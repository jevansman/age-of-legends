// Age of Legends test 182: "at least 1 scene of mew flying by in each region after he's freed
// ... and at least 1 scene of red looking for it in each region". The Red-just-misses-Mew scenes (Ilex shrine,
// Route 124, Route 210's fog) and Eterna Forest's fly-by bring their people in with these specials, so no map needs
// new objects: each one is put on the map for the scene, next to you, and taken off again at the end.
//
//   AoL_CameoSpawn   8004 graphics id, 8005 local id (use 231-239), 8006/8007 x/y (from you, or the map's own
//                    coordinates with flag 4), 8008 facing (DIR_*, 0 = down), 8009 flags: 1 no shadow, 2 starts
//                    hidden (for fly_down_slow), 4 x/y are map coordinates, 8 drawn in front of the others. VAR_RESULT = TRUE if it's out.
//   AoL_CameoRemove  8004 local id: takes it off the map.
//   AoL_CameoPoint   8004 local id (255 you), 8005/8006 pixel nudge: 8004/8005 = that point, for the effects.
//   AoL_CameoMewDue  8004 which scene (0 Ilex, 1 Route 124, 2 Route 210 fog, 3 Eterna Forest): VAR_RESULT = TRUE if
//                    it should play here and now.
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "field_player_avatar.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/map_groups.h"
#include "constants/vars.h"

void AoL_CameoSpawn(void)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    u16 flags = gSpecialVar_0x8009;
    s16 x = (s16)gSpecialVar_0x8006, y = (s16)gSpecialVar_0x8007;
    u8 dir = gSpecialVar_0x8008 ? gSpecialVar_0x8008 : DIR_SOUTH;
    u8 id;

    if (flags & 4)
    {
        x += MAP_OFFSET;
        y += MAP_OFFSET;
    }
    else
    {
        x += player->currentCoords.x;
        y += player->currentCoords.y;
    }
    gSpecialVar_Result = FALSE;
    id = SpawnSpecialObjectEventParameterized(gSpecialVar_0x8004, MOVEMENT_TYPE_NONE, gSpecialVar_0x8005, x, y,
                                              player->currentElevation);
    if (id >= OBJECT_EVENTS_COUNT)
        return;
    if (flags & 1)
        gObjectEvents[id].noShadow = TRUE;
    if (flags & 2)
        gSprites[gObjectEvents[id].spriteId].invisible = TRUE;
    if (flags & 8)
    {
        gObjectEvents[id].fixedPriority = TRUE;
        gSprites[gObjectEvents[id].spriteId].subpriority = 0;
    }
    ObjectEventTurn(&gObjectEvents[id], dir);
    gSpecialVar_Result = TRUE;
}

// special AoL_CameoPoint: 8004 local id (255 = you), 8005/8006 pixel nudge -> 8004/8005 that spot in the map's
// pixels, ready for the effect specials (src/aol_fx.c)
void AoL_CameoPoint(void)
{
    u8 id;
    s16 ox = (s16)gSpecialVar_0x8005, oy = (s16)gSpecialVar_0x8006;

    if (gSpecialVar_0x8004 == LOCALID_PLAYER)
        id = gPlayerAvatar.objectEventId;
    else if (TryGetObjectEventIdByLocalIdAndMap(gSpecialVar_0x8004, gSaveBlock1Ptr->location.mapNum,
                                                gSaveBlock1Ptr->location.mapGroup, &id))
        id = gPlayerAvatar.objectEventId;
    gSpecialVar_0x8004 = (gObjectEvents[id].currentCoords.x - MAP_OFFSET) * 16 + ox;
    gSpecialVar_0x8005 = (gObjectEvents[id].currentCoords.y - MAP_OFFSET) * 16 + oy;
}

void AoL_CameoRemove(void)
{
    u8 id;

    if (!TryGetObjectEventIdByLocalIdAndMap(gSpecialVar_0x8004, gSaveBlock1Ptr->location.mapNum,
                                            gSaveBlock1Ptr->location.mapGroup, &id))
        RemoveObjectEvent(&gObjectEvents[id]);
}

bool32 AoL_CameoMewDueFor(u32 which)
{
    u16 here = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    bool32 due = FALSE;

    // Mew is free from the Pokemon Mansion until Red finds it at the start of the war (test 181)
    if (!FlagGet(FLAG_AOL_MEW_RESCUED) || VarGet(VAR_AOL_WAR) != 0 || FlagGet(FLAG_AOL_WAR_READY))
        return FALSE;
    switch (which)
    {
    case 0:
        due = (here == MAP_ILEX_FOREST && !FlagGet(FLAG_AOL_RED_MISSED_MEW_JOHTO));
        break;
    case 1:
        // a little way out from Lilycove, so Red has room to fly in behind you
        due = (here == MAP_ROUTE124 && !FlagGet(FLAG_AOL_RED_MISSED_MEW_HOENN)
               && gSaveBlock1Ptr->pos.x >= 12 && TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING));
        break;
    case 2:
        due = (here == MAP_ROUTE210_SOUTH && !FlagGet(FLAG_AOL_RED_MISSED_MEW_SINNOH));
        break;
    case 3:
        // once you're up the first path from Route 205, where the forest opens out
        due = (here == MAP_ETERNA_FOREST && !FlagGet(FLAG_AOL_MEW_SEEN_ETERNA) && gSaveBlock1Ptr->pos.y <= 76);
        break;
    }
    return due;
}

