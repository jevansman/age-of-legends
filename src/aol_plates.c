// Age of Legends: the Plates as small sprites (18 since test 137, with the Blank Plate).
//
// ARCEUS's entrance at Spear Pillar: "maybe all the plates should be laying sideways and when he arrives they stand up
// like they are now and come around him. each type he changes into the plate of that typing should glow."
//   special AoL_PlatesSpawn   all of them appear lying flat where CYRUS laid them (swap the ring's metatiles to floor next)
//   special AoL_PlatesRise    + waitstate: one by one they stand up, then sweep in round ARCEUS and keep circling
//   special AoL_PlatesGlow    VAR_0x8004 = plate (0-17, plates_build.PLATES order), 0xFF = none; also called by
//                             AoL_ArceusTypeFlash (aol_war.c) as it steps through the types
//   special AoL_PlatesReturn  + waitstate: they fly back to the ring and stand where they were (lay the standing
//                             metatiles next)
//   special AoL_PlatesEnd     the sprites go
//
// (design note)
// him off to the left ... can we keep them circling him until hes gone?" The circle now follows whichever ARCEUS is on
// the map (its sprite, so it rises with it at the end), and keeps going from its entrance until it leaves:
//   special AoL_PlatesCircleNow  8004 = a plate to leave out (0xFF none): back in their circle straight away, after a
//                                battle or a map change wiped them (SpearPillar ON_RESUME, FLAG_AOL_PLATES_CIRCLING)
//   special AoL_PlatesTake       8004 = plate: out of the circle into the story-scene slot, glowing (then
//                                aol_plate_move 0xFF... into ARCEUS)
//   special AoL_PlatesRejoin     the story-scene plate glides back to its place in the circle
//   aol_plate_show / aol_plate_move with x = 0xFF: at / to ARCEUS's chest
//
// The story scenes ("add the plates into the scenes throughout the game with those corresponding plates"): one plate
// at a time.
//   special AoL_ScenePlateShow  8004 plate, 8005/8006 tile, 8007 flags (1 lying flat, 2 glowing, 4 bob)
//   special AoL_ScenePlateHold  8004 plate, 8005 local id of whoever has it, 8006 pixels above the middle of
//                               their sprite (22 = held up over a person's head)
//   special AoL_ScenePlateMove  8004/8005 tile, 8006 frames, 8007 pixels up from the tile's plate spot
//   special AoL_ScenePlateHide
#include "global.h"
#include "constants/maps.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "palette.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "trig.h"
#include "constants/songs.h"
#include "constants/aol_war_plates.h"
#include "constants/aol_plates.h"
#include "constants/map_event_ids.h"

#define PLATE_COUNT     18   // test 137: the Blank Plate makes 18
#define PLATE_TILE_TAG  0x5A70
#define PLATE_PAL_TAG_A 0x5A71
#define PLATE_PAL_TAG_B 0x5A72
#define FRAME_STAND     0
#define FRAME_FLAT      PLATE_COUNT
#define FRAME_GLOW      (PLATE_COUNT * 2)
#define SCENE_SLOT      PLATE_COUNT
#define NO_PLATE        0xFF
#define PLATE_MAGIC     0x5A70   // in each plate sprite's data[7], to tell it from a sprite that took its slot

// ARCEUS stands at (22,7); the ring circles the middle of its body
#define ORBIT_X   (22 * 16 + 8)
#define ORBIT_Y   (7 * 16 - 10)
#define ORBIT_RX  44
#define ORBIT_RY  16

static const u32 sPlateGfx[] = INCGFX_U32("graphics/aol_fx/plates.png", ".4bpp");
static const u16 sPlatePalA[] = INCGFX_U16("graphics/aol_fx/plates_a.pal", ".gbapal");
static const u16 sPlatePalB[] = INCGFX_U16("graphics/aol_fx/plates_b.pal", ".gbapal");

