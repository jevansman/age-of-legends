#include "global.h"
#include "aol_rules.h"
#include "bg.h"
#include "gpu_regs.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Age of Legends test 148: the GAME RULES screen. Oak opens it near the end of his
// intro, and OPTION has a GAME RULES line that opens it again. It looks like the OPTION screen.

enum
{
    WIN_HEADER,
    WIN_LIST,
    WIN_DESC,
};

#define ROWS_SHOWN  4
#define ROW_H       16
#define VALUE_X     112

// Rows in screen order; the last one is DONE.
static const u8 sRowRules[] =
{
    AOL_RULE_NUZLOCKE,
    AOL_RULE_LEVEL_CAPS,
    AOL_RULE_BAG_IN_BATTLE,
    AOL_RULE_HARD_MODE,
    AOL_RULE_EXP_SHARE,
    AOL_RULE_FAST_BATTLES,
    AOL_RULE_TEXT_SPEED,
    AOL_RULE_AUTO_RUN,
    AOL_RULE_ENCOUNTERS,
    AOL_RULE_SHINY_ODDS,
    AOL_RULE_HIDDEN_ABILITY,
};
#define ROW_DONE  ARRAY_COUNT(sRowRules)
#define ROW_COUNT (ROW_DONE + 1)

static const u8 *const sRuleNames[AOL_RULE_COUNT] =
{
    [AOL_RULE_BAG_IN_BATTLE]  = COMPOUND_STRING("Bag in Battle"),
    [AOL_RULE_LEVEL_CAPS]     = COMPOUND_STRING("Level Caps"),
    [AOL_RULE_HARD_MODE]      = COMPOUND_STRING("Hard Mode"),
    [AOL_RULE_EXP_SHARE]      = COMPOUND_STRING("Team EXP Share"),
    [AOL_RULE_FAST_BATTLES]   = COMPOUND_STRING("Fast Battles"),
    [AOL_RULE_SHINY_ODDS]     = COMPOUND_STRING("Shiny Odds"),
    [AOL_RULE_HIDDEN_ABILITY] = COMPOUND_STRING("Hidden Ability"),
    [AOL_RULE_AUTO_RUN]       = COMPOUND_STRING("Auto-Run"),
    [AOL_RULE_ENCOUNTERS]     = COMPOUND_STRING("Encounters"),
    [AOL_RULE_TEXT_SPEED]     = COMPOUND_STRING("Text Speed"),
    [AOL_RULE_NUZLOCKE]       = COMPOUND_STRING("Nuzlocke"),
};

static const u8 sText_Off[] = _("Off");
static const u8 sText_On[] = _("On");
static const u8 sText_Normal[] = _("Normal");

static const u8 *const sValueNames[AOL_RULE_COUNT][4] =
{
    [AOL_RULE_BAG_IN_BATTLE]  = {sText_Off, sText_On},
    [AOL_RULE_LEVEL_CAPS]     = {COMPOUND_STRING("Hard"), COMPOUND_STRING("Soft"), sText_Off},
    [AOL_RULE_HARD_MODE]      = {sText_Off, sText_On},
    [AOL_RULE_EXP_SHARE]      = {sText_Off, sText_On},
    [AOL_RULE_FAST_BATTLES]   = {sText_Off, sText_On},
    [AOL_RULE_SHINY_ODDS]     = {sText_Normal, COMPOUND_STRING("Boosted")},
    [AOL_RULE_HIDDEN_ABILITY] = {sText_Off, sText_On},
    [AOL_RULE_AUTO_RUN]       = {sText_Off, sText_On},
    [AOL_RULE_ENCOUNTERS]     = {sText_Normal, COMPOUND_STRING("Low"), COMPOUND_STRING("High")},
    [AOL_RULE_TEXT_SPEED]     = {COMPOUND_STRING("Slow"), COMPOUND_STRING("Mid"), COMPOUND_STRING("Fast"), COMPOUND_STRING("Instant")},
    [AOL_RULE_NUZLOCKE]       = {sText_Off, COMPOUND_STRING("Nuzlocke"), COMPOUND_STRING("Hardcore")},
};

