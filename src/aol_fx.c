// Age of Legends: overworld move effects for the final war at Spear Pillar and the Goldenrod cutaway.
//
// Shadow Ball, Psychic, lightning, beams of light, shockwaves, flames, water, Dragon Pulse, Spacial
// Rend, portals, Master Balls, coloured screen tints and shakes, all drawn with plain sprites over the
// map while the event script runs. Art: graphics/aol_fx (tools/four_regions/war_fx.py).
//
// Budget. The war fills nearly all 16 object events and most of the 16 sprite palettes, so every
// effect shares ONE palette (graphics/aol_fx/fx.pal, blend-immune so lights stay bright at night),
// and each picture sheet is loaded only while something on screen uses it. A particle pool of
// FX_MAX_PARTICLES sprites is updated by one controller task; each effect is a task that spawns
// particles on a timeline. If the game is out of sprites, tiles or the palette slot, an effect quietly
// draws less (never crashes, never stalls the script).
//
// Coordinates are map pixels without MAP_OFFSET: tile x * 16 + 8 is the middle of tile x. The script
// macros in age_of_legends_war.inc take tiles plus a pixel nudge and do that sum.
//
// Script use: the specials start an effect and return straight away, so several can run at once.
// AoL_FxWait + waitstate waits for everything that isn't a loop. AoL_FxStop ends the loops.
#include "global.h"
#include "field_weather.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "gpu_regs.h"
#include "palette.h"
#include "random.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "trig.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// ------------------------------------------------------------------ art
enum {
    SH_ORB, SH_WISP, SH_RING_PINK, SH_RING_BLUE, SH_RING_GOLD, SH_RING_DARK, SH_RING_RED, SH_BOLT,
    SH_FIRE, SH_WATER, SH_DRAGON, SH_BUBBLE, SH_IMPACT, SH_IMPACT_DARK, SH_EXPLOSION, SH_SMOKE,
    SH_SPARKLE_GOLD, SH_SPARKLE_PINK, SH_SPARKLE_BLUE, SH_BEAM_GOLD, SH_BEAM_BLUE, SH_DIAMOND,
    SH_SLASH, SH_PORTAL, SH_BALL, SH_PSYWAVE, SH_SHOCK_BLUE, SH_SHOCK_GOLD, SH_SHOCK_PINK,
    SH_SHOCK_DARK, SH_SPARK, SH_FISSURE, SH_ERUPTION, SH_ROCK, SH_DIZZY, SH_RELIC, SH_CHAIN,
    SH_COUNT
};

static const u32 sGfx_Orb[] = INCGFX_U32("graphics/aol_fx/orb_shadow.png", ".4bpp");
static const u32 sGfx_Wisp[] = INCGFX_U32("graphics/aol_fx/wisp.png", ".4bpp");
static const u32 sGfx_RingPink[] = INCGFX_U32("graphics/aol_fx/ring_pink.png", ".4bpp");
static const u32 sGfx_RingBlue[] = INCGFX_U32("graphics/aol_fx/ring_blue.png", ".4bpp");
static const u32 sGfx_RingGold[] = INCGFX_U32("graphics/aol_fx/ring_gold.png", ".4bpp");
static const u32 sGfx_RingDark[] = INCGFX_U32("graphics/aol_fx/ring_dark.png", ".4bpp");
static const u32 sGfx_RingRed[] = INCGFX_U32("graphics/aol_fx/ring_red.png", ".4bpp");
static const u32 sGfx_Bolt[] = INCGFX_U32("graphics/aol_fx/bolt.png", ".4bpp");
static const u32 sGfx_Fire[] = INCGFX_U32("graphics/aol_fx/fire.png", ".4bpp");
static const u32 sGfx_Water[] = INCGFX_U32("graphics/aol_fx/water.png", ".4bpp");
static const u32 sGfx_Dragon[] = INCGFX_U32("graphics/aol_fx/dragon.png", ".4bpp");
static const u32 sGfx_Bubble[] = INCGFX_U32("graphics/aol_fx/bubble.png", ".4bpp");
static const u32 sGfx_Impact[] = INCGFX_U32("graphics/aol_fx/impact.png", ".4bpp");
static const u32 sGfx_ImpactDark[] = INCGFX_U32("graphics/aol_fx/impact_dark.png", ".4bpp");
static const u32 sGfx_Explosion[] = INCGFX_U32("graphics/aol_fx/explosion.png", ".4bpp");
static const u32 sGfx_Smoke[] = INCGFX_U32("graphics/aol_fx/smoke.png", ".4bpp");
static const u32 sGfx_SparkleGold[] = INCGFX_U32("graphics/aol_fx/sparkle_gold.png", ".4bpp");
static const u32 sGfx_SparklePink[] = INCGFX_U32("graphics/aol_fx/sparkle_pink.png", ".4bpp");
static const u32 sGfx_SparkleBlue[] = INCGFX_U32("graphics/aol_fx/sparkle_blue.png", ".4bpp");
static const u32 sGfx_BeamGold[] = INCGFX_U32("graphics/aol_fx/beam_gold.png", ".4bpp");
static const u32 sGfx_BeamBlue[] = INCGFX_U32("graphics/aol_fx/beam_blue.png", ".4bpp");
static const u32 sGfx_Diamond[] = INCGFX_U32("graphics/aol_fx/diamond.png", ".4bpp");
static const u32 sGfx_Slash[] = INCGFX_U32("graphics/aol_fx/slash.png", ".4bpp");
static const u32 sGfx_Portal[] = INCGFX_U32("graphics/aol_fx/portal.png", ".4bpp");
static const u32 sGfx_Ball[] = INCGFX_U32("graphics/aol_fx/ball.png", ".4bpp");
static const u32 sGfx_Psywave[] = INCGFX_U32("graphics/aol_fx/psywave.png", ".4bpp");
static const u32 sGfx_ShockBlue[] = INCGFX_U32("graphics/aol_fx/shock_blue.png", ".4bpp");
static const u32 sGfx_ShockGold[] = INCGFX_U32("graphics/aol_fx/shock_gold.png", ".4bpp");
static const u32 sGfx_ShockPink[] = INCGFX_U32("graphics/aol_fx/shock_pink.png", ".4bpp");
static const u32 sGfx_ShockDark[] = INCGFX_U32("graphics/aol_fx/shock_dark.png", ".4bpp");
static const u32 sGfx_Spark[] = INCGFX_U32("graphics/aol_fx/spark.png", ".4bpp");
static const u32 sGfx_Fissure[] = INCGFX_U32("graphics/aol_fx/fissure.png", ".4bpp");
static const u32 sGfx_Eruption[] = INCGFX_U32("graphics/aol_fx/eruption.png", ".4bpp");
static const u32 sGfx_Rock[] = INCGFX_U32("graphics/aol_fx/rock.png", ".4bpp");
static const u32 sGfx_Dizzy[] = INCGFX_U32("graphics/aol_fx/dizzy.png", ".4bpp");
// test 113: the ADAMANT CRYSTAL, LUSTROUS GLOBE and GRISEOUS ORB (their item icons in fx.pal colours)
static const u32 sGfx_Relic[] = INCGFX_U32("graphics/aol_fx/relics.png", ".4bpp");
static const u32 sGfx_Chain[] = INCGFX_U32("graphics/aol_fx/red_chain.png", ".4bpp", "-mwidth 8 -mheight 8");
static const u16 sFxPal[] = INCGFX_U16("graphics/aol_fx/fx.pal", ".gbapal");

struct FxSheet
{
    const u32 *gfx;
    u8 dim;    // 16, 32 or 64: square frames
    u8 frames; // stacked top to bottom
};

static const struct FxSheet sSheets[SH_COUNT] = {
    [SH_ORB]          = {sGfx_Orb, 32, 4},
    [SH_WISP]         = {sGfx_Wisp, 16, 4},
    [SH_RING_PINK]    = {sGfx_RingPink, 32, 3},
    [SH_RING_BLUE]    = {sGfx_RingBlue, 32, 3},
    [SH_RING_GOLD]    = {sGfx_RingGold, 32, 3},
    [SH_RING_DARK]    = {sGfx_RingDark, 32, 3},
    [SH_RING_RED]     = {sGfx_RingRed, 32, 3},
    [SH_BOLT]         = {sGfx_Bolt, 32, 4},
    [SH_FIRE]         = {sGfx_Fire, 16, 4},
    [SH_WATER]        = {sGfx_Water, 16, 4},
    [SH_DRAGON]       = {sGfx_Dragon, 16, 2},
    [SH_BUBBLE]       = {sGfx_Bubble, 16, 2},
    [SH_IMPACT]       = {sGfx_Impact, 32, 3},
    [SH_IMPACT_DARK]  = {sGfx_ImpactDark, 32, 3},
    [SH_EXPLOSION]    = {sGfx_Explosion, 32, 4},
    [SH_SMOKE]        = {sGfx_Smoke, 16, 4},
    [SH_SPARKLE_GOLD] = {sGfx_SparkleGold, 16, 3},
    [SH_SPARKLE_PINK] = {sGfx_SparklePink, 16, 3},
    [SH_SPARKLE_BLUE] = {sGfx_SparkleBlue, 16, 3},
    [SH_BEAM_GOLD]    = {sGfx_BeamGold, 32, 2},
    [SH_BEAM_BLUE]    = {sGfx_BeamBlue, 32, 2},
    [SH_DIAMOND]      = {sGfx_Diamond, 16, 2},
    [SH_SLASH]        = {sGfx_Slash, 32, 2},
    [SH_PORTAL]       = {sGfx_Portal, 32, 6},   // test 165: frames 0-1 Palkia pink, 2-3 Dialga blue, 4-5 Giratina dark
    [SH_BALL]         = {sGfx_Ball, 16, 6},
    [SH_PSYWAVE]      = {sGfx_Psywave, 16, 2},
    [SH_SHOCK_BLUE]   = {sGfx_ShockBlue, 64, 1},
    [SH_SHOCK_GOLD]   = {sGfx_ShockGold, 64, 1},
    [SH_SHOCK_PINK]   = {sGfx_ShockPink, 64, 1},
    [SH_SHOCK_DARK]   = {sGfx_ShockDark, 64, 1},
    [SH_SPARK]        = {sGfx_Spark, 16, 2},
    [SH_FISSURE]      = {sGfx_Fissure, 32, 2},
    [SH_ERUPTION]     = {sGfx_Eruption, 32, 3},
    [SH_ROCK]         = {sGfx_Rock, 16, 2},
    [SH_DIZZY]        = {sGfx_Dizzy, 16, 3},
    [SH_RELIC]        = {sGfx_Relic, 32, 3},
    [SH_CHAIN]        = {sGfx_Chain, 64, 1},
};

// colour choices the script passes (VAR values)
enum { FXC_PINK, FXC_BLUE, FXC_GOLD, FXC_DARK, FXC_RED, FXC_WHITE, FXC_BLACK };

static const u8 sRingSheet[] = {SH_RING_PINK, SH_RING_BLUE, SH_RING_GOLD, SH_RING_DARK, SH_RING_RED, SH_RING_GOLD, SH_RING_DARK};
static const u8 sShockSheet[] = {SH_SHOCK_PINK, SH_SHOCK_BLUE, SH_SHOCK_GOLD, SH_SHOCK_DARK, SH_SHOCK_GOLD, SH_SHOCK_GOLD, SH_SHOCK_DARK};
static const u8 sSparkleSheet[] = {SH_SPARKLE_PINK, SH_SPARKLE_BLUE, SH_SPARKLE_GOLD, SH_WISP, SH_SPARK, SH_SPARKLE_GOLD, SH_WISP};
static const u16 sTintColor[] = {
    [FXC_PINK]  = RGB(28, 6, 22),
    [FXC_BLUE]  = RGB(4, 12, 30),
    [FXC_GOLD]  = RGB(31, 27, 8),
    [FXC_DARK]  = RGB(8, 2, 13),
    [FXC_RED]   = RGB(28, 4, 3),
    [FXC_WHITE] = RGB(31, 31, 31),
    [FXC_BLACK] = RGB(0, 0, 0),
};

#define FX_PAL_TAG          (0x4A10 | BLEND_IMMUNE_FLAG)
#define FX_TILE_TAG(sheet)  (0x4A20 + (sheet))
#define FX_MAGIC            0x4AF0
#define FX_MAX_PARTICLES    40
#define FX_SPRITE_RESERVE   10 // sprites always left free for the game (CreateSprite stops the game when it runs out)
#define FX_FREE             0xFF
#define Q8(n)               ((n) * 256)

// ------------------------------------------------------------------ particles
#define PF_AFFINE  (1 << 0) // can scale/rotate (drawn in a box twice its size)
#define PF_BEHIND  (1 << 1) // behind the map's object events instead of over them
#define PF_HFLIP   (1 << 2)
#define PF_VFLIP   (1 << 3)
#define PF_BLINK   (1 << 4) // blinks out over its last 8 frames
#define PF_LOOP    (1 << 5) // belongs to a looping effect; AoL_FxWait doesn't wait for it
#define PF_FLICKER (1 << 6) // hidden one frame in four (lightning)
#define PF_AMBIENT (1 << 7) // test 107: belongs to the war going on all round you (AoLFx_WarAmbientFrame)

enum { FM_LOOP, FM_ONCE, FM_RANDOM, FM_PINGPONG };

struct FxParticle
{
    s32 x, y;        // map pixels, Q8
    s16 vx, vy;      // Q8 per frame
    s16 ax, ay;      // Q8 per frame per frame
    u16 delay;       // frames before it appears
    u16 life;        // frames it lives once it appears (0 = until killed)
    u16 age;
    u16 scale;       // Q8 (256 = full size)
    s16 dscale;
    u16 xscale;      // Q8, multiplies scale across (beams opening)
    s16 dxscale;
    u16 rot;
    s16 drot;
    u16 minScale;    // dscale stops here (shrinking) ...
    u16 maxScale;    // ... or here (growing)
    u8 spriteId;
    u8 sheet;
    u8 flags;
    u8 fmode;
    u8 frame0;
    u8 nframes;
    u8 fdelay;
    u8 drag;         // 0 none; else velocity *= (256 - drag) / 256 each frame
};

static EWRAM_DATA struct FxParticle sP[FX_MAX_PARTICLES] = {0};
static EWRAM_DATA u8 sSheetRefs[SH_COUNT] = {0};
static EWRAM_DATA u16 sPalRefs = 0;
static EWRAM_DATA u8 sBusyEffects = 0;  // effects AoL_FxWait waits for
static EWRAM_DATA u8 sLoopEffects = 0;  // effects that run until AoL_FxStop
static EWRAM_DATA bool8 sStopLoops = FALSE;
static EWRAM_DATA u8 sBallParticle = 0; // the thrown Master Ball, between AoL_FxBallThrow and AoL_FxBallCatch
static EWRAM_DATA bool8 sTintActive = FALSE;
static EWRAM_DATA u8 sTintTask = 0;
static EWRAM_DATA bool8 sHBlankFreeWasSet = FALSE;
static EWRAM_DATA u8 sExtraFlags = 0;     // test 107: OR'd into every particle spawned while the war's ambient runs
static EWRAM_DATA u8 sRelic[4] = {0};   // + the RED CHAIN (10 Dec)
static EWRAM_DATA u16 sWaitInController = 0; // test 113: an AoL_FxWait the controller finishes (no task slot was free); counts frames from 1     // test 113: the relic particles (crystal, globe, orb), FX_FREE when not out

static const struct OamData sOam16 = {.shape = SPRITE_SHAPE(16x16), .size = SPRITE_SIZE(16x16), .priority = 1};
static const struct OamData sOam32 = {.shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .priority = 1};
static const struct OamData sOam64 = {.shape = SPRITE_SHAPE(64x64), .size = SPRITE_SIZE(64x64), .priority = 1};

static void Task_FxController(u8 taskId);
static u32 CountBusyParticles(void);
static void AmbResetAll(void);

static u16 SheetBytes(u8 sheet)
{
    return sSheets[sheet].dim * sSheets[sheet].dim / 2 * sSheets[sheet].frames;
}

static u16 TilesPerFrame(u8 sheet)
{
    return (sSheets[sheet].dim / 8) * (sSheets[sheet].dim / 8);
}

static bool8 AcquireSheet(u8 sheet)
{
    if (IndexOfSpritePaletteTag(FX_PAL_TAG) == 0xFF)
    {
        if (LoadSpritePaletteWithTag(sFxPal, FX_PAL_TAG) == 0xFF)
            return FALSE;
    }
    if (GetSpriteTileStartByTag(FX_TILE_TAG(sheet)) == 0xFFFF)
    {
        struct SpriteSheet spriteSheet;

        if (!CanAllocSpriteTiles(SheetBytes(sheet) / TILE_SIZE_4BPP))
        {
            if (sPalRefs == 0)
                FreeSpritePaletteByTag(FX_PAL_TAG);
            return FALSE;
        }
        spriteSheet.data = sSheets[sheet].gfx;
        spriteSheet.size = SheetBytes(sheet);
        spriteSheet.tag = FX_TILE_TAG(sheet);
        LoadSpriteSheet(&spriteSheet);
    }
    sSheetRefs[sheet]++;
    sPalRefs++;
    return TRUE;
}

static void ReleaseSheet(u8 sheet)
{
    if (sSheetRefs[sheet] && --sSheetRefs[sheet] == 0)
        FreeSpriteTilesByTag(FX_TILE_TAG(sheet));
    if (sPalRefs && --sPalRefs == 0)
        FreeSpritePaletteByTag(FX_PAL_TAG);
}

static void ResetFxState(void)
{
    u32 i;

    for (i = 0; i < FX_MAX_PARTICLES; i++)
        sP[i].spriteId = FX_FREE;
    for (i = 0; i < SH_COUNT; i++)
    {
        if (GetSpriteTileStartByTag(FX_TILE_TAG(i)) != 0xFFFF)
            FreeSpriteTilesByTag(FX_TILE_TAG(i));
        sSheetRefs[i] = 0;
    }
    if (IndexOfSpritePaletteTag(FX_PAL_TAG) != 0xFF)
        FreeSpritePaletteByTag(FX_PAL_TAG);
    sPalRefs = 0;
    sBusyEffects = 0;
    sLoopEffects = 0;
    sStopLoops = FALSE;
    sBallParticle = FX_FREE;
    sRelic[0] = sRelic[1] = sRelic[2] = sRelic[3] = FX_FREE;
    sTintActive = FALSE;
    sTintTask = TASK_NONE;
    sWaitInController = 0;
}

