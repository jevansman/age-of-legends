// Age of Legends: helpers for the final war at Spear Pillar.
//
// Camera pans without a camera object event. Emerald's SpawnCameraObject takes one of the 16 object
// event slots, and the war scene needs every one of them (six legendaries, the bosses, the heroes).
// Here the camera follows a plain invisible sprite instead, which we slide around in whole tiles.
#include "global.h"
#include "gpu_regs.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "field_effect_helpers.h"
#include "field_player_avatar.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "script.h"
#include "sprite.h"
#include "task.h"
#include "constants/event_objects.h"
#include "constants/field_effects.h"
#include "palette.h"
#include "util.h"
#include "constants/rgb.h"
#include "sound.h"
#include "constants/songs.h"

#define CAM_MAGIC 0x4A01

static EWRAM_DATA u8 sCamSpriteId = 0; // sprite id + 1, 0 = the camera follows the player

#define tLeftX  data[0]
#define tLeftY  data[1]
#define tSpeed  data[2]
#define tReturn data[3]

static struct Sprite *GetCamSprite(void)
{
    struct Sprite *sprite;

    if (sCamSpriteId == 0)
        return NULL;
    sprite = &gSprites[sCamSpriteId - 1];
    if (!sprite->inUse || sprite->data[7] != CAM_MAGIC)
    {
        sCamSpriteId = 0; // sprites were reset (battle, warp, menu)
        return NULL;
    }
    return sprite;
}

static struct Sprite *GetOrMakeCamSprite(void)
{
    struct Sprite *sprite = GetCamSprite();
    struct Sprite *player;
    u8 spriteId;

    if (sprite != NULL)
        return sprite;
    player = &gSprites[GetPlayerAvatarSpriteId()];
    spriteId = CreateSprite(&gDummySpriteTemplate, player->x, player->y, 0);
    if (spriteId == MAX_SPRITES)
        return NULL;
    sprite = &gSprites[spriteId];
    sprite->invisible = TRUE;
    sprite->data[7] = CAM_MAGIC;
    sCamSpriteId = spriteId + 1;
    CameraObjectSetFollowedSpriteId(spriteId);
    return sprite;
}

static s16 Step(s16 left, s16 speed)
{
    if (left > 0)
        return left < speed ? left : speed;
    if (left < 0)
        return -left < speed ? left : -speed;
    return 0;
}

static void Task_AoLCamPan(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct Sprite *sprite = GetCamSprite();
    s16 sx, sy;

    if (sprite == NULL)
    {
        DestroyTask(taskId);
        ScriptContext_Enable();
        return;
    }
    if (tLeftX == 0 && tLeftY == 0)
    {
        // Hand the camera back one frame after the last step. The camera object only turns a step
        // into map scrolling on the frame it sees it; re-pointing it in the same frame loses that last
        // step, which leaves the map scrolled a few pixels short of the player. Walking off that half-
        // tile then trips CameraUpdate's vertical check (which moves the camera sideways), so the map
        // and the sprites drift a tile apart.
        if (tReturn)
        {
            CameraObjectSetFollowedSpriteId(GetPlayerAvatarSpriteId());
            DestroySprite(sprite);
            sCamSpriteId = 0;
        }
        DestroyTask(taskId);
        ScriptContext_Enable();
        return;
    }
    sx = Step(tLeftX, tSpeed);
    sy = Step(tLeftY, tSpeed);
    sprite->x += sx;
    sprite->y += sy;
    tLeftX -= sx;
    tLeftY -= sy;
}

static void StartPan(s16 dxPixels, s16 dyPixels, s16 speed, bool32 isReturn)
{
    u8 taskId = CreateTask(Task_AoLCamPan, 80);

    if (speed != 1 && speed != 2 && speed != 4 && speed != 8 && speed != 16)
        speed = 2;
    gTasks[taskId].tLeftX = dxPixels;
    gTasks[taskId].tLeftY = dyPixels;
    gTasks[taskId].tSpeed = speed;
    gTasks[taskId].tReturn = isReturn;
}

