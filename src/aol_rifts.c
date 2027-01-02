// Age of Legends test 165: the three rifts.
//
// "the portals should not be there permanantly the whole game they should appear after obtaining mew two and
//  disappear after obtaining the pokemon inside" / "i also want route 224 to revert back to normal after defeating
//  and obtaining palkia" / "i want dialga palkia and giratina to heal back up to max hp after hitting red health or
//  0 health and transform into their origin forms mid battle too ... only when youre battling them to catch them."
//
// the author: Dialga first. Rowan rings once you've caught Rayquaza and left Sky Pillar (a rip in Celestic
// Town); with Dialga caught, Cynthia tells you about the rip at the end of Route 224; with Palkia caught, Lucas meets
// you on Route 224 and tells you about Turnback Cave. Each rift is open from being told until its Pokemon is yours.
// - Palkia's rift: while it's open (Cynthia has told you, Palkia not yet yours) Route 224, Seabreak Path and
//   Flower Paradise load their torn versions (LAYOUT_*_AOL_RIFT); otherwise the normal ones. GetMapLayout asks
//   AoL_RemapLayoutId, so a connected map is drawn torn or whole too.
// - The Origin Forme comeback: in a rift battle (FLAG_AOL_ORIGIN_BATTLE) a wild DIALGA, PALKIA or GIRATINA in its
//   normal forme can't be knocked out; the moment its HP is in the red (or a hit would have knocked it out, which
//   leaves it on 1 HP) it takes its Origin Forme and its HP is filled. Once: it's then in its Origin Forme.
#include "global.h"
#include "aol_rifts.h"
#include "field_effect.h"
#include "battle.h"
#include "battle_controllers.h"
#include "battle_interface.h"
#include "battle_scripts.h"
#include "battle_util.h"
#include "event_data.h"
#include "pokemon.h"
#include "constants/flags.h"
#include "constants/layouts.h"
#include "constants/maps.h"
#include "constants/event_objects.h"
#include "constants/event_object_movement.h"
#include "event_object_movement.h"
#include "palette.h"
#include "constants/rgb.h"
#include "random.h"
#include "sound.h"
#include "sprite.h"
#include "data/aol_time_rift_falls.h"
#include "data/aol_distortion_water.h"
#include "constants/songs.h"
#include "constants/species.h"

bool32 AoL_PalkiaRiftOpen(void)
{
    return FlagGet(FLAG_AOL_RIFT_PALKIA_TOLD) && !FlagGet(FLAG_SN_DONE_PALKIA);
}

bool32 AoL_DialgaRiftOpen(void)
{
    return FlagGet(FLAG_AOL_RIFT_DIALGA_TOLD) && !FlagGet(FLAG_SN_DONE_DIALGA);
}

bool32 AoL_GiratinaRiftOpen(void)
{
    return FlagGet(FLAG_AOL_RIFT_GIRATINA_TOLD) && !FlagGet(FLAG_SN_DONE_GIRATINA);
}

// special AoL_IsRiftOpen: VAR_0x8004 0 Palkia, 1 Dialga, 2 Giratina
bool8 AoL_IsRiftOpen(void)
{
    switch (gSpecialVar_0x8004)
    {
    case 0: return AoL_PalkiaRiftOpen();
    case 1: return AoL_DialgaRiftOpen();
    case 2: return AoL_GiratinaRiftOpen();
    }
    return FALSE;
}