// The controller runs while anything is alive. If it isn't running, nothing is: whatever the
// variables say is left over from before a battle or warp wiped the sprites and tasks.
static void EnsureController(void)
{
    if (!FuncIsActiveTask(Task_FxController))
    {
        ResetFxState();
        CreateTask(Task_FxController, 90);
        // With "H-blank interval free" set (the overworld sets it) the GBA has 954 cycles a scanline
        // for drawing sprites; without it, 1210. Nothing in the field touches OAM during H-blank, so
        // effects run with the bigger budget and the bit goes back when they finish.
        sHBlankFreeWasSet = (GetGpuReg(REG_OFFSET_DISPCNT) & DISPCNT_HBLANK_INTERVAL) != 0;
        if (sHBlankFreeWasSet)
            ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_HBLANK_INTERVAL);
    }
}

static void KillParticle(u32 i)
{
    struct Sprite *sprite;

    if (sP[i].spriteId == FX_FREE)
        return;
    sprite = &gSprites[sP[i].spriteId];
    if (sprite->inUse && sprite->data[7] == FX_MAGIC && sprite->data[6] == (s16)i)
    {
        if (sprite->oam.affineMode & ST_OAM_AFFINE_ON_MASK)
            FreeSpriteOamMatrix(sprite);
        DestroySprite(sprite);
    }
    ReleaseSheet(sP[i].sheet);
    if (sBallParticle == i)
        sBallParticle = FX_FREE;
    if (sRelic[0] == i)
        sRelic[0] = FX_FREE;
    if (sRelic[1] == i)
        sRelic[1] = FX_FREE;
    if (sRelic[2] == i)
        sRelic[2] = FX_FREE;
    if (sRelic[3] == i)
        sRelic[3] = FX_FREE;
    sP[i].spriteId = FX_FREE;
}

static void GetWorldOrigin(s16 *x, s16 *y)
{
    SetSpritePosToMapCoords(MAP_OFFSET, MAP_OFFSET, x, y);
}

// test 171: for full-screen cutscenes (src/aol_deoxys.c's sky battle): the effects' map pixels for a point on the
// screen (with the camera where it is now), and particles drawn over the text layer (where that cutscene's sky is)
static EWRAM_DATA bool8 sFxOnTop = FALSE;

void AoL_FxScreenToWorld(s32 sx, s32 sy, u16 *wx, u16 *wy)
{
    s16 ox, oy;
    GetWorldOrigin(&ox, &oy);
    *wx = sx - ox - gSpriteCoordOffsetX;
    *wy = sy - oy - gSpriteCoordOffsetY;
}

void AoL_FxSetOnTop(bool32 onTop)
{
    sFxOnTop = onTop;
}

static void SetParticleFrame(struct FxParticle *p, struct Sprite *sprite)
{
    u32 frame;
    u32 step = p->fdelay ? p->age / p->fdelay : 0;

    switch (p->fmode)
    {
    default:
    case FM_LOOP:
        frame = step % p->nframes;
        break;
    case FM_ONCE:
        frame = step < p->nframes ? step : p->nframes - 1;
        break;
    case FM_RANDOM:
        if (p->fdelay == 0 || p->age % p->fdelay)
            return;
        frame = Random() % p->nframes;
        break;
    case FM_PINGPONG:
        frame = step % (p->nframes * 2 - 2 > 0 ? p->nframes * 2 - 2 : 1);
        if (frame >= p->nframes)
            frame = p->nframes * 2 - 2 - frame;
        break;
    }
    sprite->oam.tileNum = sprite->sheetTileStart + (p->frame0 + frame) * TilesPerFrame(p->sheet);
}

static void UpdateParticleSprite(u32 i, s16 ox, s16 oy)
{
    struct FxParticle *p = &sP[i];
    struct Sprite *sprite = &gSprites[p->spriteId];

    sprite->x = ox + (p->x >> 8);
    sprite->y = oy + (p->y >> 8);
    SetParticleFrame(p, sprite);
    if (p->flags & PF_AFFINE)
    {
        s32 sx = (p->scale * p->xscale) >> 8;
        s32 sy = p->scale;
        if (sx < 4)
            sx = 4;
        if (sy < 4)
            sy = 4;
        if (p->flags & PF_HFLIP)
            sx = -sx;
        if (p->flags & PF_VFLIP)
            sy = -sy;
        SetOamMatrixRotationScaling(sprite->oam.matrixNum, sx, sy, p->rot);
    }
    sprite->invisible = FALSE;
    // test 103: far off the screen, hide it. Sprite y is only 8 bits on the GBA, so a particle a dozen rows above
    // the camera came round again in the middle of the screen (MEWTWO's charge, seen from the stairs)
    {
        s32 scrX = sprite->x + sprite->x2 + gSpriteCoordOffsetX;
        s32 scrY = sprite->y + sprite->y2 + gSpriteCoordOffsetY;
        if (scrX < -96 || scrX > DISPLAY_WIDTH + 96 || scrY < -80 || scrY > DISPLAY_HEIGHT + 80)
            sprite->invisible = TRUE;
    }
    if ((p->flags & PF_FLICKER) && (p->age & 3) == 3)
        sprite->invisible = TRUE;
    if ((p->flags & PF_BLINK) && p->life && p->life - p->age < 8 && (p->age & 1))
        sprite->invisible = TRUE;
}

// ------------------------------------------------------------------ scanline budget
// The GBA draws sprites line by line, in OAM order, and stops when the line's drawing time runs out
// (954 or 1210 cycles; a plain sprite costs its width, a scaled one 10 + 2 x its box width, and a
// double-size box is twice as wide). Effects sit in front of everything, so they come first in OAM,
// and a thick Flamethrower used to eat the whole line: the people and Pokemon on it vanished
//. So every frame the time the rest of the scene needs is set aside first,
// and an effect particle that would push any of its lines past what is left is skipped that frame.
#define FX_LINE_MARGIN 32   // slack for objects that move between this check and drawing
#define FX_LINE_PAD    4    // lines added above and below other sprites for the same reason

static const u8 sOamDims[3][4][2] = {
    {{8, 8}, {16, 16}, {32, 32}, {64, 64}},
    {{16, 8}, {32, 8}, {32, 16}, {64, 32}},
    {{8, 16}, {8, 32}, {16, 32}, {32, 64}},
};

// screen top line, height and per-line cost of a sprite as it will be drawn; FALSE if it won't be
static bool32 SpriteLineSpan(struct Sprite *sprite, s32 *top, s32 *height, s32 *cost)
{
    s32 w, h, y;
    u32 mode = sprite->oam.affineMode;

    if (!sprite->inUse || sprite->invisible || mode == ST_OAM_AFFINE_ERASE || sprite->oam.shape > 2)
        return FALSE;
    w = sOamDims[sprite->oam.shape][sprite->oam.size][0];
    h = sOamDims[sprite->oam.shape][sprite->oam.size][1];
    if (mode == ST_OAM_AFFINE_DOUBLE)
    {
        w *= 2;
        h *= 2;
    }
    y = sprite->y + sprite->y2 + sprite->centerToCornerVecY;
    if (sprite->coordOffsetEnabled)
        y += gSpriteCoordOffsetY;
    *top = y;
    *height = h;
    *cost = (mode & ST_OAM_AFFINE_ON_MASK) ? 10 + 2 * w : w;
    return y < DISPLAY_HEIGHT && y + h > 0;
}

static void ReserveLines(u16 *lines, s32 top, s32 height, s32 cost)
{
    s32 y;

    for (y = top - FX_LINE_PAD; y < top + height + FX_LINE_PAD; y++)
    {
        if (y >= 0 && y < DISPLAY_HEIGHT)
            lines[y] += cost;
    }
}

static void KeepParticlesInLineBudget(void)
{
    u16 lines[DISPLAY_HEIGHT];
    s32 budget, i, pass;

    budget = ((GetGpuReg(REG_OFFSET_DISPCNT) & DISPCNT_HBLANK_INTERVAL) ? 954 : 1210) - FX_LINE_MARGIN;
    for (i = 0; i < DISPLAY_HEIGHT; i++)
        lines[i] = 0;
    // everything that isn't an effect gets its time first
    for (i = 0; i < MAX_SPRITES; i++)
    {
        struct Sprite *sprite = &gSprites[i];
        s32 top, height, cost;

        if (sprite->data[7] == FX_MAGIC)
            continue;
        // a sprite drawn in pieces (test 101: the war's legendaries, 96x96 in four) costs what its pieces cost
        if (sprite->inUse && !sprite->invisible && sprite->oam.affineMode == ST_OAM_AFFINE_OFF
         && sprite->subspriteTables != NULL && sprite->subspriteMode != SUBSPRITES_OFF
         && sprite->subspriteTables[sprite->subspriteTableNum].subsprites != NULL)
        {
            const struct SubspriteTable *table = &sprite->subspriteTables[sprite->subspriteTableNum];
            s32 centerY = sprite->y + sprite->y2 + (sprite->coordOffsetEnabled ? gSpriteCoordOffsetY : 0);
            u32 j;

            for (j = 0; j < table->subspriteCount; j++)
            {
                const struct Subsprite *piece = &table->subsprites[j];
                ReserveLines(lines, centerY + piece->y, sOamDims[piece->shape][piece->size][1], sOamDims[piece->shape][piece->size][0]);
            }
            continue;
        }
        if (SpriteLineSpan(sprite, &top, &height, &cost))
            ReserveLines(lines, top, height, cost);
    }
    // then the effects, cheap unscaled ones (balls, stars, sparks) before scaled ones
    for (pass = 0; pass < 2; pass++)
    {
        for (i = 0; i < FX_MAX_PARTICLES; i++)
        {
            struct FxParticle *p = &sP[i];
            struct Sprite *sprite;
            s32 top, height, cost, y, from, to;
            bool32 fits = TRUE;

            if (p->spriteId == FX_FREE || ((p->flags & PF_AFFINE) != 0) != (pass == 1))
                continue;
            sprite = &gSprites[p->spriteId];
            if (sprite->data[7] != FX_MAGIC || !SpriteLineSpan(sprite, &top, &height, &cost))
                continue;
            from = top < 0 ? 0 : top;
            to = top + height > DISPLAY_HEIGHT ? DISPLAY_HEIGHT : top + height;
            for (y = from; y < to; y++)
            {
                if (lines[y] + cost > budget)
                {
                    fits = FALSE;
                    break;
                }
            }
            if (!fits)
            {
                sprite->invisible = TRUE;
                continue;
            }
            for (y = from; y < to; y++)
                lines[y] += cost;
        }
    }
}

static void Task_FxController(u8 taskId)
{
    u32 i;
    s16 ox, oy;
    bool32 any = FALSE;

    GetWorldOrigin(&ox, &oy);
    for (i = 0; i < FX_MAX_PARTICLES; i++)
    {
        struct FxParticle *p = &sP[i];
        struct Sprite *sprite;

        if (p->spriteId == FX_FREE)
            continue;
        sprite = &gSprites[p->spriteId];
        if (!sprite->inUse || sprite->data[7] != FX_MAGIC || sprite->data[6] != (s16)i)
        {
            ReleaseSheet(p->sheet);
            p->spriteId = FX_FREE;
            continue;
        }
        any = TRUE;
        if (p->delay)
        {
            p->delay--;
            sprite->invisible = TRUE;
            continue;
        }
        if (p->life && p->age >= p->life)
        {
            KillParticle(i);
            continue;
        }
        UpdateParticleSprite(i, ox, oy);
        p->age++;
        p->vx += p->ax;
        p->vy += p->ay;
        if (p->drag)
        {
            p->vx = (p->vx * (256 - p->drag)) / 256;
            p->vy = (p->vy * (256 - p->drag)) / 256;
        }
        p->x += p->vx;
        p->y += p->vy;
        if (p->dscale)
        {
            s32 s = p->scale + p->dscale;
            if (p->dscale < 0 && s < p->minScale)
                s = p->minScale;
            if (p->dscale > 0 && s > p->maxScale)
                s = p->maxScale;
            p->scale = s;
        }
        if (p->dxscale)
        {
            s32 s = p->xscale + p->dxscale;
            if (s < 0)
                s = 0;
            if (s > 256)
                s = 256;
            p->xscale = s;
        }
        p->rot += p->drot;
    }
    if (any)
        KeepParticlesInLineBudget();
    if (sWaitInController && (++sWaitInController > 900 || (sBusyEffects == 0 && CountBusyParticles() == 0)))
    {
        sWaitInController = 0;
        ScriptContext_Enable();
    }
    if (!any && sBusyEffects == 0 && sLoopEffects == 0)
    {
        if (sWaitInController)
        {
            sWaitInController = 0;
            ScriptContext_Enable();
        }
        // nothing left: make sure the palette and every sheet are given back, and stop
        for (i = 0; i < SH_COUNT; i++)
        {
            if (GetSpriteTileStartByTag(FX_TILE_TAG(i)) != 0xFFFF)
                FreeSpriteTilesByTag(FX_TILE_TAG(i));
            sSheetRefs[i] = 0;
        }
        if (IndexOfSpritePaletteTag(FX_PAL_TAG) != 0xFF)
            FreeSpritePaletteByTag(FX_PAL_TAG);
        sPalRefs = 0;
        if (sHBlankFreeWasSet)
            SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_HBLANK_INTERVAL);
        sHBlankFreeWasSet = FALSE;
        DestroyTask(taskId);
    }
}

static u32 FreeSpriteCount(void)
{
    u32 i, n = 0;

    for (i = 0; i < MAX_SPRITES; i++)
    {
        if (!gSprites[i].inUse)
            n++;
    }
    return n;
}

// x, y: map pixels. Returns NULL when there's no room; callers just skip the particle.
static struct FxParticle *Spawn(u8 sheet, s32 x, s32 y, u8 flags)
{
    u32 i;
    u8 spriteId;
    struct SpriteTemplate tmpl;
    struct Sprite *sprite;
    struct FxParticle *p;
    const struct OamData *oam;

    flags |= sExtraFlags;
    EnsureController();
    for (i = 0; i < FX_MAX_PARTICLES; i++)
    {
        if (sP[i].spriteId == FX_FREE)
            break;
    }
    if (i == FX_MAX_PARTICLES || FreeSpriteCount() <= FX_SPRITE_RESERVE)
        return NULL;
    if (!AcquireSheet(sheet))
        return NULL;
    switch (sSheets[sheet].dim)
    {
    case 16:
        oam = &sOam16;
        break;
    case 32:
        oam = &sOam32;
        break;
    default:
        oam = &sOam64;
        break;
    }
    tmpl.tileTag = FX_TILE_TAG(sheet);
    tmpl.paletteTag = FX_PAL_TAG;
    tmpl.oam = oam;
    tmpl.anims = gDummySpriteAnimTable;
    tmpl.images = NULL;
    tmpl.affineAnims = gDummySpriteAffineAnimTable;
    tmpl.callback = SpriteCallbackDummy;
    spriteId = CreateSpriteUnchecked(&tmpl, 0, 0, (flags & PF_BEHIND) ? 250 : 1);
    if (spriteId == MAX_SPRITES)
    {
        ReleaseSheet(sheet);
        return NULL;
    }
    sprite = &gSprites[spriteId];
    if (flags & PF_AFFINE)
    {
        u8 matrixNum = AllocOamMatrix();
        if (matrixNum == 0xFF)
        {
            // no free matrix: drawing with someone else's would scale their sprite too
            DestroySprite(sprite);
            ReleaseSheet(sheet);
            return NULL;
        }
        sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
        sprite->oam.matrixNum = matrixNum;
        CalcCenterToCornerVec(sprite, sprite->oam.shape, sprite->oam.size, sprite->oam.affineMode);
    }
    sprite->coordOffsetEnabled = TRUE;
    sprite->invisible = TRUE;
    sprite->animPaused = TRUE;
    sprite->affineAnimPaused = TRUE;
    sprite->oam.priority = (flags & PF_BEHIND) ? 2 : 1;
    if (sFxOnTop)
        sprite->oam.priority = 0;
    if (!(flags & PF_AFFINE))
        sprite->oam.matrixNum = ((flags & PF_HFLIP) ? ST_OAM_HFLIP : 0) | ((flags & PF_VFLIP) ? ST_OAM_VFLIP : 0);
    sprite->data[7] = FX_MAGIC;
    sprite->data[6] = i;

    p = &sP[i];
    memset(p, 0, sizeof(*p));
    p->spriteId = spriteId;
    p->sheet = sheet;
    p->flags = flags;
    p->x = Q8(x);
    p->y = Q8(y);
    p->scale = 256;
    p->xscale = 256;
    p->maxScale = 0xFFFF;
    p->minScale = 0;
    p->nframes = 1;
    p->fdelay = 4;
    p->fmode = FM_LOOP;
    if (flags & PF_AFFINE)
        SetOamMatrixRotationScaling(sprite->oam.matrixNum, 256, 256, 0);
    return p;
}

static s32 ParticleX(struct FxParticle *p)
{
    return p->x >> 8;
}

static s32 ParticleY(struct FxParticle *p)
{
    return p->y >> 8;
}

// velocity (Q8) that covers (dx, dy) pixels in `frames` frames
static void AimParticle(struct FxParticle *p, s32 dx, s32 dy, u16 frames)
{
    if (frames == 0)
        frames = 1;
    p->vx = Q8(dx) / frames;
    p->vy = Q8(dy) / frames;
}

static void SetAnim(struct FxParticle *p, u8 frame0, u8 nframes, u8 fdelay, u8 fmode)
{
    p->frame0 = frame0;
    p->nframes = nframes;
    p->fdelay = fdelay;
    p->fmode = fmode;
}

// scale from `from` to `to` (Q8) over `frames` frames
static void ScaleOver(struct FxParticle *p, u16 from, u16 to, u16 frames)
{
    if (frames == 0)
        frames = 1;
    p->scale = from;
    p->dscale = ((s32)to - (s32)from) / frames;
    if (p->dscale == 0)
        p->dscale = (to > from) ? 1 : -1;
    p->minScale = min(from, to);
    p->maxScale = max(from, to);
}

static s32 RandRange(s32 lo, s32 hi)
{
    if (hi <= lo)
        return lo;
    return lo + (s32)(Random() % (u32)(hi - lo + 1));
}

// ------------------------------------------------------------------ effects
#define tTimer  data[0]
#define tLoop   data[15]

static bool32 HasFreeTaskSlot(void)
{
    u32 i;
    for (i = 0; i < NUM_TASKS; i++)
        if (!gTasks[i].isActive)
            return TRUE;
    return FALSE;
}

static u8 NewEffect(TaskFunc func, bool32 loop)
{
    u8 taskId;

    EnsureController();
    // Out of task slots (the GBA has 16), CreateTask hands back task 0 (the weather) instead of failing:
    // the effect would write over the weather task and be counted as busy without ever running, so
    // AoL_FxWait waited out its full timeout (29 Nov, Lugia at Shamouti). Skip the effect instead;
    // callers return on TASK_NONE.
    if (!HasFreeTaskSlot())
        return TASK_NONE;
    taskId = CreateTask(func, 80);
    gTasks[taskId].tLoop = loop;
    if (loop)
        sLoopEffects++;
    else
        sBusyEffects++;
    return taskId;
}