// special AoL_CamPan: VAR_0x8004 = tiles right (negative = left), VAR_0x8005 = tiles down,
// VAR_0x8006 = pixels per frame (1, 2, 4, 8 or 16). Follow it with waitstate.
// test 106: a pan with nothing to do still has to wake the script up AFTER its waitstate has stopped it: enabling the
// script here (before the waitstate runs) left it waiting for good. (Bit when the camera was already back on you.)
static void Task_AoLCamWakeScript(u8 taskId)
{
    DestroyTask(taskId);
    ScriptContext_Enable();
}

void AoL_CamPan(void)
{
    if (GetOrMakeCamSprite() == NULL)
    {
        CreateTask(Task_AoLCamWakeScript, 80);
        return;
    }
    StartPan((s16)gSpecialVar_0x8004 * 16, (s16)gSpecialVar_0x8005 * 16, gSpecialVar_0x8006, FALSE);
}

// special AoL_CamPanTo: like AoL_CamPan, but to a tile: VAR_0x8004/8005 = the tile to centre on (signed, so it can
// be above the map's top edge), VAR_0x8006 = pixels per frame. Follow it with waitstate. (the author: the first
// look up at the towers, from wherever you came in.)
void AoL_CamPanTo(void)
{
    struct Sprite *cam = GetOrMakeCamSprite();
    struct Sprite *player = &gSprites[GetPlayerAvatarSpriteId()];
    struct ObjectEvent *obj = &gObjectEvents[gPlayerAvatar.objectEventId];
    s16 dx, dy;

    if (cam == NULL)
    {
        CreateTask(Task_AoLCamWakeScript, 80);
        return;
    }
    dx = ((s16)gSpecialVar_0x8004 - (obj->currentCoords.x - MAP_OFFSET)) * 16 + (player->x - cam->x);
    dy = ((s16)gSpecialVar_0x8005 - (obj->currentCoords.y - MAP_OFFSET)) * 16 + (player->y - cam->y);
    StartPan(dx, dy, gSpecialVar_0x8006, FALSE);
}

// special AoL_CamReturn: pans back onto the player (wherever the player is now) and hands the camera
// back. VAR_0x8006 = pixels per frame. Follow it with waitstate. Always call it before a battle or warp.
void AoL_CamReturn(void)
{
    struct Sprite *sprite = GetCamSprite();
    struct Sprite *player = &gSprites[GetPlayerAvatarSpriteId()];

    if (sprite == NULL)
    {
        CreateTask(Task_AoLCamWakeScript, 80);
        return;
    }
    StartPan(player->x - sprite->x, player->y - sprite->y, gSpecialVar_0x8006, TRUE);
}

// special AoL_SetPlayerVisible: VAR_0x8004 = 0 hides the player's sprite, 1 shows it.
void AoL_SetPlayerVisible(void)
{
    gObjectEvents[gPlayerAvatar.objectEventId].invisible = (gSpecialVar_0x8004 == 0);
}

// special AoL_ObjectAbove: draw object VAR_0x8004 (local id on this map) above the map's top layer and keep it there,
// e.g. a Pokemon perched on a sea rock, whose lower half the rock's top layer would otherwise cover.
void AoL_ObjectAbove(void)
{
    u8 id = GetObjectEventIdByLocalIdAndMap(gSpecialVar_0x8004, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);

    if (id >= OBJECT_EVENTS_COUNT)
        return;
    gObjectEvents[id].fixedPriority = TRUE;
    gSprites[gObjectEvents[id].spriteId].oam.priority = 1;
    // (design note): a big sprite is drawn in pieces, and each piece
    // has its own layer (the lower ones go under the pillar tops), so make every piece use the sprite's own layer
    if (gSprites[gObjectEvents[id].spriteId].subspriteMode != SUBSPRITES_OFF)
        gSprites[gObjectEvents[id].spriteId].subspriteMode = SUBSPRITES_IGNORE_PRIORITY;
}

