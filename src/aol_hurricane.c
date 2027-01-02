#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "field_weather.h"
#include "palette.h"
#include "random.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "constants/event_objects.h"
#include "constants/event_object_movement.h"
#include "constants/maps.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "constants/weather.h"

// Age of Legends test 171. (design note)
// from rayquaza, that's why you're going there to investigate it". 12:20pm: "have rayquaza fly across the screen left
// and then right before landing before you".
//
// The hurricane: Sky Pillar (outside and the summit) runs the downpour weather while Rayquaza is waiting there
// (the map scripts set it). On top of the rain, this adds the wind: grey streaks tearing across the screen right
// to left, and every few seconds a gust (a howl and the screen buffeted, only while you're walking about, so it
// never fights a scene's own camera). It all stops by itself once the weather is anything else (after Rayquaza
// joins you the summit clears).
//   AoL_HurricaneFrame()   called every overworld frame on those two maps (four_regions.c AoL_RiftTint)
//
// The fly-by: special AoL_RayquazaFlyBy, VAR_0x8004 = 0 right to left, 1 left to right; VAR_0x8005 = height on
// screen (sprite centre y). A big Rayquaza sweeps across the whole screen in about a second and a half and is gone.
// The script waits with a delay (about 80 frames covers it).

#define TAG_AOL_STREAK_GFX 0x5A80
#define TAG_AOL_STREAK_PAL 0x5A80
#define AOL_STREAK_MAX     7

static const u8 sAoLStreakGfx[128] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x33, 0x22,
    0x00, 0x00, 0x00, 0x00, 0x33, 0x33, 0x33, 0x33, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x12, 0x11, 0x11, 0x11,
    0x00, 0x00, 0x33, 0x23, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x11, 0x11, 0x11, 0x21,
    0x22, 0x22, 0x22, 0x22, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x22, 0x33, 0x03, 0x00,
    0x22, 0x22, 0x32, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const u16 sAoLStreakPal[16] = {
    RGB(0, 0, 0), RGB(29, 30, 31), RGB(22, 24, 27), RGB(16, 18, 22),
};
static const struct SpriteSheet sAoLStreakSheet = {sAoLStreakGfx, sizeof(sAoLStreakGfx), TAG_AOL_STREAK_GFX};
static const struct SpritePalette sAoLStreakSpritePal = {sAoLStreakPal, TAG_AOL_STREAK_PAL};
static const struct OamData sAoLStreakOam = {
    .shape = SPRITE_SHAPE(32x8),
    .size = SPRITE_SIZE(32x8),
    .priority = 1,
};
static void SpriteCB_AoLStreak(struct Sprite *sprite);
static const struct SpriteTemplate sAoLStreakTemplate = {
    .tileTag = TAG_AOL_STREAK_GFX,
    .paletteTag = TAG_AOL_STREAK_PAL,
    .oam = &sAoLStreakOam,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_AoLStreak,
};

static EWRAM_DATA u8 sAoLStreakCount = 0;
static EWRAM_DATA u8 sAoLStreakTimer = 0;
static EWRAM_DATA u16 sAoLGustTimer = 0;
static EWRAM_DATA u8 sAoLGustLeft = 0;
static EWRAM_DATA bool8 sAoLHurricaneOn = FALSE;

#define sSpeed  data[0]
#define sSub    data[1]

static void SpriteCB_AoLStreak(struct Sprite *sprite)
{
    sprite->x -= sprite->sSpeed;
    if (++sprite->sSub >= 3)    // the wind drives slightly down as well as across
    {
        sprite->sSub = 0;
        sprite->y++;
    }
    if (sprite->x < -24 || !sAoLHurricaneOn)
    {
        DestroySprite(sprite);
    }
}

static void AoL_SpawnStreak(bool32 gust)
{
    u8 id;

    if (sAoLStreakCount >= AOL_STREAK_MAX)
        return;
    if (GetSpriteTileStartByTag(TAG_AOL_STREAK_GFX) == 0xFFFF)
        LoadSpriteSheet(&sAoLStreakSheet);
    if (IndexOfSpritePaletteTag(TAG_AOL_STREAK_PAL) == 0xFF)
        LoadSpritePalette(&sAoLStreakSpritePal);
    id = CreateSprite(&sAoLStreakTemplate, DISPLAY_WIDTH + 20 + (Random() % 24), 6 + (Random() % (DISPLAY_HEIGHT - 20)), 1);
    if (id >= MAX_SPRITES)
        return;
    gSprites[id].sSpeed = (gust ? 11 : 7) + (Random() % 4);
    gSprites[id].sSub = Random() % 3;
}