static void EndEffect(u8 taskId)
{
    if (gTasks[taskId].tLoop)
    {
        if (sLoopEffects)
            sLoopEffects--;
    }
    else if (sBusyEffects)
    {
        sBusyEffects--;
    }
    DestroyTask(taskId);
}

static u8 LoopFlag(u8 taskId)
{
    return gTasks[taskId].tLoop ? PF_LOOP : 0;
}

static s16 VarS(u16 v)
{
    return (s16)v;
}

// ---- screen tint: blends the map's palettes toward a colour (sprites keep their colours) ----
#define TINT_PALS 13
static EWRAM_DATA u16 sTintSaved[TINT_PALS * 16] = {0};

#define tColor    data[1]
#define tStrength data[2]
#define tIn       data[3]
#define tHold     data[4]
#define tOut      data[5]
#define tCoeffQ   data[6]

static void ApplyTint(u16 color, u32 coeff)
{
    u32 i;
    s32 r2 = GET_R(color), g2 = GET_G(color), b2 = GET_B(color);

    for (i = 0; i < TINT_PALS * 16; i++)
    {
        u16 c = sTintSaved[i];
        s32 r = GET_R(c), g = GET_G(c), b = GET_B(c);
        r += ((r2 - r) * (s32)coeff) >> 4;
        g += ((g2 - g) * (s32)coeff) >> 4;
        b += ((b2 - b) * (s32)coeff) >> 4;
        gPlttBufferFaded[i] = RGB(r, g, b);
    }
}

static void EndTint(u8 taskId, bool32 restore)
{
    if (restore && sTintActive)
        CpuCopy16(sTintSaved, gPlttBufferFaded, sizeof(sTintSaved));
    sTintActive = FALSE;
    sTintTask = TASK_NONE;
    EndEffect(taskId);
}

static void Task_FxTint(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 coeff;

    // a normal screen fade (fadescreen) owns the palettes now: let it have them
    if (gPaletteFade.active && gPaletteFade.mode != 2 /* HARDWARE_FADE in palette.c */)
    {
        EndTint(taskId, FALSE);
        return;
    }

    if (tTimer == 0 && !sTintActive)
    {
        CpuCopy16(gPlttBufferFaded, sTintSaved, sizeof(sTintSaved));
        sTintActive = TRUE;
    }
    if (tTimer < tIn)
        coeff = tStrength * (tTimer + 1) / tIn;
    else if (tTimer < tIn + tHold)
        coeff = tStrength;
    else if (tTimer < tIn + tHold + tOut)
        coeff = tStrength - tStrength * (tTimer - tIn - tHold + 1) / tOut;
    else
    {
        EndTint(taskId, TRUE);
        return;
    }
    ApplyTint(sTintColor[tColor], coeff);
    tTimer++;
}

static void StartTint(u8 color, u8 strength, u16 in, u16 hold, u16 out)
{
    u8 taskId;

    if (sTintTask != TASK_NONE && FuncIsActiveTask(Task_FxTint) && gTasks[sTintTask].func == Task_FxTint)
    {
        // a tint is already up: take it over from wherever it is, keeping the saved palettes
        s16 *data = gTasks[sTintTask].data;
        tColor = color;
        tStrength = strength;
        tIn = in ? in : 1;
        tHold = hold;
        tOut = out ? out : 1;
        tTimer = 1; // not 0: don't save the tinted palettes as the originals
        return;
    }
    sTintActive = FALSE;
    taskId = NewEffect(Task_FxTint, TRUE);
    if (taskId == TASK_NONE)
        return;
    sTintTask = taskId;
    gTasks[taskId].tColor = color;
    gTasks[taskId].tStrength = strength;
    gTasks[taskId].tIn = in ? in : 1;
    gTasks[taskId].tHold = hold;
    gTasks[taskId].tOut = out ? out : 1;
}

// test 171: the weather's own lightning (the thunderstorm and downpour colour maps) garbled these maps' palettes
// (white and blue on Sky Pillar, red and yellow in the Seafloor Cavern). The weather now asks for this instead: a
// clean white flash over whatever the palettes are, put back exactly afterwards.
void AoL_WeatherLightning(bool32 longBolt)
{
    // not while the screen is fading or the weather is still bringing its colours in (a warp, a battle's end)
    if (gPaletteFade.active || gWeatherPtr->palProcessingState != WEATHER_PAL_STATE_IDLE)
        return;
    if (longBolt)
        StartTint(FXC_WHITE, 11, 1, 8, 24);
    else
        StartTint(FXC_WHITE, 8, 1, 3, 6);
}

#undef tColor
#undef tStrength
#undef tIn
#undef tHold
#undef tOut
#undef tCoeffQ

// ---- camera shake (no sound, doesn't touch the script) ----
#define tAmp    data[1]
#define tCount  data[2]
#define tDelay  data[3]
#define tSign   data[4]

static void Task_FxShake(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (++tTimer % tDelay)
        return;
    tSign = !tSign;
    if (tCount-- <= 0)
    {
        SetCameraPanning(0, 0);
        InstallCameraPanAheadCallback();
        EndEffect(taskId);
        return;
    }
    SetCameraPanning(0, tSign ? tAmp : -tAmp);
}

static void StartShake(u8 amp, u8 count, u8 delay)
{
    u8 taskId;

    if (FuncIsActiveTask(Task_FxShake))
        return;
    taskId = NewEffect(Task_FxShake, FALSE);
    if (taskId == TASK_NONE)
        return;
    gTasks[taskId].tAmp = amp;
    gTasks[taskId].tCount = count;
    gTasks[taskId].tDelay = delay ? delay : 2;
    SetCameraPanningCallback(NULL);
}

#undef tAmp
#undef tCount
#undef tDelay
#undef tSign

// ---- building blocks other effects use ----

// a ring that grows (or shrinks) from the point: color FXC_*, big = the 64px shockwave
static struct FxParticle *Ring(s32 x, s32 y, u8 color, bool32 big, bool32 shrink, u16 frames, u8 flags)
{
    struct FxParticle *p = Spawn(big ? sShockSheet[color] : sRingSheet[color], x, y, flags | PF_AFFINE | PF_BLINK);
    if (p == NULL)
        return NULL;
    p->life = frames;
    if (!big)
        SetAnim(p, (color == FXC_PINK) ? 1 : 0, 1, 4, FM_LOOP);
    if (shrink)
        ScaleOver(p, big ? 512 : 480, 16, frames);
    else
        ScaleOver(p, big ? 48 : 32, 512, frames);
    return p;
}

static void Sparkle(s32 x, s32 y, u8 color, u16 delay, u16 life, s16 vx, s16 vy, u8 flags)
{
    struct FxParticle *p = Spawn(sSparkleSheet[color], x, y, flags);
    if (p == NULL)
        return;
    p->delay = delay;
    p->life = life;
    p->vx = vx;
    p->vy = vy;
    if (sSparkleSheet[color] == SH_WISP)
        SetAnim(p, 0, 4, life / 4 + 1, FM_ONCE);
    else if (sSparkleSheet[color] == SH_SPARK)
        SetAnim(p, 0, 2, 2, FM_RANDOM);
    else
        SetAnim(p, 0, 3, life / 5 + 1, FM_PINGPONG);
}

// count particles fly out from (x, y) in a circle
static void BurstOut(s32 x, s32 y, u8 sheet, u8 count, u16 speedQ8, u16 life, u8 flags)
{
    u32 i;
    u8 phase = Random();

    for (i = 0; i < count; i++)
    {
        struct FxParticle *p = Spawn(sheet, x, y, flags | PF_BLINK);
        u8 a = phase + i * 256 / count;
        if (p == NULL)
            return;
        p->life = life;
        p->vx = Cos(a, speedQ8);
        p->vy = Sin(a, speedQ8);
        p->drag = 12;
        if (sheet == SH_WISP || sheet == SH_SMOKE || sheet == SH_WATER || sheet == SH_FIRE)
            SetAnim(p, 0, sSheets[sheet].frames, life / sSheets[sheet].frames + 1, FM_ONCE);
        else if (sheet == SH_SPARK || sheet == SH_DIAMOND || sheet == SH_BUBBLE)
            SetAnim(p, 0, sSheets[sheet].frames, 3, FM_LOOP);
        else
            SetAnim(p, 0, sSheets[sheet].frames, life / 5 + 1, FM_PINGPONG);
    }
}

// count particles start on a circle of `radius` round (x, y) and fly into it over `frames`
static void ConvergeIn(s32 x, s32 y, u8 sheet, u8 count, u16 radius, u16 frames, u16 delayStep, u8 flags)
{
    u32 i;
    u8 phase = Random();

    for (i = 0; i < count; i++)
    {
        u8 a = phase + i * 256 / count + RandRange(-8, 8);
        s32 sx = x + Cos(a, radius);
        s32 sy = y + Sin(a, radius);
        struct FxParticle *p = Spawn(sheet, sx, sy, flags);
        if (p == NULL)
            return;
        p->delay = i * delayStep;
        p->life = frames;
        AimParticle(p, x - sx, y - sy, frames);
        if (sheet == SH_WISP)
            SetAnim(p, 0, 4, frames / 4 + 1, FM_ONCE);
        else if (sheet == SH_SPARK || sheet == SH_DIAMOND)
            SetAnim(p, 0, sSheets[sheet].frames, 3, FM_LOOP);
        else
            SetAnim(p, 0, sSheets[sheet].frames, 4, FM_PINGPONG);
    }
}

static void Impact(s32 x, s32 y, bool32 dark, u16 scaleTo)
{
    struct FxParticle *p = Spawn(dark ? SH_IMPACT_DARK : SH_IMPACT, x, y, PF_AFFINE);
    if (p == NULL)
        return;
    p->life = 14;
    SetAnim(p, 0, 3, 5, FM_ONCE);
    ScaleOver(p, 192, scaleTo, 14);
}

static void Explosion(s32 x, s32 y, u16 delay, u16 scale)
{
    struct FxParticle *p = Spawn(SH_EXPLOSION, x, y, PF_AFFINE);
    u32 i;

    if (p == NULL)
        return;
    p->delay = delay;
    p->life = 24;
    SetAnim(p, 0, 4, 6, FM_ONCE);
    ScaleOver(p, scale, scale + 64, 24);
    // smoke drifting up afterwards
    for (i = 0; i < 3; i++)
    {
        struct FxParticle *s = Spawn(SH_SMOKE, x + RandRange(-10, 10), y + RandRange(-6, 4), PF_BLINK);
        if (s == NULL)
            return;
        s->delay = delay + 14 + i * 5;
        s->life = 36;
        s->vy = -Q8(1) / 2;
        s->vx = RandRange(-40, 40);
        SetAnim(s, 0, 4, 10, FM_ONCE);
    }
}

// ====================================================================== Shadow Ball
// from (x, y) to (x, y), charge frames, travel frames
#define tFromX   data[1]
#define tFromY   data[2]
#define tToX     data[3]
#define tToY     data[4]
#define tCharge  data[5]
#define tTravel  data[6]
#define tOrb     data[7]
#define tNoTint  data[8]
#define tMiss    data[9]

static void Task_FxShadowBall(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct FxParticle *orb = (tOrb >= 0 && tOrb < FX_MAX_PARTICLES && sP[tOrb].spriteId != FX_FREE) ? &sP[tOrb] : NULL;
    s32 t = tTimer;

    if (t == 0)
    {
        if (!tNoTint)
            StartTint(FXC_DARK, 9, 14, tCharge + tTravel, 16);
        orb = Spawn(SH_ORB, tFromX, tFromY, PF_AFFINE);
        tOrb = orb ? (orb - sP) : -1;
        if (orb)
        {
            SetAnim(orb, 0, 4, 3, FM_LOOP);
            ScaleOver(orb, 40, 320, tCharge);
            orb->drot = 0x300;
        }
        PlaySE(SE_M_MIST);
    }
    if (t < tCharge)
    {
        // dark wisps spiral in and feed it
        if (t % 2 == 0 && t < tCharge - 6)
        {
            u8 a = Random();
            s32 r = 30 + RandRange(0, 8);
            s32 sx = tFromX + Cos(a, r), sy = tFromY + Sin(a, r);
            struct FxParticle *w = Spawn(SH_WISP, sx, sy, 0);
            if (w)
            {
                w->life = 12;
                AimParticle(w, tFromX - sx, tFromY - sy, 12);
                SetAnim(w, 0, 4, 3, FM_ONCE);
            }
        }
        if (t == tCharge / 2)
            PlaySE(SE_M_MIST);
    }
    else if (t == tCharge)
    {
        if (orb)
        {
            orb->dscale = 0;
            orb->scale = 320;
            AimParticle(orb, tToX - tFromX, tToY - tFromY, tTravel);
        }
        PlaySE(SE_M_MIST);
    }
    else if (t < tCharge + tTravel)
    {
        // a trail of shadow behind it
        if (orb)
        {
            struct FxParticle *w = Spawn(SH_WISP, ParticleX(orb) + RandRange(-7, 7), ParticleY(orb) + RandRange(-7, 7), 0);
            if (w)
            {
                w->life = 12;
                w->vy = -48;
                SetAnim(w, 0, 4, 3, FM_ONCE);
            }
        }
        if ((t - tCharge) % 5 == 0)
            PlaySE(SE_M_MIST);
    }
    else if (t == tCharge + tTravel)
    {
        if (orb)
        {
            if (tMiss)
            {
                // it carries on past and bursts against the ground behind
                orb->life = orb->age + 10;
                orb->flags |= PF_BLINK;
            }
            else
            {
                KillParticle(tOrb);
            }
        }
        tOrb = -1;
        if (!tMiss)
        {
            PlaySE(SE_M_SAND_ATTACK);
            Impact(tToX, tToY, TRUE, 448);
            Ring(tToX, tToY, FXC_DARK, FALSE, FALSE, 16, 0);
            BurstOut(tToX, tToY, SH_WISP, 8, 400, 16, 0);
            StartShake(2, 6, 2);
        }
    }
    else if (t == tCharge + tTravel + 10 && tMiss)
    {
        s32 mx = tToX + (tToX - tFromX) / 3, my = tToY + (tToY - tFromY) / 3;
        PlaySE(SE_M_SAND_ATTACK);
        Impact(mx, my, TRUE, 384);
        BurstOut(mx, my, SH_WISP, 6, 320, 14, 0);
    }
    else if (t > tCharge + tTravel + 24)
    {
        EndEffect(taskId);
        return;
    }
    tTimer++;
}

// special AoL_FxShadowBall: 8004/8005 from, 8006/8007 to, 8008 charge frames (0 = 36),
// 8009 travel frames (0 = 22), 800A 1 = no screen tint, 800B 1 = it misses (flies past and bursts behind)
void AoL_FxShadowBall(void)
{
    u8 taskId = NewEffect(Task_FxShadowBall, FALSE);
    s16 *data = gTasks[taskId].data;
    if (taskId == TASK_NONE)
        return;

    tFromX = VarS(gSpecialVar_0x8004);
    tFromY = VarS(gSpecialVar_0x8005);
    tToX = VarS(gSpecialVar_0x8006);
    tToY = VarS(gSpecialVar_0x8007);
    tCharge = gSpecialVar_0x8008 ? gSpecialVar_0x8008 : 36;
    tTravel = gSpecialVar_0x8009 ? gSpecialVar_0x8009 : 22;
    tNoTint = gSpecialVar_0x800A;
    tMiss = gSpecialVar_0x800B;
    tOrb = -1;
}

#undef tFromX
#undef tFromY
#undef tToX
#undef tToY
#undef tCharge
#undef tTravel
#undef tOrb
#undef tNoTint
#undef tMiss

// ====================================================================== Psychic
// charge: pink rings close in on the user and pink sparkles gather (loops until AoL_FxStop if asked)
#define tX       data[1]
#define tY       data[2]
#define tFrames  data[3]
#define tColor   data[4]

static void Task_FxCharge(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u8 flags = LoopFlag(taskId);

    if ((tLoop && sStopLoops) || (!tLoop && tTimer >= tFrames))
    {
        EndEffect(taskId);
        return;
    }
    if (tTimer % 12 == 0)
        Ring(tX, tY, tColor, FALSE, TRUE, 20, flags);
    if (tTimer % 4 == 0)
    {
        u8 a = Random();
        s32 r = RandRange(10, 26);
        Sparkle(tX + Cos(a, r), tY + Sin(a, r), tColor, 0, 12, -Cos(a, r * 256 / 14), -Sin(a, r * 256 / 14), flags);
    }
    if (tTimer % 48 == 0 && tColor == FXC_PINK)
        PlaySE(SE_M_SUPERSONIC);
    if (tTimer % 48 == 0 && tColor == FXC_GOLD)
        PlaySE(SE_M_CHARGE);
    tTimer++;
}

// special AoL_FxCharge: 8004/8005 at, 8006 frames (0 = until AoL_FxStop), 8007 colour (FXC_*)
void AoL_FxCharge(void)
{
    u8 taskId = NewEffect(Task_FxCharge, gSpecialVar_0x8006 == 0);
    s16 *data = gTasks[taskId].data;
    if (taskId == TASK_NONE)
        return;

    sStopLoops = FALSE;
    tX = VarS(gSpecialVar_0x8004);
    tY = VarS(gSpecialVar_0x8005);
    tFrames = gSpecialVar_0x8006;
    tColor = gSpecialVar_0x8007;
}

#undef tX
#undef tY
#undef tFrames
#undef tColor

// the Psychic blast itself: waves of force roll from the user to the target, which is wrapped in
// pink rings and sparkles
#define tFromX   data[1]
#define tFromY   data[2]
#define tToX     data[3]
#define tToY     data[4]
#define tDelay   data[5]
#define tSheet   data[6]
#define tColor   data[7]

static void Task_FxWave(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 t = tTimer - tDelay;
    const s32 travel = 18;

    if (t < 0)
    {
        tTimer++;
        return;
    }
    if (t < 6 * 4 && t % 4 == 0)
    {
        struct FxParticle *p = Spawn(tSheet, tFromX, tFromY, PF_AFFINE);
        if (p)
        {
            p->life = travel;
            AimParticle(p, tToX - tFromX, tToY - tFromY, travel);
            ScaleOver(p, 128, (tSheet == SH_RING_RED) ? 160 : 320, travel);
            SetAnim(p, (tSheet == SH_RING_RED) ? 2 : 0, (tSheet == SH_RING_RED) ? 1 : 2, 3, FM_LOOP);
            if (tSheet == SH_SPARKLE_GOLD)
                SetAnim(p, 0, 3, 3, FM_PINGPONG);
        }
    }
    if (t == travel)
    {
        Ring(tToX, tToY, tColor, FALSE, FALSE, 18, 0);
        if (tSheet == SH_PSYWAVE)
            BurstOut(tToX, tToY, SH_SPARKLE_PINK, 6, 360, 14, 0);
        else if (tSheet == SH_SPARKLE_GOLD)
            BurstOut(tToX, tToY, SH_SPARK, 5, 360, 12, 0);
    }
    if (t == travel + 10 && tSheet == SH_PSYWAVE)
        Ring(tToX, tToY, tColor, FALSE, FALSE, 18, 0);
    if (t > travel + 24)
    {
        EndEffect(taskId);
        return;
    }
    tTimer++;
}

