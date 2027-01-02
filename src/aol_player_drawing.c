// Age of Legends: the players' drawings at their full size, as sprites. The 64-pixel Trainer picture the Hall of Fame used is the
// drawing shrunk to fit, which spoils the face. 64x80, in two sprites with a palette each (tools/aol_card/build.py).
#include "global.h"
#include "aol_player_drawing.h"
#include "palette.h"
#include "sprite.h"

static const u8 sBoyTop_Gfx[] = INCGFX_U8("graphics/trainer_card/aol/hof_boy_top.png", ".4bpp");
static const u8 sBoyBottom_Gfx[] = INCGFX_U8("graphics/trainer_card/aol/hof_boy_bot.png", ".4bpp");
static const u8 sGirlTop_Gfx[] = INCGFX_U8("graphics/trainer_card/aol/hof_girl_top.png", ".4bpp");
static const u8 sGirlBottom_Gfx[] = INCGFX_U8("graphics/trainer_card/aol/hof_girl_bot.png", ".4bpp");
static const u16 sBoyTop_Pal[] = INCGFX_U16("graphics/trainer_card/aol/hof_boy_top.png", ".gbapal");
static const u16 sBoyBottom_Pal[] = INCGFX_U16("graphics/trainer_card/aol/hof_boy_bot.png", ".gbapal");
static const u16 sGirlTop_Pal[] = INCGFX_U16("graphics/trainer_card/aol/hof_girl_top.png", ".gbapal");
static const u16 sGirlBottom_Pal[] = INCGFX_U16("graphics/trainer_card/aol/hof_girl_bot.png", ".gbapal");

static const struct SpriteFrameImage sImages[GENDER_COUNT][2] =
{
    [MALE]   = {{sBoyTop_Gfx, sizeof(sBoyTop_Gfx)}, {sBoyBottom_Gfx, sizeof(sBoyBottom_Gfx)}},
    [FEMALE] = {{sGirlTop_Gfx, sizeof(sGirlTop_Gfx)}, {sGirlBottom_Gfx, sizeof(sGirlBottom_Gfx)}},
};
static const u16 *const sPalettes[GENDER_COUNT][2] = {[MALE] = {sBoyTop_Pal, sBoyBottom_Pal}, [FEMALE] = {sGirlTop_Pal, sGirlBottom_Pal}};

static const struct OamData sOam_64x64 = {.shape = SPRITE_SHAPE(64x64), .size = SPRITE_SIZE(64x64)};
static const struct OamData sOam_64x32 = {.shape = SPRITE_SHAPE(64x32), .size = SPRITE_SIZE(64x32)};
static const union AnimCmd sAnim_Still[] = {ANIMCMD_FRAME(0, 1), ANIMCMD_END};
static const union AnimCmd *const sAnims[] = {sAnim_Still};

#define sTopId   data[0]
#define sLowerId data[1]

static void SpriteCB_Lower(struct Sprite *sprite)
{
    sprite->x = gSprites[sprite->sTopId].x;
}

// Feet on row y, the middle at x. Uses OBJ palettes paletteSlot and lowerPaletteSlot. Move the sprite this returns; the legs follow.
u32 AoL_CreatePlayerDrawing(u32 gender, s32 x, s32 y, u32 paletteSlot, u32 lowerPaletteSlot)
{
    u32 i, ids[2] = {MAX_SPRITES, MAX_SPRITES};
    u32 slots[2] = {paletteSlot, lowerPaletteSlot};

    for (i = 0; i < 2; i++)
    {
        struct SpriteTemplate template =
        {
            .tileTag = TAG_NONE,
            .paletteTag = TAG_NONE,
            .oam = (i == 0) ? &sOam_64x64 : &sOam_64x32,
            .anims = sAnims,
            .images = &sImages[gender][i],
            .affineAnims = gDummySpriteAffineAnimTable,
            .callback = (i == 0) ? SpriteCallbackDummy : SpriteCB_Lower,
        };

        LoadPalette(sPalettes[gender][i], OBJ_PLTT_ID(slots[i]), PLTT_SIZE_4BPP);
        ids[i] = CreateSprite(&template, x, y - 80 + (i == 0 ? 32 : 64 + 16), 0);
        if (ids[i] != MAX_SPRITES)
            gSprites[ids[i]].oam.paletteNum = slots[i];
    }
    if (ids[0] != MAX_SPRITES)
        gSprites[ids[0]].sLowerId = ids[1];
    if (ids[1] != MAX_SPRITES)
        gSprites[ids[1]].sTopId = ids[0];
    return ids[0];
}

void AoL_DestroyPlayerDrawing(u32 spriteId)
{
    if (spriteId >= MAX_SPRITES)
        return;
    if (gSprites[spriteId].sLowerId < MAX_SPRITES)
        DestroySprite(&gSprites[gSprites[spriteId].sLowerId]);
    DestroySprite(&gSprites[spriteId]);
}
