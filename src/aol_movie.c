#include "global.h"
#include "aol_movie.h"
#include "gba/m4a_internal.h"
#include "bg.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "main.h"
#include "four_regions.h"
#include "m4a.h"
#include "malloc.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "title_screen.h"
#include "trig.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Age of Legends, test 194 (the author, after approving the intro and credits videos:
// "Sweet those both look perfect now put them in the game").
//
// A GBA can't play a video file, so both are "display list movies": a byte stream that says, frame by frame,
// what to show. The streams are written by tools/aol194/ from the same Python that drew the videos; this file
// only plays them. Time is counted in VBlanks, so the picture stays locked to the song even if a frame runs long.
//
// Stream commands (all little-endian, unaligned):
enum
{
    MV_END_FRAME,   // -                                           this frame is complete
    MV_STOP,        // -                                           the movie is over
    MV_REG,         // u8 offset, u16 value                        SetGpuReg
    MV_BG_SCROLL,   // u8 bg (+0x80: y only), s16 x, s16 y, s16 vx, s16 vy   scroll position (px) and speed (1/256 px a frame)
    MV_VRAM_COPY,   // u16 dst/4, u24 src, u16 words               copy 32-bit words from the gfx blob into VRAM
    MV_VRAM_LZ,     // u16 dst/4, u24 src                          LZ77 from the gfx blob into VRAM
    MV_PAL,         // u16 index, u8 n, u16 colour[n]              palette entries (0-255 BG, 256-511 OBJ)
    MV_PAL_ROM,     // u16 index, u8 n (0 = 256), u24 src          the same, from the gfx blob
    MV_SPR,         // u8 slot, u16 a0, u16 a1, u16 a2, u8 hw, u8 hh, u8 frames, u8 period, u8 tilesPerFrame, u8 phase, u24 reloadSrc
    MV_KEY,         // u8 slot, s16 x, s16 y, s16 vx, s16 vy       centre (1/16 px) and speed (1/256 px a frame)
    MV_BOB,         // u8 slot, u8 amp (1/16 px), u16 step, u16 phase   y bobs on a sine (65536 = one turn)
    MV_OFF,         // u8 slot
    MV_MATRIX,      // u8 index, s16 pa, pb, pc, pd
    MV_SKY,         // u8 n, n x (u8 y, u16 colour)                the backdrop: a gradient through these stops
    MV_BGM,         // u8 op (0 play, 1 fade out, 2 stop), u16 arg
    MV_IF,          // u8 gender, u16 len                          skip len bytes unless the player is this gender
    MV_SHAKE,       // s8 dx, s8 dy                                everything moves by this much
    MV_SKY_OFF,     // -                                           stop the backdrop gradient
    MV_HDMA,        // u8 reg, u8 n (1 or 2; 0 = off), u24 src       every scanline, n values from a table in the gfx blob go to a GPU
                    //                                             register (the slanted split screens: WIN0H, WIN1H)
};

#define MV_SLOTS 96
#define MV_SKIPPABLE 1
#define MV_END_WHITE 2

struct MovieSprite
{
    u16 a0, a1, a2;         // OAM attributes without the position
    u8 active:1;
    u8 hw, hh;              // half the size of its box
    u8 frames, period, tilesPerFrame, phase;
    u8 lastFrame;
    const u32 *reloadSrc;   // frame pictures copied in as it animates (big sprites), or NULL
    s32 x, y, vx, vy;       // 1/256 px
    u16 bobStep, bobPhase;
    u8 bobAmp;
};

struct Movie
{
    const u8 *pc;
    const u32 *gfx;
    MainCallback next;
    u32 frame;              // frames played
    u32 vblanks;            // VBlanks since the start
    u8 flags;
    u8 done;                // 0 playing, 1 skipped (whiting out), 2 over
    u8 fade;
    u8 skyOn;
    u8 gender;
    s8 shakeX, shakeY;
    s32 bgX[4], bgY[4], bgVX[4], bgVY[4];
    u8 bgUsed;
    u8 nCopy;
    struct { u16 *dst; const u32 *src; u16 words; } copy[8];    // frame pictures to copy in during VBlank
    u16 sky[2][160];
    u8 skyBuf;
    const u16 *hdmaSrc;     // a per-scanline table for a register, or NULL
    u8 hdmaReg, hdmaN;
    // GPU register writes wait here for the VBlank, so a new layout, its palettes and its sprites all appear in the same frame
    // (SetGpuReg writes at once when it is called during the VBlank, which is when a frame's commands start running)
    u8 nReg;
    struct { u8 reg; u16 val; } regQ[40];
    u16 bgOfs[4][2];
    struct MovieSprite spr[MV_SLOTS];
};