// special AoL_FxPsychic: 8004/8005 from, 8006/8007 to, 8008 delay frames, 8009 kind
// (0 Psychic, 1 the pylons' red signal, 2 golden light down the signal)
void AoL_FxPsychic(void)
{
    static const u8 sheets[] = {SH_PSYWAVE, SH_RING_RED, SH_SPARKLE_GOLD};
    static const u8 colors[] = {FXC_PINK, FXC_RED, FXC_GOLD};
    u8 taskId = NewEffect(Task_FxWave, FALSE);
    s16 *data = gTasks[taskId].data;
    if (taskId == TASK_NONE)
        return;
    u8 kind = gSpecialVar_0x8009 < ARRAY_COUNT(sheets) ? gSpecialVar_0x8009 : 0;

    tFromX = VarS(gSpecialVar_0x8004);
    tFromY = VarS(gSpecialVar_0x8005);
    tToX = VarS(gSpecialVar_0x8006);
    tToY = VarS(gSpecialVar_0x8007);
    tDelay = gSpecialVar_0x8008;
    tSheet = sheets[kind];
    tColor = colors[kind];
    if (kind == 0 && tDelay == 0)
        PlaySE(SE_M_SUPERSONIC);
}

#undef tFromX
#undef tFromY
#undef tToX
#undef tToY
#undef tDelay
#undef tSheet
#undef tColor

// ====================================================================== lightning
#define tX       data[1]
#define tY       data[2]
#define tUp      data[3]
#define tLength  data[4]
#define tSegs    data[5]

static void Task_FxBolt(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 i, t = tTimer;
    s32 segs = tSegs;

    if (t == 0)
    {
        // down: segment 0 at the top and the last one ends in the strike (its flash is at y 27 of
        // its 32, so the whole bolt sits 27 + 32 * (segs - 1) above the point); up: segment 0
        // leaves the point and they climb
        s32 top = tY - 27 - 32 * (segs - 1);
        for (i = 0; i < segs; i++)
        {
            s32 sy;
            bool32 end = (!tUp && i == segs - 1);
            struct FxParticle *p;
            if (tUp)
                sy = tY - 16 - 32 * i;
            else
                sy = top + 16 + 32 * i;
            p = Spawn(SH_BOLT, tX, sy, PF_FLICKER | ((Random() & 1) ? PF_HFLIP : 0));
            if (p == NULL)
                continue;
            p->delay = i;
            p->life = 26;
            if (end)
                SetAnim(p, 3, 1, 4, FM_LOOP);
            else
                SetAnim(p, 0, 3, 3, FM_RANDOM);
        }
        PlaySE(SE_M_THUNDERBOLT2);
    }
    else if (t == segs + 1)
    {
        // where it lands (down) or where it leaves the user (up)
        s32 hx = tX, hy = tUp ? tY - 8 : tY;
        Impact(hx, hy, FALSE, 512);
        Ring(hx, hy, FXC_GOLD, tUp ? FALSE : TRUE, FALSE, 18, 0);
        BurstOut(hx, hy, SH_SPARK, 6, 512, 14, 0);
        StartShake(tUp ? 1 : 3, 8, 2);
    }
    else if (t == segs + 8 && !tUp)
    {
        Explosion(tX, tY - 4, 0, 288);
    }
    else if (t > segs + 30)
    {
        EndEffect(taskId);
        return;
    }
    tTimer++;
}

// special AoL_FxBolt: 8004/8005 point, 8006 0 = down from the sky onto it, 1 = up out of it,
// 8007 length in pixels (0 = 160)
void AoL_FxBolt(void)
{
    u8 taskId = NewEffect(Task_FxBolt, FALSE);
    s16 *data = gTasks[taskId].data;
    if (taskId == TASK_NONE)
        return;

    tX = VarS(gSpecialVar_0x8004);
    tY = VarS(gSpecialVar_0x8005);
    tUp = gSpecialVar_0x8006;
    tLength = gSpecialVar_0x8007 ? gSpecialVar_0x8007 : 160;
    tSegs = (tLength + 31) / 32;
    if (tSegs > 8)
        tSegs = 8;
}

#undef tX
#undef tY
#undef tUp
#undef tLength
#undef tSegs

// ====================================================================== beam of light from the sky
#define tX       data[1]
#define tY       data[2]
#define tColor   data[3]
#define tHold    data[4]
#define tSegs    data[5]
#define tOpen    12
#define tClose   14
#define tParts   (&data[8]) // up to 7 segments: data[8..14]

static void Task_FxBeam(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 i, t = tTimer;
    s16 *parts = tParts;

    if (t == 0)
    {
        for (i = 0; i < tSegs; i++)
        {
            // grows down from the top of the screen
            // each 32px slice is drawn at 1.5x, so 48px tall
            struct FxParticle *p = Spawn(tColor == FXC_BLUE ? SH_BEAM_BLUE : SH_BEAM_GOLD, tX, tY - 24 - 48 * i, PF_AFFINE | PF_BEHIND);
            parts[i] = p ? (p - sP) : -1;
            if (p == NULL)
                continue;
            p->delay = (tSegs - 1 - i) * 2;
            p->life = 0;
            p->scale = 384;
            p->xscale = 0;
            p->dxscale = 256 / tOpen;
            SetAnim(p, 0, 2, 4, FM_LOOP);
            if (i & 1)
                p->frame0 = 1, p->nframes = 1;
        }
    }
    if (t == tSegs * 2 + tOpen / 2)
        Ring(tX, tY, tColor, TRUE, FALSE, 22, 0);
    if (t > tSegs * 2 && t < tSegs * 2 + tOpen + tHold && t % 3 == 0)
    {
        // motes of light drifting down the column
        u8 col = (tColor == FXC_BLUE) ? FXC_BLUE : FXC_GOLD;
        Sparkle(tX + RandRange(-14, 14), tY - RandRange(16, 48 * tSegs - 16), col, 0, 16, 0, Q8(1), 0);
    }
    if (t == tSegs * 2 + tOpen + tHold)
    {
        for (i = 0; i < tSegs; i++)
        {
            if (parts[i] >= 0 && parts[i] < FX_MAX_PARTICLES && sP[parts[i]].spriteId != FX_FREE)
            {
                sP[parts[i]].dxscale = -256 / tClose;
                sP[parts[i]].life = sP[parts[i]].age + tClose + 1;
            }
        }
    }
    if (t > tSegs * 2 + tOpen + tHold + tClose + 2)
    {
        EndEffect(taskId);
        return;
    }
    tTimer++;
}

// special AoL_FxBeam: 8004/8005 where it touches down, 8006 colour (FXC_GOLD or FXC_BLUE),
// 8007 frames it stays open, 8008 height in pixels (0 = 176)
void AoL_FxBeam(void)
{
    u8 taskId = NewEffect(Task_FxBeam, FALSE);
    s16 *data = gTasks[taskId].data;
    if (taskId == TASK_NONE)
        return;
    s32 height = gSpecialVar_0x8008 ? gSpecialVar_0x8008 : 176;

    tX = VarS(gSpecialVar_0x8004);
    tY = VarS(gSpecialVar_0x8005);
    tColor = gSpecialVar_0x8006;
    tHold = gSpecialVar_0x8007;
    tSegs = (height + 47) / 48;
    if (tSegs > 7)
        tSegs = 7;
}

#undef tX
#undef tY
#undef tColor
#undef tHold
#undef tSegs
#undef tOpen
#undef tClose
#undef tParts

// ====================================================================== rings and shockwaves
#define tX       data[1]
#define tY       data[2]
#define tColor   data[3]
#define tShrink  data[4]
#define tCount   data[5]
#define tEvery   data[6]
#define tBig     data[7]
#define tFrames  data[8]

static void Task_FxRings(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (tTimer % tEvery == 0 && tTimer / tEvery < tCount)
        Ring(tX, tY, tColor, tBig, tShrink, tFrames, 0);
    if (tTimer > tEvery * tCount + tFrames)
    {
        EndEffect(taskId);
        return;
    }
    tTimer++;
}

// special AoL_FxRings: 8004/8005 at, 8006 colour, 8007 0 = grow, 1 = close in, 8008 count,
// 8009 frames between them, 800A 1 = big shockwave, 800B frames each lasts (0 = 20)
void AoL_FxRings(void)
{
    u8 taskId = NewEffect(Task_FxRings, FALSE);
    s16 *data = gTasks[taskId].data;
    if (taskId == TASK_NONE)
        return;

    tX = VarS(gSpecialVar_0x8004);
    tY = VarS(gSpecialVar_0x8005);
    tColor = gSpecialVar_0x8006;
    tShrink = gSpecialVar_0x8007;
    tCount = gSpecialVar_0x8008 ? gSpecialVar_0x8008 : 1;
    tEvery = gSpecialVar_0x8009 ? gSpecialVar_0x8009 : 8;
    tBig = gSpecialVar_0x800A;
    tFrames = gSpecialVar_0x800B ? gSpecialVar_0x800B : 20;
}

#undef tX
#undef tY
#undef tColor
#undef tShrink
#undef tCount
#undef tEvery
#undef tBig
#undef tFrames

// ====================================================================== sparkles, sparks, wisps
#define tX       data[1]
#define tY       data[2]
#define tColor   data[3]
#define tMode    data[4]
#define tRadius  data[5]
#define tFrames  data[6]
#define tEvery   data[7]

enum { SPK_TWINKLE, SPK_FALL, SPK_RISE, SPK_BURST, SPK_GATHER };

static void Task_FxSparkles(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u8 flags = LoopFlag(taskId);

    if ((tLoop && sStopLoops) || (!tLoop && tTimer >= tFrames))
    {
        EndEffect(taskId);
        return;
    }
    if (tTimer % tEvery == 0)
    {
        u8 a = Random();
        s32 r = RandRange(0, tRadius);
        s32 x = tX + Cos(a, r), y = tY + Sin(a, r) / 2;
        switch (tMode)
        {
        case SPK_TWINKLE:
            Sparkle(x, y, tColor, 0, 15, 0, 0, flags);
            break;
        case SPK_FALL:
            Sparkle(x, tY - RandRange(0, tRadius * 2), tColor, 0, 24, RandRange(-20, 20), Q8(1) + RandRange(0, 96), flags);
            break;
        case SPK_RISE:
            Sparkle(x, y, tColor, 0, 24, RandRange(-24, 24), -Q8(1) - RandRange(0, 96), flags);
            break;
        case SPK_BURST:
            BurstOut(tX, tY, sSparkleSheet[tColor], 6, 448, 16, flags);
            break;
        case SPK_GATHER:
            ConvergeIn(tX, tY, sSparkleSheet[tColor], 3, tRadius, 16, 2, flags);
            break;
        }
    }
    tTimer++;
}

// special AoL_FxSparkles: 8004/8005 at, 8006 colour (FXC_PINK/BLUE/GOLD sparkles, FXC_DARK wisps,
// FXC_RED electric sparks), 8007 mode (0 twinkle, 1 fall, 2 rise, 3 burst, 4 gather in),
// 8008 radius, 8009 frames (0 = until AoL_FxStop), 800A frames between them (0 = 4)
void AoL_FxSparkles(void)
{
    u8 taskId = NewEffect(Task_FxSparkles, gSpecialVar_0x8009 == 0);
    s16 *data = gTasks[taskId].data;
    if (taskId == TASK_NONE)
        return;

    sStopLoops = FALSE;
    tX = VarS(gSpecialVar_0x8004);
    tY = VarS(gSpecialVar_0x8005);
    tColor = gSpecialVar_0x8006;
    tMode = gSpecialVar_0x8007;
    tRadius = gSpecialVar_0x8008 ? gSpecialVar_0x8008 : 16;
    tFrames = gSpecialVar_0x8009;
    tEvery = gSpecialVar_0x800A ? gSpecialVar_0x800A : 4;
}

#undef tX
#undef tY
#undef tColor
#undef tMode
#undef tRadius
#undef tFrames
#undef tEvery

// ====================================================================== a building on fire
// (design note) Flames lick up at
// random spots over a box (the struck tower) and smoke drifts up off them, until the frames run out or AoL_FxStop.
// special AoL_FxBlaze: 8004/8005 centre, 8006/8007 half width/height (px), 8008 frames (0 = until AoL_FxStop),
// 8009 frames between flames (0 = 3)
#define tX      data[1]
#define tY      data[2]
#define tHalfW  data[3]
#define tHalfH  data[4]
#define tFrames data[5]
#define tEvery  data[6]

static void Task_FxBlaze(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u8 flags = LoopFlag(taskId) | PF_BLINK;

    if ((tLoop && sStopLoops) || (!tLoop && tTimer >= tFrames))
    {
        EndEffect(taskId);
        return;
    }
    if (tTimer % tEvery == 0)
    {
        s32 x = tX + RandRange(-tHalfW, tHalfW), y = tY + RandRange(-tHalfH, tHalfH);
        struct FxParticle *p = Spawn(SH_FIRE, x, y, flags);
        if (p != NULL)
        {
            p->life = 20 + RandRange(0, 12);
            p->vx = RandRange(-12, 12);
            p->vy = -Q8(1) / 2 - RandRange(0, 64);
            SetAnim(p, 0, 4, p->life / 4 + 1, FM_ONCE);
        }
        if ((tTimer / tEvery) % 3 == 0)
        {
            p = Spawn(SH_SMOKE, x + RandRange(-4, 4), y - 10, flags);
            if (p != NULL)
            {
                p->life = 36;
                p->vx = RandRange(-20, 28);
                p->vy = -Q8(1) + 32;
                SetAnim(p, 0, 4, p->life / 4 + 1, FM_ONCE);
            }
        }
    }
    tTimer++;
}

void AoL_FxBlaze(void)
{
    u8 taskId = NewEffect(Task_FxBlaze, gSpecialVar_0x8008 == 0);
    s16 *data = gTasks[taskId].data;
    if (taskId == TASK_NONE)
        return;

    sStopLoops = FALSE;
    tX = VarS(gSpecialVar_0x8004);
    tY = VarS(gSpecialVar_0x8005);
    tHalfW = gSpecialVar_0x8006;
    tHalfH = gSpecialVar_0x8007;
    tFrames = gSpecialVar_0x8008;
    tEvery = gSpecialVar_0x8009 ? gSpecialVar_0x8009 : 3;
}

#undef tX
#undef tY
#undef tHalfW
#undef tHalfH
#undef tFrames
#undef tEvery

// ====================================================================== bursts and explosions
// special AoL_FxBurst: 8004/8005 at, 8006 kind (0 hit, 1 dark hit, 2 explosion, 3 big explosion,
// 4 smoke, 5 splash, 6 flames, 7 dust), 8007 delay frames
#define tX      data[1]
#define tY      data[2]
#define tKind   data[3]
#define tDelay  data[4]

static void Task_FxBurst(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 t = tTimer - tDelay;

    if (t == 0)
    {
        switch (tKind)
        {
        case 0:
            Impact(tX, tY, FALSE, 448);
            BurstOut(tX, tY, SH_SPARKLE_GOLD, 5, 400, 14, 0);
            break;
        case 1:
            Impact(tX, tY, TRUE, 448);
            BurstOut(tX, tY, SH_WISP, 6, 360, 14, 0);
            break;
        case 2:
            Explosion(tX, tY, 0, 256);
            break;
        case 3:
            Explosion(tX, tY, 0, 384);
            Explosion(tX - 14, tY + 6, 6, 256);
            Explosion(tX + 14, tY - 4, 10, 256);
            Explosion(tX + 4, tY - 14, 16, 224);
            Ring(tX, tY, FXC_RED, TRUE, FALSE, 22, 0);
            StartShake(3, 10, 2);
            break;
        case 4:
            BurstOut(tX, tY, SH_SMOKE, 6, 160, 30, 0);
            break;
        case 5:
            BurstOut(tX, tY, SH_WATER, 7, 420, 18, 0);
            BurstOut(tX, tY, SH_BUBBLE, 4, 260, 20, 0);
            break;
        case 6:
            BurstOut(tX, tY, SH_FIRE, 7, 380, 18, 0);
            break;
        case 7:
            BurstOut(tX, tY, SH_SMOKE, 8, 300, 22, 0);
            break;
        }
    }
    if (t > 40)
    {
        EndEffect(taskId);
        return;
    }
    tTimer++;
}

void AoL_FxBurst(void)
{
    u8 taskId = NewEffect(Task_FxBurst, FALSE);
    s16 *data = gTasks[taskId].data;
    if (taskId == TASK_NONE)
        return;

    tX = VarS(gSpecialVar_0x8004);
    tY = VarS(gSpecialVar_0x8005);
    tKind = gSpecialVar_0x8006;
    tDelay = gSpecialVar_0x8007;
}

#undef tX
#undef tY
#undef tKind
#undef tDelay

// ====================================================================== streams (breath attacks)
// special AoL_FxStream: 8004/8005 from, 8006/8007 to, 8008 kind (0 flames, 1 water, 2 Dragon Pulse,
// 3 bubbles, 4 shadow (Shadow Force)), 8009 frames it pours (0 = 40), 800A delay
#define tFromX   data[1]
#define tFromY   data[2]
#define tToX     data[3]
#define tToY     data[4]
#define tKind    data[5]
#define tFrames  data[6]
#define tDelay   data[7]