u16 AoL_RemapLayoutId(u16 mapLayoutId)
{
    switch (mapLayoutId)
    {
    case LAYOUT_ROUTE224:
        return AoL_PalkiaRiftOpen() ? LAYOUT_ROUTE224_AOL_RIFT : mapLayoutId;
    case LAYOUT_SEABREAK_PATH_SOUTH:
        return AoL_PalkiaRiftOpen() ? LAYOUT_SEABREAK_PATH_SOUTH_AOL_RIFT : mapLayoutId;
    case LAYOUT_SEABREAK_PATH_NORTH:
        return AoL_PalkiaRiftOpen() ? LAYOUT_SEABREAK_PATH_NORTH_AOL_RIFT : mapLayoutId;
    case LAYOUT_FLOWER_PARADISE:
        return AoL_PalkiaRiftOpen() ? LAYOUT_FLOWER_PARADISE_AOL_RIFT : mapLayoutId;
    // test 167: while Dialga's rift is open, time is going wrong in Celestic's ruins: the
    // tunnel turns from temple to cave to a prehistoric cave the nearer you get to the portal
    case LAYOUT_CELESTIC_TOWN_RUINS:
        return AoL_DialgaRiftOpen() ? LAYOUT_CELESTIC_TOWN_RUINS_AOL_RIFT : mapLayoutId;
    // test 172: "make the turnback cave become more distorted the closer you get ... It should
    // all go back to normal after returning in the portal after catching giratina" (tools/aol172/turnback_rift.py)
    case LAYOUT_TURNBACK_CAVE_ROOM1:
        return AoL_GiratinaRiftOpen() ? LAYOUT_TURNBACK_CAVE_ROOM1_AOL_RIFT : mapLayoutId;
    case LAYOUT_TURNBACK_CAVE_PILLAR1:
        return AoL_GiratinaRiftOpen() ? LAYOUT_TURNBACK_CAVE_PILLAR1_AOL_RIFT : mapLayoutId;
    case LAYOUT_TURNBACK_CAVE_ROOM2:
        return AoL_GiratinaRiftOpen() ? LAYOUT_TURNBACK_CAVE_ROOM2_AOL_RIFT : mapLayoutId;
    case LAYOUT_TURNBACK_CAVE_PILLAR2:
        return AoL_GiratinaRiftOpen() ? LAYOUT_TURNBACK_CAVE_PILLAR2_AOL_RIFT : mapLayoutId;
    case LAYOUT_TURNBACK_CAVE_ROOM3:
        return AoL_GiratinaRiftOpen() ? LAYOUT_TURNBACK_CAVE_ROOM3_AOL_RIFT : mapLayoutId;
    case LAYOUT_TURNBACK_CAVE_PILLAR3:
        return AoL_GiratinaRiftOpen() ? LAYOUT_TURNBACK_CAVE_PILLAR3_AOL_RIFT : mapLayoutId;
    case LAYOUT_TURNBACK_CAVE_GIRATINA_ROOM:
        return AoL_GiratinaRiftOpen() ? LAYOUT_TURNBACK_CAVE_GIRATINA_ROOM_AOL_RIFT : mapLayoutId;
    }
    return mapLayoutId;
}

// the bridge's far half and the rift's island play Spear Pillar's music while the rift is open
u16 AoL_RiftMusic(u8 mapGroup, u8 mapNum)
{
    u16 map = (mapGroup << 8) | mapNum;
    if ((map == MAP_SEABREAK_PATH_NORTH || map == MAP_FLOWER_PARADISE) && AoL_PalkiaRiftOpen())
        return MUS_DPP_SPEAR_PILLAR;
    // test 167: "i want dialgas protal to sound the spear pillar song too"
    if (map == MAP_CELESTIC_TOWN_RUINS && AoL_DialgaRiftOpen())
        return MUS_DPP_SPEAR_PILLAR;
    return MUS_NONE;
}

// ------------------------------------------------------------------ the Origin Forme comeback
static u16 OriginOf(u16 species)
{
    switch (species)
    {
    case SPECIES_DIALGA:            return SPECIES_DIALGA_ORIGIN;
    case SPECIES_PALKIA:            return SPECIES_PALKIA_ORIGIN;
    case SPECIES_GIRATINA_ALTERED:  return SPECIES_GIRATINA_ORIGIN;
    }
    return SPECIES_NONE;
}