// where each plate lies in the ring, in plates_build.PLATES order
static const u8 sRing[PLATE_COUNT][2] = {
    {AOL_PLATE_FLAME_X, AOL_PLATE_FLAME_Y},   {AOL_PLATE_SPLASH_X, AOL_PLATE_SPLASH_Y},
    {AOL_PLATE_ZAP_X, AOL_PLATE_ZAP_Y},       {AOL_PLATE_MEADOW_X, AOL_PLATE_MEADOW_Y},
    {AOL_PLATE_ICICLE_X, AOL_PLATE_ICICLE_Y}, {AOL_PLATE_FIST_X, AOL_PLATE_FIST_Y},
    {AOL_PLATE_TOXIC_X, AOL_PLATE_TOXIC_Y},   {AOL_PLATE_EARTH_X, AOL_PLATE_EARTH_Y},
    {AOL_PLATE_SKY_X, AOL_PLATE_SKY_Y},       {AOL_PLATE_MIND_X, AOL_PLATE_MIND_Y},
    {AOL_PLATE_INSECT_X, AOL_PLATE_INSECT_Y}, {AOL_PLATE_STONE_X, AOL_PLATE_STONE_Y},
    {AOL_PLATE_SPOOKY_X, AOL_PLATE_SPOOKY_Y}, {AOL_PLATE_DRACO_X, AOL_PLATE_DRACO_Y},
    {AOL_PLATE_DREAD_X, AOL_PLATE_DREAD_Y},   {AOL_PLATE_IRON_X, AOL_PLATE_IRON_Y},
    {AOL_PLATE_PIXIE_X, AOL_PLATE_PIXIE_Y},   {AOL_PLATE_BLANK_X, AOL_PLATE_BLANK_Y},
};

// the order they stand up in: from the head of the altar, both sides together
static const u8 sRiseOrder[PLATE_COUNT] = {17, 15, 13, 14, 8, 12, 16, 6, 0, 1, 3, 4, 7, 11, 5, 10, 2, 9};

enum {
    PM_OFF,
    PM_STILL,   // where it is
    PM_HOP,     // standing up: a little jump on the spot
    PM_GLIDE,   // from (sx,sy) to (ex,ey)
    PM_ORBIT,   // round ARCEUS
    PM_HOLD,    // over someone's head
};

struct PlateSprite
{
    u8 spriteId;
    u8 mode;
    u8 plate;
    u8 frame;
    u8 bob;
    u8 holder;      // object event id, PM_HOLD
    s16 x, y;       // world pixels (the map's top-left corner is 0,0)
    s16 sx, sy, ex, ey;
    u16 t, len;
    s16 lift;
    u8 thenCircle;  // a glide that ends in the circle
};

static EWRAM_DATA struct PlateSprite sPl[PLATE_COUNT + 1] = {0};
// (EWRAM can only start at zero, so these three hold their value plus one: 0 = none)
static EWRAM_DATA u8 sPlateTaskP1 = 0;
static EWRAM_DATA u8 sAngle = 0;
static EWRAM_DATA u8 sGlowP1 = 0;
static EWRAM_DATA u8 sGlowMatrixP1 = 0;
#define sPlateTask  ((u8)(sPlateTaskP1 - 1))
#define sGlow       ((u8)(sGlowP1 - 1))
#define sGlowMatrix ((u8)(sGlowMatrixP1 - 1))
static EWRAM_DATA u16 sGlowAge = 0;
static EWRAM_DATA u8 sWaiting = 0;   // 1: AoL_PlatesRise, 2: AoL_PlatesReturn are holding the script
static EWRAM_DATA u16 sClock = 0;
// the middle of the circle, in the plates' own pixels, following ARCEUS's sprite (see CircleCentre)
static EWRAM_DATA s16 sCx = 0, sCy = 0;
static EWRAM_DATA s16 sDy = 0;
static EWRAM_DATA bool8 sDyKnown = FALSE;
static EWRAM_DATA bool8 sArceusShown = FALSE;
// AoL_PlatesCircleNow's plates come out on the plate task's next frame (leave-out plate + 1; 0 = none pending):
// ON_RESUME runs before the field's own sprites are made again, and a plate made then could have its sprite slot
// handed to someone else's sprite
static EWRAM_DATA u16 sCirclePendingP1 = 0;

static const struct OamData sOam8 = {.shape = SPRITE_SHAPE(8x8), .size = SPRITE_SIZE(8x8), .priority = 1};

static void Task_Plates(u8 taskId);