static const u8 *const sValueDescs[AOL_RULE_COUNT][4] =
{
    [AOL_RULE_BAG_IN_BATTLE] = {
        COMPOUND_STRING("Only Poké Balls, in wild battles.\nTrainers don't use items either."),
        COMPOUND_STRING("You and Trainers can use items\nfrom the Bag in battle."),
    },
    [AOL_RULE_LEVEL_CAPS] = {
        COMPOUND_STRING("Your Pokémon can't level past the\ncap of the region you're in."),
        COMPOUND_STRING("Past the cap, your Pokémon only\nget a little EXP."),
        COMPOUND_STRING("No level caps at all."),
    },
    [AOL_RULE_HARD_MODE] = {
        COMPOUND_STRING("Trainers battle as usual."),
        COMPOUND_STRING("Every Trainer battles as smart as\nthey can."),
    },
    [AOL_RULE_EXP_SHARE] = {
        COMPOUND_STRING("Only Pokémon that battle get EXP."),
        COMPOUND_STRING("Every Pokémon in your party gets\nEXP from each battle."),
    },
    [AOL_RULE_FAST_BATTLES] = {
        COMPOUND_STRING("Battles play their animations."),
        COMPOUND_STRING("Battles skip the move animations\nand the slide-in at the start."),
    },
    [AOL_RULE_SHINY_ODDS] = {
        COMPOUND_STRING("Shiny Pokémon are 1 in 4,096."),
        COMPOUND_STRING("Shiny Pokémon are about 1 in 512."),
    },
    [AOL_RULE_HIDDEN_ABILITY] = {
        COMPOUND_STRING("Wild Pokémon have their usual\nabilities."),
        COMPOUND_STRING("Wild Pokémon can have any of their\nabilities, hidden ones too."),
    },
    [AOL_RULE_AUTO_RUN] = {
        COMPOUND_STRING("Hold B to run."),
        COMPOUND_STRING("You always run. Hold B to walk."),
    },
    [AOL_RULE_ENCOUNTERS] = {
        COMPOUND_STRING("Wild Pokémon appear as often as\nusual."),
        COMPOUND_STRING("Wild Pokémon appear half as often."),
        COMPOUND_STRING("Wild Pokémon appear twice as often."),
    },
    [AOL_RULE_TEXT_SPEED] = {
        COMPOUND_STRING("Text prints slowly."),
        COMPOUND_STRING("Text prints at a normal speed."),
        COMPOUND_STRING("Text prints quickly."),
        COMPOUND_STRING("Text appears all at once."),
    },
    [AOL_RULE_NUZLOCKE] = {
        COMPOUND_STRING("No Nuzlocke rules."),
        COMPOUND_STRING("One catch per area. Fainted Pokémon\nrest in a Memorial box until the end."),
        COMPOUND_STRING("Nuzlocke, Set style, hard caps, no\nitems. Lose and the save is erased."),
    },
};

static const u8 sText_Title[] = _("Game Rules");
static const u8 sText_Done[] = _("Done");
static const u8 sText_DoneDescIntro[] = _("Start your journey with these rules.\nMost can be changed later in Option.");
static const u8 sText_DoneDesc[] = _("Keep these rules.");
static const u8 sText_NuzlockeLocked[] = _("Picked when your journey began.\nIt can't be changed now.");
static const u8 sText_CapsLocked[] = _("A Hardcore Nuzlocke keeps the\nlevel caps hard.");
static const u8 sText_BagHardcore[] = _("Hardcore Nuzlocke: you can't use\nitems. On lets Trainers use theirs.");

static const u16 sBg_Pal[] = {RGB(5, 5, 12)};
static const u16 sText_Pal[] = INCGFX_U16("graphics/interface/option_menu_text.pal", ".gbapal");

static const struct WindowTemplate sWinTemplates[] =
{
    [WIN_HEADER] = {.bg = 1, .tilemapLeft = 2, .tilemapTop = 1,  .width = 26, .height = 2,  .paletteNum = 1, .baseBlock = 2},
    [WIN_LIST]   = {.bg = 0, .tilemapLeft = 2, .tilemapTop = 5,  .width = 26, .height = 8,  .paletteNum = 1, .baseBlock = 0x36},
    [WIN_DESC]   = {.bg = 1, .tilemapLeft = 2, .tilemapTop = 15, .width = 26, .height = 4,  .paletteNum = 1, .baseBlock = 0x106},
    DUMMY_WIN_TEMPLATE
};