static void Task_FxStream(u8 taskId)
{
    static const u8 sheets[] = {SH_FIRE, SH_WATER, SH_DRAGON, SH_BUBBLE, SH_WISP, SH_DIAMOND}; // 5 = Ice Beam
    static const u8 speed[] = {4, 5, 3, 2, 5, 6}; // pixels per frame
    s16 *data = gTasks[taskId].data;
    s32 t = tTimer - tDelay;
    u8 kind = (tKind >= 0 && tKind < 6) ? tKind : 0;
    s32 dist = abs(tToX - tFromX) + abs(tToY - tFromY);
    s32 trip = dist / speed[kind];
    u8 travel[6];

    if (trip < 10)
        trip = 10;
    if (trip > 28)
        trip = 28;
    travel[kind] = trip;

    if (t < 0)
    {
        tTimer++;
        return;
    }
    if (t == 0)
    {
        static const u16 sounds[] = {SE_M_FLAMETHROWER, SE_M_HYDRO_PUMP, SE_M_PSYBEAM, SE_M_BUBBLE_BEAM, SE_M_FAINT_ATTACK, SE_M_ICY_WIND};
        PlaySE(sounds[kind]);
        if (kind == 2)
            Ring(tFromX, tFromY, FXC_BLUE, FALSE, TRUE, 14, 0);
    }
    if (t < tFrames && (kind != 3 || t % 2 == 0))
    {
        s32 dx = tToX - tFromX, dy = tToY - tFromY;
        s32 spread = (kind == 3) ? 10 : (kind == 5) ? 2 : 5;
        // jitter across the line of fire
        s32 jx = RandRange(-spread, spread), jy = RandRange(-spread, spread);
        struct FxParticle *p = Spawn(sheets[kind], tFromX, tFromY, PF_AFFINE);
        if (p)
        {
            p->life = travel[kind];
            AimParticle(p, dx + jx, dy + jy, travel[kind]);
            switch (kind)
            {
            case 0: // flames: small and white at the mouth, big and red by the target
                SetAnim(p, 0, 4, travel[kind] / 4 + 1, FM_ONCE);
                ScaleOver(p, 176, 448, travel[kind]);
                break;
            case 1:
                SetAnim(p, 0, 3, 3, FM_LOOP);
                ScaleOver(p, 192, 352, travel[kind]);
                break;
            case 2:
                SetAnim(p, 0, 2, 3, FM_LOOP);
                ScaleOver(p, 128, 384, travel[kind]);
                p->drot = 0x800;
                break;
            case 3:
                SetAnim(p, 0, 2, 6, FM_LOOP);
                ScaleOver(p, 160, 288, travel[kind]);
                p->ay = -6;
                break;
            case 4:
                SetAnim(p, 0, 4, travel[kind] / 4 + 1, FM_ONCE);
                ScaleOver(p, 320, 160, travel[kind]);
                break;
            case 5: // Ice Beam: a tight line of ice crystals
                SetAnim(p, 0, 2, 3, FM_LOOP);
                ScaleOver(p, 200, 300, travel[kind]);
                break;
            }
        }
        if (kind == 1 && t % 6 == 0)
            PlaySE(SE_M_HYDRO_PUMP);
    }
    if (t >= travel[kind] && t < tFrames + travel[kind] && t % 8 == 0)
    {
        // what it does to the target
        switch (kind)
        {
        case 0:
            BurstOut(tToX, tToY, SH_FIRE, 3, 300, 14, 0);
            break;
        case 1:
            BurstOut(tToX, tToY, SH_WATER, 3, 360, 14, 0);
            break;
        case 2:
            Ring(tToX, tToY, FXC_BLUE, FALSE, FALSE, 14, 0);
            break;
        case 3:
            BurstOut(tToX, tToY, SH_BUBBLE, 2, 200, 16, 0);
            break;
        case 4:
            Impact(tToX, tToY, TRUE, 384);
            break;
        case 5:
            BurstOut(tToX, tToY, SH_DIAMOND, 4, 260, 14, 0);
            break;
        }
    }
    if (t == tFrames + travel[kind] && kind == 2)
        PlaySE(SE_M_PSYBEAM2);
    if (t > tFrames + travel[kind] + 16)
    {
        EndEffect(taskId);
        return;
    }
    tTimer++;
}

void AoL_FxStream(void)
{
    u8 taskId = NewEffect(Task_FxStream, FALSE);
    s16 *data = gTasks[taskId].data;
    if (taskId == TASK_NONE)
        return;

    tFromX = VarS(gSpecialVar_0x8004);
    tFromY = VarS(gSpecialVar_0x8005);
    tToX = VarS(gSpecialVar_0x8006);
    tToY = VarS(gSpecialVar_0x8007);
    tKind = gSpecialVar_0x8008 < 6 ? gSpecialVar_0x8008 : 0;
    tFrames = gSpecialVar_0x8009 ? gSpecialVar_0x8009 : 40;
    tDelay = gSpecialVar_0x800A;
}

#undef tFromX
#undef tFromY
#undef tToX
#undef tToY
#undef tKind
#undef tFrames
#undef tDelay

// ====================================================================== Earth Power
// The ground shakes, a crack runs from the user to the target and glows under it, then plumes of
// earth and magma burst up out of it with rocks flying (Earth Power's battle animation: a fissure
// under the target and fire plumes rising from it).
// special AoL_FxEarthPower: 8004/8005 the user's feet, 8006/8007 the target's feet,
// 8008/8009 the target's body (where the hit lands), 800A delay
#define tFromX   data[1]
#define tFromY   data[2]
#define tToX     data[3]
#define tToY     data[4]
#define tBodyX   data[5]
#define tBodyY   data[6]
#define tDelay   data[7]

static void Task_FxEarthPower(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 t = tTimer - tDelay;
    const s32 crackSteps = 5;

    if (t < 0)
    {
        tTimer++;
        return;
    }
    if (t == 0)
    {
        PlaySE(SE_M_EARTHQUAKE);
        StartShake(2, 14, 2);
        StartTint(FXC_RED, 5, 20, 60, 24);
    }
    // the crack runs along the ground towards the target
    if (t < crackSteps * 4 && t % 4 == 0)
    {
        s32 n = t / 4 + 1;
        s32 x = tFromX + (tToX - tFromX) * n / (crackSteps + 1);
        s32 y = tFromY + (tToY - tFromY) * n / (crackSteps + 1);
        struct FxParticle *p = Spawn(SH_FISSURE, x, y, PF_BEHIND | PF_BLINK | ((n & 1) ? PF_HFLIP : 0));
        if (p)
        {
            p->life = 70 - t;
            SetAnim(p, 0, 2, 4, FM_RANDOM);
        }
    }
    // and opens up under it
    if (t == crackSteps * 4)
    {
        struct FxParticle *p = Spawn(SH_FISSURE, tToX, tToY, PF_AFFINE | PF_BEHIND | PF_BLINK);
        if (p)
        {
            p->life = 56;
            SetAnim(p, 0, 2, 3, FM_RANDOM);
            ScaleOver(p, 128, 448, 10);
        }
        p = Spawn(SH_FISSURE, tToX + 6, tToY - 3, PF_AFFINE | PF_BEHIND | PF_BLINK | PF_HFLIP);
        if (p)
        {
            p->delay = 4;
            p->life = 50;
            SetAnim(p, 0, 2, 3, FM_RANDOM);
            ScaleOver(p, 128, 384, 10);
        }
    }
    // three bursts of plumes, each with rocks thrown up
    if (t >= 34 && t < 70 && (t - 34) % 12 == 0)
    {
        u32 i;
        PlaySE(SE_M_FLAME_WHEEL2);
        for (i = 0; i < 3; i++)
        {
            s32 px = tToX + RandRange(-16, 16);
            // the plume's foot is 14 below the middle of its frame; drawn at 1.375x that's 19
            struct FxParticle *p = Spawn(SH_ERUPTION, px, tToY - 19, PF_AFFINE);
            if (p)
            {
                p->delay = i * 2;
                p->life = 18;
                p->scale = 352;
                SetAnim(p, 0, 3, 6, FM_ONCE);
            }
        }
        for (i = 0; i < 4; i++)
        {
            struct FxParticle *r = Spawn(SH_ROCK, tToX + RandRange(-12, 12), tToY - 4, PF_AFFINE | PF_BLINK);
            if (r)
            {
                r->life = 28;
                r->vx = RandRange(-200, 200);
                r->vy = -RandRange(700, 1000);
                r->ay = 64;
                r->drot = (Random() & 1) ? 0x900 : -0x900;
                r->scale = RandRange(160, 288);
                SetAnim(r, Random() & 1, 1, 4, FM_LOOP);
            }
        }
    }
    if (t == 40 || t == 64)
    {
        Impact(tBodyX, tBodyY, FALSE, 480);
        BurstOut(tBodyX, tBodyY, SH_FIRE, 5, 360, 16, 0);
    }
    if (t == 76)
        BurstOut(tToX, tToY - 6, SH_SMOKE, 6, 180, 30, 0);
    if (t > 100)
    {
        EndEffect(taskId);
        return;
    }
    tTimer++;
}

void AoL_FxEarthPower(void)
{
    u8 taskId = NewEffect(Task_FxEarthPower, FALSE);
    s16 *data = gTasks[taskId].data;
    if (taskId == TASK_NONE)
        return;

    tFromX = VarS(gSpecialVar_0x8004);
    tFromY = VarS(gSpecialVar_0x8005);
    tToX = VarS(gSpecialVar_0x8006);
    tToY = VarS(gSpecialVar_0x8007);
    tBodyX = VarS(gSpecialVar_0x8008);
    tBodyY = VarS(gSpecialVar_0x8009);
    tDelay = gSpecialVar_0x800A;
}

#undef tFromX
#undef tFromY
#undef tToX
#undef tToY
#undef tBodyX
#undef tBodyY
#undef tDelay

// ====================================================================== Spacial Rend
// special AoL_FxSlash: 8004/8005 at, 8006 slashes (0 = 3), 8007 delay
#define tX      data[1]
#define tY      data[2]
#define tCount  data[3]
#define tDelay  data[4]

static void Task_FxSlash(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 t = tTimer - tDelay;

    if (t >= 0 && t % 7 == 0 && t / 7 < tCount)
    {
        s32 n = t / 7;
        struct FxParticle *p = Spawn(SH_SLASH, tX + RandRange(-10, 10), tY + RandRange(-8, 8), PF_AFFINE | ((n & 1) ? PF_HFLIP : 0));
        if (p)
        {
            p->life = 14;
            SetAnim(p, 0, 2, 6, FM_ONCE);
            ScaleOver(p, 160, 480, 6);
        }
        PlaySE(SE_M_RAZOR_WIND);
        BurstOut(tX, tY, SH_SPARKLE_PINK, 3, 420, 12, 0);
    }
    if (t == tCount * 7 + 2)
    {
        PlaySE(SE_M_GUST2);
        Ring(tX, tY, FXC_PINK, TRUE, FALSE, 18, 0);
        Impact(tX, tY, FALSE, 384);
    }
    if (t > tCount * 7 + 24)
    {
        EndEffect(taskId);
        return;
    }
    tTimer++;
}

void AoL_FxSlash(void)
{
    u8 taskId = NewEffect(Task_FxSlash, FALSE);
    s16 *data = gTasks[taskId].data;
    if (taskId == TASK_NONE)
        return;

    tX = VarS(gSpecialVar_0x8004);
    tY = VarS(gSpecialVar_0x8005);
    tCount = gSpecialVar_0x8006 ? gSpecialVar_0x8006 : 3;
    tDelay = gSpecialVar_0x8007;
}

#undef tX
#undef tY
#undef tCount
#undef tDelay

// ====================================================================== a tear in space (Palkia)
// special AoL_FxPortal: 8004/8005 centre, 8006 frames it stays open, 8007 colour (FXC_PINK; FXC_DARK
// for the Distortion World)
#define tX      data[1]
#define tY      data[2]
#define tHold   data[3]
#define tPart   data[4]
#define tColor  data[5]

static void Task_FxPortal(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct FxParticle *p = (tPart >= 0 && sP[tPart].spriteId != FX_FREE) ? &sP[tPart] : NULL;
    s32 t = tTimer;

    if (t == 0)
    {
        // test 169: colour | 0x80 =
        // already open (no growing, no sound): a portal you arrive through is there before the screen fades in
        bool32 open = (tColor & 0x80) != 0;
        tColor &= 0x7F;
        // test 165: a rift that stays open sits behind people, so you're seen stepping into it
        p = Spawn(SH_PORTAL, tX, tY, PF_AFFINE | (tHold == -1 ? PF_BEHIND : 0));
        tPart = p ? (p - sP) : -1;
        if (p)
        {
            // (design note)
            SetAnim(p, tColor == FXC_BLUE ? 2 : tColor == FXC_DARK ? 4 : 0, 2, 5, FM_LOOP);
            p->xscale = 256;
            ScaleOver(p, open ? 480 : 12, 480, open ? 1 : 14);
            p->drot = open ? 0x380 : 0x700;
        }
        if (open)
        {
            tTimer = 15;
            return;
        }
        PlaySE(SE_M_RAZOR_WIND);
    }
    if (t < 14 && t % 3 == 0)
        Sparkle(tX + RandRange(-24, 24), tY + RandRange(-30, 30), (tColor == FXC_DARK || tColor == FXC_BLUE) ? tColor : FXC_PINK, 0, 14, 0, 0, 0);
    if (t == 14)
    {
        PlaySE(SE_M_GUST2);
        Ring(tX, tY, tColor, TRUE, FALSE, 20, 0);
    }
    // test 164: hold 0xFFFF (-1) = stays open for as long as you're on the map (the Palkia rift)
    if (tHold == -1 && t >= 40)
    {
        tTimer = 15;
        t = 15;
    }
    if (t > 14 && (tHold == -1 || t < 14 + tHold) && t % 5 == 0)
    {
        // sparkles swirling into the edge
        u8 a = Random();
        Sparkle(tX + Cos(a, 34), tY + Sin(a, 40), (tColor == FXC_DARK || tColor == FXC_BLUE) ? tColor : FXC_PINK, 0, 10, -Cos(a, 512), -Sin(a, 512), 0);
    }
    if (t == 14 && p)
        p->drot = 0x380;   // open, still turning
    if (tHold != -1 && t == 14 + tHold && p)
    {
        // and back down into the point it came from, spinning faster
        ScaleOver(p, p->scale, 8, 12);
        p->drot = 0x900;
        p->life = p->age + 13;
        PlaySE(SE_M_TELEPORT);
    }
    if (tHold != -1 && t > 14 + tHold + 14)
    {
        EndEffect(taskId);
        return;
    }
    tTimer++;
}

// special AoL_FxPortalClose (test 169): every portal held open on the map closes now, spinning back down into
// its point (the way a timed one ends)
void AoL_FxPortalClose(void)
{
    u32 i;
    for (i = 0; i < NUM_TASKS; i++)
    {
        if (gTasks[i].isActive && gTasks[i].func == Task_FxPortal)
        {
            s16 *data = gTasks[i].data;
            if (tHold == -1 && tTimer >= 15)
                tHold = tTimer - 14;
        }
    }
}

void AoL_FxPortal(void)
{
    u8 taskId = NewEffect(Task_FxPortal, FALSE);
    s16 *data = gTasks[taskId].data;
    if (taskId == TASK_NONE)
        return;

    tX = VarS(gSpecialVar_0x8004);
    tY = VarS(gSpecialVar_0x8005);
    tHold = gSpecialVar_0x8006 ? gSpecialVar_0x8006 : 40;
    tColor = gSpecialVar_0x8007;
    tPart = -1;
}

#undef tX
#undef tY
#undef tHold
#undef tPart
#undef tColor

// ====================================================================== Master Balls
#define tFromX   data[1]
#define tFromY   data[2]
#define tToX     data[3]
#define tToY     data[4]
#define tSummon  data[5]
#define tBall    data[6]
#define tKind    data[7] // AOL_BALL_MASTER 0 (evil bosses only), AOL_BALL_POKE 1, AOL_BALL_ULTRA 2: frames kind*2, kind*2+1

static const s32 sBallFlight = 26;

static void Task_FxBallThrow(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct FxParticle *ball = (tBall >= 0 && sP[tBall].spriteId != FX_FREE) ? &sP[tBall] : NULL;
    s32 t = tTimer;

    if (t == 0)
    {
        // a lob: up and over, landing on the target
        const s32 g = 40; // Q8 px per frame per frame
        ball = Spawn(SH_BALL, tFromX, tFromY - 8, PF_AFFINE | PF_LOOP);
        tBall = ball ? (ball - sP) : -1;
        if (ball)
        {
            ball->vx = Q8(tToX - tFromX) / sBallFlight;
            ball->vy = (Q8(tToY - tFromY + 8) - g * sBallFlight * sBallFlight / 2) / sBallFlight;
            ball->ay = g;
            ball->drot = 0x1400;
            ball->scale = 256;
            ball->frame0 = tKind * 2;
        }
        PlaySE(SE_BALL_THROW);
    }
    else if (t == sBallFlight)
    {
        if (ball)
        {
            ball->vx = ball->vy = ball->ay = 0;
            ball->drot = 0;
            ball->rot = 0;
            ball->frame0 = tKind * 2;
            ball->x = Q8(tToX);
            ball->y = Q8(tToY);
        }
        PlaySE(SE_BALL_OPEN);
        Impact(tToX, tToY, FALSE, 512);
        Ring(tToX, tToY, FXC_PINK, TRUE, FALSE, 20, 0);
        BurstOut(tToX, tToY, SH_SPARKLE_PINK, 8, 480, 18, 0);
        if (tSummon && ball)
        {
            KillParticle(tBall);
            tBall = -1;
        }
        else if (ball)
        {
            sBallParticle = tBall;
        }
    }
    else if (t > sBallFlight + 4)
    {
        EndEffect(taskId);
        return;
    }
    tTimer++;
}

// special AoL_FxBallThrow: 8004/8005 thrower, 8006/8007 target, 8008 1 = a Pokemon comes out (the
// ball is gone after the flash), 0 = a catch (the ball waits there for AoL_FxBallCatch);
// 8009 the ball: 0 Master Ball, 1 Poke Ball, 2 Ultra Ball.
// Takes sBallFlight + 5 frames; the script does its white flash and addobject/removeobject at the end.
void AoL_FxBallThrow(void)
{
    u8 taskId = NewEffect(Task_FxBallThrow, FALSE);
    s16 *data = gTasks[taskId].data;
    if (taskId == TASK_NONE)
        return;

    if (sBallParticle != FX_FREE)
        KillParticle(sBallParticle);
    tFromX = VarS(gSpecialVar_0x8004);
    tFromY = VarS(gSpecialVar_0x8005);
    tToX = VarS(gSpecialVar_0x8006);
    tToY = VarS(gSpecialVar_0x8007);
    tSummon = gSpecialVar_0x8008;
    tKind = gSpecialVar_0x8009 <= 2 ? gSpecialVar_0x8009 : 1;
    tBall = -1;
}

#undef tFromX
#undef tFromY
#undef tToX
#undef tToY
#undef tSummon
#undef tBall
#undef tKind

// the ball drops to the ground, wobbles three times and clicks shut
#define tGroundY data[1]
#define tBall    data[2]
#define tBreak   data[3]   // wobbles before it bursts open again (0 = it holds)