static EWRAM_DATA struct Movie *sMovie = NULL;

extern const u8 gAoLMovieCreditsStream[];
extern const u32 gAoLMovieCreditsGfx[];
extern const u8 gAoLMovieIntroStream[];
extern const u32 gAoLMovieIntroGfx[];

static inline u32 RdU8(void) { return *sMovie->pc++; }
static inline u32 RdU16(void) { const u8 *p = sMovie->pc; sMovie->pc += 2; return p[0] | (p[1] << 8); }
static inline s32 RdS16(void) { return (s16)RdU16(); }
static inline u32 RdU24(void) { const u8 *p = sMovie->pc; sMovie->pc += 3; return p[0] | (p[1] << 8) | (p[2] << 16); }

static void VBlankCB_Movie(void)
{
    struct Movie *m = sMovie;
    u32 i;

    if (m == NULL)
        return;
    m->vblanks++;
    LoadOam();
    TransferPlttBuffer();
    for (i = 0; i < m->nReg; i++)
        *(vu16 *)(REG_BASE + m->regQ[i].reg) = m->regQ[i].val;
    m->nReg = 0;
    for (i = 0; i < 4; i++)
    {
        if (m->bgUsed & (1 << i))
        {
            *(vu16 *)(REG_ADDR_BG0HOFS + i * 4) = m->bgOfs[i][0];
            *(vu16 *)(REG_ADDR_BG0VOFS + i * 4) = m->bgOfs[i][1];
        }
    }
    for (i = 0; i < m->nCopy; i++)
        CpuFastCopy(m->copy[i].src, m->copy[i].dst, m->copy[i].words * 4);
    m->nCopy = 0;
    DmaStop(0);
    if (m->skyOn)
    {
        const u16 *sky = m->sky[m->skyBuf];
        *(u16 *)BG_PLTT = sky[0];
        DmaSet(0, &sky[1], (void *)BG_PLTT, ((DMA_ENABLE | DMA_START_HBLANK | DMA_REPEAT | DMA_SRC_INC | DMA_DEST_FIXED | DMA_16BIT) << 16) | 1);
    }
    else if (m->hdmaSrc != NULL)
    {
        const u16 *t = m->hdmaSrc;
        vu16 *dst = (vu16 *)(REG_BASE + m->hdmaReg);
        u32 n = m->hdmaN;
        dst[0] = t[0];
        if (n == 2)
            dst[1] = t[1];
        DmaSet(0, t + n, dst, ((DMA_ENABLE | DMA_START_HBLANK | DMA_REPEAT | DMA_SRC_INC | (n == 2 ? DMA_DEST_RELOAD : DMA_DEST_FIXED) | DMA_16BIT) << 16) | n);
    }
}

static void BuildSky(void)
{
    struct Movie *m = sMovie;
    u32 n = RdU8(), i, y, y0, c0;
    u16 *dst = m->sky[m->skyBuf ^ 1];

    y0 = RdU8(); c0 = RdU16();
    for (y = 0; y < y0 && y < 160; y++)
        dst[y] = c0;
    for (i = 1; i < n; i++)
    {
        u32 y1 = RdU8(), c1 = RdU16();
        s32 r0 = c0 & 31, g0 = (c0 >> 5) & 31, b0 = (c0 >> 10) & 31;
        s32 r1 = c1 & 31, g1 = (c1 >> 5) & 31, b1 = (c1 >> 10) & 31;
        s32 d = y1 - y0;
        for (y = y0; y < y1 && y < 160; y++)
        {
            s32 k = y - y0;
            dst[y] = (r0 + ((r1 - r0) * k + d / 2) / d) | ((g0 + ((g1 - g0) * k + d / 2) / d) << 5) | ((b0 + ((b1 - b0) * k + d / 2) / d) << 10);
        }
        y0 = y1; c0 = c1;
    }
    for (y = y0; y < 160; y++)
        dst[y] = c0;
    m->skyBuf ^= 1;
    m->skyOn = TRUE;
}

