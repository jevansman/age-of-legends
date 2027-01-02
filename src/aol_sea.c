// Age of Legends: the open sea off Route 128 (MAP_AOL_OPEN_SEA). The two giant Wailords, the swell and the
// drifting wave crests.
//
// the author 7:33-7:46pm: his side-on Wailord picture "exactly" as the sprite, "a little definition", then
// "can we have some visable choppy waves and light swaying and bobing around in the waves too. im not a fan of
// the straight line water lines", "lower longer waves", "perfect use this for the scene".
//
// Each Wailord is four 64x64 sprites side by side. Their picture is not fixed: it is redrawn here from the
// 256x96 sheet (tools/four_regions/open_sea/build_open_sea.py), moved down by however far the Wailord is under
// (rising, sinking, bobbing) and cut off at a waterline that rolls with a long low swell, with foam where the
// body meets the sea. Both Wailords share the one drawing (the second is the first mirrored), so the pair costs
// 256 sprite tiles. Whoever stands on a back is moved onto it and bobs and sways with it. Long flat wave crests
// drift across the open water behind everything.
//
// specials:
//   AoL_SeaReset         forget everything (the map's ON_TRANSITION)
//   AoL_SeaResume        start the sea, and put back whatever was there (the map's ON_RESUME: also after battles)
//   AoL_SeaWailordStage  VAR_0x8004 = which Wailord (0 BRENDAN's, 1 AQUA's), VAR_0x8005 = the stage
//   AoL_SeaWailordMove   VAR_0x8004 = which, from stage VAR_0x8005 to stage VAR_0x8006, a stage (8 pixels) every
//                        VAR_0x8007 frames; smooth, a pixel at a time. It doesn't wait.
// Stages: BRENDAN's 0 none, 1 and 2 a shadow under the water, 3 (just under) to 11 (riding at full height);
// AQUA's 0 none, 1 (just under) to 9 (full height).
#include "global.h"
#include "bg.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect_helpers.h"
#include "field_player_avatar.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "gpu_regs.h"
#include "palette.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "trig.h"
#include "constants/aol_open_sea.h"
#include "constants/event_objects.h"
#include "constants/event_object_movement.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/weather.h"

#include "data/aol_sea_tables.h"
#include "data/aol_voyage.h"

static const u32 sWhaleGfx[] = INCGFX_U32("graphics/aol_sea/wailord.png", ".4bpp");
static const u32 sCrestGfx[] = INCGFX_U32("graphics/aol_sea/crest.png", ".4bpp");
static const u16 sSeaPal[] = INCGFX_U16("graphics/aol_sea/sea.pal", ".gbapal");

#define SEA_PAL_TAG     0x4B40      // (0x4A20-0x4A5F are the effect sheets of aol_fx.c)
#define SEA_WHALE_TAG   0x4B41
#define SEA_WHALE_TAG2  0x4B45      // AQUA's own drawing, while the two differ on screen (test 98)
#define SEA_CREST_TAG   0x4B42

#define PIX_FOAM    8
#define PIX_FOAM2   9
#define PIX_SHADOW  12

#define MARGIN      2                           // empty rows at the top of the drawing, for the bob
#define WL_ROW      (SEA_WHALE_WL + MARGIN)     // the row of the drawing that is sea level
#define BODY_TOP    (AOL_SEA_LEVEL - WL_ROW)    // map y of the top of the drawing
#define SHADOW_TOP  (AOL_SEA_LEVEL - 25)        // the shadow lies round whoever floats above it
#define HIDDEN_D    64                          // this far down, nothing shows
// Test 94 ( (design note)
// on him properly"): a person's feet go this many pixels down into the back (it is seen from a little above,
// so the top of the outline is its far edge), and their shadow goes with them. Before, their feet were on
// the outline and the shadow stayed down on the tile they stand on, under them on the whale's side.
#define FEET_SINK   3

#define SEA_MAGIC   0x5EA5          // in data[7] of every sprite made here
#define NUM_WHALES  2
#define NUM_CRESTS  6
#define BUF_SIZE    (256 * TILE_SIZE_4BPP)

enum { WM_NONE, WM_SHADOW, WM_SHADOW2, WM_BODY };

struct SeaWhale
{
    u8 mode;
    u8 spriteIds[4];
    u8 sprites;             // which of the four pieces hold a sprite (bits 0-3): only the ones in view do
    s16 d, target;          // rows it is under: 0 riding at full height, HIDDEN_D out of sight
    u8 every, timer;        // frames per row while it moves
};

struct SeaState
{
    bool8 active;
    struct SeaWhale whale[NUM_WHALES];
    u8 crestIds[NUM_CRESTS];
    bool8 crests;
    bool8 noCrests;         // AoL_SeaMakeRoom: no crests while the big fight needs the sprites
    bool8 voyage;           // AoL_SeaVoyage has BRENDAN's Wailord: leave its sprites alone
    u16 timer;
    u16 riders;             // object events currently moved onto a back
    s16 drawnKey;           // what the shared drawing shows now
    u8 drawnPhase, drawnMode;
    // Test 98: the Wailords ride nose to nose, so both are on screen while one comes up or goes down. Then AQUA's
    // gets a drawing and sheet of its own (SEA_WHALE_TAG2, only while needed: it is 256 tiles of sprite memory)
    bool8 split;
    s16 drawnKey2;
    u8 drawnPhase2, drawnMode2;
};

static EWRAM_DATA struct SeaState sSea = {0};
static EWRAM_DATA ALIGNED(4) u8 sSeaBuf[BUF_SIZE] = {0};
static EWRAM_DATA ALIGNED(4) u8 sSeaBuf2[BUF_SIZE] = {0};
static EWRAM_DATA u8 *sDrawTo = NULL;      // which of the two DrawBody and DrawShadow fill

static void Task_Sea(u8 taskId);
bool32 AoL_FloatHas(u8 localId);

static const struct OamData sOamWhale = {.shape = SPRITE_SHAPE(64x64), .size = SPRITE_SIZE(64x64), .priority = 2};
static const struct OamData sOamCrest = {.shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .priority = 3};

static const s16 sWhaleX[NUM_WHALES] = {AOL_SEA_OURS_PX, AOL_SEA_THEIRS_PX};

// ---------------------------------------------------------------- drawing
static inline u32 SrcRow(u32 tx, s32 sy)
{
    if (sy < 0 || sy >= 96)
        return 0;
    return sWhaleGfx[((sy >> 3) * 32 + tx) * 8 + (sy & 7)];
}