// A battle or a map change wipes every sprite and task; when that has happened, the plates this file thinks it
// has are long gone, so forget them rather than destroy sprites that now belong to someone else.
static void ForgetIfWiped(void)
{
    if (sPlateTaskP1 != 0 && FuncIsActiveTask(Task_Plates) && gTasks[sPlateTask].func == Task_Plates)
        return;
    memset(sPl, 0, sizeof(sPl));
    sPlateTaskP1 = 0;
    sGlowP1 = 0;
    sGlowMatrixP1 = 0;
    sWaiting = 0;
}

static bool8 LoadPlateGfx(void)
{
    if (GetSpriteTileStartByTag(PLATE_TILE_TAG) == 0xFFFF)
    {
        struct SpriteSheet sheet = {sPlateGfx, PLATE_COUNT * 3 * TILE_SIZE_4BPP, PLATE_TILE_TAG};
        if (!CanAllocSpriteTiles(PLATE_COUNT * 3))
            return FALSE;
        LoadSpriteSheet(&sheet);
    }
    if (IndexOfSpritePaletteTag(PLATE_PAL_TAG_A) == 0xFF)
        LoadSpritePaletteWithTag(sPlatePalA, PLATE_PAL_TAG_A);
    if (IndexOfSpritePaletteTag(PLATE_PAL_TAG_B) == 0xFF)
        LoadSpritePaletteWithTag(sPlatePalB, PLATE_PAL_TAG_B);
    return TRUE;
}

static void FreePlateGfxIfDone(void)
{
    u32 i;
    for (i = 0; i <= PLATE_COUNT; i++)
    {
        if (sPl[i].mode != PM_OFF)
            return;
    }
    FreeSpriteTilesByTag(PLATE_TILE_TAG);
    FreeSpritePaletteByTag(PLATE_PAL_TAG_A);
    FreeSpritePaletteByTag(PLATE_PAL_TAG_B);
    if (sGlowMatrix != 0xFF)
    {
        FreeOamMatrix(sGlowMatrix);
        sGlowMatrixP1 = (u8)((0xFF) + 1);
    }
    sGlowP1 = (u8)((NO_PLATE) + 1);
    if (sPlateTask != TASK_NONE && FuncIsActiveTask(Task_Plates))
        DestroyTask(sPlateTask);
    sPlateTaskP1 = (u8)((TASK_NONE) + 1);
}

static void EnsureTask(void)
{
    if (sPlateTask == TASK_NONE || !FuncIsActiveTask(Task_Plates))
        sPlateTaskP1 = (u8)((CreateTask(Task_Plates, 90)) + 1);
}

static bool8 SpawnPlate(u32 slot, u32 plate, s16 x, s16 y, u8 frame)
{
    ForgetIfWiped();
    struct SpriteTemplate tmpl;
    u8 spriteId;

    if (sPl[slot].mode != PM_OFF)
        DestroySprite(&gSprites[sPl[slot].spriteId]);
    sPl[slot].mode = PM_OFF;
    if (!LoadPlateGfx())
        return FALSE;
    tmpl.tileTag = PLATE_TILE_TAG;
    tmpl.paletteTag = plate < 11 ? PLATE_PAL_TAG_A : PLATE_PAL_TAG_B;
    tmpl.oam = &sOam8;
    tmpl.anims = gDummySpriteAnimTable;
    tmpl.images = NULL;
    tmpl.affineAnims = gDummySpriteAffineAnimTable;
    tmpl.callback = SpriteCallbackDummy;
    spriteId = CreateSpriteUnchecked(&tmpl, 0, 0, 1);
    if (spriteId == MAX_SPRITES)
        return FALSE;
    gSprites[spriteId].coordOffsetEnabled = TRUE;
    gSprites[spriteId].invisible = TRUE;
    gSprites[spriteId].data[7] = PLATE_MAGIC;
    sPl[slot].spriteId = spriteId;
    sPl[slot].plate = plate;
    sPl[slot].frame = frame;
    sPl[slot].x = x;
    sPl[slot].y = y;
    sPl[slot].bob = FALSE;
    sPl[slot].lift = 0;
    sPl[slot].t = 0;
    sPl[slot].thenCircle = FALSE;
    sPl[slot].mode = PM_STILL;
    EnsureTask();
    return TRUE;
}

