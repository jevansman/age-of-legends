// Age of Legends test 127 ( (design note)
// the entire game"). People who come up to you in a scene now walk in from off screen instead of being added a
// few tiles away. The path is worked out on the spot: a breadth-first search from you over tiles you could walk
// on (same collision, elevation and object rules as your own steps; no ledges, doors, stairs or water) finds the
// nearest tile outside the camera view. Everyone starts on that tile and walks the path in single file, a tile
// apart, the first one ending next to you facing you. Leaving retraces it and removes them once they're out of
// view.
//
// specials (+ waitstate):
//   AoL_CrewWalkIn   8004-8008 local ids (0 = none; the first is the leader), 8009 the side of you the leader
//                    should end on (0 any, else DIR_*; falls back to any), 800A flags (1 = you turn to face the
//                    leader, 2 = the leader shows "!" on arrival, 8 = in through the nearest door). VAR_RESULT = 1 if it worked, 0 if no path
//                    (then everyone is added where the map places them, as before).
//   AoL_CrewWalkOut  8004-8008 local ids: they walk back out of view the way they came (or by a fresh search if
//                    they've moved) and are removed. 8009 flags (4 = they run).
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "malloc.h"
#include "metatile_behavior.h"
#include "overworld.h"
#include "script.h"
#include "script_movement.h"
#include "sound.h"
#include "constants/songs.h"
#include "task.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"

#define CREW_MAX    5
#define PATH_MAX    60
#define SEARCH_R    20
#define SEARCH_W    (SEARCH_R * 2 + 1)
#define UNSEEN      0xFFFF

#define FLAG_FACE_LEADER  1
#define FLAG_LEADER_EMOTE 2
#define FLAG_FAST         4
#define FLAG_VIA_DOOR     8   // Chapter 4 replay: in through the nearest door (a cave's entrance), not round a corner

// the search's work space comes off the heap while it runs (EWRAM is full)
EWRAM_DATA static u16 *sPrev = NULL;
EWRAM_DATA static u16 *sQueue = NULL;
EWRAM_DATA static s16 sPathX[PATH_MAX] = {0};
EWRAM_DATA static s16 sPathY[PATH_MAX] = {0};
EWRAM_DATA static u8 sPathLen = 0;
EWRAM_DATA static u8 sCrew[CREW_MAX] = {0};
EWRAM_DATA static u8 sCrewCount = 0;
EWRAM_DATA static u8 sMoves[CREW_MAX + 1][PATH_MAX + CREW_MAX + 8] = {0};
EWRAM_DATA static u8 sRemoveWhenDone = 0;
EWRAM_DATA static u8 sPathMapNum = 0;
EWRAM_DATA static u8 sPathMapGroup = 0;
EWRAM_DATA static u8 sToDoor = 0;       // the search looks for a door (warp) instead of an off-screen tile
EWRAM_DATA static u8 sDoorSound = 0;    // play the door sound when the walk-out finishes

static const s8 sDirDX[5] = {0, 0, 0, -1, 1};   // by DIR_*: none, south, north, west, east
static const s8 sDirDY[5] = {0, 1, -1, 0, 0};
static const u8 sWalkAction[5] = {MOVEMENT_ACTION_STEP_END, MOVEMENT_ACTION_WALK_NORMAL_DOWN, MOVEMENT_ACTION_WALK_NORMAL_UP,
                                  MOVEMENT_ACTION_WALK_NORMAL_LEFT, MOVEMENT_ACTION_WALK_NORMAL_RIGHT};
static const u8 sWalkFastAction[5] = {MOVEMENT_ACTION_STEP_END, MOVEMENT_ACTION_WALK_FAST_DOWN, MOVEMENT_ACTION_WALK_FAST_UP,
                                      MOVEMENT_ACTION_WALK_FAST_LEFT, MOVEMENT_ACTION_WALK_FAST_RIGHT};
static const u8 sFaceAction[5] = {MOVEMENT_ACTION_STEP_END, MOVEMENT_ACTION_FACE_DOWN, MOVEMENT_ACTION_FACE_UP,
                                  MOVEMENT_ACTION_FACE_LEFT, MOVEMENT_ACTION_FACE_RIGHT};