static inline u32 SrcPix(u32 x, s32 sy)
{
    return (SrcRow(x >> 3, sy) >> ((x & 7) * 4)) & 15;
}

static inline u32 *DestRow(u32 tx, u32 y)
{
    return (u32 *)(sDrawTo != NULL ? sDrawTo : sSeaBuf) + (((tx >> 3) * 64 + (y >> 3) * 8 + (tx & 7)) * 8 + (y & 7));
}

// the Wailord `d` rows down, cut at the rolling waterline
static void DrawBody(s32 d, u32 phase)
{
    u32 tx, y, i;
    const s8 *wave = sSeaWave[phase];

    for (tx = 0; tx < 32; tx++)
    {
        for (y = 0; y < 64; y++)
        {
            u32 word = 0;
            s32 sy = (s32)y - d;

            if (y < WL_ROW - 2)
            {
                word = SrcRow(tx, sy);
            }
            else if (y <= WL_ROW + 3)
            {
                for (i = 0; i < 8; i++)
                {
                    u32 x = tx * 8 + i;
                    s32 wy = WL_ROW + wave[x & 63];
                    u32 pix = 0;

                    if ((s32)y < wy)
                        pix = SrcPix(x, sy);
                    else if ((s32)y <= wy + 1 && SrcPix(x, wy - 1 - d))
                        pix = ((s32)y == wy || (x + phase) % 3 == 0) ? PIX_FOAM : PIX_FOAM2;
                    word |= pix << (i * 4);
                }
            }
            *DestRow(tx, y) = word;
        }
    }
}

// its shape under the water, before it comes up
static void DrawShadow(bool32 dense)
{
    u32 tx, y, i;

    for (tx = 0; tx < 32; tx++)
    {
        for (y = 0; y < 64; y++)
        {
            u32 src = SrcRow(tx, y), word = 0;

            for (i = 0; i < 8; i++)
            {
                u32 x = tx * 8 + i;
                bool32 on = dense ? ((x + y) & 1) == 0 : ((x & 1) == 0 && (y & 1) == 0);
                if (on && ((src >> (i * 4)) & 15))
                    word |= PIX_SHADOW << (i * 4);
            }
            *DestRow(tx, y) = word;
        }
    }
}

// ---------------------------------------------------------------- sprites
static bool32 Mine(u32 spriteId)
{
    return spriteId < MAX_SPRITES && gSprites[spriteId].inUse && gSprites[spriteId].data[7] == SEA_MAGIC;
}

static bool32 EnsureGfx(void)
{
    u32 pal;

    if (IndexOfSpritePaletteTag(SEA_PAL_TAG) == 0xFF)
    {
        pal = LoadSpritePaletteWithTag(sSeaPal, SEA_PAL_TAG);
        if (pal == 0xFF)
            return FALSE;
        UpdateSpritePaletteWithWeather(pal, FALSE);
    }
    return TRUE;
}

static void MakeWhalePiece(u32 which, u32 k)
{
    struct SeaWhale *w = &sSea.whale[which];
    struct SpriteTemplate tmpl = {0};
    u8 id;

    if ((w->sprites & (1 << k)) || !EnsureGfx())
        return;
    if (GetSpriteTileStartByTag(SEA_WHALE_TAG) == 0xFFFF)
    {
        struct SpriteSheet sheet = {sSeaBuf, BUF_SIZE, SEA_WHALE_TAG};

        CpuFill32(0, sSeaBuf, BUF_SIZE);
        if (LoadSpriteSheet(&sheet) == 0)
            return;
        sSea.drawnMode = WM_NONE;
    }
    tmpl.tileTag = SEA_WHALE_TAG;
    tmpl.paletteTag = SEA_PAL_TAG;
    tmpl.oam = &sOamWhale;
    tmpl.anims = gDummySpriteAnimTable;
    tmpl.affineAnims = gDummySpriteAffineAnimTable;
    tmpl.callback = SpriteCallbackDummy;
    id = CreateSprite(&tmpl, 0, 0, 254);
    if (id == MAX_SPRITES)
        return;
    w->spriteIds[k] = id;
    gSprites[id].oam.tileNum = gSprites[id].sheetTileStart + k * 64;
    if (which == 1 && sSea.split && GetSpriteTileStartByTag(SEA_WHALE_TAG2) != 0xFFFF)
    {
        gSprites[id].sheetTileStart = GetSpriteTileStartByTag(SEA_WHALE_TAG2);
        gSprites[id].oam.tileNum = gSprites[id].sheetTileStart + k * 64;
    }
    gSprites[id].oam.matrixNum = which ? ST_OAM_HFLIP : 0;
    gSprites[id].coordOffsetEnabled = TRUE;
    gSprites[id].invisible = TRUE;
    gSprites[id].data[7] = SEA_MAGIC;
    w->sprites |= 1 << k;
}

static void FreeWhalePiece(u32 which, u32 k)
{
    struct SeaWhale *w = &sSea.whale[which];

    if (!(w->sprites & (1 << k)))
        return;
    if (Mine(w->spriteIds[k]))
        DestroySprite(&gSprites[w->spriteIds[k]]);
    w->sprites &= ~(1 << k);
}

static void FreeWhaleSprites(u32 which)
{
    u32 k;

    for (k = 0; k < 4; k++)
        FreeWhalePiece(which, k);
}

static void MakeCrests(void)
{
    struct SpriteTemplate tmpl = {0};
    u32 i;

    if (sSea.crests || !EnsureGfx())
        return;
    if (GetSpriteTileStartByTag(SEA_CREST_TAG) == 0xFFFF)
    {
        struct SpriteSheet sheet = {sCrestGfx, sizeof(sCrestGfx), SEA_CREST_TAG};
        if (LoadSpriteSheet(&sheet) == 0)
            return;
    }
    tmpl.tileTag = SEA_CREST_TAG;
    tmpl.paletteTag = SEA_PAL_TAG;
    tmpl.oam = &sOamCrest;
    tmpl.anims = gDummySpriteAnimTable;
    tmpl.affineAnims = gDummySpriteAffineAnimTable;
    tmpl.callback = SpriteCallbackDummy;
    for (i = 0; i < NUM_CRESTS; i++)
    {
        u8 id = CreateSprite(&tmpl, 0, 0, 255);
        sSea.crestIds[i] = id;
        if (id != MAX_SPRITES)
        {
            gSprites[id].invisible = TRUE;
            gSprites[id].data[7] = SEA_MAGIC;
        }
    }
    sSea.crests = TRUE;
}