static void Task_FxBallCatch(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct FxParticle *ball = (tBall >= 0 && sP[tBall].spriteId != FX_FREE) ? &sP[tBall] : NULL;
    s32 t = tTimer;

    if (ball == NULL)
    {
        EndEffect(taskId);
        return;
    }
    if (t == 0)
    {
        ball->vy = 0;
        ball->ay = 64;
    }
    if (ball->ay && ParticleY(ball) >= tGroundY)
    {
        // land with a little bounce
        ball->y = Q8(tGroundY);
        if (ball->vy > Q8(1))
        {
            ball->vy = -ball->vy / 3;
            PlaySE(SE_BALL_BOUNCE_1);
        }
        else
        {
            ball->vy = ball->ay = 0;
        }
    }
    if (tBreak && t == 40 + 32 * tBreak)
    {
        // it breaks out: the ball bursts open and is gone (the script puts the Pokemon back)
        PlaySE(SE_BALL_OPEN);
        BurstOut(ParticleX(ball), ParticleY(ball) - 4, SH_SPARKLE_PINK, 6, 380, 18, 0);
        KillParticle(sBallParticle);
        sBallParticle = FX_FREE;
        EndEffect(taskId);
        return;
    }
    // three wobbles, at 40, 72 and 104: tip one way, swing through to the other, back upright
    if (t >= 40 && t < 136)
    {
        s32 s = (t - 40) % 32;
        if (s == 0)
        {
            PlaySE(SE_BALL);
            ball->drot = -0x600;
        }
        else if (s == 4)
        {
            ball->drot = 0x600;
        }
        else if (s == 12)
        {
            ball->drot = -0x600;
        }
        else if (s == 16)
        {
            ball->drot = 0;
            ball->rot = 0;
        }
    }
    if (t == 136)
    {
        PlaySE(SE_RG_BALL_CLICK);
        BurstOut(ParticleX(ball), ParticleY(ball) - 4, SH_SPARKLE_GOLD, 3, 300, 18, 0);
    }
    if (t == 170)
    {
        // back to whoever threw it
        ball->life = ball->age + 8;
        ball->flags |= PF_BLINK;
        sBallParticle = FX_FREE;
    }
    if (t > 180)
    {
        EndEffect(taskId);
        return;
    }
    tTimer++;
}

// special AoL_FxBallCatch: 8004 pixels the ball drops to the ground (0 = 20). About 3 seconds.
void AoL_FxBallCatch(void)
{
    u8 taskId = NewEffect(Task_FxBallCatch, FALSE);
    s16 *data = gTasks[taskId].data;
    if (taskId == TASK_NONE)
        return;

    tBall = (sBallParticle != FX_FREE) ? sBallParticle : -1;
    tGroundY = (tBall >= 0) ? ParticleY(&sP[tBall]) + (gSpecialVar_0x8004 ? gSpecialVar_0x8004 : 20) : 0;
}

// special AoL_FxBallBreak: like AoL_FxBallCatch, but after 8005 wobbles the ball bursts open.
void AoL_FxBallBreak(void)
{
    u8 taskId = NewEffect(Task_FxBallCatch, FALSE);
    s16 *data = gTasks[taskId].data;
    if (taskId == TASK_NONE)
        return;

    tBall = (sBallParticle != FX_FREE) ? sBallParticle : -1;
    tGroundY = (tBall >= 0) ? ParticleY(&sP[tBall]) + (gSpecialVar_0x8004 ? gSpecialVar_0x8004 : 20) : 0;
    tBreak = gSpecialVar_0x8005 ? gSpecialVar_0x8005 : 1;
}

#undef tGroundY
#undef tBall
#undef tBreak

// ====================================================================== gathering in
// special AoL_FxConverge: 8004/8005 at, 8006 what (0 pink sparkles, 1 blue diamonds, 2 gold sparkles,
// 3 shadow wisps, 4 electric sparks), 8007 count, 8008 radius, 8009 frames each takes, 800A stagger
void AoL_FxConverge(void)
{
    static const u8 sheets[] = {SH_SPARKLE_PINK, SH_DIAMOND, SH_SPARKLE_GOLD, SH_WISP, SH_SPARK};
    u8 what = gSpecialVar_0x8006 < ARRAY_COUNT(sheets) ? gSpecialVar_0x8006 : 0;

    ConvergeIn(VarS(gSpecialVar_0x8004), VarS(gSpecialVar_0x8005), sheets[what],
               gSpecialVar_0x8007 ? gSpecialVar_0x8007 : 8,
               gSpecialVar_0x8008 ? gSpecialVar_0x8008 : 40,
               gSpecialVar_0x8009 ? gSpecialVar_0x8009 : 18,
               gSpecialVar_0x800A, 0);
}

// special AoL_FxScatter: like AoL_FxConverge but outwards. 8004/8005 at, 8006 what, 8007 count,
// 8008 speed in 1/16 pixels per frame (0 = 28), 8009 frames
void AoL_FxScatter(void)
{
    static const u8 sheets[] = {SH_SPARKLE_PINK, SH_DIAMOND, SH_SPARKLE_GOLD, SH_WISP, SH_SPARK, SH_SMOKE};
    u8 what = gSpecialVar_0x8006 < ARRAY_COUNT(sheets) ? gSpecialVar_0x8006 : 0;

    BurstOut(VarS(gSpecialVar_0x8004), VarS(gSpecialVar_0x8005), sheets[what],
             gSpecialVar_0x8007 ? gSpecialVar_0x8007 : 8,
             (gSpecialVar_0x8008 ? gSpecialVar_0x8008 : 28) * 16,
             gSpecialVar_0x8009 ? gSpecialVar_0x8009 : 18, 0);
}

// ====================================================================== tint, shake, wait, stop
// special AoL_FxTint: 8004 colour (FXC_*), 8005 strength 0-16, 8006 frames in, 8007 frames held,
// 8008 frames out
void AoL_FxTint(void)
{
    StartTint(gSpecialVar_0x8004 < ARRAY_COUNT(sTintColor) ? gSpecialVar_0x8004 : 0, min(gSpecialVar_0x8005, 16),
              gSpecialVar_0x8006, gSpecialVar_0x8007, gSpecialVar_0x8008);
}

// special AoL_FxShake: 8004 pixels, 8005 shakes, 8006 frames between
void AoL_FxShake(void)
{
    StartShake(gSpecialVar_0x8004, gSpecialVar_0x8005, gSpecialVar_0x8006);
}

static u32 CountBusyParticles(void)
{
    u32 i, n = 0;

    for (i = 0; i < FX_MAX_PARTICLES; i++)
    {
        if (sP[i].spriteId != FX_FREE && !(sP[i].flags & PF_LOOP))
            n++;
    }
    return n;
}

#define tTimeout data[1]

static void Task_FxWait(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (!FuncIsActiveTask(Task_FxController) || (sBusyEffects == 0 && CountBusyParticles() == 0) || ++tTimeout > 900)
    {
        DestroyTask(taskId);
        ScriptContext_Enable();
    }
}

#undef tTimeout

// special AoL_FxWait: follow with waitstate. Waits for every effect that isn't a loop. (Always through
// the task, even with nothing running: enabling the script here, before its waitstate, would hang it.)
void AoL_FxWait(void)
{
    // test 113: with every task slot taken, CreateTask would hand back task 0 and the script would wait forever;
    // the controller (always running while anything is) does the waiting instead
    if (!HasFreeTaskSlot() && FuncIsActiveTask(Task_FxController))
    {
        sWaitInController = 1;
        return;
    }
    CreateTask(Task_FxWait, 95);
}

// ------------------------------------------------------------------ relics
// Test 113: "these items should also be used in the war to summon dialga palkia and giratina who take
// them upon being summoned"; "when they take their orb/crystal/globe i want them all to change to their origin forms".
// special AoL_FxRelic: 8004/8005 from, 8006/8007 to, 8008 which (0 ADAMANT CRYSTAL, 1 LUSTROUS GLOBE, 2 GRISEOUS ORB, 3 RED CHAIN),
// 8009 frames, 800A what happens at the end: 0 it stays there (until taken or cleared), 1 it's taken (a burst in its
// colour and it's gone), 2 it drops to the ground there and stays. A relic that's already out starts from where it is.
// Waited for by AoL_FxWait while it moves; one that stays doesn't hold the script up.
#define tWhich  data[1]
#define tToX    data[2]
#define tToY    data[3]
#define tFrames data[4]
#define tEnd    data[5]

static void Task_FxRelic(u8 taskId)
{
    static const u8 sheets[] = {SH_SPARKLE_BLUE, SH_SPARKLE_PINK, SH_SPARKLE_GOLD, SH_SPARK};
    static const u8 colors[] = {FXC_BLUE, FXC_PINK, FXC_GOLD, FXC_RED};
    s16 *data = gTasks[taskId].data;
    u8 i = sRelic[tWhich];
    struct FxParticle *p = (i != FX_FREE && sP[i].spriteId != FX_FREE) ? &sP[i] : NULL;

    if (p == NULL)
    {
        EndEffect(taskId);
        return;
    }
    if (tTimer == tFrames)
    {
        p->vx = p->vy = p->ax = p->ay = 0;
        p->x = Q8(tToX);
        p->y = Q8(tToY);
        if (tEnd == 1)
        {
            PlaySE(SE_M_REFLECT);
            BurstOut(tToX, tToY, sheets[tWhich], 8, 420, 20, 0);
            Ring(tToX, tToY, colors[tWhich], FALSE, FALSE, 18, 0);
            KillParticle(i);
        }
        else if (tEnd == 2)
        {
            PlaySE(SE_BALL_BOUNCE_1);
        }
        EndEffect(taskId);
        return;
    }
    // a little rise and fall on the way (an arc), and a twinkle every so often
    if (tTimer == 0)
    {
        AimParticle(p, tToX - ParticleX(p), tToY - ParticleY(p), tFrames);
        if (tEnd != 2)
        {
            // falls back to the line by the end: up by a*T*T/8 in the middle
            p->ay = 24;
            p->vy -= 24 * tFrames / 2;
        }
    }
    if ((tTimer & 7) == 0)
        Sparkle(ParticleX(p) + RandRange(-8, 8), ParticleY(p) + RandRange(-8, 8), colors[tWhich], 0, 16, 0, -64, 0);
    tTimer++;
}

void AoL_FxRelic(void)
{
    u8 taskId;
    s16 *data;
    u8 which = gSpecialVar_0x8008 <= 3 ? gSpecialVar_0x8008 : 0;
    s16 fromX = VarS(gSpecialVar_0x8004), fromY = VarS(gSpecialVar_0x8005);
    u8 i = sRelic[which];

    EnsureController(); // (a fresh controller starts with every relic FX_FREE)
    i = sRelic[which];
    if (i == FX_FREE || sP[i].spriteId == FX_FREE)
    {
        // PF_LOOP: a relic that just sits there mustn't hold up AoL_FxWait; and never part of the war's ambient
        u8 extra = sExtraFlags;
        struct FxParticle *p;
        sExtraFlags = 0;
        // which 3: the RED CHAIN, a triangle round the three relics, under them
        p = Spawn(which == 3 ? SH_CHAIN : SH_RELIC, fromX, fromY, PF_LOOP | (which == 3 ? PF_BEHIND : 0));
        sExtraFlags = extra;
        if (p == NULL)
            return;
        SetAnim(p, which == 3 ? 0 : which, 1, 4, FM_LOOP);
        p->frame0 = which == 3 ? 0 : which;
        sRelic[which] = p - sP;
    }
    if (gSpecialVar_0x8009 == 0)
        return; // just put it there
    taskId = NewEffect(Task_FxRelic, FALSE);
    if (taskId == TASK_NONE)
        return;
    data = gTasks[taskId].data;
    tWhich = which;
    tToX = VarS(gSpecialVar_0x8006);
    tToY = VarS(gSpecialVar_0x8007);
    tFrames = gSpecialVar_0x8009;
    tEnd = gSpecialVar_0x800A;
}

// special AoL_FxRelicClear: the relics are gone from the screen (end of the war, or a warp)
void AoL_FxRelicClear(void)
{
    u32 k;
    if (!FuncIsActiveTask(Task_FxController))
        return;
    for (k = 0; k < 4; k++)
    {
        if (sRelic[k] != FX_FREE)
            KillParticle(sRelic[k]);
        sRelic[k] = FX_FREE;
    }
}

#undef tWhich
#undef tToX
#undef tToY
#undef tFrames
#undef tEnd

// special AoL_FxStop: ends the loops (Psychic charging, falling sparkles...); they fade out on their own.
// VAR_0x8004 = 1 also clears everything still on screen at once (before a battle or a warp).
void AoL_FxStop(void)
{
    u32 i;

    if (!FuncIsActiveTask(Task_FxController))
        return;
    sStopLoops = TRUE;
    if (gSpecialVar_0x8004 == 1)
    {
        AmbResetAll();
        for (i = 0; i < FX_MAX_PARTICLES; i++)
            KillParticle(i);
        if (sTintTask != TASK_NONE && gTasks[sTintTask].isActive && gTasks[sTintTask].func == Task_FxTint)
            EndTint(sTintTask, TRUE);
    }
}

// ------------------------------------------------------------------ dizzy
// Dazed: three stars circle over a head, a swirl turns
// above them and the body sways a little, until that object is gone (caught, removed), the map changes, or
// AoL_FxStop. A loop effect: AoL_FxWait doesn't wait for it.
#define tX      data[1]
#define tY      data[2]
#define tLocal  data[3]
#define tMap    data[4]
#define tPart0  data[5]   // data[5..8]: the three stars and the swirl (particle indices)
#define DIZZY_PARTS 4

static void Task_FxDizzy(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u8 obj = GetObjectEventIdByLocalIdAndMap(tLocal, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
    bool32 gone = obj >= OBJECT_EVENTS_COUNT
               || tMap != (gSaveBlock1Ptr->location.mapGroup << 8 | gSaveBlock1Ptr->location.mapNum);
    u32 k;

    if (gone || sStopLoops)
    {
        if (!gone)
            gSprites[gObjectEvents[obj].spriteId].x2 = 0;
        for (k = 0; k < DIZZY_PARTS; k++)
            if (data[5 + k] >= 0)
                KillParticle(data[5 + k]);
        EndEffect(taskId);
        return;
    }
    for (k = 0; k < DIZZY_PARTS; k++)
    {
        struct FxParticle *p;
        s32 x, y;

        if (data[5 + k] < 0)
        {
            p = Spawn(SH_DIZZY, tX, tY, PF_AFFINE | PF_LOOP);
            if (p == NULL)
                continue;
            p->life = 0;
            p->fmode = FM_LOOP;
            p->frame0 = (k < 3) ? 0 : 2;
            p->nframes = (k < 3) ? 2 : 1;
            p->fdelay = 8 + k * 2;
            data[5 + k] = p - sP;
        }
        p = &sP[data[5 + k]];
        if (k < 3)
        {
            // round an ellipse over the head, a third of the way apart; bigger passing in front
            u8 a = (tTimer * 3 + k * 85) & 0xFF;
            x = tX + Cos(a, 15);
            y = tY + Sin(a, 5);
            p->scale = 196 + Sin(a, 60);
        }
        else
        {
            // the swirl bobs just above the stars and keeps turning
            x = tX;
            y = tY - 9 + Sin((tTimer * 4) & 0xFF, 2);
            p->scale = 236;
            p->rot -= 0x900;
        }
        p->x = x << 8;
        p->y = y << 8;
        p->vx = p->vy = 0;
    }
    // and the body sways, a pixel or two either way
    gSprites[gObjectEvents[obj].spriteId].x2 = Sin((tTimer * 2) & 0xFF, 2);
    tTimer++;
}

// special AoL_FxDizzy: 8004/8005 the point over the head, 8006 the dazed object's local id (on this map)
void AoL_FxDizzy(void)
{
    u8 taskId = NewEffect(Task_FxDizzy, TRUE);
    s16 *data = gTasks[taskId].data;
    if (taskId == TASK_NONE)
        return;
    u32 k;

    sStopLoops = FALSE;
    tX = VarS(gSpecialVar_0x8004);
    tY = VarS(gSpecialVar_0x8005);
    tLocal = gSpecialVar_0x8006;
    tMap = gSaveBlock1Ptr->location.mapGroup << 8 | gSaveBlock1Ptr->location.mapNum;
    for (k = 0; k < DIZZY_PARTS; k++)
        data[5 + k] = -1;
}

#undef tX
#undef tY
#undef tLocal
#undef tMap
#undef tPart0
#undef DIZZY_PARTS

// VAR_0x8004 = an object's local id (or OBJ_EVENT_ID_PLAYER). Sets VAR_0x8004 / VAR_0x8005 to the middle
// of the tile it stands on, in the map pixels the effects take, plus the nudge in VAR_0x8005 (signed,
// e.g. -8 for the body of a 32x32 Pokemon). For scenes whose positions depend on where the player is.
void AoL_FxObjectPoint(void)
{
    u8 id = GetObjectEventIdByLocalId(gSpecialVar_0x8004);
    s16 nudge = (s16)gSpecialVar_0x8005;

    if (id >= OBJECT_EVENTS_COUNT)
    {
        gSpecialVar_0x8004 = 0;
        gSpecialVar_0x8005 = 0;
        return;
    }
    gSpecialVar_0x8004 = (gObjectEvents[id].currentCoords.x - MAP_OFFSET) * 16 + 8;
    gSpecialVar_0x8005 = (gObjectEvents[id].currentCoords.y - MAP_OFFSET) * 16 + 8 + nudge;
}

// ====================================================================== the war all round you (test 107)
// (design note)
// multiple overworld battles happening all around. have the screen shake with sound effects every now and then. have
// keep the legendaries moves battling and keep this war in the map all happening all on and endless loop until youre
// finished with the final battle."
//
// AoLFx_WarAmbientFrame runs from AoLCrowd_Update every overworld frame while the war's crowd is up, so it stops by
// itself in battles, menus and warps, and needs no task slot of its own. It plays short exchanges between the fighters
// in sWarFights (src/data/aol_war_fights.h: a hero side and a villain side, each a crowd member or a character standing
// on a tile): the attacker steps in, its move flies across, the target flinches and sometimes answers. Every so often
// something goes off with a boom (and now and then a shake), lightning comes down on a fight, HO-OH's fire rains on
// the grunts from the sky (FLAG_AOL_WAR_HOOH_SKY), and while the trio and the titans are still out their moves go on
// at the top of the plaza (seen when the camera's up there; heard as a far-off cry when it isn't).
// All its particles are loop particles: AoL_FxWait never waits for them. It only starts something when there's room
// left for the scripts' own effects (particles, sprites and task slots), never during a fade or a battle's opening,
// and its sounds wait until no other sound effect or cry is playing.
// special AoL_WarAmbient: VAR_0x8004 = what to hold: 1 everything new, 2 the legendaries, 4 booms/shakes/sounds.
#include "aol_crowd.h"
#include "battle_transition.h"
#include "constants/flags.h"
#include "constants/vars.h"
#include "constants/species.h"

enum {
    WM_NONE,
    WM_FIRE, WM_WATER, WM_BUBBLE, WM_SHADOW, WM_ICE, WM_DRAGON, WM_PSYCHIC, WM_ELECTRIC, WM_ROCK, WM_POISON,
    WM_PHYSICAL, WM_SLASH, WM_STOMP, WM_LEAF,
    // not between fighters
    WM_SKYBOLT, WM_SACREDFIRE, WM_ERUPTION, WM_RINGS, WM_REND,
};

struct AoLWarFight
{
    u8 ax, ay;        // the hero side's fighter (a person or a Pokemon), map tile
    u8 tx, ty;        // the villain side's
    u8 moveA, moveT;  // the hero's move, and the villain's answer (WM_NONE: never answers)
    u8 bigA, bigT;    // 1 = a 64x64 sprite (aimed at its body, higher up)
    u8 fromRound, untilRound; // VAR_AOL_WAR_SCENE (untilRound 0 = no end)
};

#include "data/aol_war_fights.h"

#define AMB_SLOTS        3   // exchanges at once
#define AMB_MAX_PARTS    12  // ambient particles alive at once
#define AMB_FREE_PARTS   16  // particle slots always left for the scripts
#define AMB_FREE_TASKS   5   // task slots always left for the scripts
#define AMB_HOLD_ALL     1
#define AMB_HOLD_LEGENDS 2
#define AMB_HOLD_LOUD    4

struct AmbExchange
{
    u8 move;            // WM_*, WM_NONE = free slot
    u8 aSpr, tSpr;      // sprites that step in / flinch (MAX_SPRITES = none)
    u8 ax, ay, tx, ty;  // their tiles (to check the crowd hasn't swapped the sprite)
    u8 answer;          // the move the target answers with afterwards (WM_NONE = none)
    s8 dir;             // +1: the target is to the right
    s16 fx, fy, gx, gy; // from / to, map px
    s16 t;              // frames since it started (negative: waiting to start)
    u8 travel;
    bool8 loud;
};

static EWRAM_DATA struct AmbExchange sAmbX[AMB_SLOTS] = {0};
static EWRAM_DATA u16 sAmbNext[5] = {0}; // frames until the next: exchange, boom, sky strike, HO-OH, legendary
static EWRAM_DATA u8 sAmbHold = 0;
static EWRAM_DATA u16 sAmbFrame = 0;

enum { AN_EXCHANGE, AN_BOOM, AN_SKY, AN_HOOH, AN_LEGEND };

static u32 FreeTaskSlots(void)
{
    u32 i, n = 0;

    for (i = 0; i < NUM_TASKS; i++)
    {
        if (!gTasks[i].isActive)
            n++;
    }
    return n;
}

static u32 CountParticles(u8 flagMask)
{
    u32 i, n = 0;

    for (i = 0; i < FX_MAX_PARTICLES; i++)
    {
        if (sP[i].spriteId != FX_FREE && (flagMask == 0 || (sP[i].flags & flagMask)))
            n++;
    }
    return n;
}

// is there room to start something without eating what the scripts need?
static bool32 AmbRoom(u32 partsWanted)
{
    if (FreeTaskSlots() < AMB_FREE_TASKS && !FuncIsActiveTask(Task_FxController))
        return FALSE;
    if (FreeTaskSlots() < AMB_FREE_TASKS - 1)
        return FALSE;
    if (CountParticles(PF_AMBIENT) + partsWanted > AMB_MAX_PARTS)
        return FALSE;
    if (FX_MAX_PARTICLES - CountParticles(0) < AMB_FREE_PARTS + partsWanted)
        return FALSE;
    if (FreeSpriteCount() <= FX_SPRITE_RESERVE + 6 + partsWanted)
        return FALSE;
    return TRUE;
}

// a fighter on tile (x, y): a crowd member's sprite, or a character standing there, or MAX_SPRITES
static u8 FighterSprite(s32 x, s32 y)
{
    u32 i;
    u8 sprite = AoLCrowd_SpriteAt(x, y);

    if (sprite != MAX_SPRITES)
        return sprite;
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *obj = &gObjectEvents[i];
        if (obj->active && !obj->invisible && !obj->isPlayer
         && obj->currentCoords.x - MAP_OFFSET == x && obj->currentCoords.y - MAP_OFFSET == y
         && obj->spriteId < MAX_SPRITES)
            return obj->spriteId;
    }
    return MAX_SPRITES;
}