bool32 AoL_OriginComebackArmed(u32 battler)
{
    return FlagGet(FLAG_AOL_ORIGIN_BATTLE)
        && !(gBattleTypeFlags & BATTLE_TYPE_TRAINER)
        && battler < gBattlersCount
        && !IsOnPlayerSide(battler)
        && OriginOf(gBattleMons[battler].species) != SPECIES_NONE;
}

// a hit (or passive damage) that would knock it out leaves it on 1 HP instead
s32 AoL_OriginClampDamage(u32 battler, s32 damage)
{
    if (damage > 0 && AoL_OriginComebackArmed(battler) && damage >= gBattleMons[battler].hp)
        return gBattleMons[battler].hp > 0 ? gBattleMons[battler].hp - 1 : 0;
    return damage;
}

bool32 AoL_TryOriginComeback(u32 battler)
{
    struct Pokemon *mon;
    u16 target;

    if (!AoL_OriginComebackArmed(battler) || gBattleMons[battler].hp == 0)
        return FALSE;
    if (GetHPBarLevel(gBattleMons[battler].hp, gBattleMons[battler].maxHP) != HP_BAR_RED)
        return FALSE;

    target = OriginOf(gBattleMons[battler].species);
    mon = GetBattlerMon(battler);
    if (GetBattlerPartyState(battler)->changedSpecies == SPECIES_NONE)
        GetBattlerPartyState(battler)->changedSpecies = gBattleMons[battler].species;
    SetMonData(mon, MON_DATA_SPECIES, &target);
    gBattleMons[battler].species = target;
    RecalcBattlerStats(battler, mon, FALSE);
    gBattleScripting.battler = battler;
    SetHealAmount(battler, gBattleMons[battler].maxHP - gBattleMons[battler].hp);
    BattleScriptCall(BattleScript_AoLOriginComeback);
    return TRUE;
}

// ---------------------------------------------------------------------------
// test 167: the ancient plains inside Dialga's rift. "other fossil pokemon ... like aerodactyl.
// flying across the sky just for scenic effect." Test 168 took the fly-overs out ("Remove shiny arydactyl"); test 169
// brings back one ( (design note)
// slower and easier to see, it was just a bit too quick before"): a single Aerodactyl, half the speed, flapping at
// the normal rate, a little lower in the sky, no ground shadow (so it never reads as two), in a greyer palette
// (its overworld lilac looked shiny). The waterfall and the river shimmer.
// AoL_TimeRiftFrame runs every frame on that map (four_regions.c AoL_RiftTint); the flight itself is the sprite's
// own callback, so it carries on under a message box too.
// ---------------------------------------------------------------------------
#define TAG_AOL_FLYER_PAL 0x5A72
static EWRAM_DATA u8 sAoLFlyer = 0;
static EWRAM_DATA u8 sAoLFallsTick = 0;
static EWRAM_DATA u8 sAoLFlyerRetry = 0;
static const u16 sAoLFlyerPal[16] = {
    RGB(19, 26, 20), RGB(8, 8, 10), RGB(0, 0, 0), RGB(15, 14, 18), RGB(18, 17, 21), RGB(22, 22, 25), RGB(21, 18, 21),
    RGB(14, 12, 14), RGB(25, 25, 25), RGB(29, 29, 30), RGB(12, 2, 2), RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0),
    RGB(0, 0, 0), RGB(0, 0, 0),
};
static const struct SpritePalette sAoLFlyerSpritePal = {sAoLFlyerPal, TAG_AOL_FLYER_PAL};

#define sTimer  data[0]
#define sDx     data[1]
#define sFlying data[2]