static void FreeCrests(void)
{
    u32 i;

    if (!sSea.crests)
        return;
    for (i = 0; i < NUM_CRESTS; i++)
    {
        if (Mine(sSea.crestIds[i]))
            DestroySprite(&gSprites[sSea.crestIds[i]]);
    }
    sSea.crests = FALSE;
}

static void StartSea(void)
{
    u32 i;

    // sprites and tasks are wiped by battles and map loads: whatever the ids say, start again
    for (i = 0; i < NUM_WHALES; i++)
        sSea.whale[i].sprites = 0;
    sSea.crests = FALSE;
    sSea.riders = 0;
    sSea.drawnMode = WM_NONE;
    sSea.split = FALSE;
    sSea.drawnMode2 = WM_NONE;
    sSea.active = TRUE;
    if (!FuncIsActiveTask(Task_Sea))
        CreateTask(Task_Sea, 85);
    if (!sSea.noCrests)
        MakeCrests();
}

// ---------------------------------------------------------------- every frame
static s32 Mod(s32 a, s32 m)
{
    a %= m;
    return a < 0 ? a + m : a;
}

static void WorldOrigin(s16 *x, s16 *y)
{
    SetSpritePosToMapCoords(MAP_OFFSET, MAP_OFFSET, x, y);
    *x += gSpriteCoordOffsetX;
    *y += gSpriteCoordOffsetY;
}

// the shadow sprite (expansion's overworld shadows) of an object, which sits where the object stands
static struct Sprite *ShadowOf(struct ObjectEvent *obj)
{
    u32 i;

    for (i = 0; i < MAX_SPRITES; i++)
    {
        struct Sprite *s = &gSprites[i];
        if (s->inUse && s->callback == UpdateShadowFieldEffect && s->data[0] == obj->localId
         && s->data[1] == obj->mapNum && s->data[2] == obj->mapGroup)
            return s;
    }
    return NULL;
}

// Test 97 ( (design note) he picked 2x, then at 9:11am, seeing
// them by the Wailords, "shrink them back down to the 1.5x" for GROUDON and KYOGRE): the three are drawn bigger by
// the GBA itself (a scaled sprite), flipped through the scaling when they face east. Their graphics
// (OBJ_EVENT_GFX_AOL_SEA_*) say 128x128, so the middle of each picture is 64 pixels above the bottom of its tile,
// and the game keeps them on screen until the whole box has left it. The four scaling matrices are kept out of the
// effects' hands.
// Test 98 ( (design note)
// bigger and his normal sprite needs to be smaller"; his picks: the normal one down to 1.5x, the flying one 1.5x
// longer): all of them are 1.5x now, the flying serpent's two halves too (their tiles 6 apart, not 4, so the scaled
// halves still meet). And the Wailords ride in front of the three now, so the three are drawn behind them
// (subpriority 255, the Wailords' pieces are 254).
#define GIANT_MATRIX        28      // + 1 flipped; + 2 for the 1.5x pair

extern u32 gOamMatrixAllocBitmap;

static void ScaleGiants(void)
{
    u32 i;

    gOamMatrixAllocBitmap |= 0xFu << GIANT_MATRIX;
    SetOamMatrix(GIANT_MATRIX, 0x80, 0, 0, 0x80);
    SetOamMatrix(GIANT_MATRIX + 1, (u16)-0x80, 0, 0, 0x80);
    SetOamMatrix(GIANT_MATRIX + 2, 0xAB, 0, 0, 0xAB);
    SetOamMatrix(GIANT_MATRIX + 3, (u16)-0xAB, 0, 0, 0xAB);
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *obj = &gObjectEvents[i];
        struct Sprite *sprite;
        bool32 behind;

        if (!obj->active || obj->spriteId >= MAX_SPRITES)
            continue;
        switch (obj->graphicsId)
        {
        case OBJ_EVENT_GFX_AOL_SEA_RAYQUAZA:
        case OBJ_EVENT_GFX_AOL_SEA_GROUDON:
        case OBJ_EVENT_GFX_AOL_SEA_KYOGRE:
            behind = TRUE;
            break;
        case OBJ_EVENT_GFX_AOL_RAYQUAZA_FLY_HEAD:
        case OBJ_EVENT_GFX_AOL_RAYQUAZA_FLY_TAIL:
            behind = FALSE;
            break;
        default:
            continue;
        }
        sprite = &gSprites[obj->spriteId];
        sprite->subspriteMode = SUBSPRITES_OFF;
        sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
        sprite->oam.matrixNum = GIANT_MATRIX + 2 + (obj->facingDirection == DIR_EAST);
        CalcCenterToCornerVec(sprite, SPRITE_SHAPE(64x64), SPRITE_SIZE(64x64), ST_OAM_AFFINE_DOUBLE);
        if (behind)
        {
            obj->fixedPriority = TRUE;
            sprite->oam.priority = 2;
            sprite->subpriority = 255;
        }
    }
}

// The two-piece flying serpents (GIOVANNI's GYARADOS, the RAYQUAZA that flies past) slither like GOLD's: their
// wave keeps running while they hover (a standing object's animation is paused on one frame), and the two
// halves are kept in step (one of them can leave the camera's range and come back on its own).
static struct Sprite *SpriteOfGfx(u16 graphicsId)
{
    u32 i;

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].active && gObjectEvents[i].graphicsId == graphicsId && gObjectEvents[i].spriteId < MAX_SPRITES)
        {
            gObjectEvents[i].noShadow = TRUE;
            return &gSprites[gObjectEvents[i].spriteId];
        }
    }
    return NULL;
}

static void RunSerpents(void)
{
    static const u16 pairs[2][2] = {
        {OBJ_EVENT_GFX_AOL_GYARADOS_GIOVANNI, OBJ_EVENT_GFX_AOL_GYARADOS_TAIL_NORMAL},
        {OBJ_EVENT_GFX_AOL_RAYQUAZA_FLY_HEAD, OBJ_EVENT_GFX_AOL_RAYQUAZA_FLY_TAIL},
    };
    u32 i;

    for (i = 0; i < 2; i++)
    {
        struct Sprite *head = SpriteOfGfx(pairs[i][0]), *tail = SpriteOfGfx(pairs[i][1]);

        if (head != NULL)
            head->animPaused = FALSE;
        if (tail != NULL)
            tail->animPaused = FALSE;
        if (head != NULL && tail != NULL
         && (head->animNum != tail->animNum || head->animCmdIndex != tail->animCmdIndex || head->animDelayCounter != tail->animDelayCounter))
        {
            StartSpriteAnim(tail, head->animNum);
            StartSpriteAnim(head, head->animNum);
        }
    }
}