static void KillPlate(u32 slot)
{
    ForgetIfWiped();
    if (sPl[slot].mode == PM_OFF)
        return;
    if (slot == sGlow)
    {
        gSprites[sPl[slot].spriteId].oam.affineMode = ST_OAM_AFFINE_OFF;
        sGlowP1 = (u8)((NO_PLATE) + 1);
    }
    DestroySprite(&gSprites[sPl[slot].spriteId]);
    sPl[slot].mode = PM_OFF;
}

// the spot a standing plate's sprite sits on, for a ring tile (the same place as the standing metatile's plate)
static void RingSpot(u32 plate, s16 *x, s16 *y, bool32 flat)
{
    *x = sRing[plate][0] * 16 + 17;
    *y = sRing[plate][1] * 16 + (flat ? 19 : 18);
}

static void OrbitSpot(u32 plate, u8 angle, s16 *x, s16 *y)
{
    u8 a = angle + (plate * 256) / PLATE_COUNT;
    *x = sCx + Cos(a, ORBIT_RX);
    *y = sCy + Sin(a, ORBIT_RY);
}

// The middle of the circle: under the middle of whichever ARCEUS is on the map, at the height the circle has always
// had round it (measured once from ARCEUS standing on the altar at (22,7)), so it follows ARCEUS when it moves or
// rises. ox, oy: where the plates' (0,0) is on screen this frame.
static void CircleCentre(s16 ox, s16 oy)
{
    static const u8 sArceusIds[] = {LOCALID_AOL_WSP_ARCEUS, LOCALID_AOL_WSP_ARCEUS_E, LOCALID_AOL_WSP_ARCEUS_P};
    static const u8 sHallIds[] = {LOCALID_HALL_OF_ORIGIN_ARCEUS};
    const u8 *ids = sArceusIds;
    u32 i, count = ARRAY_COUNT(sArceusIds);

    // test 163: the Plates circle ARCEUS in the Hall of Origin too
    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_HALL_OF_ORIGIN)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_HALL_OF_ORIGIN))
    {
        ids = sHallIds;
        count = ARRAY_COUNT(sHallIds);
    }
    sArceusShown = FALSE;
    for (i = 0; i < count; i++)
    {
        u8 id = GetObjectEventIdByLocalIdAndMap(ids[i], gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
        struct ObjectEvent *obj;
        struct Sprite *h;
        if (id >= OBJECT_EVENTS_COUNT)
            continue;
        obj = &gObjectEvents[id];
        if (!obj->active || obj->invisible || obj->spriteId >= MAX_SPRITES)
            continue;
        h = &gSprites[obj->spriteId];
        if (h->invisible)
            continue;
        if (!sDyKnown && !obj->singleMovementActive
         && obj->currentCoords.x == 22 + MAP_OFFSET && obj->currentCoords.y == 7 + MAP_OFFSET)
        {
            sDy = (oy + ORBIT_Y) - (h->y + h->y2);
            sDyKnown = TRUE;
        }
        sCx = h->x + h->x2 - ox;
        sCy = h->y + h->y2 + (sDyKnown ? sDy : 0) - oy;
        sArceusShown = TRUE;
        return;
    }
}

static void UpdateCentreNow(void)
{
    s16 ox, oy;
    SetSpritePosToMapCoords(MAP_OFFSET, MAP_OFFSET, &ox, &oy);
    CircleCentre(ox - 8, oy - 8);
}

static void StartGlide(u32 slot, s16 ex, s16 ey, u16 len)
{
    sPl[slot].sx = sPl[slot].x;
    sPl[slot].sy = sPl[slot].y;
    sPl[slot].ex = ex;
    sPl[slot].ey = ey;
    sPl[slot].t = 0;
    sPl[slot].len = len ? len : 1;
    sPl[slot].mode = PM_GLIDE;
}

