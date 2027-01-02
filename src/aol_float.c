// Age of Legends: flight paths for map objects in scenes. A "floater" holds an object's
// drawn offset from its tile (sprite x2/y2) and moves it along straight lines and loops, flapping and
// facing the way it flies, bobbing when it hovers, optionally tinted dark (a shape under the water).
// It lasts until the object is removed. Used at Shamouti: Red's birds loop over the sea one by one and
// hover at their spots; Lugia circles under the water as a dark shape, bursts up and comes down to hover.
//
// specials (VAR_0x8004 = the object's local id on this map; offsets are pixels from its tile, up negative):
//   AoL_FloatStart  8005/8006 offset, 8007 flags (FLOAT_*)
//   AoL_FloatLine   8005/8006 to, 8007 frames, 8008 ease (0 linear, 1 out, 2 in, 3 in-out), 8009 wait
//   AoL_FloatLoop   8005/8006 centre, 8007/8008 radii, 8009 sweep (256 = a turn; + clockwise), 800A frames,
//                   800B wait. It starts from where the object is and eases onto the loop.
//   AoL_FloatSet    8005 what (0 flags, 1 tint 0-16), 8006 value, 8007 frames (tint)
//   AoL_FloatWait   waits for the object's current move to finish
#include "global.h"
#include "event_object_movement.h"
#include "palette.h"
#include "script.h"
#include "sprite.h"
#include "task.h"
#include "trig.h"
#include "event_data.h"
#include "util.h"
#include "constants/rgb.h"
#include "constants/event_object_movement.h"

#define FLOAT_FLAP     (1 << 0)
#define FLOAT_BOB      (1 << 1)
#define FLOAT_FACE     (1 << 2)   // face the way it flies
#define FLOAT_HIDDEN   (1 << 3)   // invisible until it first moves
#define FLOAT_DARK     (1 << 4)   // start tinted dark (under the water)

#define MAX_FLOATERS 8

enum { SEG_NONE, SEG_LINE, SEG_LOOP };

struct Floater {
    bool8 used, waiting;
    u8 localId, flags, seg, ease, lastDir;
    s16 x, y;               // offset now
    s16 x0, y0, x1, y1;     // line
    s16 cx, cy, rx, ry;     // loop
    s16 sweep;
    u8 a0;
    u16 k0;                 // starting distance from the centre, 256 = on the loop
    u16 t, dur, timer;
    u8 tint, tintFrom, tintTo;
    u16 tintT, tintDur;
};

static EWRAM_DATA struct Floater sFloat[MAX_FLOATERS] = {0};

static s16 VarS16(u16 v) { return (s16)v; }

static u8 Atan256(s32 y, s32 x)
{
    s32 ax = x < 0 ? -x : x, ay = y < 0 ? -y : y, r, a;
    if (ax == 0 && ay == 0)
        return 0;
    if (ax >= ay)
        r = (ay << 8) / ax;
    else
        r = (ax << 8) / ay;
    a = (32 * r + (11 * r * (256 - r)) / 256) / 256;   // 0..32 in the first octant
    if (ay > ax)
        a = 64 - a;
    if (x < 0)
        a = 128 - a;
    if (y < 0)
        a = 256 - a;
    return a & 0xFF;
}

static u32 ISqrt(u32 n)
{
    u32 r = 0, b = 1u << 30;
    while (b > n)
        b >>= 2;
    while (b)
    {
        if (n >= r + b)
        {
            n -= r + b;
            r = (r >> 1) + b;
        }
        else
        {
            r >>= 1;
        }
        b >>= 2;
    }
    return r;
}

static s32 Ease(u32 ease, s32 p) // p 0..256
{
    switch (ease)
    {
    case 1: return 256 - ((256 - p) * (256 - p)) / 256;
    case 2: return (p * p) / 256;
    case 3: return p < 128 ? (2 * p * p) / 256 : 256 - (2 * (256 - p) * (256 - p)) / 256;
    default: return p;
    }
}

static struct Floater *Find(u8 localId)
{
    u32 i;
    for (i = 0; i < MAX_FLOATERS; i++)
        if (sFloat[i].used && sFloat[i].localId == localId)
            return &sFloat[i];
    return NULL;
}