static void MoveRiders(s16 ox, s16 oy, s32 bob, s32 sway)
{
    u32 i, k;

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *obj = &gObjectEvents[i];
        struct Sprite *sprite;
        const struct ObjectEventGraphicsInfo *info;
        s32 cx, foot;
        bool32 riding = FALSE;

        if (!obj->active || obj->spriteId >= MAX_SPRITES)
        {
            sSea.riders &= ~(1 << i);
            continue;
        }
        sprite = &gSprites[obj->spriteId];
        info = GetObjectEventGraphicsInfo(obj->graphicsId);
        if (!obj->isPlayer && AoL_FloatHas(obj->localId))
        {
            obj->noShadow = TRUE;     // up in the air: no shadow left behind on the tile it was put on
            continue;
        }
        if (info->height > 32 || (obj->isPlayer && (gPlayerAvatar.flags & PLAYER_AVATAR_FLAG_SURFING)))
            continue;
        cx = sprite->x + gSpriteCoordOffsetX;
        foot = sprite->y + gSpriteCoordOffsetY + info->height / 2;
        for (k = 0; k < NUM_WHALES && !riding; k++)
        {
            struct SeaWhale *w = &sSea.whale[k];
            s32 col, surface;

            if (w->mode != WM_BODY)
                continue;
            col = cx - (ox + sWhaleX[k] + sway);
            if (k)
                col = 239 - col;
            if (col < 0 || col >= 240)
                continue;
            surface = oy + BODY_TOP + MARGIN + sWhaleTop[col] + w->d + bob + 1;
            // someone already standing on a back stays on it as it sinks (test 95: AQUA's goes down with ARCHIE
            // and MAXIE still on it, and the script takes each off with a splash as the water reaches him)
            if (surface - foot >= -12 && surface - foot <= ((sSea.riders & (1 << i)) ? 80 : 12)
             && (surface < oy + AOL_SEA_LEVEL - 1 || (sSea.riders & (1 << i))))
            {
                // the sprite's last row is empty: its feet (row height - 2) go FEET_SINK below the outline
                sprite->y2 = surface - foot + 1 + FEET_SINK;
                sprite->x2 = sway;
                riding = TRUE;
            }
        }
        if (riding)
        {
            struct Sprite *shadow = ShadowOf(obj);
            sSea.riders |= 1 << i;
            if (shadow != NULL)
            {
                shadow->x2 = sprite->x2;
                shadow->y2 = sprite->y2 + 1;    // round the feet, on the back
            }
        }
        else if (sSea.riders & (1 << i))
        {
            struct Sprite *shadow = ShadowOf(obj);
            sSea.riders &= ~(1 << i);
            sprite->x2 = 0;
            sprite->y2 = 0;
            if (shadow != NULL)
                shadow->x2 = shadow->y2 = 0;
        }
    }
}

// AQUA's sheet of its own (test 98)
static bool32 EnsureSheet2(void)
{
    if (GetSpriteTileStartByTag(SEA_WHALE_TAG2) == 0xFFFF)
    {
        struct SpriteSheet sheet = {sSeaBuf2, BUF_SIZE, SEA_WHALE_TAG2};

        CpuFill32(0, sSeaBuf2, BUF_SIZE);
        if (LoadSpriteSheet(&sheet) == 0)
            return FALSE;
        sSea.drawnMode2 = WM_NONE;
    }
    return TRUE;
}

// point a Wailord's pieces at one sheet or the other
static void UseSheet(u32 which, u16 tag)
{
    struct SeaWhale *w = &sSea.whale[which];
    u16 start = GetSpriteTileStartByTag(tag);
    u32 k;

    if (start == 0xFFFF)
        return;
    for (k = 0; k < 4; k++)
    {
        if ((w->sprites & (1 << k)) && Mine(w->spriteIds[k]))
        {
            gSprites[w->spriteIds[k]].sheetTileStart = start;
            gSprites[w->spriteIds[k]].oam.tileNum = start + k * 64;
        }
    }
}