static void DrawPlate(u32 slot, s16 ox, s16 oy)
{
    struct PlateSprite *p = &sPl[slot];
    struct Sprite *sprite = &gSprites[p->spriteId];
    s32 y = p->y - p->lift;
    u32 frame = p->frame + p->plate;

    if (p->bob)
        y += Sin((sClock * 4) & 0xFF, 2);
    if (slot == sGlow)
        frame = FRAME_GLOW + p->plate;
    sprite->x = ox + p->x;
    sprite->y = oy + y;
    sprite->oam.tileNum = sprite->sheetTileStart + frame;
    sprite->invisible = (p->mode == PM_ORBIT && !sArceusShown);
    // behind ARCEUS on the far side of the circle, in front of it on the near side
    if (p->mode == PM_ORBIT && p->y < sCy)
    {
        sprite->oam.priority = 2;
        sprite->subpriority = 255;
    }
    else
    {
        sprite->oam.priority = 1;
        sprite->subpriority = 1;
    }
    {
        s32 scrX = sprite->x + gSpriteCoordOffsetX;
        s32 scrY = sprite->y + gSpriteCoordOffsetY;
        if (scrX < -32 || scrX > DISPLAY_WIDTH + 32 || scrY < -32 || scrY > DISPLAY_HEIGHT + 32)
            sprite->invisible = TRUE;
    }
}