static const struct BgTemplate sBgTemplates[] =
{
    {.bg = 1, .charBaseIndex = 1, .mapBaseIndex = 30, .screenSize = 0, .paletteMode = 0, .priority = 0, .baseTile = 0},
    {.bg = 0, .charBaseIndex = 1, .mapBaseIndex = 31, .screenSize = 0, .paletteMode = 0, .priority = 1, .baseTile = 0},
};

struct RulesMenu
{
    void (*returnCallback)(void);
    bool8 fromIntro;
    u8 cursor;
    u8 top;
    u8 values[AOL_RULE_COUNT];
};

EWRAM_DATA static struct RulesMenu sMenu = {0};

static void Task_RulesFadeIn(u8 taskId);
static void Task_RulesInput(u8 taskId);
static void Task_RulesFadeOut(u8 taskId);

static void MainCB2(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static bool32 IsHardcorePicked(void)
{
    return sMenu.values[AOL_RULE_NUZLOCKE] == AOL_NUZLOCKE_HARDCORE;
}

static bool32 IsRuleLocked(u32 rule)
{
    if (rule == AOL_RULE_NUZLOCKE)
        return !sMenu.fromIntro;
    if (rule == AOL_RULE_LEVEL_CAPS)
        return IsHardcorePicked() && (sMenu.fromIntro || AoL_HardcoreActive());
    return FALSE;
}

static u32 ShownValue(u32 rule)
{
    if (rule == AOL_RULE_LEVEL_CAPS && IsRuleLocked(rule))
        return AOL_LEVEL_CAPS_HARD;
    return sMenu.values[rule];
}

static void PrintColored(u32 windowId, const u8 *str, u32 x, u32 y, u32 fg, u32 shadow)
{
    u8 colors[3] = {TEXT_COLOR_WHITE, fg, shadow};
    AddTextPrinterParameterized3(windowId, FONT_NORMAL, x, y, colors, TEXT_SKIP_DRAW, str);
}

static void DrawList(void)
{
    u32 i;

    FillWindowPixelBuffer(WIN_LIST, PIXEL_FILL(1));
    for (i = 0; i < ROWS_SHOWN && sMenu.top + i < ROW_COUNT; i++)
    {
        u32 row = sMenu.top + i;
        u32 y = i * ROW_H + 1;

        if (row == ROW_DONE)
        {
            PrintColored(WIN_LIST, sText_Done, 8, y, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY);
        }
        else
        {
            u32 rule = sRowRules[row];
            const u8 *value = sValueNames[rule][ShownValue(rule)];

            PrintColored(WIN_LIST, sRuleNames[rule], 8, y, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY);
            if (IsRuleLocked(rule))
            {
                PrintColored(WIN_LIST, value, VALUE_X + 8, y, TEXT_COLOR_LIGHT_GRAY, TEXT_COLOR_WHITE);
            }
            else if (row == sMenu.cursor)
            {
                StringCopy(gStringVar4, COMPOUND_STRING("{LEFT_ARROW_2}"));
                StringAppend(gStringVar4, value);
                StringAppend(gStringVar4, COMPOUND_STRING("{RIGHT_ARROW_2}"));
                PrintColored(WIN_LIST, gStringVar4, VALUE_X, y, TEXT_COLOR_RED, TEXT_COLOR_LIGHT_RED);
            }
            else
            {
                PrintColored(WIN_LIST, value, VALUE_X + 8, y, TEXT_COLOR_GREEN, TEXT_COLOR_LIGHT_GREEN);
            }
        }
    }
    // little marks when there is more above or below
    if (sMenu.top > 0)
        PrintColored(WIN_LIST, COMPOUND_STRING("{UP_ARROW_2}"), 196, 1, TEXT_COLOR_LIGHT_GRAY, TEXT_COLOR_WHITE);
    if (sMenu.top + ROWS_SHOWN < ROW_COUNT)
        PrintColored(WIN_LIST, COMPOUND_STRING("{DOWN_ARROW_2}"), 196, (ROWS_SHOWN - 1) * ROW_H + 1, TEXT_COLOR_LIGHT_GRAY, TEXT_COLOR_WHITE);
    CopyWindowToVram(WIN_LIST, COPYWIN_GFX);

    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(16, DISPLAY_WIDTH - 16));
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE((sMenu.cursor - sMenu.top) * ROW_H + 40, (sMenu.cursor - sMenu.top) * ROW_H + 56));
}