static void Task_Sea(u8 taskId)
{
    s16 ox, oy;
    s32 bob, sway, owner = -1;
    u32 phase, i, k;

    if (!sSea.active)
    {
        DestroyTask(taskId);
        return;
    }
    if (sSea.voyage)
        return;
    // Test 98: with the Wailords nose to nose in front of GROUDON and KYOGRE, the lines through them have more sprite
    // on them than the 954 cycles the GBA has with "H-blank interval free" set (the overworld sets it; the wave crests
    // lost lines). Nothing here touches OAM during H-blank, so like the effects (aol_fx.c) the sea runs with 1210.
    ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_HBLANK_INTERVAL);
    // A map load wipes every sprite after the map's scripts first run: if ours are gone, make them again
    for (i = 0; i < NUM_WHALES; i++)
    {
        struct SeaWhale *w = &sSea.whale[i];

        for (k = 0; k < 4; k++)
        {
            if ((w->sprites & (1 << k)) && !Mine(w->spriteIds[k]))
            {
                w->sprites &= ~(1 << k);
                sSea.drawnMode = WM_NONE;
                sSea.drawnMode2 = WM_NONE;
            }
        }
    }
    if (sSea.crests && !Mine(sSea.crestIds[0]))
        sSea.crests = FALSE;
    if (!sSea.crests && !sSea.noCrests)
        MakeCrests();
    sSea.timer++;
    phase = (sSea.timer / 6) % SEA_WAVE_PHASES;
    bob = sSeaBob[(sSea.timer / 5) & 63];
    sway = sSeaSway[(sSea.timer / 5) & 63];
    WorldOrigin(&ox, &oy);

    // rising and sinking, a row at a time
    for (i = 0; i < NUM_WHALES; i++)
    {
        struct SeaWhale *w = &sSea.whale[i];

        if (w->mode == WM_BODY && w->d != w->target && ++w->timer >= w->every)
        {
            w->timer = 0;
            w->d += (w->target > w->d) ? 1 : -1;
        }
    }

    // place the sprites; the one on screen (the moving one, if both are) gets the drawing
    for (i = 0; i < NUM_WHALES; i++)
    {
        struct SeaWhale *w = &sSea.whale[i];
        bool32 body = (w->mode == WM_BODY);
        bool32 onScreen = FALSE;
        s32 edge = ox + sWhaleX[i] - (i ? 16 : 0);      // left edge of its four pieces
        s32 top = oy + (body ? BODY_TOP : SHADOW_TOP);

        if (w->mode == WM_NONE)
            continue;
        // the game has 64 sprites and the rain alone takes two dozen: a Wailord out of view holds none, and of
        // one partly in view only the 64-pixel pieces on screen hold a sprite (test 95: the big fight's attacks
        // need the room)
        if (edge <= -256 - 8 || edge >= DISPLAY_WIDTH + 8 || top <= -64 || top >= DISPLAY_HEIGHT)
        {
            FreeWhaleSprites(i);
            continue;
        }
        for (k = 0; k < 4; k++)
        {
            struct Sprite *sprite;
            s32 left = ox + sWhaleX[i] + (body ? sway : 0) + (i ? (3 - (s32)k) * 64 - 16 : (s32)k * 64);

            if (left <= -64 - 4 || left >= DISPLAY_WIDTH + 4)
            {
                FreeWhalePiece(i, k);
                continue;
            }
            MakeWhalePiece(i, k);
            if (!(w->sprites & (1 << k)))
                continue;
            sprite = &gSprites[w->spriteIds[k]];
            sprite->x = left + 32 - gSpriteCoordOffsetX;
            sprite->y = top + 32 - gSpriteCoordOffsetY;
            sprite->invisible = (left <= -64 || left >= DISPLAY_WIDTH || top <= -64 || top >= DISPLAY_HEIGHT);
            if (!sprite->invisible)
                onScreen = TRUE;
        }
        if (onScreen && (owner < 0 || w->d != w->target))
            owner = i;
    }
    // Test 98: both on screen but not alike (one coming up or going down by the other): AQUA's gets its own sheet
    {
        struct SeaWhale *a = &sSea.whale[0], *b = &sSea.whale[1];
        bool32 both = (a->sprites != 0 && b->sprites != 0 && a->mode != WM_NONE && b->mode != WM_NONE);
        bool32 split = both && (a->mode != b->mode || (a->mode == WM_BODY && a->d != b->d));

        if (sSea.split && GetSpriteTileStartByTag(SEA_WHALE_TAG2) == 0xFFFF)
            sSea.split = FALSE;     // a battle or map load took the sheet away

        if (split && !sSea.split && EnsureSheet2())
        {
            sSea.split = TRUE;
            UseSheet(1, SEA_WHALE_TAG2);
        }
        else if (!split && sSea.split)
        {
            UseSheet(1, SEA_WHALE_TAG);
            FreeSpriteTilesByTag(SEA_WHALE_TAG2);
            sSea.split = FALSE;
            sSea.drawnMode2 = WM_NONE;
        }
        if (sSea.split)
            owner = 0;
    }
    if (owner >= 0)
    {
        struct SeaWhale *w = &sSea.whale[owner];
        s16 key = (w->mode == WM_BODY) ? w->d + bob + MARGIN : 0;
        u8 ph = (w->mode == WM_BODY) ? phase : 0;

        if (sSea.drawnMode != w->mode || sSea.drawnKey != key || sSea.drawnPhase != ph)
        {
            u16 start = GetSpriteTileStartByTag(SEA_WHALE_TAG);

            if (start != 0xFFFF)
            {
                sDrawTo = sSeaBuf;
                if (w->mode == WM_BODY)
                    DrawBody(key, ph);
                else
                    DrawShadow(w->mode == WM_SHADOW2);
                RequestSpriteCopy(sSeaBuf, (u8 *)OBJ_VRAM0 + start * TILE_SIZE_4BPP, BUF_SIZE);
                sSea.drawnMode = w->mode;
                sSea.drawnKey = key;
                sSea.drawnPhase = ph;
            }
        }
    }
    if (sSea.split)
    {
        struct SeaWhale *w = &sSea.whale[1];
        s16 key = (w->mode == WM_BODY) ? w->d + bob + MARGIN : 0;
        u8 ph = (w->mode == WM_BODY) ? phase : 0;

        if (sSea.drawnMode2 != w->mode || sSea.drawnKey2 != key || sSea.drawnPhase2 != ph)
        {
            u16 start = GetSpriteTileStartByTag(SEA_WHALE_TAG2);

            if (start != 0xFFFF)
            {
                sDrawTo = sSeaBuf2;
                if (w->mode == WM_BODY)
                    DrawBody(key, ph);
                else
                    DrawShadow(w->mode == WM_SHADOW2);
                sDrawTo = sSeaBuf;
                RequestSpriteCopy(sSeaBuf2, (u8 *)OBJ_VRAM0 + start * TILE_SIZE_4BPP, BUF_SIZE);
                sSea.drawnMode2 = w->mode;
                sSea.drawnKey2 = key;
                sSea.drawnPhase2 = ph;
            }
        }
    }

    MoveRiders(ox, oy, bob, sway);
    ScaleGiants();
    RunSerpents();

    // The camera goes far from you here (the sea is 50 tiles wide since test 95), and sprite x on the GBA wraps
    // round every 512 pixels: your surf blob, which never hides itself, came back on screen by the far Wailord.
    for (i = 0; i < MAX_SPRITES; i++)
    {
        struct Sprite *s = &gSprites[i];
        if (s->inUse && s->callback == UpdateSurfBlobFieldEffect)
        {
            s32 x = s->x + s->x2 + gSpriteCoordOffsetX;
            s->invisible = (x < -48 || x > DISPLAY_WIDTH + 48);
        }
    }

    // long low crests drifting west across the open water, wrapping round the view (not while the flying serpent goes
    // past: its two halves are scaled, and cost the lines they cross a lot, test 98)
    if (sSea.crests)
    {
        bool32 serpent = (SpriteOfGfx(OBJ_EVENT_GFX_AOL_RAYQUAZA_FLY_HEAD) != NULL);

        for (i = 0; i < NUM_CRESTS; i++)
        {
            struct Sprite *sprite;
            s32 wx, wy, up;

            if (!Mine(sSea.crestIds[i]))
                continue;
            sprite = &gSprites[sSea.crestIds[i]];
            wx = (s32)i * 149 - (s32)(sSea.timer * (3 + (i % 3))) / 8;
            wy = (s32)i * 87 + (i & 1) * 9;
            up = Sin((sSea.timer * 2 + i * 71) & 0xFF, 100);
            sprite->x = Mod(wx + ox, 336) - 48 + 16;
            sprite->y = Mod(wy + oy, 208) - 24 + 4;
            sprite->invisible = (up < -50) || serpent;
            sprite->oam.tileNum = sprite->sheetTileStart + (up > 55 ? 4 : 0);
        }
    }
}