static struct ObjectEvent *Player(void)
{
    return &gObjectEvents[gPlayerAvatar.objectEventId];
}

// outside the camera view (16x32 people: one extra tile above). The view is centred on the camera, which is
// the player unless a scene has panned it away.
static bool32 IsOffScreen(s16 x, s16 y)
{
    s16 dx = x - (gSaveBlock1Ptr->pos.x + MAP_OFFSET), dy = y - (gSaveBlock1Ptr->pos.y + MAP_OFFSET);
    return dx >= 8 || dx <= -8 || dy >= 6 || dy <= -6;
}

static bool32 InMap(s16 x, s16 y)
{
    return x >= MAP_OFFSET && y >= MAP_OFFSET
        && x < gMapHeader.mapLayout->width + MAP_OFFSET && y < gMapHeader.mapLayout->height + MAP_OFFSET;
}

static bool32 IsCrew(u8 objEventId)
{
    u32 i;
    for (i = 0; i < sCrewCount; i++)
        if (gObjectEvents[objEventId].localId == sCrew[i])
            return TRUE;
    return FALSE;
}

// a tile someone could walk onto, moving in `dir`
static bool32 CanStep(s16 x, s16 y, u8 dir)
{
    struct ObjectEvent *p = Player();
    u8 behavior, objId;
    enum Collision c;

    if (!InMap(x, y))
        return FALSE;
    if (x == p->currentCoords.x && y == p->currentCoords.y)
        return FALSE;
    c = GetCollisionAtCoords(p, x, y, dir);
    if (c == COLLISION_OBJECT_EVENT)
    {
        // the crew themselves don't block (they may still be on the map from an earlier step)
        objId = GetObjectEventIdByXY(x, y);
        if (objId >= OBJECT_EVENTS_COUNT || !IsCrew(objId))
            return FALSE;
    }
    else if (c != COLLISION_NONE)
    {
        return FALSE;
    }
    behavior = MapGridGetMetatileBehaviorAt(x, y);
    if (MetatileBehavior_IsJumpEast(behavior) || MetatileBehavior_IsJumpWest(behavior)
     || MetatileBehavior_IsJumpNorth(behavior) || MetatileBehavior_IsJumpSouth(behavior)
     || MetatileBehavior_IsDoor(behavior) || MetatileBehavior_IsWarpDoor(behavior) || MetatileBehavior_IsNonAnimDoor(behavior)
     || MetatileBehavior_IsLadder(behavior) || MetatileBehavior_IsEscalator(behavior)
     || MetatileBehavior_IsDirectionalStairWarp(behavior) || MetatileBehavior_IsDeepSouthWarp(behavior)
     || MetatileBehavior_IsSurfableWaterOrUnderwater(behavior) || MetatileBehavior_IsWaterfall(behavior))
        return FALSE;
    return TRUE;
}

static bool32 IsWarpTile(s16 x, s16 y)
{
    u32 i;
    for (i = 0; i < gMapHeader.events->warpCount; i++)
        if (gMapHeader.events->warps[i].x + MAP_OFFSET == x && gMapHeader.events->warps[i].y + MAP_OFFSET == y)
            return TRUE;
    return FALSE;
}

static u16 Idx(s16 x, s16 y, s16 ox, s16 oy)
{
    return (y - oy + SEARCH_R) * SEARCH_W + (x - ox + SEARCH_R);
}

