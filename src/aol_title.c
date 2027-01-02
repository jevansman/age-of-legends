// Age of Legends test 177: the title screen (the author: his picture of Mewtwo and Arceus, look B, "POKeMON AGE OF
// LEGENDS" with the classic logo; "perfect lets go with b"). One 256-colour picture (tools/aol176/title_art.py --build ->
// graphics/aol_title/), PRESS START as two blinking sprites. Same buttons, music and time-out as the title it replaces
// (src/sinnoh_title.c, kept in the build but no longer called).
#include "global.h"
#include "berry_fix_program.h"
#include "clear_save_data_menu.h"
#include "config/quickstart.h"
#include "gpu_regs.h"
#include "intro.h"
#include "m4a.h"
#include "main.h"
#include "main_menu.h"
#include "palette.h"
#include "quickstart.h"
#include "reset_rtc_screen.h"
#include "event_data.h"
#include "scanline_effect.h"
#include "sinnoh_opening.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "constants/rgb.h"
#include "constants/songs.h"

#define CLEAR_SAVE_BUTTON_COMBO   (B_BUTTON | SELECT_BUTTON | DPAD_UP)
#define RESET_RTC_BUTTON_COMBO    (B_BUTTON | SELECT_BUTTON | DPAD_LEFT)
#define BERRY_UPDATE_BUTTON_COMBO (B_BUTTON | SELECT_BUTTON)
#define TITLE_TIMEOUT (60 * 45)
#define TAG_PRESS_START 0x5A90

static const u32 sTitleTiles[] = INCBIN_U32("graphics/aol_title/title.8bpp");
static const u16 sTitlePal[] = INCBIN_U16("graphics/aol_title/title.gbapal");
static const u8 sPressStartGfx[] = INCBIN_U8("graphics/aol_title/press_start.4bpp");
static const u16 sPressStartPal[] = INCBIN_U16("graphics/aol_title/press_start.gbapal");