static void Task_Plates(u8 taskId)
{
    s16 ox, oy;
    u32 i, busy = 0;

    sClock++;
    sAngle += 2;
    SetSpritePosToMapCoords(MAP_OFFSET, MAP_OFFSET, &ox, &oy);
    // plates count from a corner 8 pixels up and left of the map's, so a tile's middle is x * 16 + 16, y * 16 + 16;
    // + 17 keeps this file's code the same length, so every function stays put and players' cheat codes still fit
    // (test 218: the tile spots used + 8, which hung every plate half a tile up and to the left of where it lay)
    ox -= 8;
    oy -= 8;
    CircleCentre(ox, oy);
    // a plate whose sprite is no longer its own (the field remade its sprites under it) is dropped, never moved, and
    // if it was circling it comes straight back
    {
        bool32 lost = FALSE;
        for (i = 0; i <= PLATE_COUNT; i++)
        {
            struct Sprite *sp = &gSprites[sPl[i].spriteId];
            if (sPl[i].mode == PM_OFF || sPl[i].spriteId >= MAX_SPRITES)
                continue;
            if (!sp->inUse || sp->data[7] != PLATE_MAGIC || sp->callback != SpriteCallbackDummy)
            {
                if (sPl[i].mode == PM_ORBIT && i < PLATE_COUNT)
                    lost = TRUE;
                sPl[i].mode = PM_OFF;
                if (i == sGlow)
                    sGlowP1 = (u8)((NO_PLATE) + 1);
            }
        }
        if (lost && sCirclePendingP1 == 0)
            sCirclePendingP1 = (u16)NO_PLATE + 1;
    }
    if (sCirclePendingP1 != 0)
    {
        u8 leaveOut = sCirclePendingP1 - 1;
        sCirclePendingP1 = 0;
        for (i = 0; i < PLATE_COUNT; i++)
        {
            s16 x, y;
            if (i == leaveOut || sPl[i].mode != PM_OFF)
                continue;
            OrbitSpot(i, sAngle, &x, &y);
            if (SpawnPlate(i, i, x, y, FRAME_STAND))
                sPl[i].mode = PM_ORBIT;
        }
    }
    for (i = 0; i <= PLATE_COUNT; i++)
    {
        struct PlateSprite *p = &sPl[i];
        switch (p->mode)
        {
        case PM_OFF:
            continue;
        case PM_HOP:
            // up and down over 14 frames, standing up at the top of the jump
            p->t++;
            p->lift = Sin((p->t * 128) / 14, 7);
            if (p->t == 7)
            {
                p->frame = FRAME_STAND;
                RingSpot(p->plate, &p->x, &p->y, FALSE);
            }
            if (p->t >= 14)
            {
                p->lift = 0;
                p->mode = PM_STILL;
            }
            busy++;
            break;
        case PM_GLIDE:
        {
            // eased: quick off the mark, slowing into place
            s32 t = ++p->t;
            s32 n = p->len;
            s32 e = 256 - ((n - t) * (n - t) * 256) / (n * n);
            p->x = p->sx + ((p->ex - p->sx) * e) / 256;
            p->y = p->sy + ((p->ey - p->sy) * e) / 256;
            if (i < PLATE_COUNT && sWaiting == 1)
                p->lift = Sin((t * 128) / n, 10);
            if (t >= n)
            {
                p->x = p->ex;
                p->y = p->ey;
                p->lift = 0;
                p->mode = ((i < PLATE_COUNT && sWaiting == 1) || p->thenCircle) ? PM_ORBIT : PM_STILL;
                p->thenCircle = FALSE;
            }
            busy++;
            break;
        }
        case PM_ORBIT:
            OrbitSpot(p->plate, sAngle, &p->x, &p->y);
            break;
        case PM_HOLD:
        {
            struct ObjectEvent *obj = &gObjectEvents[p->holder];
            if (obj->active)
            {
                struct Sprite *h = &gSprites[obj->spriteId];
                gSprites[p->spriteId].x = h->x + h->x2;
                gSprites[p->spriteId].y = h->y + h->y2 - p->lift + Sin((sClock * 4) & 0xFF, 1);
                gSprites[p->spriteId].oam.tileNum = gSprites[p->spriteId].sheetTileStart + p->frame + p->plate;
                gSprites[p->spriteId].oam.priority = 1;
                gSprites[p->spriteId].invisible = h->invisible;
            }
            else
            {
                gSprites[p->spriteId].invisible = TRUE;
            }
            continue;
        }
        }
        DrawPlate(i, ox, oy);
    }

    // the glowing plate swells and settles
    if (sGlow != NO_PLATE && sGlowMatrix != 0xFF)
    {
        s32 s;
        sGlowAge++;
        if (sGlowAge < 8)
            s = 256 + sGlowAge * 24;
        else if (sGlowAge < 16)
            s = 448 - (sGlowAge - 8) * 12;
        else
            s = 352 + Sin((sClock * 8) & 0xFF, 16);
        SetOamMatrixRotationScaling(sGlowMatrix, s, s, 0);
    }

    // the script waiting on the plates?
    if (sWaiting)
    {
        bool32 done = TRUE;
        for (i = 0; i < PLATE_COUNT; i++)
        {
            if (sPl[i].mode == PM_HOP || sPl[i].mode == PM_GLIDE)
                done = FALSE;
            if (sWaiting == 1 && sPl[i].mode == PM_STILL)
                done = FALSE;
        }
        if (sWaiting == 1)
        {
            // standing up one at a time, then each sweeps off to its place on the circle
            static const u8 sRiseGap = 5;
            u16 t = gTasks[taskId].data[0]++;
            if (t % sRiseGap == 0 && t / sRiseGap < PLATE_COUNT)
            {
                u32 k = sRiseOrder[t / sRiseGap];
                if (sPl[k].mode == PM_STILL)
                {
                    sPl[k].mode = PM_HOP;
                    sPl[k].t = 0;
                    PlaySE(SE_BALL_TRAY_BALL);
                }
            }
            if (t == PLATE_COUNT * sRiseGap + 30)
            {
                // every plate leaves the ring for its place on the circle at once
                PlaySE(SE_M_COSMIC_POWER);
                for (i = 0; i < PLATE_COUNT; i++)
                {
                    s16 ex, ey;
                    OrbitSpot(i, sAngle + 80, &ex, &ey); // where its place on the circle will be when it gets there
                    StartGlide(i, ex, ey, 40);
                }
            }
            if (t < PLATE_COUNT * sRiseGap + 31)
                done = FALSE;
        }
        if (done)
        {
            // AoL_PlatesGather: they've all met in the middle, and become one
            if (sWaiting == 3)
            {
                for (i = 0; i < PLATE_COUNT; i++)
                    KillPlate(i);
            }
            sWaiting = 0;
            gTasks[taskId].data[0] = 0;
            ScriptContext_Enable();
        }
    }
}

void AoL_PlatesSpawn(void)
{
    u32 i;
    for (i = 0; i < PLATE_COUNT; i++)
    {
        s16 x, y;
        RingSpot(i, &x, &y, TRUE);
        SpawnPlate(i, i, x, y, FRAME_FLAT);
    }
}

void AoL_PlatesRise(void)
{
    ForgetIfWiped();
    if (sPlateTask == TASK_NONE)
    {
        ScriptContext_Enable();
        return;
    }
    gTasks[sPlateTask].data[0] = 0;
    sWaiting = 1;
}