// From (sx, sy) out to the nearest off-screen tile. firstDir limits the first step (0 = any). Fills sPath from
// the far end (index 0) back to the tile next to the start (index sPathLen-1). TRUE if found.
static bool32 SearchOutWith(s16 sx, s16 sy, u8 firstDir)
{
    u32 head = 0, tail = 0, i;
    u16 src = Idx(sx, sy, sx, sy), found = UNSEEN, n;
    s16 x, y, nx, ny;
    u8 d;

    for (i = 0; i < SEARCH_W * SEARCH_W; i++)
        sPrev[i] = UNSEEN;
    sPrev[src] = src;
    sQueue[tail++] = src;
    while (head < tail && found == UNSEEN)
    {
        n = sQueue[head++];
        x = (n % SEARCH_W) - SEARCH_R + sx;
        y = (n / SEARCH_W) - SEARCH_R + sy;
        for (d = DIR_SOUTH; d <= DIR_EAST; d++)
        {
            u16 m;
            if (n == src && firstDir != DIR_NONE && d != firstDir)
                continue;
            nx = x + sDirDX[d];
            ny = y + sDirDY[d];
            if (nx - sx > SEARCH_R || sx - nx > SEARCH_R || ny - sy > SEARCH_R || sy - ny > SEARCH_R)
                continue;
            m = Idx(nx, ny, sx, sy);
            if (sPrev[m] != UNSEEN)
                continue;
            // small rooms with no tile out of view: in or out through the door instead
            if (sToDoor && InMap(nx, ny) && IsWarpTile(nx, ny)
             && !(nx == Player()->currentCoords.x && ny == Player()->currentCoords.y))
            {
                sPrev[m] = n;
                found = m;
                break;
            }
            if (!CanStep(nx, ny, d))
                continue;
            sPrev[m] = n;
            if (!sToDoor && IsOffScreen(nx, ny))
            {
                found = m;
                break;
            }
            sQueue[tail++] = m;
        }
    }
    if (found == UNSEEN)
        return FALSE;
    // walk back from the far end to the start
    sPathLen = 0;
    for (n = found; n != src && sPathLen < PATH_MAX; n = sPrev[n])
    {
        sPathX[sPathLen] = (n % SEARCH_W) - SEARCH_R + sx;
        sPathY[sPathLen] = (n / SEARCH_W) - SEARCH_R + sy;
        sPathLen++;
    }
    return n == src;
}

static bool32 SearchOut(s16 sx, s16 sy, u8 firstDir)
{
    bool32 ok = FALSE;
    sPrev = Alloc(SEARCH_W * SEARCH_W * sizeof(u16));
    sQueue = Alloc(SEARCH_W * SEARCH_W * sizeof(u16));
    sToDoor = FALSE;
    if (sPrev != NULL && sQueue != NULL)
        ok = SearchOutWith(sx, sy, firstDir);
    TRY_FREE_AND_SET_NULL(sPrev);
    TRY_FREE_AND_SET_NULL(sQueue);
    return ok;
}

// the nearest door (warp) someone could walk to from (sx, sy); same path layout as SearchOut
static bool32 SearchDoor(s16 sx, s16 sy, u8 firstDir)
{
    bool32 ok = FALSE;
    sPrev = Alloc(SEARCH_W * SEARCH_W * sizeof(u16));
    sQueue = Alloc(SEARCH_W * SEARCH_W * sizeof(u16));
    sToDoor = TRUE;
    if (sPrev != NULL && sQueue != NULL)
        ok = SearchOutWith(sx, sy, firstDir);
    sToDoor = FALSE;
    TRY_FREE_AND_SET_NULL(sPrev);
    TRY_FREE_AND_SET_NULL(sQueue);
    return ok;
}

static void RememberPathMap(void)
{
    sPathMapNum = gSaveBlock1Ptr->location.mapNum;
    sPathMapGroup = gSaveBlock1Ptr->location.mapGroup;
}

static u8 DirBetween(s16 x0, s16 y0, s16 x1, s16 y1)
{
    if (x1 > x0) return DIR_EAST;
    if (x1 < x0) return DIR_WEST;
    if (y1 > y0) return DIR_SOUTH;
    return DIR_NORTH;
}

// the way to face from (x0,y0) to look at (x1,y1): the longer axis wins
static u8 FaceToward(s16 x0, s16 y0, s16 x1, s16 y1)
{
    s16 dx = x1 - x0, dy = y1 - y0;
    if ((dx < 0 ? -dx : dx) > (dy < 0 ? -dy : dy))
        return dx > 0 ? DIR_EAST : DIR_WEST;
    return dy > 0 ? DIR_SOUTH : DIR_NORTH;
}