static void SpriteCB_AoLFlyer(struct Sprite *sprite)
{
    if (!sprite->sFlying)
    {
        if (--sprite->sTimer > 0)
            return;
        sprite->sFlying = TRUE;
        if (Random() & 1)
        {
            sprite->x = -40;
            sprite->sDx = 1;
            StartSpriteAnim(sprite, ANIM_STD_GO_EAST);
        }
        else
        {
            sprite->x = DISPLAY_WIDTH + 40;
            sprite->sDx = -1;
            StartSpriteAnim(sprite, ANIM_STD_GO_WEST);
        }
        sprite->y = 28 + (Random() % 40);
        sprite->invisible = FALSE;
        if ((Random() % 2) == 0)
            PlayCry_Normal(SPECIES_AERODACTYL, -30);
        return;
    }
    sprite->x += sprite->sDx;
    if (sprite->x < -48 || sprite->x > DISPLAY_WIDTH + 48)
    {
        sprite->sFlying = FALSE;
        sprite->invisible = TRUE;
        sprite->sTimer = 360 + (Random() % 540);   // 6 to 15 seconds till the next pass
    }
}

static bool32 AoL_FlyerValid(void)
{
    return sAoLFlyer < MAX_SPRITES && gSprites[sAoLFlyer].inUse && gSprites[sAoLFlyer].callback == SpriteCB_AoLFlyer;
}

static void AoL_MakeFlyer(void)
{
    u8 pal;
    struct Sprite *f;

    if (sAoLFlyerRetry)
    {
        sAoLFlyerRetry--;
        return;
    }
    sAoLFlyer = CreateObjectGraphicsSprite(OBJ_EVENT_GFX_SPECIES(AERODACTYL), SpriteCB_AoLFlyer, -64, -64, 0);
    if (sAoLFlyer >= MAX_SPRITES)
    {
        sAoLFlyerRetry = 60;
        return;
    }
    f = &gSprites[sAoLFlyer];
    pal = LoadSpritePalette(&sAoLFlyerSpritePal);
    if (pal != 0xFF)
        f->oam.paletteNum = pal;
    f->oam.priority = 0;
    f->invisible = TRUE;
    f->sFlying = FALSE;
    f->sTimer = 150 + (Random() % 150);    // the first one soon after you arrive
}

#undef sTimer
#undef sDx
#undef sFlying

// Called by AllocSpriteTiles when there's no room (31 Dec): Dialga needs one unbroken run of 384 tiles, so the flyer
// gives its own up and comes back later. Returns TRUE if it did.
bool32 AoL_TryFreeFlyerTiles(void)
{
    u16 start;

    if (!AoL_FlyerValid())
        return FALSE;
    start = gSprites[sAoLFlyer].sheetTileStart;
    DestroySprite(&gSprites[sAoLFlyer]);
    FieldEffectFreeTilesIfUnused(start);
    sAoLFlyerRetry = 255;
    return TRUE;
}

void AoL_TimeRiftFrame(void)
{
    u32 i;
    u16 *pal, last;

    // the waterfall and the river shimmer: its four colours roll round every 8 frames
    if (++sAoLFallsTick >= 8)
    {
        sAoLFallsTick = 0;
        pal = &gPlttBufferUnfaded[AOL_TIME_RIFT_FALLS_SLOT * 16];
        last = pal[sAoLFallsIdx[3]];
        for (i = 3; i > 0; i--)
            pal[sAoLFallsIdx[i]] = pal[sAoLFallsIdx[i - 1]];
        pal[sAoLFallsIdx[0]] = last;
        if (!gPaletteFade.active)
            CpuCopy16(pal, &gPlttBufferFaded[AOL_TIME_RIFT_FALLS_SLOT * 16], 32);
    }
    if (!AoL_FlyerValid())
        AoL_MakeFlyer();
}

// ---------------------------------------------------------------------------
// test 172: while Giratina's
// rift is open, Turnback Cave's rooms past the entrance waver like heat haze, more in each room you go through and most
// right at the portal: every line of the map is pushed a little sideways along a slow moving wave (an H-blank DMA of
// the three map layers' scroll registers, rebuilt each V-blank from the camera's own scroll). People and the text
// layer don't move with it. Off again everywhere else (and whenever another scanline effect is running).
#include "gpu_regs.h"
#include "scanline_effect.h"
#include "trig.h"