// special AoL_SeaPlayerOffSurf: the Wailord's back has come up under you, so you are standing, not surfing
// (what Task_WaitStopSurfing does at the end of a normal hop ashore, without the hop).
void AoL_SeaPlayerOffSurf(void)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];

    if (!(gPlayerAvatar.flags & PLAYER_AVATAR_FLAG_SURFING))
        return;
    DestroySprite(&gSprites[player->fieldEffectSpriteId]);
    player->fieldEffectSpriteId = 0;
    gPlayerAvatar.flags &= ~PLAYER_AVATAR_FLAG_SURFING;
    gPlayerAvatar.flags |= PLAYER_AVATAR_FLAG_ON_FOOT;
    ObjectEventSetGraphicsId(player, GetPlayerAvatarGraphicsIdByStateId(PLAYER_AVATAR_STATE_NORMAL));
    ObjectEventTurn(player, player->facingDirection);
    gSprites[player->spriteId].y2 = 0;
    player->triggerGroundEffectsOnMove = TRUE;
}

// special AoL_SmokePuff: a puff of smoke on map tile (VAR_0x8004, VAR_0x8005) after VAR_0x8006 frames.
void AoL_SmokePuff(void)
{
    s16 x = (s16)gSpecialVar_0x8004 + MAP_OFFSET;
    s16 y = (s16)gSpecialVar_0x8005 + MAP_OFFSET;

    // the puff writes its metatile back when it ends: hand it the same tile, collision included
    // (the effect counts its delay down before checking it, so 0 would mean "wait 65535 frames")
    StartAshFieldEffect(x, y, MapGridGetMetatileIdAt(x, y) | (MapGridGetCollisionAt(x, y) << MAPGRID_COLLISION_SHIFT), gSpecialVar_0x8006 + 1);
}

// ---------------------------------------------------------------- the six legendaries at the open sea's size
// Test 101 ( (design note)
// make sure palkia dialga and giratina all get the sprite sizes to match"): the war's GROUDON, KYOGRE, RAYQUAZA,
// DIALGA, PALKIA and GIRATINA are drawn at 1.5x, the open sea's size. GROUDON, KYOGRE and RAYQUAZA are scaled by
// the GBA, as on the open sea (src/aol_sea.c ScaleGiants), with matrices 30/31 (1.5x, and flipped for east; the two
// scenes are never loaded together). DIALGA, PALKIA and GIRATINA are pre-drawn at that size instead
// (tools/four_regions/war/war_giants_15x.py, the same pixels the GBA's scaling gave them), in four plain pieces:
// six hardware-scaled giants cost 266 sprite cycles a scanline each, and where the trio's boxes met the titans'
// the GBA ran out of sprite time (GIRATINA's lower half and the people near the top vanished in the opening).
// Pre-drawing all six doesn't fit in sprite memory, so only the trio is. This runs from
// UpdateObjectEventSpriteVisibility every frame, so it holds through floats, camera moves and respawns. The picture
// is lifted by (1.5 - 1) * 32 px so its bottom stays where the 1x sprite's feet were. the author picked layout B
// (3:12pm, after A at 3:11pm): DIALGA, PALKIA and GIRATINA drawn 2 tiles further back.
extern u32 gOamMatrixAllocBitmap;
#define WAR_GIANT_MATRIX    30
#define WAR_GIANT_LIFT      16
#define WAR_TRIO_BACK       32