void AoL_PlatesGlowPlate(u8 plate)
{
    ForgetIfWiped();
    if (sGlow != NO_PLATE && sPl[sGlow].mode != PM_OFF)
    {
        struct Sprite *old = &gSprites[sPl[sGlow].spriteId];
        old->oam.affineMode = ST_OAM_AFFINE_OFF;
        CalcCenterToCornerVec(old, old->oam.shape, old->oam.size, old->oam.affineMode);
    }
    sGlowP1 = (u8)((NO_PLATE) + 1);
    if (plate >= PLATE_COUNT || sPl[plate].mode == PM_OFF)
        return;
    if (sGlowMatrix == 0xFF)
        sGlowMatrixP1 = (u8)((AllocOamMatrix()) + 1);
    sGlowP1 = (u8)((plate) + 1);
    sGlowAge = 0;
    if (sGlowMatrix != 0xFF)
    {
        struct Sprite *s = &gSprites[sPl[plate].spriteId];
        s->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
        s->oam.matrixNum = sGlowMatrix;
        CalcCenterToCornerVec(s, s->oam.shape, s->oam.size, s->oam.affineMode);
        SetOamMatrixRotationScaling(sGlowMatrix, 0x100, 0x100, 0);
    }
}

void AoL_PlatesGlow(void)
{
    AoL_PlatesGlowPlate(gSpecialVar_0x8004);
}

bool8 AoL_PlatesAreCircling(void)
{
    return sPl[0].mode == PM_ORBIT;
}

void AoL_PlatesReturn(void)
{
    ForgetIfWiped();
    u32 i;
    AoL_PlatesGlowPlate(NO_PLATE);
    if (sPlateTask == TASK_NONE)
    {
        ScriptContext_Enable();
        return;
    }
    for (i = 0; i < PLATE_COUNT; i++)
    {
        s16 x, y;
        if (sPl[i].mode == PM_OFF)
            continue;
        RingSpot(i, &x, &y, FALSE);
        sPl[i].frame = FRAME_STAND;
        StartGlide(i, x, y, 36 + (i % 4) * 6);
    }
    PlaySE(SE_M_COSMIC_POWER);
    sWaiting = 2;
}

void AoL_PlatesEnd(void)
{
    u32 i;
    AoL_PlatesGlowPlate(NO_PLATE);
    for (i = 0; i < PLATE_COUNT; i++)
        KillPlate(i);
    sWaiting = 0;
    FreePlateGfxIfDone();
}

// ------------------------------------------------------------------ one plate in a story scene
void AoL_ScenePlateShow(void)
{
    u16 flags = gSpecialVar_0x8007;
    s16 x = gSpecialVar_0x8005 * 16 + 17;
    s16 y = gSpecialVar_0x8006 * 16 + ((flags & 1) ? 19 : 18);

    if (gSpecialVar_0x8005 == 0xFF)
    {
        // at ARCEUS's chest
        ForgetIfWiped();
        UpdateCentreNow();
        x = sCx;
        y = sCy - 6;
    }

    if (!SpawnPlate(SCENE_SLOT, gSpecialVar_0x8004, x, y, (flags & 1) ? FRAME_FLAT : FRAME_STAND))
        return;
    sPl[SCENE_SLOT].bob = (flags & 4) != 0;
    if (flags & 2)
        sGlowP1 = (u8)((SCENE_SLOT) + 1), sGlowAge = 0;
}