// ---------------------------------------------------------------- specials
// special AoL_SeaMakeRoom: VAR_0x8004 1 = make room for the fight against RAYQUAZA (no wave crests, the downpour
// down to 16 drops at a time, field_weather_effect.c AoL_RainCap), 0 = back to normal
void AoL_SeaMakeRoom(void)
{
    if (gSpecialVar_0x8004)
    {
        sSea.noCrests = TRUE;
        FreeCrests();
        AoL_RainCap(16);
    }
    else
    {
        sSea.noCrests = FALSE;
        AoL_RainCap(0);
        if (sSea.active)
            MakeCrests();
    }
}

void AoL_SeaReset(void)
{
    memset(&sSea, 0, sizeof(sSea));
    sSea.whale[AOL_SEA_WAILORD_THEIRS].mode = WM_BODY;     // AQUA's is there from the start, riding high
}

void AoL_SeaResume(void)
{
    StartSea();
}

static void SetStage(u32 which, u32 stage)
{
    struct SeaWhale *w;
    u32 first = which ? 1 : 3;      // the first body stage

    if (which >= NUM_WHALES)
        return;
    if (!sSea.active || !FuncIsActiveTask(Task_Sea))
        StartSea();
    w = &sSea.whale[which];
    if (stage == 0)
    {
        w->mode = WM_NONE;
        FreeWhaleSprites(which);
        return;
    }
    if (stage < first)
    {
        w->mode = (stage == 1) ? WM_SHADOW : WM_SHADOW2;
    }
    else
    {
        w->mode = WM_BODY;
        w->d = w->target = HIDDEN_D - (s32)(stage - first) * 8;
        if (w->d < 0)
            w->d = w->target = 0;
    }
}

void AoL_SeaWailordStage(void)
{
    SetStage(gSpecialVar_0x8004, gSpecialVar_0x8005);
}

void AoL_SeaWailordMove(void)
{
    u32 which = gSpecialVar_0x8004;
    u32 first = which ? 1 : 3;
    struct SeaWhale *w;
    s32 target;

    if (which >= NUM_WHALES || gSpecialVar_0x8005 < first || gSpecialVar_0x8006 < first)
        return;
    SetStage(which, gSpecialVar_0x8005);
    w = &sSea.whale[which];
    target = HIDDEN_D - (s32)(gSpecialVar_0x8006 - first) * 8;
    w->target = target < 0 ? 0 : target;
    w->every = gSpecialVar_0x8007 >= 8 ? gSpecialVar_0x8007 / 8 : 1;
    w->timer = 0;
}

// ---------------------------------------------------------------- the voyage home (test 95)
// (design note)
// land"; his picks: a separate side-on cinematic, and the storm clears near land. special AoL_SeaVoyage (then
// waitstate), with the screen already black: BRENDAN's WAILORD swims east through the downpour with you, BRENDAN and
// STEVEN on its back, the sea and wave crests scrolling past and storm clouds drifting overhead; EVER GRANDE comes in
// from the right on the horizon; the rain eases off and the sky clears as it gets close; then black again. It is
// drawn over the map on BG0 (its own tiles and BG palette 12, which belongs to the map tileset hidden behind it, so
// the weather's darkening, lightning and clearing all reach it) with the Wailord's own four sprites and drawing.
// Art: tools/four_regions/open_sea/voyage.py.

extern const u8 gWeatherCloudTiles[];

#define VOY_PAL_BG          12
#define VOY_TILE_BASE       1
#define VOY_LAND_TAG        0x4B43
#define VOY_CLOUD_TAG       0x4B44
#define VOY_FRAMES          660
#define VOY_WATERLINE       128             // screen y of sea level under the Wailord
#define VOY_WHALE_LEFT      (-26)           // screen x of the left edge of its drawing (the tail goes off screen)
#define NUM_VOY_CLOUDS      4
#define NUM_VOY_CRESTS      7
#define VOY_RAIN_EASES      300             // the downpour becomes rain...
#define VOY_RAIN_STOPS      430             // ... then stops
#define VOY_CLEAR_FROM      300             // the sky and land go from storm to clear colours
#define VOY_CLEAR_TO        600

struct Voyage
{
    u16 timer;
    u8 state;
    u8 riders[3], land[2], clouds[NUM_VOY_CLOUDS], crests[NUM_VOY_CRESTS];
    s16 crestX[NUM_VOY_CRESTS];
    u8 landPal, cloudPal;
    s32 scroll;                             // the sea, in 1/16 pixels
    u16 savedPal[16];
};

static EWRAM_DATA struct Voyage sVoy = {0};

static const s16 sVoyCrests[NUM_VOY_CRESTS][2] = {      // y, speed (1/16 px a frame): nearer is faster
    {70, 10}, {78, 14}, {90, 18}, {104, 24}, {116, 30}, {140, 44}, {152, 52},
};
static const s16 sVoyClouds[NUM_VOY_CLOUDS][3] = {{30, 8, 5}, {120, 2, 4}, {210, 14, 6}, {300, 0, 3}};   // x, y, speed

static const struct OamData sOamVoyCloud = {.shape = SPRITE_SHAPE(64x64), .size = SPRITE_SIZE(64x64), .priority = 0};
static const struct OamData sOamVoyLand = {.shape = SPRITE_SHAPE(64x64), .size = SPRITE_SIZE(64x64), .priority = 0};

static u16 BlendColor(u16 a, u16 b, s32 t, s32 n)
{
    s32 r = (a & 31) + (((b & 31) - (a & 31)) * t) / n;
    s32 g = ((a >> 5) & 31) + ((((b >> 5) & 31) - ((a >> 5) & 31)) * t) / n;
    s32 bl = ((a >> 10) & 31) + ((((b >> 10) & 31) - ((a >> 10) & 31)) * t) / n;
    return RGB(r, g, bl);
}

static void VoyagePalettes(s32 t, s32 n)
{
    u32 i;

    for (i = 1; i < 16; i++)
        gPlttBufferUnfaded[BG_PLTT_ID(VOY_PAL_BG) + i] = BlendColor(sVoyBgPalStorm[i], sVoyBgPalClear[i], t, n);
    ApplyWeatherColorMapToPals(VOY_PAL_BG, 1);
    if (sVoy.landPal != 0xFF)
    {
        for (i = 1; i < 16; i++)
            gPlttBufferUnfaded[OBJ_PLTT_ID(sVoy.landPal) + i] = BlendColor(sVoyLandPalStorm[i], sVoyLandPalClear[i], t, n);
        ApplyWeatherColorMapToPals(16 + sVoy.landPal, 1);
    }
    if (sVoy.cloudPal != 0xFF)
    {
        for (i = 1; i < 16; i++)
            gPlttBufferUnfaded[OBJ_PLTT_ID(sVoy.cloudPal) + i] = BlendColor(sVoyCloudPalStorm[i], sVoyCloudPalClear[i], t, n);
        ApplyWeatherColorMapToPals(16 + sVoy.cloudPal, 1);
    }
}