// Which side of you they come up on. Asked for a side? Try it first. Otherwise the shortest way in, but not from
// below if there's any other way: the text box covers the bottom of the screen, so a line of people standing below
// you would be hidden while they talk. From above costs a little too (they'd stand behind you on screen).
static bool32 FindWayIn(s16 px, s16 py, u8 pref)
{
    static const u8 sOrder[4] = {DIR_WEST, DIR_EAST, DIR_NORTH, DIR_SOUTH};
    static const u8 sPenalty[4] = {0, 0, 2, 40};
    u32 i, best = 4, bestScore = 0xFFFF;

    if (pref >= DIR_SOUTH && pref <= DIR_EAST && SearchOut(px, py, pref))
        return TRUE;
    for (i = 0; i < 4; i++)
    {
        if (SearchOut(px, py, sOrder[i]) && sPathLen + sPenalty[i] < bestScore)
        {
            bestScore = sPathLen + sPenalty[i];
            best = i;
        }
    }
    if (best == 4)
        return SearchDoor(px, py, DIR_NONE);
    return SearchOut(px, py, sOrder[best]);
}

static void ReadCrew(void)
{
    const u16 *vars[CREW_MAX] = {&gSpecialVar_0x8004, &gSpecialVar_0x8005, &gSpecialVar_0x8006, &gSpecialVar_0x8007, &gSpecialVar_0x8008};
    u32 i;
    sCrewCount = 0;
    for (i = 0; i < CREW_MAX; i++)
        if (*vars[i] != 0)
            sCrew[sCrewCount++] = *vars[i];
}

