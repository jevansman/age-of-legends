#include "global.h"
#include "bg.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_weather.h"
#include "gpu_regs.h"
#include "main.h"
#include "palette.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "trig.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Age of Legends: GOLD's red GYARADOS in the air. (design note)
// more like its flying up in the sky and landing and then reverting to its original grounded sprite. maybe
// in between them taking off and arriving at orange islands their should be a quick cut scene of them
// flying through the clouds".
//
// 1. Height. The flying GYARADOS is two object events (a head half and a tail half). While it flies they
//    are drawn some pixels above where they stand, so the shadow stays on the ground under them and they
//    read as up in the air; the height changes smoothly for a climb or a descent.
//      special AoL_SerpentAltitude: VAR_0x8004 head local id, VAR_0x8005 tail local id,
//                                   VAR_0x8006 height now, VAR_0x8007 height to reach, VAR_0x8008 frames
//      special AoL_SerpentApply:    put the two halves at the current height at once (after they have just
//                                   been taken off and put back on with another picture)
//      special AoL_SerpentAltitudeOff
// 2. The clouds. special AoL_SkyFlight (then waitstate), with the screen already black: a few seconds of
//    the three of you on GYARADOS streaming through the clouds, then black again.
//      VAR_0x8004 = 0 flying west (to the island), 1 flying east (home)

static EWRAM_DATA u8 sSerpentIds[2] = {0};
static EWRAM_DATA s16 sSerpentHeight = 0;
static EWRAM_DATA bool8 sSerpentUp = FALSE;

#define tFrom   data[0]
#define tTo     data[1]
#define tFrames data[2]
#define tTime   data[3]

void AoL_SerpentApply(void)
{
    u32 i;
    u8 objId;

    if (!sSerpentUp)
        return;
    for (i = 0; i < 2; i++)
    {
        if (!TryGetObjectEventIdByLocalIdAndMap(sSerpentIds[i], gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &objId))
            gSprites[gObjectEvents[objId].spriteId].y2 = -sSerpentHeight;
    }
}

static void Task_SerpentAltitude(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (!sSerpentUp)
    {
        DestroyTask(taskId);
        return;
    }
    if (tTime < tFrames)
        tTime++;
    sSerpentHeight = tFrom + (tTo - tFrom) * tTime / tFrames;
    AoL_SerpentApply();
}

void AoL_SerpentAltitude(void)
{
    u8 taskId = FindTaskIdByFunc(Task_SerpentAltitude);

    if (taskId == TASK_NONE)
        taskId = CreateTask(Task_SerpentAltitude, 80);
    sSerpentIds[0] = gSpecialVar_0x8004;
    sSerpentIds[1] = gSpecialVar_0x8005;
    gTasks[taskId].tFrom = gSpecialVar_0x8006;
    gTasks[taskId].tTo = gSpecialVar_0x8007;
    gTasks[taskId].tFrames = max(1, gSpecialVar_0x8008);
    gTasks[taskId].tTime = 0;
    sSerpentHeight = gSpecialVar_0x8006;
    sSerpentUp = TRUE;
    AoL_SerpentApply();
}

void AoL_SerpentAltitudeOff(void)
{
    sSerpentUp = FALSE;
    sSerpentHeight = 0;
}

#undef tFrom
#undef tTo
#undef tFrames
#undef tTime

// ------------------------------------------------------------------ through the clouds

extern const u8 gWeatherCloudTiles[];

#define TAG_SKY_CLOUD 0x5A10
#define NUM_SKY_CLOUDS 7
#define SKY_FRAMES 230

static const u16 sSkyCloudPalette[16] = {
    RGB(8, 18, 31), RGB(31, 31, 31), RGB(22, 27, 31), RGB(25, 28, 31), RGB(18, 24, 31), RGB(29, 30, 31),
};
static const u16 sSkyColor = RGB(8, 18, 31);
static const u8 sSolidTile[32] = {[0 ... 31] = 0x11};

static const struct SpriteSheet sSkyCloudSheet = {gWeatherCloudTiles, 0x800, TAG_SKY_CLOUD};
static const struct SpritePalette sSkyCloudSpritePalette = {sSkyCloudPalette, TAG_SKY_CLOUD};

static const struct OamData sSkyCloudOam = {
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
    .priority = 0,
};

static void SpriteCB_SkyCloud(struct Sprite *sprite)
{
    // data[0] = speed in 1/16 pixels a frame (signed), data[1] = fraction
    sprite->data[1] += sprite->data[0];
    sprite->x += sprite->data[1] >> 4;
    sprite->data[1] &= 0xF;
    if (sprite->data[0] > 0 && sprite->x > 240 + 40)
        sprite->x -= 240 + 96;
    else if (sprite->data[0] < 0 && sprite->x < -40)
        sprite->x += 240 + 96;
}