static u8 MakeVoySprite(u16 tileTag, u16 palTag, const struct OamData *oam, s16 x, s16 y, u8 subpriority)
{
    struct SpriteTemplate tmpl = {0};
    u8 id;

    tmpl.tileTag = tileTag;
    tmpl.paletteTag = palTag;
    tmpl.oam = oam;
    tmpl.anims = gDummySpriteAnimTable;
    tmpl.affineAnims = gDummySpriteAffineAnimTable;
    tmpl.callback = SpriteCallbackDummy;
    id = CreateSprite(&tmpl, x, y, subpriority);
    if (id != MAX_SPRITES)
        gSprites[id].data[7] = SEA_MAGIC;
    return id;
}

static void VoyagePlace(void)
{
    s32 t = sVoy.timer;
    s32 bob = sSeaBob[(t / 5) & 63], sway = sSeaSway[(t / 5) & 63];
    u32 phase = (t / 6) % SEA_WAVE_PHASES;
    s16 key = bob + MARGIN;
    s32 top = VOY_WATERLINE - WL_ROW;         // screen y of the top of the drawing
    u32 i, k;
    static const s16 riderX[3] = {102, 132, 162};

    // the Wailord, bobbing and swaying, its waterline rolling
    if (sSea.drawnMode != WM_BODY || sSea.drawnKey != key || sSea.drawnPhase != phase)
    {
        u16 start = GetSpriteTileStartByTag(SEA_WHALE_TAG);
        if (start != 0xFFFF)
        {
            DrawBody(key, phase);
            RequestSpriteCopy(sSeaBuf, (u8 *)OBJ_VRAM0 + start * TILE_SIZE_4BPP, BUF_SIZE);
            sSea.drawnMode = WM_BODY;
            sSea.drawnKey = key;
            sSea.drawnPhase = phase;
        }
    }
    for (k = 0; k < 4; k++)
    {
        struct SeaWhale *w = &sSea.whale[AOL_SEA_WAILORD_OURS];
        if (w->sprites & (1 << k))
        {
            struct Sprite *sprite = &gSprites[w->spriteIds[k]];
            sprite->x = VOY_WHALE_LEFT + k * 64 + 32 + sway;
            sprite->y = top + 32;
        }
    }
    // you, BRENDAN and STEVEN standing on its back (feet a few pixels into it, as on the map)
    for (i = 0; i < 3; i++)
    {
        s32 col = riderX[i] - VOY_WHALE_LEFT;
        s32 surface = top + key + sWhaleTop[col] + 1;
        if (sVoy.riders[i] != MAX_SPRITES)
        {
            gSprites[sVoy.riders[i]].x = riderX[i] + sway;
            gSprites[sVoy.riders[i]].y = surface + 1 + FEET_SINK - 16;
        }
    }
    // the sea scrolls under us, the crests go by, the clouds drift
    sVoy.scroll += 20;
    ChangeBgX(0, (sVoy.scroll >> 4) << 8, BG_COORD_SET);
    for (i = 0; i < NUM_VOY_CRESTS; i++)
    {
        if (sVoy.crests[i] == MAX_SPRITES)
            continue;
        sVoy.crestX[i] -= sVoyCrests[i][1];
        if (sVoy.crestX[i] < -24 * 16)
            sVoy.crestX[i] += (240 + 48) * 16;
        gSprites[sVoy.crests[i]].x = sVoy.crestX[i] >> 4;
        gSprites[sVoy.crests[i]].oam.tileNum = gSprites[sVoy.crests[i]].sheetTileStart + (((t / 10 + i * 3) & 4) ? 4 : 0);
    }
    for (i = 0; i < NUM_VOY_CLOUDS; i++)
    {
        if (sVoy.clouds[i] == MAX_SPRITES)
            continue;
        gSprites[sVoy.clouds[i]].x = 32 + ((sVoyClouds[i][0] * 16 - t * sVoyClouds[i][2] + 4000 * 16) / 16) % 368 - 64;
    }
    // EVER GRANDE comes in from the right on the horizon
    if (sVoy.land[0] != MAX_SPRITES)
    {
        s32 x = 256 - ((256 - 116) * max(0, t - 40)) / (VOY_FRAMES - 80);
        gSprites[sVoy.land[0]].x = x + 32;
        if (sVoy.land[1] != MAX_SPRITES)
            gSprites[sVoy.land[1]].x = x + 96;
    }
}