// Runs the commands of one frame. FALSE when the movie has ended.
static bool32 RunFrame(void)
{
    struct Movie *m = sMovie;

    for (;;)
    {
        u32 cmd = RdU8();
        switch (cmd)
        {
        case MV_END_FRAME:
            return TRUE;
        case MV_STOP:
            m->pc--;
            return FALSE;
        case MV_REG:
        {
            u32 reg = RdU8(), val = RdU16();
            if (m->nReg < ARRAY_COUNT(m->regQ))
            {
                m->regQ[m->nReg].reg = reg;
                m->regQ[m->nReg].val = val;
                m->nReg++;
            }
            break;
        }
        case MV_BG_SCROLL:
        {
            u32 b = RdU8(), bg = b & 3;
            s32 x = RdS16() << 8, y = RdS16() << 8, vx = RdS16(), vy = RdS16();
            if (!(b & 0x80))        // 0x80: only the height changes, the sideways drift carries on
            {
                m->bgX[bg] = x; m->bgVX[bg] = vx;
            }
            m->bgY[bg] = y; m->bgVY[bg] = vy;
            m->bgUsed |= 1 << bg;
            break;
        }
        case MV_VRAM_COPY:
        {
            u16 *dst = (u16 *)(VRAM + RdU16() * 4);
            const u32 *src = &m->gfx[RdU24() / 4];
            CpuFastCopy(src, dst, RdU16() * 4);
            break;
        }
        case MV_VRAM_LZ:
        {
            void *dst = (void *)(VRAM + RdU16() * 4);
            LZ77UnCompVram(&m->gfx[RdU24() / 4], dst);
            break;
        }
        case MV_PAL:
        {
            u32 i = RdU16(), n = RdU8();
            while (n--)
                gPlttBufferFaded[i++ & 0x1FF] = RdU16();
            break;
        }
        case MV_PAL_ROM:
        {
            u32 i = RdU16(), n = RdU8();
            if (n == 0)
                n = 256;
            CpuCopy16(&m->gfx[RdU24() / 4], &gPlttBufferFaded[i], n * 2);
            break;
        }
        case MV_SPR:
        {
            struct MovieSprite *s = &m->spr[RdU8() % MV_SLOTS];
            u32 src;
            s->a0 = RdU16(); s->a1 = RdU16(); s->a2 = RdU16();
            s->hw = RdU8(); s->hh = RdU8();
            s->frames = RdU8(); s->period = RdU8(); s->tilesPerFrame = RdU8(); s->phase = RdU8();
            src = RdU24();
            s->reloadSrc = (src == 0xFFFFFF) ? NULL : &m->gfx[src / 4];
            s->lastFrame = 0xFF;
            s->active = TRUE;
            break;
        }
        case MV_KEY:
        {
            struct MovieSprite *s = &m->spr[RdU8() % MV_SLOTS];
            s->x = RdS16() << 4; s->y = RdS16() << 4;
            s->vx = RdS16(); s->vy = RdS16();
            break;
        }
        case MV_BOB:
        {
            struct MovieSprite *s = &m->spr[RdU8() % MV_SLOTS];
            s->bobAmp = RdU8(); s->bobStep = RdU16(); s->bobPhase = RdU16();
            break;
        }
        case MV_OFF:
        {
            struct MovieSprite *s = &m->spr[RdU8() % MV_SLOTS];
            s->active = FALSE;
            s->bobAmp = 0;
            break;
        }
        case MV_MATRIX:
        {
            u32 i = (RdU8() & 31) * 4;
            gMain.oamBuffer[i + 0].affineParam = RdS16();
            gMain.oamBuffer[i + 1].affineParam = RdS16();
            gMain.oamBuffer[i + 2].affineParam = RdS16();
            gMain.oamBuffer[i + 3].affineParam = RdS16();
            break;
        }
        case MV_SKY:
            BuildSky();
            break;
        case MV_SKY_OFF:
            m->skyOn = FALSE;
            break;
        case MV_HDMA:
        {
            u32 reg = RdU8(), n = RdU8(), src = RdU24();
            m->hdmaReg = reg; m->hdmaN = n;
            if (n)
            {
                // DMA0 can only read internal memory, so the table is copied out of the ROM (into the sky's buffer: never both at once)
                CpuCopy16(&m->gfx[src / 4], m->sky[0], 160 * 2 * n);
                m->hdmaSrc = m->sky[0];
                m->skyOn = FALSE;
            }
            else
            {
                m->hdmaSrc = NULL;
            }
            break;
        }
        case MV_BGM:
        {
            u32 op = RdU8(), arg = RdU16();
            if (op == 0)
                PlayBGM(arg);
            else if (op == 1)
                FadeOutBGM(arg);
            else
                m4aMPlayAllStop();
            break;
        }
        case MV_IF:
        {
            u32 gender = RdU8(), len = RdU16();
            if (gender != m->gender)
                m->pc += len;
            break;
        }
        case MV_SHAKE:
            m->shakeX = (s8)RdU8();
            m->shakeY = (s8)RdU8();
            break;
        default:        // a damaged stream: stop
            m->pc--;
            return FALSE;
        }
    }
}