static void DrawDesc(void)
{
    const u8 *desc;

    FillWindowPixelBuffer(WIN_DESC, PIXEL_FILL(1));
    if (sMenu.cursor == ROW_DONE)
    {
        desc = sMenu.fromIntro ? sText_DoneDescIntro : sText_DoneDesc;
    }
    else
    {
        u32 rule = sRowRules[sMenu.cursor];
        if (rule == AOL_RULE_NUZLOCKE && IsRuleLocked(rule))
            desc = sText_NuzlockeLocked;
        else if (rule == AOL_RULE_LEVEL_CAPS && IsRuleLocked(rule))
            desc = sText_CapsLocked;
        else if (rule == AOL_RULE_BAG_IN_BATTLE && IsHardcorePicked() && (sMenu.fromIntro || AoL_HardcoreActive()))
            desc = sText_BagHardcore;
        else
            desc = sValueDescs[rule][sMenu.values[rule]];
    }
    PrintColored(WIN_DESC, desc, 2, 1, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY);
    CopyWindowToVram(WIN_DESC, COPYWIN_GFX);
}

#define TILE_TOP_CORNER_L 0x1A2
#define TILE_TOP_EDGE     0x1A3
#define TILE_TOP_CORNER_R 0x1A4
#define TILE_LEFT_EDGE    0x1A5
#define TILE_RIGHT_EDGE   0x1A7
#define TILE_BOT_CORNER_L 0x1A8
#define TILE_BOT_EDGE     0x1A9
#define TILE_BOT_CORNER_R 0x1AA

static void DrawFrame(u32 top, u32 height)
{
    FillBgTilemapBufferRect(1, TILE_TOP_CORNER_L,  1, top,              1,  1,      7);
    FillBgTilemapBufferRect(1, TILE_TOP_EDGE,      2, top,              26, 1,      7);
    FillBgTilemapBufferRect(1, TILE_TOP_CORNER_R, 28, top,              1,  1,      7);
    FillBgTilemapBufferRect(1, TILE_LEFT_EDGE,     1, top + 1,          1,  height, 7);
    FillBgTilemapBufferRect(1, TILE_RIGHT_EDGE,   28, top + 1,          1,  height, 7);
    FillBgTilemapBufferRect(1, TILE_BOT_CORNER_L,  1, top + 1 + height, 1,  1,      7);
    FillBgTilemapBufferRect(1, TILE_BOT_EDGE,      2, top + 1 + height, 26, 1,      7);
    FillBgTilemapBufferRect(1, TILE_BOT_CORNER_R, 28, top + 1 + height, 1,  1,      7);
}

static void CB2_InitRulesMenu(void)
{
    switch (gMain.state)
    {
    default:
    case 0:
        SetVBlankCallback(NULL);
        gMain.state++;
        break;
    case 1:
        DmaClearLarge16(3, (void *)(VRAM), VRAM_SIZE, 0x1000);
        DmaClear32(3, OAM, OAM_SIZE);
        DmaClear16(3, PLTT, PLTT_SIZE);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        ChangeBgX(0, 0, BG_COORD_SET);
        ChangeBgY(0, 0, BG_COORD_SET);
        ChangeBgX(1, 0, BG_COORD_SET);
        ChangeBgY(1, 0, BG_COORD_SET);
        InitWindows(sWinTemplates);
        DeactivateAllTextPrinters();
        SetGpuReg(REG_OFFSET_WIN0H, 0);
        SetGpuReg(REG_OFFSET_WIN0V, 0);
        SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG0);
        SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_CLR);
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_DARKEN);
        SetGpuReg(REG_OFFSET_BLDALPHA, 0);
        SetGpuReg(REG_OFFSET_BLDY, 4);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        ShowBg(0);
        ShowBg(1);
        gMain.state++;
        break;
    case 2:
        ResetPaletteFade();
        ScanlineEffect_Stop();
        ResetTasks();
        ResetSpriteData();
        gMain.state++;
        break;
    case 3:
        LoadBgTiles(1, GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->tiles, 0x120, 0x1A2);
        LoadPalette(sBg_Pal, BG_PLTT_ID(0), sizeof(sBg_Pal));
        LoadPalette(GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->pal, BG_PLTT_ID(7), PLTT_SIZE_4BPP);
        LoadPalette(sText_Pal, BG_PLTT_ID(1), sizeof(sText_Pal));
        gMain.state++;
        break;
    case 4:
        PutWindowTilemap(WIN_HEADER);
        FillWindowPixelBuffer(WIN_HEADER, PIXEL_FILL(1));
        PrintColored(WIN_HEADER, sText_Title, 4, 1, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY);
        CopyWindowToVram(WIN_HEADER, COPYWIN_FULL);
        PutWindowTilemap(WIN_LIST);
        PutWindowTilemap(WIN_DESC);
        DrawFrame(0, 2);
        DrawFrame(4, 8);
        DrawFrame(14, 4);
        CopyBgTilemapBufferToVram(1);
        DrawList();
        DrawDesc();
        CopyWindowToVram(WIN_LIST, COPYWIN_FULL);
        CopyWindowToVram(WIN_DESC, COPYWIN_FULL);
        gMain.state++;
        break;
    case 5:
        CreateTask(Task_RulesFadeIn, 0);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB);
        SetMainCallback2(MainCB2);
        return;
    }
}