static const struct SpriteSheet sPressStartSheet = {sPressStartGfx, sizeof(sPressStartGfx), TAG_PRESS_START};
static const struct SpritePalette sPressStartSpritePal = {sPressStartPal, TAG_PRESS_START};
static const struct OamData sPressStartOam = {.shape = SPRITE_SHAPE(32x16), .size = SPRITE_SIZE(32x16), .priority = 0};
static const union AnimCmd sAnim_Left[] = {ANIMCMD_FRAME(0, 1), ANIMCMD_END};
static const union AnimCmd sAnim_Right[] = {ANIMCMD_FRAME(8, 1), ANIMCMD_END};
static const union AnimCmd *const sPressStartAnims[] = {sAnim_Left, sAnim_Right};
static const struct SpriteTemplate sPressStartTemplate =
{
    .tileTag = TAG_PRESS_START,
    .paletteTag = TAG_PRESS_START,
    .oam = &sPressStartOam,
    .anims = sPressStartAnims,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

#define tCounter data[0]
#define tSpriteL data[1]
#define tSpriteR data[2]

static void Task_AoLTitle(u8 taskId);

static void CB2_AoLTitle(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB_AoLTitle(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void CB2_InitAoLTitleScreen(void)
{
    u32 i;
    u8 taskId;
    u16 *map = (u16 *)BG_SCREEN_ADDR(31);

    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    DmaFill16(3, 0, VRAM, VRAM_SIZE);
    DmaFill32(3, 0, OAM, OAM_SIZE);
    // test 194: the intro hands over on a white screen and this screen fades in from white, so no black frames in between
    DmaFill16(3, gSinnohOpeningFinished ? RGB_WHITE : RGB_BLACK, PLTT, PLTT_SIZE);
    ResetPaletteFade();
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    FreeAllSpritePalettes();
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    SetGpuReg(REG_OFFSET_BG0HOFS, 0);
    SetGpuReg(REG_OFFSET_BG0VOFS, 0);

    // 600 8bpp tiles from char block 0 (38400 bytes, ends well before screen block 31), drawn in order
    CpuCopy32(sTitleTiles, (void *)BG_CHAR_ADDR(0), sizeof(sTitleTiles));
    for (i = 0; i < 20 * 30; i++)
        map[(i / 30) * 32 + (i % 30)] = i;
    LoadPalette(sTitlePal, BG_PLTT_ID(0), sizeof(sTitlePal));
    SetGpuReg(REG_OFFSET_BG0CNT, BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(31) | BGCNT_256COLOR | BGCNT_TXT256x256);

    LoadSpriteSheet(&sPressStartSheet);
    LoadSpritePalette(&sPressStartSpritePal);
    taskId = CreateTask(Task_AoLTitle, 0);
    gTasks[taskId].tCounter = 0;
    gTasks[taskId].tSpriteL = CreateSprite(&sPressStartTemplate, 104, 150, 0);
    gTasks[taskId].tSpriteR = CreateSprite(&sPressStartTemplate, 136, 150, 0);
    StartSpriteAnim(&gSprites[gTasks[taskId].tSpriteR], 1);

    BlendPalettes(PALETTES_ALL, 16, RGB_WHITE);
    BeginNormalPaletteFade(PALETTES_ALL, 1, 16, 0, RGB_WHITEALPHA);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON | DISPCNT_BG0_ON);
    EnableInterrupts(INTR_FLAG_VBLANK);
    SetVBlankCallback(VBlankCB_AoLTitle);
    SetMainCallback2(CB2_AoLTitle);
    // coming from the opening film its music carries on, then the title theme starts (as before)
    if (!gSinnohOpeningFinished)
        PlayBGM(MUS_AOL_TITLE_LOOP);   // test 194: the press start loop from the intro song (was MUS_DPP_TITLE)
    gSinnohOpeningFinished = FALSE;
}

static void CB2_GoTo(MainCallback cb)
{
    if (!UpdatePaletteFade())
        SetMainCallback2(cb);
}
static void CB2_GoToMainMenu(void) { CB2_GoTo(CB2_InitMainMenu); }
static void CB2_GoToCopyright(void) { CB2_GoTo(CB2_InitCopyrightScreenAfterTitleScreen); }
static void CB2_GoToClearSave(void) { CB2_GoTo(CB2_InitClearSaveDataScreen); }
static void CB2_GoToResetRtc(void) { CB2_GoTo(CB2_InitResetRtcScreen); }
static void CB2_GoToBerryFix(void)
{
    if (!UpdatePaletteFade())
    {
        m4aMPlayAllStop();
        SetMainCallback2(CB2_InitBerryFixProgram);
    }
}

static void Task_AoLTitle(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (gPaletteFade.active)
        return;
    tCounter++;
    if ((gMPlayInfo_BGM.status & 0xFFFF) == 0)
        PlayBGM(MUS_AOL_TITLE_LOOP);   // test 194: the press start loop from the intro song (was MUS_DPP_TITLE)
    if ((tCounter % 32) == 0)
    {
        bool32 hide = (tCounter / 32) & 1;
        gSprites[tSpriteL].invisible = hide;
        gSprites[tSpriteR].invisible = hide;
    }
    if (QUICKSTART && JOY_NEW(SELECT_BUTTON))
        Quickstart();

    if (JOY_NEW(A_BUTTON) || JOY_NEW(START_BUTTON))
    {
        PlayCry_Normal(SPECIES_MEWTWO, 0);
        FadeOutBGM(4);
        BeginNormalPaletteFade(PALETTES_ALL, 4, 0, 16, RGB_WHITEALPHA);
        SetMainCallback2(CB2_GoToMainMenu);
    }
    else if (JOY_HELD(CLEAR_SAVE_BUTTON_COMBO) == CLEAR_SAVE_BUTTON_COMBO)
    {
        SetMainCallback2(CB2_GoToClearSave);
    }
    else if (JOY_HELD(RESET_RTC_BUTTON_COMBO) == RESET_RTC_BUTTON_COMBO && CanResetRTC() == TRUE)
    {
        FadeOutBGM(4);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        SetMainCallback2(CB2_GoToResetRtc);
    }
    else if (JOY_HELD(BERRY_UPDATE_BUTTON_COMBO) == BERRY_UPDATE_BUTTON_COMBO)
    {
        FadeOutBGM(4);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        SetMainCallback2(CB2_GoToBerryFix);
    }
    else if (tCounter >= TITLE_TIMEOUT)
    {
        FadeOutBGM(4);
        BeginNormalPaletteFade(PALETTES_ALL, 2, 0, 16, RGB_WHITEALPHA);
        SetMainCallback2(CB2_GoToCopyright);
    }
}