void AoL_ScaleWarGiant(struct ObjectEvent *obj, struct Sprite *sprite)
{
    switch (obj->graphicsId)
    {
    case OBJ_EVENT_GFX_AOL_WAR_GROUDON:
    case OBJ_EVENT_GFX_AOL_WAR_KYOGRE:
    case OBJ_EVENT_GFX_AOL_WAR_RAYQUAZA:
        gOamMatrixAllocBitmap |= 0x3u << WAR_GIANT_MATRIX;
        SetOamMatrix(WAR_GIANT_MATRIX, 0xAB, 0, 0, 0xAB);
        SetOamMatrix(WAR_GIANT_MATRIX + 1, (u16)-0xAB, 0, 0, 0xAB);
        sprite->subspriteMode = SUBSPRITES_OFF;
        sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
        sprite->oam.matrixNum = WAR_GIANT_MATRIX + (obj->facingDirection == DIR_EAST);
        sprite->centerToCornerVecX = -64;
        sprite->centerToCornerVecY = -64 - WAR_GIANT_LIFT;
        break;
    case OBJ_EVENT_GFX_AOL_WAR_DIALGA:
    case OBJ_EVENT_GFX_AOL_WAR_PALKIA:
    case OBJ_EVENT_GFX_AOL_WAR_GIRATINA:
    case OBJ_EVENT_GFX_AOL_WAR_DIALGA_ORIGIN:
    case OBJ_EVENT_GFX_AOL_WAR_PALKIA_ORIGIN:
    case OBJ_EVENT_GFX_AOL_WAR_GIRATINA_ALTERED:
        // the pieces (sOamTables_AoLWarTrio) place the picture; the corner offsets only tell the game where the
        // picture is when it works out whether it's off screen
        sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
        if (sprite->subspriteMode == SUBSPRITES_OFF)
            sprite->subspriteMode = SUBSPRITES_IGNORE_PRIORITY;
        if (sprite->subspriteTableNum == 0)
            sprite->subspriteTableNum = 1;
        sprite->centerToCornerVecX = -48;
        sprite->centerToCornerVecY = -48 - WAR_GIANT_LIFT - WAR_TRIO_BACK;
        break;
    default:
        return;
    }
    // the whole scanline's sprite time (1210 cycles, not 954) while they're out, as on the open sea
    ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_HBLANK_INTERVAL);
}

// test 106 ( (design note)
// finishing the battle to get to the next battle. even if only a few squares"; 10:10am: "dont make it like youre asked
// if you want to save, just make it so you have a chance to go to your bag, swap around items, swap around your team
// order and save if you wish between fights"). Between the war's battles you're let go in a small pen of the plaza and
// walk up to the next fight yourself (a coord event at the front of the pen starts it). The crowd's people have no
// collision, so the pen's edge is made solid while you're in it.
// special AoL_WarPen: VAR_0x8004 = 1, 2 or 3 (before MAXIE and ARCHIE / CYRUS / GIOVANNI) puts that pen up, 0 takes
// it down. VAR_0x8005 = 1 on a fresh map load: forget the tiles of any earlier pen without touching them.
struct WarPen
{
    u8 x0, y0, x1, y1;  // the tiles you may walk on (the front row holds the coord events)
};

static const struct WarPen sWarPens[] =
{
    {20, 16, 24, 21},   // 1: from the lane (21,20) up to MAXIE and ARCHIE's spot (23,16)
    {22, 14, 25, 18},   // 2: from (23,16) up to CYRUS (23,13)
    {23, 12, 25, 15},   // 3: from (23,13) up to GIOVANNI (23,12)
    {21, 21, 22, 23},   // 4: test 107: the top of the stairs, before the admins: row 21 is the step forward
};

#define MAX_PEN_TILES 32
static EWRAM_DATA u8 sPenTiles[MAX_PEN_TILES][2] = {0};
static EWRAM_DATA u8 sPenCount = 0;