static struct ObjectEvent *GetObj(u8 localId)
{
    u8 id = GetObjectEventIdByLocalIdAndMap(localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
    return id < OBJECT_EVENTS_COUNT ? &gObjectEvents[id] : NULL;
}

static void ApplyTint(struct Floater *f, struct Sprite *sprite)
{
    u32 pal = OBJ_PLTT_ID(sprite->oam.paletteNum);
    if (gPaletteFade.active)
        return;
    if (f->tint > 0)
        BlendPalette(pal, 16, f->tint, RGB(2, 5, 10));
    else
        CpuCopy16(&gPlttBufferUnfaded[pal], &gPlttBufferFaded[pal], PLTT_SIZE_4BPP);
}

// one task runs every floater (the GBA has only 16 task slots, and scenes use plenty of effects)
static void UpdateFloater(struct Floater *f)
{
    struct ObjectEvent *obj = GetObj(f->localId);
    struct Sprite *sprite;
    s16 oldX = f->x, oldY = f->y;
    s32 bob = 0;

    if (obj == NULL)
    {
        if (f->waiting)
            ScriptContext_Enable();
        f->used = FALSE;
        return;
    }
    sprite = &gSprites[obj->spriteId];
    f->timer++;

    if (f->seg == SEG_LINE)
    {
        s32 p = Ease(f->ease, (f->t * 256) / f->dur);
        f->x = f->x0 + ((f->x1 - f->x0) * p) / 256;
        f->y = f->y0 + ((f->y1 - f->y0) * p) / 256;
    }
    else if (f->seg == SEG_LOOP)
    {
        s32 k = f->k0, ramp = f->dur / 4;
        u8 a = (f->a0 + (f->sweep * (s32)f->t) / f->dur) & 0xFF;
        if (f->t < ramp)
            k = f->k0 + ((256 - (s32)f->k0) * Ease(3, (f->t * 256) / ramp)) / 256;
        else
            k = 256;
        f->x = f->cx + (Cos(a, f->rx) * k) / 256;
        f->y = f->cy + (Sin(a, f->ry) * k) / 256;
    }
    if (f->seg != SEG_NONE)
    {
        if (++f->t > f->dur)
        {
            f->seg = SEG_NONE;
            if (f->waiting)
            {
                f->waiting = FALSE;
                ScriptContext_Enable();
            }
        }
        if (f->flags & FLOAT_HIDDEN)
        {
            f->flags &= ~FLOAT_HIDDEN;
            sprite->invisible = FALSE;
        }
    }

    // face the way it flies
    if ((f->flags & FLOAT_FACE) && (f->x != oldX || f->y != oldY))
    {
        s32 dx = f->x - oldX, dy = f->y - oldY;
        u8 dir = (abs(dx) >= abs(dy)) ? (dx > 0 ? DIR_EAST : DIR_WEST) : (dy > 0 ? DIR_SOUTH : DIR_NORTH);
        if (dir != f->lastDir && (abs(dx) + abs(dy)) >= 1)
        {
            f->lastDir = dir;
            ObjectEventTurn(obj, dir);
            ObjectEventClearHeldMovement(obj);
        }
    }
    if (f->flags & FLOAT_FLAP)
    {
        if (ObjectEventClearHeldMovementIfFinished(obj) || !obj->heldMovementActive)
            ObjectEventSetHeldMovement(obj, GetWalkInPlaceFastMovementAction(obj->facingDirection));
    }
    if ((f->flags & FLOAT_BOB) && f->seg == SEG_NONE)
        bob = Sin((f->timer * 5) & 0xFF, 3);

    sprite->x2 = f->x;
    sprite->y2 = f->y + bob;

    if (f->tintDur != 0)
    {
        f->tintT++;
        f->tint = f->tintFrom + ((s32)(f->tintTo - f->tintFrom) * f->tintT) / f->tintDur;
        if (f->tintT >= f->tintDur)
            f->tintDur = 0, f->tint = f->tintTo;
        ApplyTint(f, sprite);
    }
    else if (f->tint > 0)
    {
        ApplyTint(f, sprite);
    }
}

// is this object (local id on this map) being moved by a floater? (src/aol_sea.c leaves those alone)
bool32 AoL_FloatHas(u8 localId)
{
    u32 i;

    for (i = 0; i < MAX_FLOATERS; i++)
    {
        if (sFloat[i].used && sFloat[i].localId == localId)
            return TRUE;
    }
    return FALSE;
}

static void Task_FloatAll(u8 taskId)
{
    u32 i, n = 0;
    for (i = 0; i < MAX_FLOATERS; i++)
    {
        if (sFloat[i].used)
        {
            UpdateFloater(&sFloat[i]);
            n += sFloat[i].used;
        }
    }
    if (n == 0)
        DestroyTask(taskId);
}

void AoL_FloatStart(void)
{
    struct Floater *f = Find(gSpecialVar_0x8004);
    struct ObjectEvent *obj = GetObj(gSpecialVar_0x8004);
    u32 i;

    if (obj == NULL)
        return;
    if (f == NULL)
    {
        for (i = 0; i < MAX_FLOATERS; i++)
            if (!sFloat[i].used)
                break;
        if (i == MAX_FLOATERS)
            return;
        f = &sFloat[i];
        memset(f, 0, sizeof(*f));
        f->used = TRUE;
        f->localId = gSpecialVar_0x8004;
    }
    // test 169: a battle kills the task but leaves the floaters marked used, so a float after a battle
    // (Groudon's and Kyogre's joins) found its old floater and nothing ran it: always make sure the task is there
    if (!FuncIsActiveTask(Task_FloatAll))
        CreateTask(Task_FloatAll, 81);
    f->x = VarS16(gSpecialVar_0x8005);
    f->y = VarS16(gSpecialVar_0x8006);
    f->flags = gSpecialVar_0x8007;
    f->seg = SEG_NONE;
    f->lastDir = obj->facingDirection;
    UnfreezeObjectEvent(obj);
    gSprites[obj->spriteId].x2 = f->x;
    gSprites[obj->spriteId].y2 = f->y;
    if (f->flags & FLOAT_HIDDEN)
        gSprites[obj->spriteId].invisible = TRUE;
    if (f->flags & FLOAT_DARK)
    {
        f->tint = 13;
        ApplyTint(f, &gSprites[obj->spriteId]);
    }
}

void AoL_FloatLine(void)
{
    struct Floater *f = Find(gSpecialVar_0x8004);
    if (f == NULL)
        return;
    f->x0 = f->x, f->y0 = f->y;
    f->x1 = VarS16(gSpecialVar_0x8005);
    f->y1 = VarS16(gSpecialVar_0x8006);
    f->dur = max(gSpecialVar_0x8007, 1);
    f->ease = gSpecialVar_0x8008;
    f->t = 0;
    f->seg = SEG_LINE;
    f->waiting = gSpecialVar_0x8009 != 0;
}

void AoL_FloatLoop(void)
{
    struct Floater *f = Find(gSpecialVar_0x8004);
    s32 dx, dy, nx, ny;
    if (f == NULL)
        return;
    f->cx = VarS16(gSpecialVar_0x8005);
    f->cy = VarS16(gSpecialVar_0x8006);
    f->rx = max(VarS16(gSpecialVar_0x8007), 1);
    f->ry = max(VarS16(gSpecialVar_0x8008), 1);
    f->sweep = VarS16(gSpecialVar_0x8009);
    f->dur = max(gSpecialVar_0x800A, 1);
    f->waiting = gSpecialVar_0x800B != 0;
    dx = f->x - f->cx;
    dy = f->y - f->cy;
    nx = (dx * 256) / f->rx;
    ny = (dy * 256) / f->ry;
    f->a0 = Atan256(ny, nx);
    f->k0 = min(ISqrt(nx * nx + ny * ny), 1024);
    f->t = 0;
    f->seg = SEG_LOOP;
}

void AoL_FloatSet(void)
{
    struct Floater *f = Find(gSpecialVar_0x8004);
    if (f == NULL)
        return;
    if (gSpecialVar_0x8005 == 0)
    {
        f->flags = gSpecialVar_0x8006;
    }
    else
    {
        f->tintFrom = f->tint;
        f->tintTo = min(gSpecialVar_0x8006, 16);
        f->tintDur = gSpecialVar_0x8007;
        f->tintT = 0;
        if (f->tintDur == 0)
        {
            struct ObjectEvent *obj = GetObj(f->localId);
            f->tint = f->tintTo;
            if (obj != NULL)
                ApplyTint(f, &gSprites[obj->spriteId]);
        }
    }
}

// special + waitstate: carries on when the object's current move is done (at once if none)
static void Task_FloatWaitNow(u8 taskId)
{
    ScriptContext_Enable();
    DestroyTask(taskId);
}

void AoL_FloatWait(void)
{
    struct Floater *f = Find(gSpecialVar_0x8004);
    if (f != NULL && f->seg != SEG_NONE)
        f->waiting = TRUE;
    else
        CreateTask(Task_FloatWaitNow, 81);
}