static bool32 FighterStillThere(u8 sprite, s32 x, s32 y)
{
    if (sprite >= MAX_SPRITES || !gSprites[sprite].inUse)
        return FALSE;
    if (AoLCrowd_IsSpriteAt(sprite, x, y))
        return TRUE;
    return FighterSprite(x, y) == sprite;
}

static void AmbPlaySE(u16 se)
{
    if ((sAmbHold & AMB_HOLD_LOUD) || IsSEPlaying() || IsCryPlaying())
        return;
    PlaySE(se);
}

static void AmbShake(u8 amp, u8 count)
{
    u8 taskId;

    if ((sAmbHold & AMB_HOLD_LOUD) || FuncIsActiveTask(Task_FxShake) || FreeTaskSlots() < AMB_FREE_TASKS)
        return;
    taskId = NewEffect(Task_FxShake, TRUE); // a loop effect: AoL_FxWait doesn't wait for it
    if (taskId == TASK_NONE)
        return;
    gTasks[taskId].data[1] = amp;
    gTasks[taskId].data[2] = count;
    gTasks[taskId].data[3] = 2;
    SetCameraPanningCallback(NULL);
}

// a small hit (no OAM matrix: there are only 32)
static void AmbHit(s32 x, s32 y, bool32 dark)
{
    struct FxParticle *p = Spawn(dark ? SH_IMPACT_DARK : SH_IMPACT, x, y, 0);
    if (p == NULL)
        return;
    p->life = 12;
    SetAnim(p, 0, 3, 4, FM_ONCE);
}

static const u8 sMoveSheet[] = {
    [WM_FIRE] = SH_FIRE, [WM_WATER] = SH_WATER, [WM_BUBBLE] = SH_BUBBLE, [WM_SHADOW] = SH_WISP, [WM_ICE] = SH_DIAMOND,
    [WM_DRAGON] = SH_DRAGON, [WM_PSYCHIC] = SH_PSYWAVE, [WM_ELECTRIC] = SH_SPARK, [WM_ROCK] = SH_ROCK,
    [WM_POISON] = SH_WISP, [WM_LEAF] = SH_SLASH, [WM_SACREDFIRE] = SH_FIRE,
};

static const u16 sMoveSE[] = {
    [WM_FIRE] = SE_M_EMBER, [WM_WATER] = SE_M_BUBBLE2, [WM_BUBBLE] = SE_M_BUBBLE, [WM_SHADOW] = SE_M_FAINT_ATTACK,
    [WM_ICE] = SE_M_ICY_WIND, [WM_DRAGON] = SE_M_DRAGON_RAGE, [WM_PSYCHIC] = SE_M_PSYBEAM,
    [WM_ELECTRIC] = SE_M_THUNDERBOLT, [WM_ROCK] = SE_M_ROCK_THROW, [WM_POISON] = SE_M_TOXIC,
    [WM_PHYSICAL] = SE_M_COMET_PUNCH, [WM_SLASH] = SE_M_CUT, [WM_STOMP] = SE_M_STRENGTH, [WM_LEAF] = SE_M_RAZOR_WIND,
};

static bool32 IsProjectile(u8 move)
{
    return move >= WM_FIRE && move <= WM_POISON;
}

// what's left of the hit: a few bits of the move scattering
static void AmbHitBurst(u8 move, s32 x, s32 y)
{
    switch (move)
    {
    case WM_FIRE:
    case WM_SACREDFIRE:
        BurstOut(x, y, SH_FIRE, 4, 300, 14, 0);
        break;
    case WM_WATER:
    case WM_BUBBLE:
        BurstOut(x, y, SH_WATER, 4, 320, 14, 0);
        break;
    case WM_ICE:
        BurstOut(x, y, SH_DIAMOND, 4, 300, 14, 0);
        break;
    case WM_ELECTRIC:
        BurstOut(x, y, SH_SPARK, 4, 380, 12, 0);
        break;
    case WM_PSYCHIC:
        BurstOut(x, y, SH_SPARKLE_PINK, 3, 300, 14, 0);
        break;
    case WM_SHADOW:
    case WM_POISON:
        BurstOut(x, y, SH_WISP, 4, 280, 16, 0);
        break;
    case WM_ROCK:
    case WM_STOMP:
        BurstOut(x, y + 8, SH_SMOKE, 4, 260, 18, 0);
        break;
    default:
        BurstOut(x, y, SH_SPARKLE_GOLD, 3, 320, 12, 0);
        break;
    }
}

// a fighter's body point: a person or 32x32 Pokemon (x, y, 8, 0); a 64x64 one (x, y, 8, -16)
static void FighterPoint(s32 tx, s32 ty, bool32 big, s16 *x, s16 *y)
{
    *x = tx * 16 + 8;
    *y = ty * 16 + (big ? -16 : 0);
}

static struct AmbExchange *FreeSlot(void)
{
    u32 i;

    for (i = 0; i < AMB_SLOTS; i++)
    {
        if (sAmbX[i].move == WM_NONE)
            return &sAmbX[i];
    }
    return NULL;
}

static void EndSlot(struct AmbExchange *x)
{
    if (x->aSpr < MAX_SPRITES && FighterStillThere(x->aSpr, x->ax, x->ay))
        gSprites[x->aSpr].x2 = 0;
    if (x->tSpr < MAX_SPRITES && FighterStillThere(x->tSpr, x->tx, x->ty))
    {
        gSprites[x->tSpr].x2 = 0;
        gSprites[x->tSpr].invisible = FALSE;
    }
    x->move = WM_NONE;
}

static void StartFight(struct AmbExchange *x, const struct AoLWarFight *f, bool32 heroFirst)
{
    u8 aSpr = FighterSprite(f->ax, f->ay), tSpr = FighterSprite(f->tx, f->ty);

    memset(x, 0, sizeof(*x));
    if (heroFirst)
    {
        x->move = f->moveA;
        x->answer = f->moveT;
        x->aSpr = aSpr; x->ax = f->ax; x->ay = f->ay;
        x->tSpr = tSpr; x->tx = f->tx; x->ty = f->ty;
        FighterPoint(f->ax, f->ay, f->bigA, &x->fx, &x->fy);
        FighterPoint(f->tx, f->ty, f->bigT, &x->gx, &x->gy);
    }
    else
    {
        x->move = f->moveT;
        x->answer = f->moveA;
        x->aSpr = tSpr; x->ax = f->tx; x->ay = f->ty;
        x->tSpr = aSpr; x->tx = f->ax; x->ty = f->ay;
        FighterPoint(f->tx, f->ty, f->bigT, &x->fx, &x->fy);
        FighterPoint(f->ax, f->ay, f->bigA, &x->gx, &x->gy);
    }
    x->dir = (x->gx > x->fx) ? 1 : (x->gx < x->fx) ? -1 : 0;
    x->travel = (abs(x->gx - x->fx) + abs(x->gy - x->fy)) / 3;
    if (x->travel < 8)
        x->travel = 8;
    if (x->travel > 22)
        x->travel = 22;
    x->loud = (Random() % 3) == 0;
}

// A fight plays when at least one side is on the screen (and actually there), and the other side is either on the
// screen too or just past its edge: a move can fly in from, or out to, someone the camera can't see.
static bool32 FightLive(const struct AoLWarFight *f, u16 round)
{
    s32 ax = f->ax * 16 + 8, ay = f->ay * 16 + (f->bigA ? -16 : 0);
    s32 tx = f->tx * 16 + 8, ty = f->ty * 16 + (f->bigT ? -16 : 0);
    bool32 aIn = AoL_MapPixelInView(ax, ay, 4), tIn = AoL_MapPixelInView(tx, ty, 4);

    if (round < f->fromRound || (f->untilRound && round >= f->untilRound))
        return FALSE;
    if (!aIn && !tIn)
        return FALSE;
    if (aIn && FighterSprite(f->ax, f->ay) == MAX_SPRITES)
        return FALSE;
    if (tIn && FighterSprite(f->tx, f->ty) == MAX_SPRITES)
        return FALSE;
    if (!aIn && !AoL_MapPixelInView(ax, ay, -40))
        return FALSE;
    if (!tIn && !AoL_MapPixelInView(tx, ty, -40))
        return FALSE;
    return TRUE;
}

// a fight on the screen right now, picked at random (NULL if none)
static const struct AoLWarFight *PickFight(u16 round)
{
    u32 tries, start = Random() % ARRAY_COUNT(sWarFights);

    for (tries = 0; tries < ARRAY_COUNT(sWarFights); tries++)
    {
        const struct AoLWarFight *f = &sWarFights[(start + tries) % ARRAY_COUNT(sWarFights)];
        if (f->moveA == WM_NONE && f->moveT == WM_NONE)
            continue;
        if (FightLive(f, round))
            return f;
    }
    return NULL;
}

static bool32 FighterBusy(s32 x, s32 y)
{
    u32 i;

    for (i = 0; i < AMB_SLOTS; i++)
    {
        if (sAmbX[i].move != WM_NONE
         && ((sAmbX[i].ax == x && sAmbX[i].ay == y) || (sAmbX[i].tx == x && sAmbX[i].ty == y)))
            return TRUE;
    }
    return FALSE;
}

// one frame of an exchange between two fighters
static void RunFight(struct AmbExchange *x)
{
    s32 t = x->t, hit;
    bool32 aOk = FighterStillThere(x->aSpr, x->ax, x->ay), tOk = FighterStillThere(x->tSpr, x->tx, x->ty);

    if (t < 0)
    {
        x->t++;
        return;
    }
    if (!aOk && !tOk)
    {
        // the camera's moved on and both have gone from the screen
        x->move = WM_NONE;
        return;
    }
    hit = IsProjectile(x->move) ? 4 + x->travel : 5;
    // the attacker steps in and back
    if (aOk)
    {
        static const s8 sStep[] = {1, 2, 3, 3, 3, 2, 2, 1, 1, 0};
        static const s8 sLunge[] = {2, 4, 6, 7, 6, 4, 2, 1, 0, 0};
        const s8 *step = IsProjectile(x->move) ? sStep : sLunge;
        gSprites[x->aSpr].x2 = (t < 10) ? step[t] * x->dir : 0;
    }
    if (t == 0 && x->loud && x->move < ARRAY_COUNT(sMoveSE) && sMoveSE[x->move])
        AmbPlaySE(sMoveSE[x->move]);
    // the move on its way
    if (IsProjectile(x->move) && t >= 2 && t < 10 && (t & 1) == 0)
    {
        struct FxParticle *p;
        s32 jx = RandRange(-3, 3), jy = RandRange(-3, 3);
        p = Spawn(sMoveSheet[x->move], x->fx + x->dir * 6 + jx, x->fy + jy, (x->dir < 0) ? PF_HFLIP : 0);
        if (p != NULL)
        {
            p->life = x->travel;
            AimParticle(p, x->gx - (x->fx + x->dir * 6) - jx, x->gy - x->fy - jy, x->travel);
            if (x->move == WM_ROCK)
            {
                p->vy -= Q8(2);
                p->ay = Q8(4) / x->travel;
            }
            SetAnim(p, 0, sSheets[sMoveSheet[x->move]].frames, 3, (x->move == WM_ELECTRIC) ? FM_RANDOM : FM_LOOP);
        }
    }
    // the hit
    if (t == hit)
    {
        if (x->move == WM_SLASH || x->move == WM_LEAF)
        {
            struct FxParticle *p = Spawn(SH_SLASH, x->gx, x->gy, (x->dir < 0) ? PF_HFLIP : 0);
            if (p != NULL)
            {
                p->life = 12;
                SetAnim(p, 0, 2, 4, FM_ONCE);
            }
        }
        AmbHit(x->gx, x->gy, x->move == WM_SHADOW || x->move == WM_POISON);
        AmbHitBurst(x->move, x->gx, x->gy);
        if (x->move == WM_STOMP)
        {
            AmbShake(1, 6);
            AmbPlaySE(SE_M_STRENGTH);
        }
    }
    // the target flinches back and flickers
    if (tOk && t >= hit && t < hit + 10)
    {
        s32 k = t - hit;
        gSprites[x->tSpr].x2 = (k < 6) ? x->dir * ((k & 1) ? 1 : 2) : 0;
        gSprites[x->tSpr].invisible = (k < 6) && (k & 1);
    }
    if (t >= hit + 12)
    {
        u8 answer = x->answer;
        EndSlot(x);
        // and sometimes it answers back
        if (answer != WM_NONE && (Random() & 1) && tOk && aOk)
        {
            struct AmbExchange old = *x;
            x->move = answer;
            x->answer = WM_NONE;
            x->aSpr = old.tSpr; x->ax = old.tx; x->ay = old.ty;
            x->tSpr = old.aSpr; x->tx = old.ax; x->ty = old.ay;
            x->fx = old.gx; x->fy = old.gy;
            x->gx = old.fx; x->gy = old.fy;
            x->dir = -old.dir;
            x->loud = (Random() % 3) == 0;
            x->t = -RandRange(6, 16);
        }
        return;
    }
    x->t++;
}

// lightning out of the sky onto (gx, gy), or HO-OH's fire raining down from above the screen onto it
static void RunSkyStrike(struct AmbExchange *x)
{
    s32 t = x->t;

    if (x->move == WM_SKYBOLT)
    {
        s32 segs = x->travel;
        if (t == 0)
        {
            s32 i, top = x->gy - 27 - 32 * (segs - 1);
            for (i = 0; i < segs; i++)
            {
                struct FxParticle *p = Spawn(SH_BOLT, x->gx, top + 16 + 32 * i, PF_FLICKER | ((Random() & 1) ? PF_HFLIP : 0));
                if (p == NULL)
                    continue;
                p->delay = i;
                p->life = 20;
                if (i == segs - 1)
                    SetAnim(p, 3, 1, 4, FM_LOOP);
                else
                    SetAnim(p, 0, 3, 3, FM_RANDOM);
            }
            AmbPlaySE(SE_THUNDER);
        }
        else if (t == segs + 1)
        {
            AmbHit(x->gx, x->gy, FALSE);
            BurstOut(x->gx, x->gy, SH_SPARK, 5, 480, 14, 0);
            if (Random() & 1)
                AmbShake(2, 6);
        }
        else if (t > segs + 24)
        {
            x->move = WM_NONE;
            return;
        }
    }
    else // WM_SACREDFIRE
    {
        if (t == 0)
        {
            if (!(sAmbHold & AMB_HOLD_LOUD) && !IsCryPlaying() && !IsSEPlaying())
                PlayCry_NormalNoDucking(SPECIES_HO_OH, 0, 90, 10);
        }
        if (t >= 4 && t < 20 && (t & 1) == 0)
        {
            s32 jx = RandRange(-6, 6);
            struct FxParticle *p = Spawn(SH_FIRE, x->fx + jx, x->fy, 0);
            if (p != NULL)
            {
                p->life = 22;
                AimParticle(p, x->gx - x->fx - jx + RandRange(-8, 8), x->gy - x->fy, 22);
                SetAnim(p, 0, 4, 3, FM_LOOP);
            }
        }
        if (t == 4)
            AmbPlaySE(SE_M_SACRED_FIRE);
        if (t == 26)
        {
            Explosion(x->gx, x->gy, 0, 256);
            BurstOut(x->gx, x->gy, SH_FIRE, 5, 360, 16, 0);
            AmbShake(2, 6);
        }
        if (t > 60)
        {
            x->move = WM_NONE;
            return;
        }
    }
    x->t++;
}

