// Age of Legends test 176 (the author, wall walk pick B "the ceiling only"; 3:08pm "And turnback cave too not
// just his world, remember as you get closer to the portal in turnback it should get gradually more distortion worldy").
// Whoever stands on a "ceiling" tile is upside down: the sprite is flipped top to bottom and hangs down from the tile
// (its feet at the tile's top edge), with no shadow.
//   - the Distortion World: Giratina's island, which hangs upside down (tools/aol175/dw_ceiling.py made its metatiles,
//     the tileset's last AOL_DW_CEILING_COUNT);
//   - Turnback Cave while Giratina's rift is open: the patches of the Distortion World's grass that have grown through
//     the floor (gTileset_AoL_TurnbackRift's 16 grass metatiles); there are more of them in every room.
// Nothing is saved: it goes by the tile you're on, every frame (AoL_CeilingFrame, from overworld.c's OverworldBasic).
// The player turns over in 8 frames with a sound; everyone else is simply drawn the right way up for their tile.
#include "global.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "sound.h"
#include "sprite.h"
#include "constants/songs.h"
#include "constants/map_groups.h"
#include "data/aol_dw_ceiling.h"

#define AOL_TURNBACK_GRASS_FIRST 597   // GE0..GE15 (tools/aol172/turnback_rift.py: 512 + 49 temple + 36 torn floors)
#define AOL_TURNBACK_GRASS_COUNT 16
#define TURN_FRAMES 8

u32 AoL_TurnbackRiftDepth(void);

static EWRAM_DATA u16 sFlipped = 0;       // bit per object event id: we turned it over
static EWRAM_DATA u8 sPlayerTurn = 0;     // frames left of the player's turn
static EWRAM_DATA bool8 sPlayerUp = FALSE;

static u32 CeilingMap(void)
{
    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_AOL_DISTORTION_WORLD)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_AOL_DISTORTION_WORLD))
        return 1;
    if (AoL_TurnbackRiftDepth() != 0)
        return 2;
    return 0;
}

static bool32 CeilingAt(u32 map, s32 x, s32 y)
{
    u32 id = MapGridGetMetatileIdAt(x, y);

    if (map == 1)
        return id >= AOL_DW_CEILING_FIRST && id < AOL_DW_CEILING_FIRST + AOL_DW_CEILING_COUNT;
    return id >= AOL_TURNBACK_GRASS_FIRST && id < AOL_TURNBACK_GRASS_FIRST + AOL_TURNBACK_GRASS_COUNT;
}

static void SetFlip(struct ObjectEvent *obj, struct Sprite *sprite, bool32 up, s32 drop)
{
    sprite->vFlip = up;
    if (!(sprite->oam.affineMode & ST_OAM_AFFINE_NORMAL))
    {
        if (up)
            sprite->oam.matrixNum |= 1 << 4;
        else
            sprite->oam.matrixNum &= ~(1 << 4);
    }
    sprite->y2 = drop;
    obj->noShadow = up;
}

void AoL_CeilingFrame(void)
{
    u32 i, map = CeilingMap();

    if (map == 0 && sFlipped == 0)
        return;
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *obj = &gObjectEvents[i];
        struct Sprite *sprite;
        bool32 up, was = (sFlipped >> i) & 1;
        s32 drop;

        if (!obj->active || obj->spriteId >= MAX_SPRITES)
        {
            sFlipped &= ~(1 << i);
            continue;
        }
        sprite = &gSprites[obj->spriteId];
        up = map != 0 && CeilingAt(map, obj->currentCoords.x, obj->currentCoords.y);
        // people hang a tile down from where they stand; big Pokemon (Giratina) just turn over where they float
        drop = (sprite->oam.shape == SPRITE_SHAPE(16x32) && sprite->oam.size == SPRITE_SIZE(16x32)) ? 16 : 0;
        if (obj->isPlayer)
        {
            if (up != sPlayerUp)
            {
                sPlayerUp = up;
                sPlayerTurn = TURN_FRAMES;
                PlaySE(SE_M_TELEPORT);
            }
            if (sPlayerTurn != 0)
            {
                s32 t = TURN_FRAMES - --sPlayerTurn;      // 1..TURN_FRAMES
                bool32 half = t > TURN_FRAMES / 2;
                SetFlip(obj, sprite, half ? up : !up, (up ? t : TURN_FRAMES - t) * drop / TURN_FRAMES);
                sFlipped |= 1 << i;
                continue;
            }
        }
        if (up)
        {
            SetFlip(obj, sprite, TRUE, drop);
            sFlipped |= 1 << i;
        }
        else if (was)
        {
            SetFlip(obj, sprite, FALSE, 0);
            sFlipped &= ~(1 << i);
        }
    }
}