#undef sSpeed
#undef sSub

static bool32 AoL_OnSkyPillar(void)
{
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    return map == MAP_SKY_PILLAR_TOP || map == MAP_SKY_PILLAR_OUTSIDE;
}

// A task, so the wind carries on through scenes and message boxes too (map scripts are frozen then)
static void Task_AoLHurricane(u8 taskId)
{
    if (GetCurrentWeather() != WEATHER_DOWNPOUR || !AoL_OnSkyPillar())
    {
        sAoLHurricaneOn = FALSE;   // the streaks see this and go
        if (sAoLGustLeft)
            SetCameraPanning(0, 0);
        sAoLGustLeft = 0;
        DestroyTask(taskId);
        return;
    }
    if (!sAoLHurricaneOn)
    {
        sAoLHurricaneOn = TRUE;
        sAoLStreakCount = 0;
        sAoLStreakTimer = 0;
        sAoLGustLeft = 0;
        sAoLGustTimer = 90 + (Random() % 90);
    }
    // count the streaks that are really up (a map change or a battle tears them down without telling us)
    {
        u32 i;
        sAoLStreakCount = 0;
        for (i = 0; i < MAX_SPRITES; i++)
            if (gSprites[i].inUse && gSprites[i].callback == SpriteCB_AoLStreak)
                sAoLStreakCount++;
    }

    if (sAoLStreakTimer)
        sAoLStreakTimer--;
    else
    {
        AoL_SpawnStreak(sAoLGustLeft != 0);
        sAoLStreakTimer = sAoLGustLeft ? 2 : 6 + (Random() % 10);
    }

    if (sAoLGustLeft)
    {
        sAoLGustLeft--;
        if (!ArePlayerFieldControlsLocked())
            SetCameraPanning(sAoLGustLeft ? ((sAoLGustLeft & 2) ? 2 : -2) : 0, 0);
        else if (sAoLGustLeft == 0)
            SetCameraPanning(0, 0);
    }
    else if (--sAoLGustTimer == 0)
    {
        sAoLGustTimer = 150 + (Random() % 150);   // a gust every 2.5 to 5 seconds
        sAoLGustLeft = 30;
        PlaySE((Random() & 1) ? SE_M_GUST : SE_M_GUST2);
    }
}

// From the field every free frame on the two maps, and special AoL_HurricaneStart from their ON_RESUME scripts
// (after a battle or a warp in). Starts the task if the storm is on and it isn't running.
void AoL_HurricaneFrame(void)
{
    if (GetCurrentWeather() == WEATHER_DOWNPOUR && AoL_OnSkyPillar() && !FuncIsActiveTask(Task_AoLHurricane))
    {
        sAoLHurricaneOn = FALSE;
        CreateTask(Task_AoLHurricane, 80);
    }
}

void AoL_HurricaneStart(void)
{
    AoL_HurricaneFrame();
}

// ---------------------------------------------------------------- the fly-by
#define sDx data[0]

static void SpriteCB_AoLRayquazaFlyBy(struct Sprite *sprite)
{
    sprite->x += sprite->sDx;
    if (sprite->x < -72 || sprite->x > DISPLAY_WIDTH + 72)
        DestroySpriteAndFreeResources(sprite);
}

void AoL_RayquazaFlyBy(void)
{
    bool32 east = gSpecialVar_0x8004 != 0;
    u8 id = CreateObjectGraphicsSprite(OBJ_EVENT_GFX_SPECIES(RAYQUAZA), SpriteCB_AoLRayquazaFlyBy,
                                       east ? -64 : DISPLAY_WIDTH + 64, gSpecialVar_0x8005, 0);
    struct Sprite *s;

    if (id >= MAX_SPRITES)
        return;
    s = &gSprites[id];
    s->oam.priority = 0;
    s->sDx = east ? 5 : -5;
    StartSpriteAnim(s, east ? ANIM_STD_GO_EAST : ANIM_STD_GO_WEST);
    PlaySE(SE_M_TWISTER);
}

#undef sDx