static void BlockPenTile(s32 x, s32 y)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;

    if (sPenCount >= MAX_PEN_TILES || x < 0 || y < 0 || x >= layout->width || y >= layout->height)
        return;
    // only tiles the map itself lets you walk on (so taking the pen down never opens a wall), whatever a saved map view
    // has already put back
    if (layout->map[x + layout->width * y] & MAPGRID_COLLISION_MASK)
        return;
    MapGridSetMetatileImpassabilityAt(x + MAP_OFFSET, y + MAP_OFFSET, TRUE);
    sPenTiles[sPenCount][0] = x;
    sPenTiles[sPenCount][1] = y;
    sPenCount++;
}

void AoL_WarPen(void)
{
    u32 i;
    s32 x, y;
    const struct WarPen *pen;

    if (gSpecialVar_0x8005 != 1)
    {
        for (i = 0; i < sPenCount; i++)
            MapGridSetMetatileImpassabilityAt(sPenTiles[i][0] + MAP_OFFSET, sPenTiles[i][1] + MAP_OFFSET, FALSE);
    }
    sPenCount = 0;
    if (gSpecialVar_0x8004 < 1 || gSpecialVar_0x8004 > ARRAY_COUNT(sWarPens))
        return;
    pen = &sWarPens[gSpecialVar_0x8004 - 1];
    for (x = pen->x0; x <= pen->x1; x++)
    {
        BlockPenTile(x, pen->y0 - 1);
        BlockPenTile(x, pen->y1 + 1);
    }
    for (y = pen->y0; y <= pen->y1; y++)
    {
        BlockPenTile(pen->x0 - 1, y);
        BlockPenTile(pen->x1 + 1, y);
    }
}

// test 113:
// special AoL_WarSetObjectGfx: the object VAR_0x8004 (local id, this map) changes to the sprite VAR_0x8005 on the
// spot, the way DIALGA, PALKIA and GIRATINA go Origin (and back) in the war. The script also sets the trio's
// VAR_OBJ_GFX_ID_1..3, which their map objects use, so they keep the new look if the game spawns them again.
void AoL_WarSetObjectGfx(void)
{
    u8 id;

    if (TryGetObjectEventIdByLocalIdAndMap(gSpecialVar_0x8004, gSaveBlock1Ptr->location.mapNum,
                                           gSaveBlock1Ptr->location.mapGroup, &id))
        return;
    ObjectEventSetGraphicsId(&gObjectEvents[id], gSpecialVar_0x8005);
    // (design note) The new
    // pictures only reach the screen when the sprite's animation next changes frame, and a legendary standing still
    // never does, so its old form stayed up. Copy the current frame of the new pictures in now.
    {
        struct Sprite *sprite = &gSprites[gObjectEvents[id].spriteId];
        if (sprite->images != NULL && sprite->anims != NULL)
        {
            const union AnimCmd *cmd = &sprite->anims[sprite->animNum][sprite->animCmdIndex];
            u16 frame = (cmd->type < 0) ? 0 : cmd->frame.imageValue;
            RequestSpriteFrameImageCopy(frame, sprite->oam.tileNum, sprite->images);
        }
    }
}