void AoL_OpenRulesMenu(bool32 fromIntro, void (*returnCallback)(void))
{
    u32 i;

    if (fromIntro)
        AoL_BeginIntroRules();
    sMenu.fromIntro = fromIntro;
    sMenu.returnCallback = returnCallback;
    sMenu.cursor = 0;
    sMenu.top = 0;
    for (i = 0; i < AOL_RULE_COUNT; i++)
        sMenu.values[i] = AoL_GetRule(i);
    gMain.state = 0;
    SetMainCallback2(CB2_InitRulesMenu);
}

static void Task_RulesFadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_RulesInput;
}

static void MoveCursor(s32 delta)
{
    sMenu.cursor = (sMenu.cursor + ROW_COUNT + delta) % ROW_COUNT;
    if (sMenu.cursor < sMenu.top)
        sMenu.top = sMenu.cursor;
    else if (sMenu.cursor >= sMenu.top + ROWS_SHOWN)
        sMenu.top = sMenu.cursor - ROWS_SHOWN + 1;
    PlaySE(SE_SELECT);
    DrawList();
    DrawDesc();
}

static void Task_RulesInput(u8 taskId)
{
    if (JOY_NEW(A_BUTTON) && sMenu.cursor == ROW_DONE)
    {
        u32 i;
        PlaySE(SE_SELECT);
        for (i = 0; i < AOL_RULE_COUNT; i++)
        {
            if (!(i == AOL_RULE_NUZLOCKE && !sMenu.fromIntro))
                AoL_SetRule(i, sMenu.values[i]);
        }
        if (IsHardcorePicked() && sMenu.fromIntro)
            AoL_SetRule(AOL_RULE_LEVEL_CAPS, AOL_LEVEL_CAPS_HARD);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_RulesFadeOut;
    }
    else if (JOY_NEW(B_BUTTON | START_BUTTON))
    {
        if (sMenu.cursor != ROW_DONE)
            MoveCursor(ROW_DONE - sMenu.cursor);
    }
    else if (JOY_REPEAT(DPAD_UP))
    {
        MoveCursor(-1);
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        MoveCursor(1);
    }
    else if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT) && sMenu.cursor != ROW_DONE)
    {
        u32 rule = sRowRules[sMenu.cursor];
        u32 count = AoL_RuleValueCount(rule);

        if (IsRuleLocked(rule))
        {
            PlaySE(SE_FAILURE);
            return;
        }
        if (JOY_NEW(DPAD_RIGHT))
            sMenu.values[rule] = (sMenu.values[rule] + 1) % count;
        else
            sMenu.values[rule] = (sMenu.values[rule] + count - 1) % count;
        PlaySE(SE_SELECT);
        DrawList();
        DrawDesc();
    }
}

static void Task_RulesFadeOut(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        FreeAllWindowBuffers();
        SetMainCallback2(sMenu.returnCallback);
    }
}
