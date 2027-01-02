#include "global.h"
#include "bg.h"
#include "event_data.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "script.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/rgb.h"

// Age of Legends: chapter cards ( (design note)
// time theres a black screen that says chapter 2 then chapter 3 and then finally chapter 4").
// special AoL_ShowChapterCard: VAR_0x8004 = chapter (2-4), VAR_0x8005 = 1 to leave the screen black at the
// end (when a warp follows). Follow it with waitstate. Chapter 1 is drawn by the intro (rowan_intro.c).

extern const u8 gText_AoL_Chapter1[], gText_AoL_Chapter1Name[];
extern const u8 gText_AoL_Chapter2[], gText_AoL_Chapter2Name[];
extern const u8 gText_AoL_Chapter3[], gText_AoL_Chapter3Name[];
extern const u8 gText_AoL_Chapter4[], gText_AoL_Chapter4Name[];
extern const u8 gText_AoL_Chapter5[], gText_AoL_Chapter5Name[];

static const u8 *const sChapterText[][2] = {
    {gText_AoL_Chapter1, gText_AoL_Chapter1Name},
    {gText_AoL_Chapter2, gText_AoL_Chapter2Name},
    {gText_AoL_Chapter3, gText_AoL_Chapter3Name},
    {gText_AoL_Chapter4, gText_AoL_Chapter4Name},
    {gText_AoL_Chapter5, gText_AoL_Chapter5Name},   // test 178: after the war
};

static const struct WindowTemplate sWindowTemplate_Chapter =
{
    .bg = 0,
    .tilemapLeft = 0,
    .tilemapTop = 6,
    .width = 30,
    .height = 8,
    .paletteNum = 15,
    .baseBlock = 1,
};

static const u8 sChapterTextColors[] = {TEXT_COLOR_TRANSPARENT, TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY};

#define tState     data[0]
#define tWindowId  data[1]
#define tTimer     data[2]
#define tChapter   data[3]
#define tStayBlack data[4]

static void Task_ChapterCard(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 i;

    switch (tState)
    {
    case 0:
        if (!gPaletteFade.active)
        {
            FadeScreen(FADE_TO_BLACK, 0);
            tState++;
        }
        break;
    case 1:
        if (gPaletteFade.active)
            break;
        tWindowId = AddWindow(&sWindowTemplate_Chapter);
        Menu_LoadStdPalAt(BG_PLTT_ID(15));
        FillWindowPixelBuffer(tWindowId, PIXEL_FILL(0));
        for (i = 0; i < 2; i++)
        {
            const u8 *str = sChapterText[tChapter - 1][i];
            AddTextPrinterParameterized3(tWindowId, FONT_NORMAL, (240 - GetStringWidth(FONT_NORMAL, str, 0)) / 2, 12 + i * 18, sChapterTextColors, TEXT_SKIP_DRAW, str);
        }
        PutWindowTilemap(tWindowId);
        CopyWindowToVram(tWindowId, COPYWIN_FULL);
        tTimer = 200;
        tState++;
        break;
    case 2:
        // about three seconds, or A/B once it has been up for half a second
        if (--tTimer == 0 || (tTimer < 170 && JOY_NEW(A_BUTTON | B_BUTTON)))
        {
            ClearWindowTilemap(tWindowId);
            CopyWindowToVram(tWindowId, COPYWIN_MAP);
            RemoveWindow(tWindowId);
            tTimer = 20;
            tState++;
        }
        break;
    case 3:
        if (--tTimer)
            break;
        if (tStayBlack)
        {
            DestroyTask(taskId);
            ScriptContext_Enable();
        }
        else
        {
            FadeScreen(FADE_FROM_BLACK, 0);
            tState++;
        }
        break;
    case 4:
        if (!gPaletteFade.active)
        {
            DestroyTask(taskId);
            ScriptContext_Enable();
        }
        break;
    }
}

void AoL_ShowChapterCard(void)
{
    u8 taskId = CreateTask(Task_ChapterCard, 80);
    u16 chapter = gSpecialVar_0x8004;

    if (chapter < 1 || chapter > ARRAY_COUNT(sChapterText))
        chapter = 1;
    gTasks[taskId].tChapter = chapter;
    gTasks[taskId].tStayBlack = gSpecialVar_0x8005;
}