void AoL_CameoMewDue(void)
{
    gSpecialVar_Result = AoL_CameoMewDueFor(gSpecialVar_0x8004);
}

// ---------------------------------------------------------------------------------------------------- flying
// test 183. One flier at a time.
// special AoL_CameoFly (+ waitstate): 8004 local id; it is drawn (8005, 8006) pixels off its own tile and glides
// to (8007, 8008) over 8009 frames (y up is negative), flapping, turned the way it's going. 800A flags: 1 slows
// into the end (a landing or a hover), 2 starts slow (a take-off), 4 it then hovers there, bobbing and flapping,
// until the next AoL_CameoFly or until it's taken off the map, 8 it has landed: back on its own tile, drawn in
// the normal order, its shadow back. It's drawn over everything while it's off its tile.
#include "task.h"
#include "trig.h"
#include "field_effect_helpers.h"
#include "script.h"
#include "sound.h"
#include "constants/songs.h"

static EWRAM_DATA struct {
    u8 localId, flags, hoverTask, priority;
    bool8 hovering;
    s16 x0, y0, x1, y1;
    u16 frames, timer;
} sFly = {0};

static struct ObjectEvent *FlyObject(void)
{
    u8 id;

    if (TryGetObjectEventIdByLocalIdAndMap(sFly.localId, gSaveBlock1Ptr->location.mapNum,
                                           gSaveBlock1Ptr->location.mapGroup, &id))
        return NULL;
    return &gObjectEvents[id];
}

static void FlyFlap(struct ObjectEvent *obj)
{
    if (ObjectEventClearHeldMovementIfFinished(obj) || !obj->heldMovementActive)
        ObjectEventSetHeldMovement(obj, GetWalkInPlaceFastMovementAction(obj->facingDirection));
}

static void FlyDraw(struct ObjectEvent *obj, s32 x, s32 y)
{
    struct Sprite *sprite = &gSprites[obj->spriteId];
    bool32 up = (x != 0 || y != 0);

    sprite->x2 = x;
    sprite->y2 = y;
    obj->fixedPriority = up;
    if (up)
    {
        sprite->oam.priority = 1;
        sprite->subpriority = 0;
    }
}

static void Task_CameoHover(u8 taskId)
{
    struct ObjectEvent *obj = FlyObject();

    if (!sFly.hovering || obj == NULL)
    {
        sFly.hovering = FALSE;
        DestroyTask(taskId);
        return;
    }
    FlyFlap(obj);
    FlyDraw(obj, sFly.x1, sFly.y1 + Sin((gTasks[taskId].data[0]++ * 6) & 0xFF, 3));
}

static void Task_CameoFly(u8 taskId)
{
    struct ObjectEvent *obj = FlyObject();
    s32 p, e;

    if (obj == NULL)
    {
        ScriptContext_Enable();
        DestroyTask(taskId);
        return;
    }
    if (sFly.timer % 18 == 0)
        PlaySE(SE_M_WING_ATTACK);
    p = (sFly.timer * 256) / sFly.frames;           // 0..256
    e = p;
    if ((sFly.flags & 3) == 3)
        e = (p * p * (768 - 2 * p)) / 65536;        // slow at both ends
    else if (sFly.flags & 1)
        e = 256 - ((256 - p) * (256 - p)) / 256;
    else if (sFly.flags & 2)
        e = (p * p) / 256;
    FlyFlap(obj);
    FlyDraw(obj, sFly.x0 + ((sFly.x1 - sFly.x0) * e) / 256, sFly.y0 + ((sFly.y1 - sFly.y0) * e) / 256);
    if (sFly.timer++ >= sFly.frames)
    {
        FlyDraw(obj, sFly.x1, sFly.y1);
        if (sFly.flags & 8)
        {
            FlyDraw(obj, 0, 0);
            gSprites[obj->spriteId].oam.priority = sFly.priority;
            obj->noShadow = FALSE;
            SetUpShadow(obj);
        }
        else if (sFly.flags & 4)
        {
            sFly.hovering = TRUE;
            sFly.hoverTask = CreateTask(Task_CameoHover, 80);
        }
        ScriptContext_Enable();
        DestroyTask(taskId);
    }
}

void AoL_CameoFly(void)
{
    struct ObjectEvent *obj;

    sFly.hovering = FALSE;                          // the hover task ends itself next frame
    sFly.localId = gSpecialVar_0x8004;
    sFly.x0 = (s16)gSpecialVar_0x8005;
    sFly.y0 = (s16)gSpecialVar_0x8006;
    sFly.x1 = (s16)gSpecialVar_0x8007;
    sFly.y1 = (s16)gSpecialVar_0x8008;
    sFly.frames = gSpecialVar_0x8009 ? gSpecialVar_0x8009 : 1;
    sFly.flags = gSpecialVar_0x800A;
    sFly.timer = 0;
    obj = FlyObject();
    if (obj != NULL)
    {
        UnfreezeObjectEvent(obj);
        if (!obj->fixedPriority)
            sFly.priority = gSprites[obj->spriteId].oam.priority;
        obj->noShadow = TRUE;
        if (sFly.x1 != sFly.x0)
            ObjectEventTurn(obj, sFly.x1 > sFly.x0 ? DIR_EAST : DIR_WEST);
        gSprites[obj->spriteId].invisible = FALSE;
        FlyDraw(obj, sFly.x0, sFly.y0);
    }
    CreateTask(Task_CameoFly, 80);
}