// the wave borrows the scanline effect's first buffer (960 u16 = 160 lines x 6): it only runs while that's idle
#define sAoLWaveBuf (gScanlineEffectRegBuffers[0])
static EWRAM_DATA bool8 sAoLWaveOn = FALSE;
static EWRAM_DATA u8 sAoLWaveAmp = 0;   // quarter pixels
static EWRAM_DATA u16 sAoLWaveT = 0;

void AoL_DistortionWaveSetAmp(u32 quarterPixels)
{
    sAoLWaveAmp = quarterPixels;
}

// called from field_camera.c FieldUpdateBgTilemapScroll (V-blank) with the map layers' scroll for this frame
static void AoL_DistortionWorldWater(void);

void AoL_DistortionWaveVBlank(u16 hofs, u16 vofs)
{
    u32 line;

    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_AOL_DISTORTION_WORLD)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_AOL_DISTORTION_WORLD))
        AoL_DistortionWorldWater();

    if (sAoLWaveAmp == 0 || gScanlineEffect.state != 0)
    {
        if (sAoLWaveOn && gScanlineEffect.state == 0)
            DmaStop(0);
        sAoLWaveOn = FALSE;
        return;
    }
    sAoLWaveT++;
    for (line = 0; line < DISPLAY_HEIGHT; line++)
    {
        // line + 1: the DMA after line N's drawing sets up line N + 1 (line 0 keeps the plain scroll)
        s32 w = (gSineTable[((line + 1) * 5 + sAoLWaveT * 2) & 0xFF] * sAoLWaveAmp) >> 10;
        u16 *p = &sAoLWaveBuf[line * 6];
        p[0] = p[2] = p[4] = hofs + w;
        p[1] = p[3] = p[5] = vofs;
    }
    DmaStop(0);
    DmaSet(0, (const u32 *)sAoLWaveBuf, &REG_BG1HOFS, ((DMA_ENABLE | DMA_START_HBLANK | DMA_REPEAT | DMA_32BIT | DMA_DEST_RELOAD) << 16) | 3);
    sAoLWaveOn = TRUE;
}

// 0 outside Turnback Cave (or with the rift shut), else how deep in you are: 1 (Room 1) .. 7 (the altar room)
u32 AoL_TurnbackRiftDepth(void)
{
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;

    if (!AoL_GiratinaRiftOpen())
        return 0;
    switch (map)
    {
    case MAP_TURNBACK_CAVE_ROOM1:         return 1;
    case MAP_TURNBACK_CAVE_PILLAR1:       return 2;
    case MAP_TURNBACK_CAVE_ROOM2:         return 3;
    case MAP_TURNBACK_CAVE_PILLAR2:       return 4;
    case MAP_TURNBACK_CAVE_ROOM3:         return 5;
    case MAP_TURNBACK_CAVE_PILLAR3:       return 6;
    case MAP_TURNBACK_CAVE_GIRATINA_ROOM: return 7;
    }
    return 0;
}

// test 172: the sideways waterfall's four
// band colours roll round every 5 frames, so the bands run east off the island into the void
static EWRAM_DATA u8 sAoLDWWaterTick = 0;

static void AoL_DistortionWorldWater(void)
{
    u32 i;
    u16 *pal, last;

    if (++sAoLDWWaterTick < 5)
        return;
    sAoLDWWaterTick = 0;
    pal = &gPlttBufferUnfaded[AOL_DISTORTION_WATER_SLOT * 16];
    last = pal[sAoLDistortionWaterIdx[3]];
    for (i = 3; i > 0; i--)
        pal[sAoLDistortionWaterIdx[i]] = pal[sAoLDistortionWaterIdx[i - 1]];
    pal[sAoLDistortionWaterIdx[0]] = last;
    if (!gPaletteFade.active)
        CpuCopy16(pal, &gPlttBufferFaded[AOL_DISTORTION_WATER_SLOT * 16], 32);
}