static const struct SpriteTemplate sSkyCloudTemplate = {
    .tileTag = TAG_SKY_CLOUD,
    .paletteTag = TAG_SKY_CLOUD,
    .oam = &sSkyCloudOam,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_SkyCloud,
};

static void SpriteCB_SkySerpent(struct Sprite *sprite)
{
    sprite->data[0] += 3;
    sprite->y2 = gSineTable[sprite->data[0] & 0xFF] >> 6;     // a slow rise and fall of a few pixels
}

// x, y, speed (1/16 px a frame), in front of GYARADOS?
static const s16 sSkyClouds[NUM_SKY_CLOUDS][4] = {
    { 20,  24,  40, 0}, {150,  40,  56, 0}, { 90, 120,  72, 0}, {230, 104,  48, 0},
    { 60, 150, 104, 1}, {200, 164, 128, 1}, {130,   6,  88, 0},
};

#define tState  data[0]
#define tTimer  data[1]
#define tHead   data[2]
#define tTail   data[3]
#define tSaved  data[4]
#define tEast   data[5]
#define tCloud(i) data[6 + (i)]

static void Task_SkyFlight(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 i;

    switch (tState)
    {
    case 0:
        if (gPaletteFade.active)
            break;
        // a plain sky over the whole screen, on the text layer, so the map and everyone on it are behind it
        tSaved = gPlttBufferUnfaded[BG_PLTT_ID(14) + 1];
        LoadBgTiles(0, sSolidTile, sizeof(sSolidTile), 1);
        gPlttBufferUnfaded[BG_PLTT_ID(14) + 1] = sSkyColor;
        FillBgTilemapBufferRect(0, 1, 0, 0, 32, 32, 14);
        CopyBgTilemapBufferToVram(0);
        LoadSpriteSheet(&sSkyCloudSheet);
        LoadSpritePalette(&sSkyCloudSpritePalette);
        for (i = 0; i < NUM_SKY_CLOUDS; i++)
        {
            u8 id = CreateSprite(&sSkyCloudTemplate, sSkyClouds[i][0], sSkyClouds[i][1], sSkyClouds[i][3] ? 2 : 20 + i);
            tCloud(i) = id;
            if (id != MAX_SPRITES)
                gSprites[id].data[0] = tEast ? -sSkyClouds[i][2] : sSkyClouds[i][2];
        }
        // GYARADOS with GOLD and RED on the head half and you on the tail half
        tHead = CreateObjectGraphicsSprite(OBJ_EVENT_GFX_AOL_GOLD_GYARADOS, SpriteCB_SkySerpent, tEast ? 152 : 88, 84, 10);
        tTail = CreateObjectGraphicsSprite(VarGet(VAR_OBJ_GFX_ID_0), SpriteCB_SkySerpent, tEast ? 88 : 152, 84, 10);
        for (i = 0; i < 2; i++)
        {
            u8 id = (i == 0) ? tHead : tTail;
            if (id != MAX_SPRITES)
            {
                gSprites[id].oam.priority = 0;
                gSprites[id].data[0] = 0;
                StartSpriteAnim(&gSprites[id], tEast ? ANIM_STD_GO_EAST : ANIM_STD_GO_WEST);
            }
        }
        BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
        FadeScreen(FADE_FROM_BLACK, 0);
        PlaySE(SE_M_FLY);
        tTimer = SKY_FRAMES;
        tState++;
        break;
    case 1:
        if (tTimer == SKY_FRAMES / 2)
            PlaySE(SE_M_FLY);
        if (--tTimer == 0)
        {
            FadeScreen(FADE_TO_BLACK, 0);
            tState++;
        }
        break;
    case 2:
        if (gPaletteFade.active)
            break;
        for (i = 0; i < NUM_SKY_CLOUDS; i++)
        {
            if (tCloud(i) != MAX_SPRITES)
                DestroySprite(&gSprites[tCloud(i)]);
        }
        if (tHead != MAX_SPRITES)
            DestroySprite(&gSprites[tHead]);
        if (tTail != MAX_SPRITES)
            DestroySprite(&gSprites[tTail]);
        FreeSpriteTilesByTag(TAG_SKY_CLOUD);
        FreeSpritePaletteByTag(TAG_SKY_CLOUD);
        FillBgTilemapBufferRect(0, 0, 0, 0, 32, 32, 0);
        CopyBgTilemapBufferToVram(0);
        gPlttBufferUnfaded[BG_PLTT_ID(14) + 1] = tSaved;
        ScriptContext_Enable();
        DestroyTask(taskId);
        break;
    }
}

void AoL_SkyFlight(void)
{
    u8 taskId = CreateTask(Task_SkyFlight, 80);

    gTasks[taskId].tState = 0;
    gTasks[taskId].tEast = (gSpecialVar_0x8004 != 0);
    AoL_SerpentAltitudeOff();
}