// ---------------------------------------------------------------- ARCEUS's entrance
// Chapter 4 notes s8: "when arceus is summoned I want him to quickly flash through every single typing
// before going back to the normal typing as a part of his grand entrance."
// special AoL_ArceusTypeFlash: object VAR_0x8004 (local id) is ARCEUS's war sprite. Its palette is swapped through all
// seventeen other types' overworld colours (the same art; each type folder's overworld_normal.pal lines up with the
// war sprite's own palette, index for index) and back to Normal. VAR_0x8005 = frames per type. Follow it with waitstate.
static const u16 sArceusTypePals[][16] =
{
    INCGFX_U16("graphics/pokemon/arceus/fighting/overworld_normal.pal", ".gbapal"),
    INCGFX_U16("graphics/pokemon/arceus/flying/overworld_normal.pal", ".gbapal"),
    INCGFX_U16("graphics/pokemon/arceus/poison/overworld_normal.pal", ".gbapal"),
    INCGFX_U16("graphics/pokemon/arceus/ground/overworld_normal.pal", ".gbapal"),
    INCGFX_U16("graphics/pokemon/arceus/rock/overworld_normal.pal", ".gbapal"),
    INCGFX_U16("graphics/pokemon/arceus/bug/overworld_normal.pal", ".gbapal"),
    INCGFX_U16("graphics/pokemon/arceus/ghost/overworld_normal.pal", ".gbapal"),
    INCGFX_U16("graphics/pokemon/arceus/steel/overworld_normal.pal", ".gbapal"),
    INCGFX_U16("graphics/pokemon/arceus/fire/overworld_normal.pal", ".gbapal"),
    INCGFX_U16("graphics/pokemon/arceus/water/overworld_normal.pal", ".gbapal"),
    INCGFX_U16("graphics/pokemon/arceus/grass/overworld_normal.pal", ".gbapal"),
    INCGFX_U16("graphics/pokemon/arceus/electric/overworld_normal.pal", ".gbapal"),
    INCGFX_U16("graphics/pokemon/arceus/psychic/overworld_normal.pal", ".gbapal"),
    INCGFX_U16("graphics/pokemon/arceus/ice/overworld_normal.pal", ".gbapal"),
    INCGFX_U16("graphics/pokemon/arceus/dragon/overworld_normal.pal", ".gbapal"),
    INCGFX_U16("graphics/pokemon/arceus/dark/overworld_normal.pal", ".gbapal"),
    INCGFX_U16("graphics/pokemon/arceus/fairy/overworld_normal.pal", ".gbapal"),
    INCGFX_U16("graphics/pokemon/arceus/overworld_normal.pal", ".gbapal"),
};

#define tPalNum data[0]
#define tStep   data[1]
#define tTimer  data[2]
#define tFrames data[3]
#define tFlash  data[4]

// the Plate (aol_plates.c, plates_build.PLATES order) for each step above; Normal has none
static const u8 sArceusTypePlate[] = {5, 8, 6, 7, 11, 10, 12, 15, 0, 1, 3, 2, 9, 4, 13, 14, 16, 17}; // last: back to Normal, the Blank Plate (test 137)

void AoL_PlatesGlowPlate(u8 plate);

static void Task_AoLArceusTypeFlash(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (tFlash > 0)
    {
        tFlash -= 2;
        BlendPalette(OBJ_PLTT_ID(tPalNum), 16, tFlash > 0 ? tFlash : 0, RGB_WHITE);
    }
    if (tTimer > 0)
    {
        tTimer--;
        return;
    }
    if (tStep >= (s16)ARRAY_COUNT(sArceusTypePals))
    {
        DestroyTask(taskId);
        ScriptContext_Enable();
        return;
    }
    LoadPalette(sArceusTypePals[tStep], OBJ_PLTT_ID(tPalNum), PLTT_SIZE_4BPP);
    // (design note): the Plate of each type glows as ARCEUS takes it on, and ARCEUS
    // flashes white at every change, fading into the new colours
    AoL_PlatesGlowPlate(sArceusTypePlate[tStep]);
    tFlash = 14;
    PlaySE(tStep == (s16)ARRAY_COUNT(sArceusTypePals) - 1 ? SE_M_MORNING_SUN : SE_M_DETECT);
    tStep++;
    tTimer = (tStep == (s16)ARRAY_COUNT(sArceusTypePals)) ? 40 : tFrames;
}