static void Task_WaitCrew(u8 taskId)
{
    u32 i;
    if (!ScriptMovement_IsAllObjectMovementFinished())
        return;
    if (sRemoveWhenDone)
    {
        if (sDoorSound)
            PlaySE(SE_EXIT);
        sDoorSound = FALSE;
        for (i = 0; i < sCrewCount; i++)
            RemoveObjectEventByLocalIdAndMap(sCrew[i], gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
        sRemoveWhenDone = FALSE;
    }
    DestroyTask(taskId);
    ScriptContext_Enable();
}

static void StartWaiting(void)
{
    CreateTask(Task_WaitCrew, 80);
}

static void Move(u8 localId, const u8 *script)
{
    ScriptMovement_StartObjectMovementScript(localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, script);
}

// put an object (already spawned or not) at map coords (x, y) on the tile's own elevation
static void PlaceObject(u8 localId, s16 x, s16 y)
{
    u8 objId, elevation = MapGridGetElevationAt(x, y);
    u32 i;

    if (elevation == 0 || elevation == 15)
        elevation = Player()->currentElevation;
    for (i = 0; i < OBJECT_EVENT_TEMPLATES_COUNT; i++)
    {
        if (gSaveBlock1Ptr->objectEventTemplates[i].localId == localId)
            gSaveBlock1Ptr->objectEventTemplates[i].elevation = elevation;
    }
    SetObjEventTemplateCoords(localId, x - MAP_OFFSET, y - MAP_OFFSET);
    if (TryGetObjectEventIdByLocalIdAndMap(localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &objId))
        TrySpawnObjectEvent(localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
    else
        MoveObjectEventToMapCoords(&gObjectEvents[objId], x, y);
}

void AoL_CrewWalkIn(void)
{
    struct ObjectEvent *p = Player();
    s16 px = p->currentCoords.x, py = p->currentCoords.y, ax, ay;
    u8 pref = gSpecialVar_0x8009, flags = gSpecialVar_0x800A;
    const u8 *walk;
    u32 i, k, m;

    ReadCrew();
    gSpecialVar_Result = FALSE;
    if (sCrewCount == 0 || !(((flags & FLAG_VIA_DOOR) && SearchDoor(px, py, DIR_NONE)) || FindWayIn(px, py, pref)))
    {
        // no way in: add them where the map has them, as before
        for (i = 0; i < sCrewCount; i++)
            TrySpawnObjectEvent(sCrew[i], gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
        CreateTask(Task_WaitCrew, 80);
        return;
    }
    gSpecialVar_Result = TRUE;
    RememberPathMap();
    if (IsWarpTile(sPathX[0], sPathY[0]))
        PlaySE(SE_EXIT);
    walk = (flags & FLAG_FAST) ? sWalkFastAction : sWalkAction;
    ax = sPathX[sPathLen - 1];
    ay = sPathY[sPathLen - 1];
    for (i = 0; i < sCrewCount; i++)
    {
        u8 *mv = sMoves[i];
        m = 0;
        PlaceObject(sCrew[i], sPathX[0], sPathY[0]);
        for (k = 0; k < i; k++)
            mv[m++] = (flags & FLAG_FAST) ? MOVEMENT_ACTION_DELAY_8 : MOVEMENT_ACTION_DELAY_16;
        // member i stops i tiles short of the end, so they line up in single file
        for (k = 0; k + 1 + i < sPathLen; k++)
            mv[m++] = walk[DirBetween(sPathX[k], sPathY[k], sPathX[k + 1], sPathY[k + 1])];
        if (i == 0)
        {
            mv[m++] = sFaceAction[DirBetween(ax, ay, px, py)];
            if (flags & FLAG_LEADER_EMOTE)
                mv[m++] = MOVEMENT_ACTION_EMOTE_EXCLAMATION_MARK;
        }
        mv[m++] = MOVEMENT_ACTION_STEP_END;
        Move(sCrew[i], mv);
    }
    if (flags & FLAG_FACE_LEADER)
    {
        u8 *mv = sMoves[CREW_MAX];
        m = 0;
        // turn as the leader arrives
        for (k = 0; k + 2 < sPathLen && m < PATH_MAX; k++)
            mv[m++] = (flags & FLAG_FAST) ? MOVEMENT_ACTION_DELAY_8 : MOVEMENT_ACTION_DELAY_16;
        mv[m++] = sFaceAction[DirBetween(px, py, ax, ay)];
        mv[m++] = MOVEMENT_ACTION_STEP_END;
        Move(LOCALID_PLAYER, mv);
    }
    sRemoveWhenDone = FALSE;
    StartWaiting();
}

void AoL_CrewWalkOut(void)
{
    u32 i, k, m, j;
    bool32 inPlace = TRUE;
    u8 objId;
    const u8 *walk = (gSpecialVar_0x8009 & FLAG_FAST) ? sWalkFastAction : sWalkAction;

    ReadCrew();
    // still where the walk-in left them? then retrace that path
    if (sPathLen == 0 || sPathMapNum != gSaveBlock1Ptr->location.mapNum || sPathMapGroup != gSaveBlock1Ptr->location.mapGroup)
        inPlace = FALSE;
    for (i = 0; i < sCrewCount && inPlace; i++)
    {
        if (TryGetObjectEventIdByLocalIdAndMap(sCrew[i], gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &objId)
         || i + 1 > sPathLen
         || gObjectEvents[objId].currentCoords.x != sPathX[sPathLen - 1 - i]
         || gObjectEvents[objId].currentCoords.y != sPathY[sPathLen - 1 - i])
            inPlace = FALSE;
    }
    if (inPlace)
    {
        for (i = 0; i < sCrewCount; i++)
        {
            u8 *mv = sMoves[i];
            m = 0;
            // everyone moves at once, the back of the line first, like a train
            for (k = sPathLen - 1 - i; k > 0; k--)
                mv[m++] = walk[DirBetween(sPathX[k], sPathY[k], sPathX[k - 1], sPathY[k - 1])];
            mv[m++] = MOVEMENT_ACTION_SET_INVISIBLE;
            mv[m++] = MOVEMENT_ACTION_STEP_END;
            Move(sCrew[i], mv);
        }
        sDoorSound = IsWarpTile(sPathX[0], sPathY[0]);
    }
    else
    {
        // each finds their own way out, a moment apart
        sDoorSound = FALSE;
        for (i = 0; i < sCrewCount; i++)
        {
            u8 *mv = sMoves[i];
            struct ObjectEvent *o;
            s16 cx, cy;
            m = 0;
            if (TryGetObjectEventIdByLocalIdAndMap(sCrew[i], gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &objId))
                continue;
            o = &gObjectEvents[objId];
            cx = o->currentCoords.x;
            cy = o->currentCoords.y;
            for (j = 0; j < i; j++)
                mv[m++] = MOVEMENT_ACTION_DELAY_8;
            // FLAG_VIA_DOOR: out through the nearest door (a cave's entrance) first (Chapter 4 replay, lake allies)
            if (((gSpecialVar_0x8009 & FLAG_VIA_DOOR) && SearchDoor(cx, cy, DIR_NONE) && (sDoorSound = TRUE))
             || SearchOut(cx, cy, DIR_NONE) || (SearchDoor(cx, cy, DIR_NONE) && (sDoorSound = TRUE)))
            {
                // from where they stand onto the path's near end, then out along it
                mv[m++] = walk[DirBetween(cx, cy, sPathX[sPathLen - 1], sPathY[sPathLen - 1])];
                for (k = sPathLen - 1; k > 0 && m < PATH_MAX + CREW_MAX; k--)
                    mv[m++] = walk[DirBetween(sPathX[k], sPathY[k], sPathX[k - 1], sPathY[k - 1])];
            }
            mv[m++] = MOVEMENT_ACTION_SET_INVISIBLE;
            mv[m++] = MOVEMENT_ACTION_STEP_END;
            Move(sCrew[i], mv);
        }
        sPathLen = 0;
    }
    sRemoveWhenDone = TRUE;
    StartWaiting();
}

// special AoL_WalkInTo (+ waitstate): one person (or POKéMON) walks into view to a given spot.
// 8004 local id, 8005/8006 the spot (map coords), 8007 which way they face at the end (0 = towards you),
// 8008 flags (1 = you turn to face them, 2 = "!" on arrival, 4 = they run). The path is searched from the spot out
// to the nearest tile outside the camera view. VAR_RESULT = 0 if there's no way in (they're then just put there).
// AoL_CrewWalkOut afterwards retraces the same path.
void AoL_WalkInTo(void)
{
    u8 id = gSpecialVar_0x8004, face = gSpecialVar_0x8007, flags = gSpecialVar_0x8008;
    s16 tx = (s16)gSpecialVar_0x8005 + MAP_OFFSET, ty = (s16)gSpecialVar_0x8006 + MAP_OFFSET;
    struct ObjectEvent *p = Player();
    const u8 *walk = (flags & FLAG_FAST) ? sWalkFastAction : sWalkAction;
    u8 *mv = sMoves[0];
    u32 k, m = 0;

    sCrew[0] = id;
    sCrewCount = 1;
    gSpecialVar_Result = FALSE;
    if (!(SearchOut(tx, ty, DIR_NONE) || SearchDoor(tx, ty, DIR_NONE)) || sPathLen >= PATH_MAX)
    {
        sPathLen = 0;
        PlaceObject(id, tx, ty);
        CreateTask(Task_WaitCrew, 80);
        return;
    }
    gSpecialVar_Result = TRUE;
    RememberPathMap();
    if (IsWarpTile(sPathX[0], sPathY[0]))
        PlaySE(SE_EXIT);
    sPathX[sPathLen] = tx;
    sPathY[sPathLen] = ty;
    sPathLen++;
    PlaceObject(id, sPathX[0], sPathY[0]);
    for (k = 0; k + 1 < sPathLen; k++)
        mv[m++] = walk[DirBetween(sPathX[k], sPathY[k], sPathX[k + 1], sPathY[k + 1])];
    if (face >= DIR_SOUTH && face <= DIR_EAST)
        mv[m++] = sFaceAction[face];
    else if (tx != p->currentCoords.x || ty != p->currentCoords.y)
        mv[m++] = sFaceAction[FaceToward(tx, ty, p->currentCoords.x, p->currentCoords.y)];
    if (flags & FLAG_LEADER_EMOTE)
        mv[m++] = MOVEMENT_ACTION_EMOTE_EXCLAMATION_MARK;
    mv[m++] = MOVEMENT_ACTION_STEP_END;
    Move(id, mv);
    if (flags & FLAG_FACE_LEADER)
    {
        u8 *pm = sMoves[CREW_MAX];
        m = 0;
        for (k = 0; k + 2 < sPathLen && m < PATH_MAX; k++)
            pm[m++] = (flags & FLAG_FAST) ? MOVEMENT_ACTION_DELAY_8 : MOVEMENT_ACTION_DELAY_16;
        pm[m++] = sFaceAction[FaceToward(p->currentCoords.x, p->currentCoords.y, tx, ty)];
        pm[m++] = MOVEMENT_ACTION_STEP_END;
        Move(LOCALID_PLAYER, pm);
    }
    sRemoveWhenDone = FALSE;
    StartWaiting();
}