// the trio and the titans, while they're both still out (points from WarClash in the script)
struct AmbLegendMove { u8 move; u8 fx, fy; s8 fox, foy; u8 tx, ty; s8 tox, toy; u16 species; };
static const struct AmbLegendMove sLegendMoves[] = {
    {WM_ERUPTION, 17, 12,  8,   4, 17,  9, 8, -25, SPECIES_GROUDON},          // Earth Power on DIALGA
    {WM_WATER,    27, 12,  8, -44, 27,  9, 8, -58, SPECIES_KYOGRE},           // Hydro Pump on PALKIA
    {WM_DRAGON,   22, 12,  8, -68, 22,  8, 8, -61, SPECIES_RAYQUAZA},         // Dragon Pulse on GIRATINA
    {WM_RINGS,    17,  9,  8, -64, 17, 12, 8, -32, SPECIES_DIALGA},           // Roar of Time on GROUDON
    {WM_REND,     27,  9,  8, -64, 27, 12, 8, -32, SPECIES_PALKIA},           // Spacial Rend on KYOGRE
    {WM_SHADOW,   22,  8,  8, -64, 22, 12, 8, -32, SPECIES_GIRATINA_ORIGIN},  // Shadow Force on RAYQUAZA
};

static void RunLegend(struct AmbExchange *x)
{
    s32 t = x->t;

    if (x->move == WM_WATER || x->move == WM_DRAGON || x->move == WM_SHADOW)
    {
        if (t < 24 && (t & 1) == 0)
        {
            struct FxParticle *p = Spawn(sMoveSheet[x->move], x->fx + RandRange(-4, 4), x->fy + RandRange(-4, 4), 0);
            if (p != NULL)
            {
                p->life = x->travel;
                AimParticle(p, x->gx - x->fx, x->gy - x->fy, x->travel);
                SetAnim(p, 0, sSheets[sMoveSheet[x->move]].frames, 3, FM_LOOP);
            }
        }
        if (t == x->travel + 4)
        {
            AmbHit(x->gx, x->gy, x->move == WM_SHADOW);
            AmbHitBurst(x->move, x->gx, x->gy);
        }
        if (t > x->travel + 30)
            x->move = WM_NONE;
    }
    else if (x->move == WM_ERUPTION)
    {
        if (t == 0)
            AmbPlaySE(SE_M_EARTHQUAKE);
        if (t == 6 || t == 14 || t == 22)
        {
            struct FxParticle *p = Spawn(SH_ERUPTION, x->gx + RandRange(-10, 10), x->gy, 0);
            if (p != NULL)
            {
                p->life = 18;
                SetAnim(p, 0, 3, 6, FM_ONCE);
            }
            BurstOut(x->gx, x->gy - 8, SH_ROCK, 3, 420, 16, 0);
        }
        if (t == 8)
            AmbShake(2, 8);
        if (t > 50)
            x->move = WM_NONE;
    }
    else if (x->move == WM_RINGS)
    {
        if (t == 0 || t == 8)
            Ring(x->gx, x->gy, FXC_BLUE, FALSE, FALSE, 20, 0);
        if (t == 10)
            BurstOut(x->gx, x->gy, SH_DIAMOND, 4, 360, 16, 0);
        if (t > 40)
            x->move = WM_NONE;
    }
    else // WM_REND
    {
        if (t == 0 || t == 6)
        {
            struct FxParticle *p = Spawn(SH_SLASH, x->gx + RandRange(-8, 8), x->gy + RandRange(-8, 8), (t & 2) ? PF_HFLIP : 0);
            if (p != NULL)
            {
                p->life = 14;
                SetAnim(p, 0, 2, 5, FM_ONCE);
            }
        }
        if (t == 8)
            AmbHit(x->gx, x->gy, FALSE);
        if (t > 36)
            x->move = WM_NONE;
    }
    x->t++;
}

static bool32 LegendsOut(void)
{
    return !FlagGet(FLAG_AOL_HIDE_WAR_TRIO) && !FlagGet(FLAG_AOL_HIDE_WAR_TITANS) && !(sAmbHold & AMB_HOLD_LEGENDS);
}

static void TryLegend(void)
{
    const struct AmbLegendMove *m = &sLegendMoves[Random() % ARRAY_COUNT(sLegendMoves)];
    s32 fx = m->fx * 16 + m->fox, fy = m->fy * 16 + m->foy, gx = m->tx * 16 + m->tox, gy = m->ty * 16 + m->toy;
    struct AmbExchange *x;

    if (AoL_MapPixelInView(gx, gy, 0) || AoL_MapPixelInView(fx, fy, 0))
    {
        // up on the screen: the move itself
        if ((x = FreeSlot()) == NULL || !AmbRoom(8))
            return;
        memset(x, 0, sizeof(*x));
        x->move = m->move;
        x->fx = fx; x->fy = fy; x->gx = gx; x->gy = gy;
        x->aSpr = x->tSpr = MAX_SPRITES;
        x->travel = (abs(gx - fx) + abs(gy - fy)) / 3 + 6;
        x->ax = 0xFF; // marks a legendary's move
        if (!(sAmbHold & AMB_HOLD_LOUD) && !IsCryPlaying() && !IsSEPlaying() && (Random() & 1))
            PlayCry_NormalNoDucking(m->species, 0, 100, 10);
    }
    else if (!(sAmbHold & AMB_HOLD_LOUD) && !IsCryPlaying() && !IsSEPlaying())
    {
        // out of sight up the plaza: a cry carries down to you, and the ground shakes a little
        PlayCry_NormalNoDucking(m->species, 0, 70, 10);
        AmbShake(1, 8);
    }
}

// a boom: by a fight on the screen if there is one, else somewhere off by the edge (the war beyond the screen)
static void TryBoom(u16 round)
{
    const struct AoLWarFight *f = PickFight(round);
    s32 x, y, l, r, t, b;

    if (!AmbRoom(5))
        return;
    if (f != NULL)
    {
        x = f->tx * 16 + 8 + RandRange(-10, 10);
        y = f->ty * 16 + RandRange(-6, 8);
    }
    else
    {
        AoL_GetViewRect(&l, &r, &t, &b);
        switch (Random() % 3)
        {
        case 0:
            x = l + RandRange(8, 28);
            y = RandRange(t + 40, b - 16);
            break;
        case 1:
            x = r - RandRange(8, 28);
            y = RandRange(t + 40, b - 16);
            break;
        default:
            x = RandRange(l + 16, r - 16);
            y = b - RandRange(6, 18);
            break;
        }
    }
    Explosion(x, y, 0, RandRange(208, 288));
    if (Random() % 5 < 3)
        AmbShake(2, RandRange(6, 10));
    AmbPlaySE((Random() & 1) ? SE_M_EXPLOSION : SE_M_SELF_DESTRUCT);
}

static void TrySkyStrike(u16 round, bool32 hooh)
{
    const struct AoLWarFight *f = PickFight(round);
    struct AmbExchange *x;
    s32 l, r, t, b;

    // (design note) A bolt out of the
    // sky lands on the villain of whatever fight it picks, so it looked like the hero there had thrown it. Lightning
    // now only comes down on a fight whose hero side really has an Electric move (and HO-OH's fire on any).
    if (!hooh)
    {
        u32 tries;
        for (tries = 0; f != NULL && f->moveA != WM_ELECTRIC && tries < 8; tries++)
            f = PickFight(round);
        if (f != NULL && f->moveA != WM_ELECTRIC)
            return;
    }

    if (f == NULL || (x = FreeSlot()) == NULL || !AmbRoom(hooh ? 10 : 7)
     || !AoL_MapPixelInView(f->tx * 16 + 8, f->ty * 16 + 4, 8))
        return;
    memset(x, 0, sizeof(*x));
    x->aSpr = x->tSpr = MAX_SPRITES;
    x->gx = f->tx * 16 + 8;
    x->gy = f->ty * 16 + 4;
    AoL_GetViewRect(&l, &r, &t, &b);
    if (hooh)
    {
        x->move = WM_SACREDFIRE;
        x->fx = x->gx + ((Random() & 1) ? -56 : 56);
        x->fy = t - 12;
    }
    else
    {
        x->move = WM_SKYBOLT;
        x->travel = (x->gy - t) / 32 + 1;
        if (x->travel > 5)
            x->travel = 5;
        if (x->travel < 2)
            x->travel = 2;
    }
    x->ax = 0xFE; // marks a strike from the sky
}

static void AmbResetAll(void)
{
    u32 i;

    for (i = 0; i < AMB_SLOTS; i++)
    {
        if (sAmbX[i].move != WM_NONE && sAmbX[i].ax < 0xFE)
            EndSlot(&sAmbX[i]);
        sAmbX[i].move = WM_NONE;
    }
}

void AoLFx_WarAmbientFrame(void)
{
    u32 i;
    u16 round = VarGet(VAR_AOL_WAR_SCENE), war = VarGet(VAR_AOL_WAR);
    bool32 on = (round >= 2 && round <= 4 && war >= 1 && war <= 6);

    // the running exchanges first (they stop on their own when their fighters leave the screen)
    for (i = 0; i < AMB_SLOTS; i++)
    {
        struct AmbExchange *x = &sAmbX[i];
        if (x->move == WM_NONE)
            continue;
        sExtraFlags = PF_LOOP | PF_AMBIENT;
        if (x->ax == 0xFF)
            RunLegend(x);
        else if (x->ax == 0xFE)
            RunSkyStrike(x);
        else
            RunFight(x);
        sExtraFlags = 0;
    }
    if (!on || (sAmbHold & AMB_HOLD_ALL) || gPaletteFade.active || gPaletteFade.y != 0
     || AoL_BattleTransitionRunning() || !AoLCrowd_WarActive())
        return;
    sAmbFrame++;
    for (i = 0; i < ARRAY_COUNT(sAmbNext); i++)
    {
        if (sAmbNext[i])
            sAmbNext[i]--;
    }
    sExtraFlags = PF_LOOP | PF_AMBIENT;
    if (sAmbNext[AN_EXCHANGE] == 0)
    {
        struct AmbExchange *x = FreeSlot();
        const struct AoLWarFight *f = PickFight(round);
        sAmbNext[AN_EXCHANGE] = RandRange(14, 40);
        if (x != NULL && f != NULL && !FighterBusy(f->ax, f->ay) && !FighterBusy(f->tx, f->ty) && AmbRoom(6))
        {
            bool32 heroFirst = (f->moveT == WM_NONE) || (f->moveA != WM_NONE && (Random() & 1));
            StartFight(x, f, heroFirst);
        }
    }
    if (sAmbNext[AN_BOOM] == 0)
    {
        sAmbNext[AN_BOOM] = RandRange(150, 360);
        if (!(sAmbHold & AMB_HOLD_LOUD))
            TryBoom(round);
    }
    if (sAmbNext[AN_SKY] == 0)
    {
        sAmbNext[AN_SKY] = RandRange(360, 720);
        TrySkyStrike(round, FALSE);
    }
    if (sAmbNext[AN_HOOH] == 0)
    {
        sAmbNext[AN_HOOH] = RandRange(540, 960);
        if (FlagGet(FLAG_AOL_WAR_HOOH_SKY))
            TrySkyStrike(round, TRUE);
    }
    if (sAmbNext[AN_LEGEND] == 0)
    {
        sAmbNext[AN_LEGEND] = RandRange(200, 420);
        if (LegendsOut())
            TryLegend();
    }
    sExtraFlags = 0;
}

// special AoL_WarAmbient: VAR_0x8004 = what to hold (AMB_HOLD_*; 0 = everything on). Holding everything also ends
// the exchanges going on now (a fighter mid-step is put back).
void AoL_WarAmbient(void)
{
    sAmbHold = gSpecialVar_0x8004;
    if (sAmbHold & AMB_HOLD_ALL)
        AmbResetAll();
}

// ====================================================================== the raids (test 188)
// (design note)
// enemy teams." While the war is on, every gym city has its Gym Leader's Pokemon and two grunts' Pokemon standing
// off as real characters (map objects, FLAG_AOL_HIDE_RAIDS; tools/aol188/raids.py). This trades moves between them
// with the war's own exchanges (RunFight above): a step in, the move across, the flinch, sometimes an answer. No
// booms, shakes or sky strikes: it's a street fight, not the summit. Called every overworld frame (overworld.c).
struct AoLRaidFight
{
    u16 map;
    struct AoLWarFight f;
};

#include "data/aol_raid_fights.h"

static EWRAM_DATA u16 sRaidMap = 0;  // the map the running exchanges belong to (0 = none running)
static EWRAM_DATA u16 sRaidNext = 0; // frames until the next exchange may start

static bool32 RaidFightLive(const struct AoLWarFight *f)
{
    s32 ax = f->ax * 16 + 8, ay = f->ay * 16 + (f->bigA ? -16 : 0);
    s32 tx = f->tx * 16 + 8, ty = f->ty * 16;

    return AoL_MapPixelInView(ax, ay, 4) && AoL_MapPixelInView(tx, ty, 4)
        && FighterSprite(f->ax, f->ay) != MAX_SPRITES && FighterSprite(f->tx, f->ty) != MAX_SPRITES;
}

void AoLFx_RaidAmbientFrame(void)
{
    u32 i, start;
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    bool32 on = !FlagGet(FLAG_AOL_HIDE_RAIDS);

    if (sRaidMap == 0 && !on)
        return;
    if (sRaidMap != 0 && sRaidMap != map)
    {
        // you've left the city: its fighters went with it
        for (i = 0; i < AMB_SLOTS; i++)
            sAmbX[i].move = WM_NONE;
        sRaidMap = 0;
    }
    if (AoLCrowd_WarActive())
        return; // SPEAR PILLAR's own war has the exchanges
    if (sRaidMap == map)
    {
        bool32 any = FALSE;
        for (i = 0; i < AMB_SLOTS; i++)
        {
            if (sAmbX[i].move == WM_NONE)
                continue;
            sExtraFlags = PF_LOOP | PF_AMBIENT;
            RunFight(&sAmbX[i]);
            sExtraFlags = 0;
            any = TRUE;
        }
        if (!any)
            sRaidMap = 0;
    }
    if (!on || gPaletteFade.active || gPaletteFade.y != 0 || AoL_BattleTransitionRunning())
        return;
    if (sRaidNext != 0)
    {
        sRaidNext--;
        return;
    }
    sRaidNext = RandRange(16, 44);
    start = Random() % ARRAY_COUNT(sRaidFights);
    for (i = 0; i < ARRAY_COUNT(sRaidFights); i++)
    {
        const struct AoLRaidFight *rf = &sRaidFights[(start + i) % ARRAY_COUNT(sRaidFights)];
        struct AmbExchange *x;

        if (rf->map != map || !RaidFightLive(&rf->f))
            continue;
        if (FighterBusy(rf->f.ax, rf->f.ay) || FighterBusy(rf->f.tx, rf->f.ty))
            continue;
        x = FreeSlot();
        if (x == NULL)
            return;
        // the effects' own counts are only good while their controller runs (before the first effect since power-on
        // they read as "full")
        if (!FuncIsActiveTask(Task_FxController))
            EnsureController();
        if (!AmbRoom(6))
            return;
        StartFight(x, &rf->f, Random() & 1);
        sRaidMap = map;
        return;
    }
}

// ====================================================================== shooting star (test 138)
// the author (Jirachi): from Steven's grave you see a meteor shoot across the sky toward Meteor Falls.
// A bright head of gold sparkles runs from one point to the other over `frames`, leaving a fading trail.
// special AoL_FxShootingStar: 8004/8005 from, 8006/8007 to, 8008 frames (0 = 90), 8009 colour of the trail
// (FXC_*; 0 = white)
#define tFromX  data[1]
#define tFromY  data[2]
#define tToX    data[3]
#define tToY    data[4]
#define tFrames data[5]
#define tColor  data[6]

static void Task_FxShootingStar(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 x, y;

    if (tTimer > tFrames)
    {
        EndEffect(taskId);
        return;
    }
    x = tFromX + (tToX - tFromX) * tTimer / tFrames;
    y = tFromY + (tToY - tFromY) * tTimer / tFrames;
    // the head: a tight knot of short-lived gold sparkles
    Sparkle(x + RandRange(-2, 2), y + RandRange(-2, 2), FXC_GOLD, 0, 5, 0, 0, 0);
    // the tail: sparkles left behind that drift a little and blink out
    if (tTimer % 2 == 0)
        Sparkle(x + RandRange(-3, 3), y + RandRange(-3, 3), tColor, 0, 14 + RandRange(0, 8),
                RandRange(-8, 8), RandRange(4, 16), PF_BLINK);
    tTimer++;
}

void AoL_FxShootingStar(void)
{
    u8 taskId = NewEffect(Task_FxShootingStar, FALSE);
    s16 *data = gTasks[taskId].data;
    if (taskId == TASK_NONE)
        return;

    tFromX = VarS(gSpecialVar_0x8004);
    tFromY = VarS(gSpecialVar_0x8005);
    tToX = VarS(gSpecialVar_0x8006);
    tToY = VarS(gSpecialVar_0x8007);
    tFrames = gSpecialVar_0x8008 ? gSpecialVar_0x8008 : 90;
    tColor = gSpecialVar_0x8009 ? gSpecialVar_0x8009 : FXC_WHITE;
}

#undef tFromX
#undef tFromY
#undef tToX
#undef tToY
#undef tFrames
#undef tColor

// special AoL_FxPointAtPlayer (test 138): 8004/8005 = the middle of the player's tile in effect coordinates, for
// effects that play wherever you happen to be standing (the AZURE FLUTE calling)
void AoL_FxPointAtPlayer(void)
{
    gSpecialVar_0x8004 = gSaveBlock1Ptr->pos.x * 16 + 8;
    gSpecialVar_0x8005 = gSaveBlock1Ptr->pos.y * 16;
}