// Moves the sprites and backgrounds on by one frame.
static void StepFrame(void)
{
    struct Movie *m = sMovie;
    u32 i;

    for (i = 0; i < MV_SLOTS; i++)
    {
        struct MovieSprite *s = &m->spr[i];
        if (!s->active)
            continue;
        s->x += s->vx; s->y += s->vy;
        s->bobPhase += s->bobStep;
    }
    for (i = 0; i < 4; i++)
    {
        m->bgX[i] += m->bgVX[i];
        m->bgY[i] += m->bgVY[i];
    }
}

static void BuildOam(void)
{
    struct Movie *m = sMovie;
    u32 i, n = 0;

    for (i = 0; i < MV_SLOTS && n < 128; i++)
    {
        struct MovieSprite *s = &m->spr[i];
        s32 x, y;
        u32 tile;

        if (!s->active)
            continue;
        x = ((s->x + 128) >> 8) - s->hw + m->shakeX;
        y = s->y;
        if (s->bobAmp)
            y += (s->bobAmp * gSineTable[s->bobPhase >> 8]) >> 4;     // amp is 1/16 px, the table is 8.8: /16 leaves 1/256 px
        y = ((y + 128) >> 8) - s->hh + m->shakeY;
        if (x <= -2 * s->hw || x >= 240 || y <= -2 * s->hh || y >= 160)
            continue;
        tile = s->a2;
        if (s->frames > 1)
        {
            u32 f = ((m->frame - 1 + s->phase) / s->period) % s->frames;     // m->frame - 1 is the frame on screen
            if (s->reloadSrc != NULL)
            {
                if (f != s->lastFrame && m->nCopy < ARRAY_COUNT(m->copy))
                {
                    u32 words = s->tilesPerFrame * 8;
                    m->copy[m->nCopy].dst = (u16 *)(OBJ_VRAM0 + (s->a2 & 0x3FF) * 32);
                    m->copy[m->nCopy].src = s->reloadSrc + f * words;
                    m->copy[m->nCopy].words = words;
                    m->nCopy++;
                    s->lastFrame = f;
                }
            }
            else
            {
                tile += f * s->tilesPerFrame;
            }
        }
        {
            u16 *oam = (u16 *)&gMain.oamBuffer[n];
            oam[0] = s->a0 | (y & 0xFF);
            oam[1] = s->a1 | (x & 0x1FF);
            oam[2] = tile;
        }
        n++;
    }
    for (; n < 128; n++)
        *(u16 *)&gMain.oamBuffer[n] = 0x0200;       // hidden
    for (i = 0; i < 4; i++)
    {
        if (m->bgUsed & (1 << i))
        {
            m->bgOfs[i][0] = ((m->bgX[i] + 128) >> 8) - m->shakeX;
            m->bgOfs[i][1] = ((m->bgY[i] + 128) >> 8) - m->shakeY;
        }
    }
}

static void Movie_End(void)
{
    MainCallback next = sMovie->next;

    u32 i;

    SetVBlankCallback(NULL);
    DmaStop(0);
    // the movie wrote the GPU registers itself: put every one back to 0 through SetGpuReg so its copies agree
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    for (i = REG_OFFSET_BG0CNT; i <= REG_OFFSET_BLDY; i += 2)
        SetGpuReg(i, 0);
    DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
    DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
    // the intro ends (or is skipped) on white and the press start screen fades in from white: stay white in between
    {
        u16 c = (sMovie->flags & MV_END_WHITE) ? RGB_WHITE : RGB_BLACK;
        DmaFill16(3, c, (void *)PLTT, PLTT_SIZE);
        CpuFill16(c, gPlttBufferFaded, PLTT_SIZE);
        CpuFill16(c, gPlttBufferUnfaded, PLTT_SIZE);
    }
    ResetSpriteData();
    FREE_AND_SET_NULL(sMovie);
    SetMainCallback2(next);
}

