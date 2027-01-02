// Age of Legends, Chapter 4 replay. Fog rolled down
// off Mt. Coronet blankets everything past the Route 210 narrows and everything outside Route 211's exit from the
// mountain. It's drawn into the map when the map loads (on the top layer, so it covers people too), the tiles at
// the narrows and the exit are walls while it's there, and one Defog clears all of it, starting next to you and
// rolling away. It's back the next time the map loads. Tables: src/data/aol_coronet_fog.h
// (tools/four_regions/coronet_fog/build_fog.py).
//
// specials:
//   AoL_FogApply     (map's ON_LOAD) VAR_0x8004 = which fog (0 Route 210 South, 1 Route 211 East)
//   AoL_FogInFront   VAR_RESULT = 1 if the tile you're facing is under fog
//   AoL_FogClear     (+ waitstate) the fog rolls away
//
// (design note) (look B: Mt Pyre's fog,
// whiter and solid, drifting like Mt Pyre's). The drift: AoL_FogDrift, from TilesetAnim_Celestic, copies the next
// frame of the fog tiles (data/tilesets/secondary/celestic/aol_fog_drift.bin) every 4 frames while the fog is down.
#include "global.h"
#include "event_data.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "script.h"
#include "sound.h"
#include "task.h"
#include "constants/songs.h"

struct AoLFogTile { u8 x, y; u16 metatile; };
struct AoLFogPos { u8 x, y; };
struct AoLFogMap {
    const struct AoLFogTile *tiles;
    u16 count;
    const struct AoLFogPos *bump;
    u8 bumpCount;
};

#include "data/aol_coronet_fog.h"

static EWRAM_DATA u8 sFogMap = 0;          // fog id + 1 while this map's fog is down, else 0
static EWRAM_DATA u8 sFogMapNum = 0;
static EWRAM_DATA u8 sFogMapGroup = 0;

static bool32 FogDown(void)
{
    return sFogMap != 0 && sFogMap <= ARRAY_COUNT(sFogMaps)
        && sFogMapNum == gSaveBlock1Ptr->location.mapNum && sFogMapGroup == gSaveBlock1Ptr->location.mapGroup;
}

static u16 OriginalAt(s32 x, s32 y)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;
    return layout->map[x + y * layout->width];
}

void AoL_FogApply(void)
{
    const struct AoLFogMap *fog;
    u32 i;

    if (gSpecialVar_0x8004 >= ARRAY_COUNT(sFogMaps))
        return;
    fog = &sFogMaps[gSpecialVar_0x8004];
    for (i = 0; i < fog->count; i++)
    {
        const struct AoLFogTile *t = &fog->tiles[i];
        u16 orig = OriginalAt(t->x, t->y);
        // the fog's picture, the tile's own collision and elevation
        MapGridSetMetatileEntryAt(t->x + MAP_OFFSET, t->y + MAP_OFFSET, (orig & ~MAPGRID_METATILE_ID_MASK) | t->metatile);
    }
    for (i = 0; i < fog->bumpCount; i++)
        MapGridSetMetatileImpassabilityAt(fog->bump[i].x + MAP_OFFSET, fog->bump[i].y + MAP_OFFSET, TRUE);
    sFogMap = gSpecialVar_0x8004 + 1;
    sFogMapNum = gSaveBlock1Ptr->location.mapNum;
    sFogMapGroup = gSaveBlock1Ptr->location.mapGroup;
}

static const u16 sFogDrift[] = INCBIN_U16("data/tilesets/secondary/celestic/aol_fog_drift.bin");

// the next frame of the drift, while this map's fog is down (queue = the tileset animation's DMA queue)
void AoL_FogDrift(u16 timer, void (*queue)(const u16 *src, u16 *dest, u16 size))
{
    u32 i, frame;

    if (timer % AOL_FOG_DRIFT_DELAY != 0 || !FogDown())
        return;
    frame = (timer / AOL_FOG_DRIFT_DELAY) % AOL_FOG_DRIFT_FRAMES;
    for (i = 0; i < ARRAY_COUNT(sFogDriftRuns); i++)
        queue(&sFogDrift[(frame * AOL_FOG_DRIFT_TILES + sFogDriftRuns[i][2]) * (TILE_SIZE_4BPP / 2)],
              (u16 *)(BG_VRAM + TILE_OFFSET_4BPP(NUM_TILES_IN_PRIMARY + sFogDriftRuns[i][0])),
              sFogDriftRuns[i][1] * TILE_SIZE_4BPP);
}

static bool32 IsFogged(s32 x, s32 y)
{
    const struct AoLFogMap *fog;
    u32 i;

    if (!FogDown())
        return FALSE;
    fog = &sFogMaps[sFogMap - 1];
    x -= MAP_OFFSET;
    y -= MAP_OFFSET;
    for (i = 0; i < fog->count; i++)
        if (fog->tiles[i].x == x && fog->tiles[i].y == y)
            return TRUE;
    return FALSE;
}

bool32 AoL_FogTileInFront(void)
{
    s16 x, y;
    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    return IsFogged(x, y);
}

void AoL_FogInFront(void)
{
    gSpecialVar_Result = AoL_FogTileInFront();
}

// ---------------------------------------------------------------- clearing: a ring that grows from you
#define tRadius   data[0]
#define tX        data[1]
#define tY        data[2]
#define tTimer    data[3]

static void Task_FogClear(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    const struct AoLFogMap *fog = &sFogMaps[sFogMap - 1];
    s32 r2 = tRadius * tRadius, inner = (tRadius - 1) * (tRadius - 1);
    u32 i;
    bool32 any = FALSE;

    if (++tTimer & 1)       // a tile further every other frame
        return;
    for (i = 0; i < fog->count; i++)
    {
        const struct AoLFogTile *t = &fog->tiles[i];
        s32 dx = t->x + MAP_OFFSET - tX, dy = t->y + MAP_OFFSET - tY, d2 = dx * dx + dy * dy;
        if (d2 >= r2)
        {
            any = TRUE;
            continue;
        }
        if (d2 < inner && tRadius > 1)
            continue;
        MapGridSetMetatileEntryAt(t->x + MAP_OFFSET, t->y + MAP_OFFSET, OriginalAt(t->x, t->y));
        CurrentMapDrawMetatileAt(t->x + MAP_OFFSET, t->y + MAP_OFFSET);
    }
    tRadius++;
    if (!any)
    {
        for (i = 0; i < fog->bumpCount; i++)
            MapGridSetMetatileEntryAt(fog->bump[i].x + MAP_OFFSET, fog->bump[i].y + MAP_OFFSET, OriginalAt(fog->bump[i].x, fog->bump[i].y));
        sFogMap = 0;
        DrawWholeMapView();
        DestroyTask(taskId);
        ScriptContext_Enable();
    }
}

void AoL_FogClear(void)
{
    u8 taskId;
    s16 x, y;

    if (!FogDown())
    {
        ScriptContext_Enable();
        return;
    }
    PlaySE(SE_M_GUST2);
    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    taskId = CreateTask(Task_FogClear, 80);
    gTasks[taskId].tRadius = 1;
    gTasks[taskId].tX = x;
    gTasks[taskId].tY = y;
}

#undef tRadius
#undef tX
#undef tY
#undef tTimer