void AoL_ScenePlateHold(void)
{
    ForgetIfWiped();
    u8 objId = GetObjectEventIdByLocalIdAndMap(gSpecialVar_0x8005, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
    struct PlateSprite *p = &sPl[SCENE_SLOT];

    if (objId >= OBJECT_EVENTS_COUNT)
        return;
    if (p->mode == PM_OFF || p->plate != gSpecialVar_0x8004)
    {
        if (!SpawnPlate(SCENE_SLOT, gSpecialVar_0x8004, 0, 0, FRAME_STAND))
            return;
    }
    if (sGlow == SCENE_SLOT)
        sGlowP1 = (u8)((NO_PLATE) + 1);
    p->frame = FRAME_STAND;
    p->holder = objId;
    p->lift = gSpecialVar_0x8006;
    p->mode = PM_HOLD;
}

void AoL_ScenePlateMove(void)
{
    ForgetIfWiped();
    struct PlateSprite *p = &sPl[SCENE_SLOT];
    if (p->mode == PM_OFF)
        return;
    if (p->mode == PM_HOLD)
    {
        // from wherever its holder is now
        struct Sprite *h = &gSprites[gObjectEvents[p->holder].spriteId];
        s16 ox, oy;
        SetSpritePosToMapCoords(MAP_OFFSET, MAP_OFFSET, &ox, &oy);
        p->x = h->x + h->x2 - (ox - 8);
        p->y = h->y + h->y2 - p->lift - (oy - 8);
        p->lift = 0;
    }
    p->frame = FRAME_STAND;
    if (gSpecialVar_0x8004 == 0xFF)
    {
        // into ARCEUS's chest (up 26 = where the old (22,7) target was)
        UpdateCentreNow();
        StartGlide(SCENE_SLOT, sCx, sCy + 20 - (s16)gSpecialVar_0x8007, gSpecialVar_0x8006);
        return;
    }
    StartGlide(SCENE_SLOT, gSpecialVar_0x8004 * 16 + 17, gSpecialVar_0x8005 * 16 + 18 - (s16)gSpecialVar_0x8007, gSpecialVar_0x8006);
}

void AoL_ScenePlateHide(void)
{
    KillPlate(SCENE_SLOT);
    FreePlateGfxIfDone();
}

// Test 163 ( (design note)
// legend plate"): special AoL_PlatesGather + waitstate. Every circling plate spirals in to the middle of ARCEUS, a little
// apart from each other, and they're gone; the script then shows the LEGEND PLATE (aol_plate_show 0xFF ...).
void AoL_PlatesGather(void)
{
    u32 i;
    ForgetIfWiped();
    AoL_PlatesGlowPlate(NO_PLATE);
    if (sPlateTask == TASK_NONE)
    {
        ScriptContext_Enable();
        return;
    }
    UpdateCentreNow();
    for (i = 0; i < PLATE_COUNT; i++)
    {
        if (sPl[i].mode == PM_OFF)
            continue;
        sPl[i].frame = FRAME_STAND;
        StartGlide(i, sCx, sCy - 6, 30 + i * 3);
    }
    PlaySE(SE_M_COSMIC_POWER);
    sWaiting = 3;
}

// ------------------------------------------------------------------ circling ARCEUS until it leaves
void AoL_PlatesCircleNow(void)
{
    ForgetIfWiped();
    sCirclePendingP1 = (u16)gSpecialVar_0x8004 + 1;
    EnsureTask();
}

void AoL_PlatesTake(void)
{
    u32 plate = gSpecialVar_0x8004;
    s16 x, y;

    ForgetIfWiped();
    if (plate >= PLATE_COUNT)
        return;
    if (sPl[plate].mode != PM_OFF)
    {
        x = sPl[plate].x;
        y = sPl[plate].y;
    }
    else
    {
        UpdateCentreNow();
        OrbitSpot(plate, sAngle, &x, &y);
    }
    if (sGlow == plate)
        AoL_PlatesGlowPlate(NO_PLATE);
    KillPlate(plate);
    if (!SpawnPlate(SCENE_SLOT, plate, x, y, FRAME_STAND))
        return;
    sGlowP1 = (u8)((SCENE_SLOT) + 1);
    sGlowAge = 0;
    PlaySE(SE_M_REFLECT);
}

void AoL_PlatesRejoin(void)
{
    struct PlateSprite *sc = &sPl[SCENE_SLOT];
    u32 plate;
    s16 x, y, ex, ey;
    const u16 len = 24;

    ForgetIfWiped();
    if (sc->mode == PM_OFF)
        return;
    plate = sc->plate;
    x = sc->x;
    y = sc->y - sc->lift;
    KillPlate(SCENE_SLOT);
    if (plate >= PLATE_COUNT || !SpawnPlate(plate, plate, x, y, FRAME_STAND))
        return;
    UpdateCentreNow();
    OrbitSpot(plate, sAngle + len * 2, &ex, &ey); // where its place will be when it gets there
    StartGlide(plate, ex, ey, len);
    sPl[plate].thenCircle = TRUE;
}