static void CB2_Movie(void)
{
    struct Movie *m = sMovie;
    u32 guard = 0;

    if (m->done == 2)
    {
        Movie_End();
        return;
    }
    if (m->done == 1)
    {
        // skipped: white out over a third of a second, then hand over
        u32 k = ++m->fade;
        m->regQ[0].reg = REG_OFFSET_BLDCNT; m->regQ[0].val = BLDCNT_TGT1_ALL | BLDCNT_EFFECT_LIGHTEN;
        m->regQ[1].reg = REG_OFFSET_BLDY; m->regQ[1].val = k >= 16 ? 16 : k;
        m->nReg = 2;
        if (k >= 20)
            m->done = 2;
        return;
    }
    if ((m->flags & MV_SKIPPABLE) && m->frame > 20 && (JOY_NEW(A_BUTTON) || JOY_NEW(START_BUTTON)))
    {
        m->done = 1;
        return;
    }
    // play every frame that is due (normally one)
    while (m->frame <= m->vblanks && guard++ < 6)
    {
        StepFrame();                // everything moves on from the frame before
        if (!RunFrame())            // then this frame's commands (a MV_KEY gives the position for THIS frame)
        {
            m->done = 2;
            break;
        }
        m->frame++;
    }
    if (guard >= 6)
        m->vblanks = m->frame;      // we fell far behind (a long decompress): don't race to catch up
    BuildOam();
}

static void Movie_Start(const u8 *stream, const u32 *gfx, u32 flags, MainCallback next)
{
    u32 i;

    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    m4aMPlayAllStop();
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade();
    ResetBgsAndClearDma3BusyFlags(0);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    for (i = REG_OFFSET_BG0CNT; i <= REG_OFFSET_BLDY; i += 2)
        SetGpuReg(i, 0);
    DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
    DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
    DmaFill16(3, 0, (void *)PLTT, PLTT_SIZE);
    CpuFill16(0, gPlttBufferFaded, PLTT_SIZE);
    CpuFill16(0, gPlttBufferUnfaded, PLTT_SIZE);
    for (i = 0; i < 128; i++)
        *(u16 *)&gMain.oamBuffer[i] = 0x0200;

    sMovie = AllocZeroed(sizeof(*sMovie));
    sMovie->pc = stream;
    sMovie->gfx = gfx;
    sMovie->flags = flags;
    sMovie->next = next;
    sMovie->gender = (gSaveBlock2Ptr->playerGender == FEMALE);
    EnableInterrupts(INTR_FLAG_VBLANK);
    SetVBlankCallback(VBlankCB_Movie);
    SetMainCallback2(CB2_Movie);
}

static void CB2_AfterCredits(void)
{
    // Test 214: out of the
    // dark straight into your bedroom (the continue point post_battle_event_funcs.c set), the same way the regional Leagues
    // send you on after their Hall of Fame. It used to go back to the title screen.
    InitHeap(gHeap, HEAP_SIZE);
    ResetTasks();
    ResetBgs();
    FourRegions_WarpAfterLeague();
}

void CB2_AoLCredits(void)
{
    InitHeap(gHeap, HEAP_SIZE);     // as Emerald's credits did
    Movie_Start(gAoLMovieCreditsStream, gAoLMovieCreditsGfx, 0, CB2_AfterCredits);
}

extern bool8 gSinnohOpeningFinished;    // src/sinnoh_opening.c: tells the press start screen the film's music is still playing

static void CB2_IntroToTitle(void)
{
    // the song fades out under the press start screen, which starts its own loop when the song has gone (src/aol_title.c)
    gSinnohOpeningFinished = TRUE;
    FadeOutBGM(8);
    SetMainCallback2(CB2_InitTitleScreen);
}

void CB2_AoLIntro(void)
{
    Movie_Start(gAoLMovieIntroStream, gAoLMovieIntroGfx, MV_SKIPPABLE | MV_END_WHITE, CB2_IntroToTitle);
}