void AoL_ArceusTypeFlash(void)
{
    u8 id = GetObjectEventIdByLocalIdAndMap(gSpecialVar_0x8004, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
    u8 taskId;

    if (id >= OBJECT_EVENTS_COUNT)
    {
        ScriptContext_Enable();
        return;
    }
    taskId = CreateTask(Task_AoLArceusTypeFlash, 80);
    gTasks[taskId].tPalNum = gSprites[gObjectEvents[id].spriteId].oam.paletteNum;
    gTasks[taskId].tFrames = gSpecialVar_0x8005 ? gSpecialVar_0x8005 : 6;
}

#undef tPalNum
#undef tStep
#undef tTimer
#undef tFrames
#undef tFlash


// ---------------------------------------------------------------- a rift that opens from a point
// (design note)
// small points". special AoL_ObjGrow: VAR_0x8004 an object's local id (the rift), 8005 frames, 8006 0 = grows and
// fades in from a point, 1 = shrinks and fades back into one. Follow it with waitstate. The object's sprite is scaled
// with its own affine matrix and drawn see-through (BLDALPHA) while it runs, then put back to normal.
#define tObj     data[0]
#define tFrames  data[1]
#define tT       data[2]
#define tOut     data[3]
#define tMatrix  data[4]

static void ObjGrowApply(struct Sprite *sprite, s32 t, s32 n, bool32 out, u8 matrix)
{
    s32 k = out ? (n - t) : t;              // 0 -> n as it opens
    s32 e = 256 - ((n - k) * (n - k) * 256) / (n * n);   // eased: quick at first, settling
    s32 scale = 10 + ((256 - 10) * e) / 256;
    u32 eva = (16 * k) / n;
    // the matrix works the other way round: 0x100 * 256 / scale makes the sprite `scale`/256 of its size
    SetOamMatrix(matrix, (0x100 * 256) / scale, 0, 0, (0x100 * 256) / scale);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(eva, 16 - eva));
}

static void Task_ObjGrow(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct ObjectEvent *obj = &gObjectEvents[tObj];
    struct Sprite *sprite = &gSprites[obj->spriteId];

    tT++;
    if (obj->active && tT < tFrames)
    {
        ObjGrowApply(sprite, tT, tFrames, tOut, tMatrix);
        return;
    }
    // done: back to an ordinary sprite (or gone, for one that closed)
    if (obj->active)
    {
        sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
        sprite->oam.objMode = ST_OAM_OBJ_NORMAL;
        sprite->subspriteMode = SUBSPRITES_IGNORE_PRIORITY;
        CalcCenterToCornerVec(sprite, sprite->oam.shape, sprite->oam.size, sprite->oam.affineMode);
        if (tOut)
            sprite->invisible = TRUE;
    }
    FreeOamMatrix(tMatrix);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    DestroyTask(taskId);
    ScriptContext_Enable();
}

void AoL_ObjGrow(void)
{
    u8 id, taskId, matrix;
    struct Sprite *sprite;
    s16 *data;

    if (TryGetObjectEventIdByLocalIdAndMap(gSpecialVar_0x8004, gSaveBlock1Ptr->location.mapNum,
                                           gSaveBlock1Ptr->location.mapGroup, &id)
     || (matrix = AllocOamMatrix()) == 0xFF)
    {
        ScriptContext_Enable();
        return;
    }
    sprite = &gSprites[gObjectEvents[id].spriteId];
    sprite->subspriteMode = SUBSPRITES_OFF;
    sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
    sprite->oam.matrixNum = matrix;
    sprite->oam.objMode = ST_OAM_OBJ_BLEND;
    CalcCenterToCornerVec(sprite, sprite->oam.shape, sprite->oam.size, sprite->oam.affineMode);
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT2_ALL | BLDCNT_EFFECT_BLEND);
    taskId = CreateTask(Task_ObjGrow, 80);
    data = gTasks[taskId].data;
    tObj = id;
    tFrames = gSpecialVar_0x8005 ? gSpecialVar_0x8005 : 24;
    tT = 0;
    tOut = gSpecialVar_0x8006;
    tMatrix = matrix;
    ObjGrowApply(sprite, 0, tFrames, tOut, matrix);
}

#undef tObj
#undef tFrames
#undef tT
#undef tOut
#undef tMatrix