static void Task_Voyage(u8 taskId)
{
    u32 i, k;

    switch (sVoy.state)
    {
    case 0:
    {
        u16 *map = GetBgTilemapBuffer(0);
        struct SpriteSheet landSheet = {sVoyLandGfx, sizeof(sVoyLandGfx), VOY_LAND_TAG};
        struct SpriteSheet cloudSheet = {gWeatherCloudTiles, 0x800, VOY_CLOUD_TAG};
        struct SpritePalette landPal = {sVoyLandPalStorm, VOY_LAND_TAG};
        struct SpritePalette cloudPal = {sVoyCloudPalStorm, VOY_CLOUD_TAG};
        static const u16 gfx[3] = {0, OBJ_EVENT_GFX_LINK_RS_BRENDAN, OBJ_EVENT_GFX_STEVEN};
        static const u8 order[3] = {2, 1, 0};   // STEVEN at the back, then BRENDAN, you at the front

        if (gPaletteFade.active)
            break;
        sSea.voyage = TRUE;
        sSea.noCrests = TRUE;
        FreeCrests();
        AoL_RainCap(0);
        // the backdrop
        for (i = 0; i < 16; i++)
            sVoy.savedPal[i] = gPlttBufferUnfaded[BG_PLTT_ID(VOY_PAL_BG) + i];
        LoadBgTiles(0, sVoyBgTiles, sizeof(sVoyBgTiles), VOY_TILE_BASE);
        if (map != NULL)
        {
            for (i = 0; i < 20 * 32; i++)
                map[i] = (VOY_TILE_BASE + sVoyBgMap[i]) | (VOY_PAL_BG << 12);
            CopyBgTilemapBufferToVram(0);
        }
        sVoy.scroll = 0;
        ChangeBgX(0, 0, BG_COORD_SET);
        // the Wailord's four sprites, over the backdrop
        for (k = 0; k < 4; k++)
            MakeWhalePiece(AOL_SEA_WAILORD_OURS, k);
        for (k = 0; k < 4; k++)
        {
            struct SeaWhale *w = &sSea.whale[AOL_SEA_WAILORD_OURS];
            if (w->sprites & (1 << k))
            {
                struct Sprite *sprite = &gSprites[w->spriteIds[k]];
                sprite->oam.priority = 0;
                sprite->subpriority = 140;
                sprite->coordOffsetEnabled = FALSE;
                sprite->invisible = FALSE;
            }
        }
        sSea.drawnMode = WM_NONE;
        // the three of you, facing the way it swims
        for (i = 0; i < 3; i++)
        {
            u16 id = gfx[order[i]] ? gfx[order[i]] : gObjectEvents[gPlayerAvatar.objectEventId].graphicsId;
            u8 s = CreateObjectGraphicsSprite(id, SpriteCallbackDummy, 0, 0, 130 - i);
            sVoy.riders[i] = s;
            if (s != MAX_SPRITES)
            {
                gSprites[s].oam.priority = 0;
                gSprites[s].coordOffsetEnabled = FALSE;
                StartSpriteAnim(&gSprites[s], ANIM_STD_FACE_EAST);
            }
        }
        // the land, the clouds, the crests
        LoadSpriteSheet(&landSheet);
        sVoy.landPal = LoadSpritePalette(&landPal);
        LoadSpriteSheet(&cloudSheet);
        sVoy.cloudPal = LoadSpritePalette(&cloudPal);
        sVoy.land[0] = MakeVoySprite(VOY_LAND_TAG, VOY_LAND_TAG, &sOamVoyLand, 300, VOY_HORIZON - 31, 190);
        sVoy.land[1] = MakeVoySprite(VOY_LAND_TAG, VOY_LAND_TAG, &sOamVoyLand, 364, VOY_HORIZON - 31, 190);
        if (sVoy.land[1] != MAX_SPRITES)
            gSprites[sVoy.land[1]].oam.tileNum += 64;
        for (i = 0; i < NUM_VOY_CLOUDS; i++)
            sVoy.clouds[i] = MakeVoySprite(VOY_CLOUD_TAG, VOY_CLOUD_TAG, &sOamVoyCloud, sVoyClouds[i][0], sVoyClouds[i][1], 200);
        for (i = 0; i < NUM_VOY_CRESTS; i++)
        {
            sVoy.crestX[i] = ((i * 97) % 240) * 16;
            sVoy.crests[i] = MakeVoySprite(SEA_CREST_TAG, SEA_PAL_TAG, &sOamCrest, sVoy.crestX[i] >> 4, sVoyCrests[i][0],
                                           sVoyCrests[i][0] < VOY_WATERLINE ? 160 : 120);
            if (sVoy.crests[i] != MAX_SPRITES)
                gSprites[sVoy.crests[i]].oam.priority = 0;
        }
        // the rain falls in front of it all
        for (i = 0; i < MAX_RAIN_SPRITES; i++)
        {
            if (gWeatherPtr->sprites.s1.rainSprites[i] != NULL)
                gWeatherPtr->sprites.s1.rainSprites[i]->oam.priority = 0;
        }
        sVoy.timer = 0;
        VoyagePalettes(0, 1);
        VoyagePlace();
        // test 100: the script faded out with fadescreenswapbuffers (the hardware fade), which leaves the stored
        // palettes alone, so fade back in the same way: FadeScreen would put the storm's colour map on top of
        // colours that already had it (or had a lightning flash baked in), as it did up to test 99
        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(0, 0));
        FadeScreenHardware(FADE_FROM_BLACK, 0);
        PlaySE(SE_M_SURF);
        sVoy.state++;
        break;
    }
    case 1:
        sVoy.timer++;
        VoyagePlace();
        if (sVoy.timer == VOY_RAIN_EASES)
            SetNextWeather(WEATHER_RAIN);
        if (sVoy.timer == VOY_RAIN_STOPS)
            SetNextWeather(WEATHER_NONE);
        if (sVoy.timer == VOY_FRAMES / 2)
            PlaySE(SE_M_SURF);
        if (sVoy.timer >= VOY_CLEAR_FROM && sVoy.timer <= VOY_CLEAR_TO && sVoy.timer % 4 == 0)
            VoyagePalettes(sVoy.timer - VOY_CLEAR_FROM, VOY_CLEAR_TO - VOY_CLEAR_FROM);
        if (sVoy.timer >= VOY_FRAMES)
        {
            FadeScreen(FADE_TO_BLACK, 0);
            sVoy.state++;
        }
        break;
    case 2:
        sVoy.timer++;
        VoyagePlace();
        if (gPaletteFade.active)
            break;
        for (i = 0; i < 3; i++)
            if (sVoy.riders[i] != MAX_SPRITES)
                DestroySprite(&gSprites[sVoy.riders[i]]);
        for (i = 0; i < 2; i++)
            if (sVoy.land[i] != MAX_SPRITES)
                DestroySprite(&gSprites[sVoy.land[i]]);
        for (i = 0; i < NUM_VOY_CLOUDS; i++)
            if (sVoy.clouds[i] != MAX_SPRITES)
                DestroySprite(&gSprites[sVoy.clouds[i]]);
        for (i = 0; i < NUM_VOY_CRESTS; i++)
            if (sVoy.crests[i] != MAX_SPRITES)
                DestroySprite(&gSprites[sVoy.crests[i]]);
        FreeSpriteTilesByTag(VOY_LAND_TAG);
        FreeSpritePaletteByTag(VOY_LAND_TAG);
        FreeSpriteTilesByTag(VOY_CLOUD_TAG);
        FreeSpritePaletteByTag(VOY_CLOUD_TAG);
        FreeWhaleSprites(AOL_SEA_WAILORD_OURS);
        {
            u16 *map = GetBgTilemapBuffer(0);
            if (map != NULL)
            {
                for (i = 0; i < 20 * 32; i++)
                    map[i] = 0;
                CopyBgTilemapBufferToVram(0);
            }
        }
        ChangeBgX(0, 0, BG_COORD_SET);
        for (i = 0; i < 16; i++)
            gPlttBufferUnfaded[BG_PLTT_ID(VOY_PAL_BG) + i] = sVoy.savedPal[i];
        sSea.voyage = FALSE;
        sSea.active = FALSE;        // the scene is over: the warp to EVER GRANDE comes next
        ScriptContext_Enable();
        DestroyTask(taskId);
        break;
    }
}

void AoL_SeaVoyage(void)
{
    memset(&sVoy, 0, sizeof(sVoy));
    sVoy.landPal = sVoy.cloudPal = 0xFF;
    CreateTask(Task_Voyage, 80);
}
