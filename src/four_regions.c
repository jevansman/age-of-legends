// Four Regions: Kanto, Johto, Hoenn and Sinnoh in one game.
//
// Each region keeps its own 8 badges and has its own level cap, PokeMMO
// style: the cap is the level of the ace of the next gym leader in that
// region (or the Champion's ace once all 8 badges are won), and beating
// the region's Champion removes it. Pokémon over the cap can't be used in
// that region: the ferry sends them to the PC before you land, the PC
// won't hand them back, and gifts or catches over the cap go to the PC.
#include "global.h"
#include "aol_rifts.h"
#include "aol_rematch.h"
#include "aol_legend_builds.h"
#include "aol_rules.h"
#include "aol_abilities.h"
#include "aol_arceus.h"
#include "battle.h"
#include "field_player_avatar.h"
#include "pokedex.h"
#include "event_data.h"
#include "four_regions.h"
#include "constants/weather.h"
#include "strings.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "string_util.h"
#include "constants/flags.h"
#include "constants/vars.h"
#include "constants/maps.h"
#include "constants/four_regions.h"
#include "constants/opponents.h"
#include "constants/region_map_sections.h"
#include "constants/songs.h"
#include "item.h"
#include "party_menu.h"
#include "constants/items.h"
#include "constants/item.h"
#include "pokeball.h"
#include "overworld.h"
#include "load_save.h"
#include "field_screen_effect.h"
#include "main.h"
#include "item_menu.h"
#include "script.h"
#include "event_scripts.h"
#include "constants/field_move.h"
#include "constants/trainers.h"
#include "wild_encounter.h"
#include "constants/wild_encounter.h"
#include "data.h"
#include "random.h"
#include "constants/battle.h"
#include "move.h"
#include "metatile_behavior.h"
#include "sound.h"
#include "bike.h"
#include "evolution_scene.h"
#include "palette.h"
#include "constants/rgb.h"
#include "caps.h"

#define NUM_REGION_BADGES 8

// Age of Legends (master script, sections 01 and 11): the cap is the next
// gym leader's level, in the script's gym order for that region, then the
// Champion's top level (Elite Four 58-65, Champions 66-70).
// Age of Legends test 128: level rework applied (tools/four_regions/region_levels.py): each region ends
// 3 levels after the one before (Kanto 61, Johto 64, Hoenn 67, Sinnoh 70), so the last
// region's team can be used in the next League.
static const u8 sLevelCaps[][NUM_REGION_BADGES + 1] =
{
    [REGION_KANTO]  = {15, 20, 25, 34, 40, 44, 48, 50, 61}, // Age of Legends test 129: Blaine 47 -> 48 (kanto_caps.py, then kanto_caps_blaine.py)
    [REGION_JOHTO]  = {15, 20, 26, 31, 36, 42, 47, 52, 64},
    [REGION_HOENN]  = {15, 21, 26, 35, 39, 43, 49, 55, 67},
    [REGION_SINNOH] = {15, 21, 27, 36, 40, 45, 51, 57, 70},
};

static const u8 *const sRegionNames[] =
{
    [REGION_KANTO]  = COMPOUND_STRING("Kanto"),
    [REGION_JOHTO]  = COMPOUND_STRING("Johto"),
    [REGION_HOENN]  = COMPOUND_STRING("Hoenn"),
    [REGION_SINNOH] = COMPOUND_STRING("Sinnoh"),
};

// struct MapHeader is laid out to match what mapjson writes.
STATIC_ASSERT(offsetof(struct MapHeader, regionMapSectionId) == 0x14, MapHeaderMapSecOffset);
STATIC_ASSERT(offsetof(struct MapHeader, nightMusic) == 0x18, MapHeaderNightMusicOffset);
STATIC_ASSERT(offsetof(struct MapHeader, battleType) == 0x1C, MapHeaderBattleTypeOffset);
STATIC_ASSERT(offsetof(struct MapHeader, region) == 0x1D, MapHeaderRegionOffset);
STATIC_ASSERT(sizeof(struct MapHeader) == 0x20, MapHeaderSize);
STATIC_ASSERT(MAPSEC_JOHTO_VICTORY_ROAD < METLOC_SPECIAL_EGG, CatchableMapSecsFitInMetLocation);

static enum Region SanitizeRegion(u32 region)
{
    switch (region)
    {
    case REGION_KANTO:
    case REGION_JOHTO:
    case REGION_HOENN:
        return region;
    default:
        return REGION_SINNOH;
    }
}

// Age of Legends: Kanto and Johto share one Pokemon League, walked to the HeartGold way:
// Reception Gate -> Victory Road -> Route 23 -> Indigo Plateau. Those maps belong to Kanto until Kanto's
// Hall of Fame, and to Johto from then on.
static bool32 IsSharedLeagueMap(void)
{
    static const u16 sSharedLeagueMaps[] = {
        MAP_RECEPTION_GATE, MAP_VICTORY_ROAD_KANTO_1F, MAP_VICTORY_ROAD_KANTO_B1F, MAP_VICTORY_ROAD_KANTO_B2F,
        MAP_ROUTE23_JOHTO, MAP_INDIGO_PLATEAU, MAP_INDIGO_PLATEAU_POKEMON_CENTER_1F, MAP_INDIGO_PLATEAU_POKEMON_CENTER_2F,
        MAP_POKEMON_LEAGUE_LORELEIS_ROOM, MAP_POKEMON_LEAGUE_BRUNOS_ROOM, MAP_POKEMON_LEAGUE_AGATHAS_ROOM,
        MAP_POKEMON_LEAGUE_LANCES_ROOM, MAP_POKEMON_LEAGUE_CHAMPIONS_ROOM, MAP_POKEMON_LEAGUE_HALL_OF_FAME,
    };
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sSharedLeagueMaps); i++)
    {
        if (sSharedLeagueMaps[i] == map)
            return TRUE;
    }
    return FALSE;
}

enum Region GetCurrentRegion(void)
{
    if (IsSharedLeagueMap())
        return FlagGet(FLAG_KANTO_GAME_CLEAR) ? REGION_JOHTO : REGION_KANTO;
    return SanitizeRegion(gMapHeader.region);
}

// Script special: VAR_RESULT = the region you're in (FR_REGION_* values).
// Age of Legends: indoor burial grounds, which use the graveyard battle background:
// Kanto's Pokemon Tower, the inside of Hoenn's Mt. Pyre and Sinnoh's Lost Tower.
bool32 FourRegions_IsGraveyardMap(void)
{
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;

    return (map >= MAP_POKEMON_TOWER_1F && map <= MAP_POKEMON_TOWER_7F)
        || (map >= MAP_MT_PYRE_1F && map <= MAP_MT_PYRE_6F)
        || (map >= MAP_LOST_TOWER_1F && map <= MAP_LOST_TOWER_5F);
}

// Test 122: SHAMOUTI ISLAND is on both the KANTO and the JOHTO map, like the INDIGO PLATEAU.
// While you're there it counts as the region you flew in from (FLAG_AOL_SH_FROM_JOHTO): that region's map
// for Fly, its level cap and its name for where POKéMON were met. GOLD's trip and KANTO's Fly count as KANTO.
static void SetStormWeatherIfRough(void);

void FourRegions_AdjustMapHeader(void)
{
    SetStormWeatherIfRough(); // test 131
    if (gMapHeader.regionMapSectionId == MAPSEC_SHAMOUTI_ISLAND && FlagGet(FLAG_AOL_SH_FROM_JOHTO))
    {
        gMapHeader.regionMapSectionId = MAPSEC_SHAMOUTI_ISLAND_JOHTO;
        gMapHeader.region = REGION_JOHTO;
    }
    // Test 241 (FLY to the INDIGO PLATEAU from both regions): the INDIGO PLATEAU's map says
    // JOHTO; if you came from KANTO (Route 22, or by Fly) you get KANTO's Fly map there, so you can Fly home again.
    // GetCurrentRegion still goes by which League you're on (IsSharedLeagueMap).
    if (gMapHeader.regionMapSectionId == MAPSEC_JOHTO_LEAGUE && FlagGet(FLAG_AOL_INDIGO_FROM_KANTO))
        gMapHeader.regionMapSectionId = MAPSEC_INDIGO_PLATEAU;
}

// Test 122: no Fly off SHAMOUTI ISLAND until GOLD has flown you home the first time.
bool32 FourRegions_IsShamoutiStoryOnIsland(void)
{
    if (gMapHeader.regionMapSectionId != MAPSEC_SHAMOUTI_ISLAND && gMapHeader.regionMapSectionId != MAPSEC_SHAMOUTI_ISLAND_JOHTO)
        return FALSE;
    return !FlagGet(FLAG_AOL_SHAMOUTI_RETURN) && !FlagGet(FLAG_AOL_SHAMOUTI_DONE);
}

u16 FourRegions_GetCurrentRegion(void)
{
    return GetCurrentRegion();
}

u16 GetRegionBadgeFlag(enum Region region, u32 badgeIndex)
{
    switch (SanitizeRegion(region))
    {
    case REGION_KANTO:
        return FLAG_KANTO_BADGE01_GET + badgeIndex;
    case REGION_JOHTO:
        return FLAG_JOHTO_BADGE01_GET + badgeIndex;
    case REGION_HOENN:
        return FLAG_HOENN_BADGE01_GET + badgeIndex;
    default:
        return FLAG_BADGE01_GET + badgeIndex;
    }
}

u32 GetRegionBadgeCount(enum Region region)
{
    u32 i, count = 0;

    for (i = 0; i < NUM_REGION_BADGES; i++)
    {
        if (FlagGet(GetRegionBadgeFlag(region, i)))
            count++;
    }
    return count;
}

u32 GetCurrentRegionBadgeCount(void)
{
    return GetRegionBadgeCount(GetCurrentRegion());
}

bool32 IsRegionChampionDefeated(enum Region region)
{
    switch (SanitizeRegion(region))
    {
    case REGION_KANTO:
        // Test 121 (playthrough blocker): the Hall of Fame resets the Champion's trainer
        // flags for rematches, which locked the Johto gate. The game-clear flag sticks.
        return FlagGet(FLAG_KANTO_GAME_CLEAR)
            || FlagGet(TRAINER_FLAG(TRAINER_CHAMPION_FIRST_SQUIRTLE))
            || FlagGet(TRAINER_FLAG(TRAINER_CHAMPION_FIRST_BULBASAUR))
            || FlagGet(TRAINER_FLAG(TRAINER_CHAMPION_FIRST_CHARMANDER));
    case REGION_JOHTO:
        return FlagGet(FLAG_JOHTO_CHAMPION_DEFEATED);
    case REGION_HOENN:
#ifdef TRAINER_HOENN_WALLACE
        return FlagGet(TRAINER_FLAG(TRAINER_HOENN_WALLACE));
#else
        return FALSE;
#endif
    default:
        return FlagGet(TRAINER_FLAG(TRAINER_WALLACE)); // Lider Morti's Cynthia
    }
}

#define AOL_POST_SINNOH_LEVEL_CAP 78  // Giovanni's top level in the war

u32 GetRegionLevelCap(enum Region region)
{
    region = SanitizeRegion(region);
    // Delta playtest: from the border to Prof. Elm's lab you still travel with your Kanto team, and Routes 26 and 27
    // have Lv50 Trainers. Until you have your Johto starter Johto keeps Kanto's cap (it used to be a no-badge cap,
    // so the whole team ignored orders and fell asleep there).
    if (region == REGION_JOHTO && IsRegionChampionDefeated(REGION_KANTO) && !FlagGet(FLAG_JOHTO_STARTER_RECEIVED))
        region = REGION_KANTO;
    if (IsRegionChampionDefeated(region))
    {
        // Playtest change: once a region's League is won, its cap becomes the next
        // region's Champion level (Kanto 64, Johto 67, Hoenn 70); Sinnoh's becomes 78, Giovanni's level in
        // the war. Every cap lifts once the World Tournament opens (my call: when its ferry opens, after
        // the funeral, so you can train for the Lv100 field before you sail).
        if (FlagGet(FLAG_AOL_FUNERAL_DONE) || FlagGet(FLAG_AOL_WT_OPENED) || FlagGet(FLAG_AOL_WORLD_CHAMPION))
            return MAX_LEVEL;
        if (region < REGION_SINNOH)
            return sLevelCaps[region + 1][NUM_REGION_BADGES];
        return AOL_POST_SINNOH_LEVEL_CAP;
    }
    return sLevelCaps[region][GetRegionBadgeCount(region)];
}

// Test 122: "no level caps on shamouti island".
static bool32 IsOnShamoutiIsland(void)
{
    return gMapHeader.regionMapSectionId == MAPSEC_SHAMOUTI_ISLAND
        || gMapHeader.regionMapSectionId == MAPSEC_SHAMOUTI_ISLAND_JOHTO;
}

u32 GetCurrentRegionLevelCap(void)
{
    if (IsOnShamoutiIsland())
        return MAX_LEVEL;
    return GetRegionLevelCap(GetCurrentRegion());
}

// Age of Legends test 152: the Champion's level, the cap once that League is won (rematch levels)
u32 GetRegionFinalLevelCap(enum Region region)
{
    return sLevelCaps[SanitizeRegion(region)][NUM_REGION_BADGES];
}

// Age of Legends: every roaming Pokemon in the game is met at the
// player's level cap in its region. Once that region's League is won there is no cap
// any more, so it stays at the last one (my call: 70, not 100).
u32 FourRegions_RoamerLevel(u32 region)
{
    region = SanitizeRegion(region);
    if (FlagGet(FLAG_AOL_WORLD_CHAMPION)) // test 151: every legend is level 100 after the World Tournament
        return MAX_LEVEL;
    if (IsRegionChampionDefeated(region))
        return sLevelCaps[region][NUM_REGION_BADGES];
    return GetRegionLevelCap(region);
}

bool32 IsMonOverRegionLevelCap(struct Pokemon *mon, enum Region region)
{
    if (!AoL_LevelCapsHard()) // test 148: soft or no level caps
        return FALSE;
    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
        return FALSE;
    if (region == GetCurrentRegion() && IsOnShamoutiIsland())
        return FALSE;
    return GetMonData(mon, MON_DATA_LEVEL) > GetRegionLevelCap(region);
}

bool32 IsBoxMonOverCurrentLevelCap(struct BoxPokemon *boxMon)
{
    if (!AoL_LevelCapsHard()) // test 148: soft or no level caps
        return FALSE;
    if (GetBoxMonData(boxMon, MON_DATA_SPECIES) == SPECIES_NONE || GetBoxMonData(boxMon, MON_DATA_IS_EGG))
        return FALSE;
    return GetLevelFromBoxMonExp(boxMon) > GetCurrentRegionLevelCap();
}

static u32 CountEmptyBoxSlots(void)
{
    u32 box, pos, count = 0;

    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
        {
            if (GetBoxMonDataAt(box, pos, MON_DATA_SPECIES) == SPECIES_NONE)
                count++;
        }
    }
    return count;
}

// VAR_0x8009 = destination region (FR_REGION_*).
// Sets VAR_RESULT:
//   FR_FERRY_OK          nothing over the destination's cap
//   FR_FERRY_DEPOSIT     some Pokémon will go to the PC (count in STR_VAR_3)
//   FR_FERRY_NO_MONS     every Pokémon is over the cap, so the ferry won't sail
//   FR_FERRY_PC_FULL     not enough room in the PC (slots needed in STR_VAR_3)
// STR_VAR_1 = the destination's cap, STR_VAR_2 = its name.
void FourRegions_BufferCountPhrase(u32 count, bool32 spaces);
void FourRegions_CheckFerryParty(void)
{
    enum Region dest = SanitizeRegion(gSpecialVar_0x8009);
    u32 i, over = 0, usable = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
            continue;
        if (IsMonOverRegionLevelCap(mon, dest))
            over++;
        else if (!GetMonData(mon, MON_DATA_IS_EGG))
            usable++;
    }

    ConvertIntToDecimalStringN(gStringVar1, GetRegionLevelCap(dest), STR_CONV_MODE_LEFT_ALIGN, 3);
    StringCopy(gStringVar2, sRegionNames[dest]);
    ConvertIntToDecimalStringN(gStringVar3, over, STR_CONV_MODE_LEFT_ALIGN, 1);

    if (over == 0)
        gSpecialVar_Result = FR_FERRY_OK;
    else if (usable == 0)
        gSpecialVar_Result = FR_FERRY_NO_MONS;
    else if (CountEmptyBoxSlots() < over)
        gSpecialVar_Result = FR_FERRY_PC_FULL;
    else
        gSpecialVar_Result = FR_FERRY_DEPOSIT;
    // test 136 (play-test): "1 of your Pokemon are" -> STR_VAR_3 carries the whole phrase, singular or plural
    FourRegions_BufferCountPhrase(over, gSpecialVar_Result == FR_FERRY_PC_FULL);
}

static const u8 sText_OneMonIs[] = _("1 of your Pokémon is");
static const u8 sText_MonsAre[] = _(" of your Pokémon are");
static const u8 sText_OneSpace[] = _("1 space");
static const u8 sText_Spaces[] = _(" spaces");

// STR_VAR_3 = "N of your Pokémon is/are" (spaces FALSE) or "N space(s)" (spaces TRUE).
void FourRegions_BufferCountPhrase(u32 count, bool32 spaces)
{
    if (count == 1)
    {
        StringCopy(gStringVar3, spaces ? sText_OneSpace : sText_OneMonIs);
        return;
    }
    ConvertIntToDecimalStringN(gStringVar3, count, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringAppend(gStringVar3, spaces ? sText_Spaces : sText_MonsAre);
}

// VAR_0x8009 = destination region. Call after FourRegions_CheckFerryParty
// returned FR_FERRY_DEPOSIT.
void FourRegions_DepositOverCapMons(void)
{
    enum Region dest = SanitizeRegion(gSpecialVar_0x8009);
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (IsMonOverRegionLevelCap(mon, dest) && CopyMonToPC(mon) == MON_GIVEN_TO_PC)
            ZeroMonData(mon);
    }
    CompactPartySlots();
    CalculatePlayerPartyCount();
}

// Age of Legends: arriving in a region for the first time
// puts the whole party in the PC; the region's professor then gives a starter.
// specialvar VAR_RESULT, FourRegions_CanDepositWholeParty: TRUE if the PC has
// room for every party Pokémon (STR_VAR_3 = slots needed).
u16 FourRegions_CanDepositWholeParty(void)
{
    u32 needed = CalculatePlayerPartyCount();

    ConvertIntToDecimalStringN(gStringVar3, needed, STR_CONV_MODE_LEFT_ALIGN, 1);
    return CountEmptyBoxSlots() >= needed;
}

void FourRegions_DepositWholeParty(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && CopyMonToPC(mon) == MON_GIVEN_TO_PC)
            ZeroMonData(mon);
    }
    CompactPartySlots();
    CalculatePlayerPartyCount();
}

u8 MapSecToMetLocation(u32 mapsec)
{
    static const u8 sRegionMetLocations[] =
    {
        [REGION_KANTO]  = MAPSEC_KANTO_REGION,
        [REGION_JOHTO]  = MAPSEC_JOHTO_REGION,
        [REGION_HOENN]  = MAPSEC_HOENN_REGION,
        [REGION_SINNOH] = MAPSEC_SINNOH_REGION,
    };

    if (mapsec < METLOC_SPECIAL_EGG)
        return mapsec;
    return sRegionMetLocations[GetCurrentRegion()];
}

// STR_VAR_1 = the current region's cap, STR_VAR_2 = its name.
void FourRegions_BufferRegionCap(void)
{
    ConvertIntToDecimalStringN(gStringVar1, GetCurrentRegionLevelCap(), STR_CONV_MODE_LEFT_ALIGN, 3);
    StringCopy(gStringVar2, sRegionNames[GetCurrentRegion()]);
}

// Whose PC the Pokemon Storage System is called after, by region: Bill in Kanto and Johto, Lanette in
// Hoenn, Bebe in Sinnoh (test 224: it said Bebe everywhere outside Kanto).
static const u8 sPCName_Bill[] = _("Bill's");
static const u8 sPCName_Lanette[] = _("Lanette's");
static const u8 sPCName_Bebe[] = _("Bebe's");
const u8 *FourRegions_GetPCCreatorName(void)
{
    switch (GetCurrentRegion())
    {
    case REGION_HOENN:
        return sPCName_Lanette;
    case REGION_SINNOH:
        return sPCName_Bebe;
    default:
        return sPCName_Bill;
    }
}

// special FourRegions_BufferPCCreatorName: the same name, into STR_VAR_1.
void FourRegions_BufferPCCreatorName(void)
{
    StringCopy(gStringVar1, FourRegions_GetPCCreatorName());
}

// specialvar VAR_RESULT, FourRegions_GetRegionBadgeCount: badges held for the region you're standing in.
// Johto's 5th-7th leaders (Chuck, Jasmine, Pryce) pick their team from this, like Heart & Soul does.
u16 FourRegions_GetRegionBadgeCount(void)
{
    return GetCurrentRegionBadgeCount();
}

// ---------------------------------------------------------------------------
// Battle music by region: Kanto plays FireRed's, Johto HeartGold's, Hoenn
// Emerald's and Sinnoh Diamond/Pearl's (where the Sinnoh hack has them;
// otherwise Emerald's).
// ---------------------------------------------------------------------------

u16 FourRegions_GetWildBattleMusic(void)
{
    switch (GetCurrentRegion())
    {
    case REGION_KANTO: return MUS_RG_VS_WILD;
    case REGION_JOHTO: return MUS_HG_VS_WILD;
    case REGION_HOENN: return MUS_VS_WILD;
    default:           return MUS_DPP_VS_WILD;
    }
}

// Age of Legends test 128.
// GIOVANNI and CYRUS share the Boss class, so GIOVANNI is told apart by name and keeps the Kanto
// gym leader theme (what plays when you fight him at the Viridian Gym), in any region.
// MUS_NONE: not GIOVANNI.
static const u8 sText_AoLGiovanni[] = _("Giovanni");

u16 FourRegions_GetGiovanniMusic(u16 trainerId, bool32 victory)
{
    if (trainerId == TRAINER_NONE || StringCompare(GetTrainerNameFromId(trainerId), sText_AoLGiovanni) != 0)
        return MUS_NONE;
    return victory ? MUS_RG_VICTORY_GYM_LEADER : MUS_AOL_VS_GIOVANNI;   // test 175: his own theme
}

// MUS_NONE: use the usual (Emerald) choice for this class.
u16 FourRegions_GetTrainerBattleMusic(u32 trainerClass)
{
    switch (GetCurrentRegion())
    {
    case REGION_KANTO:
        switch (trainerClass)
        {
        case TRAINER_CLASS_CHAMPION_FRLG:
        case TRAINER_CLASS_CHAMPION:
            return MUS_RG_VS_CHAMPION;
        case TRAINER_CLASS_LEADER_FRLG:
        case TRAINER_CLASS_ELITE_FOUR_FRLG:
        case TRAINER_CLASS_BOSS_FRLG:
        case TRAINER_CLASS_LEADER:
        case TRAINER_CLASS_ELITE_FOUR:
            return MUS_RG_VS_GYM_LEADER;
        default:
            return MUS_RG_VS_TRAINER;
        }
    case REGION_JOHTO:
        switch (trainerClass)
        {
        case TRAINER_CLASS_CHAMPION:
            return MUS_HG_VS_CHAMPION;
        case TRAINER_CLASS_LEADER:
        case TRAINER_CLASS_ELITE_FOUR:
            return MUS_HG_VS_GYM_LEADER;
        default:
            return MUS_HG_VS_TRAINER;
        }
    case REGION_HOENN:
        return MUS_NONE;
    default: // Sinnoh
        switch (trainerClass)
        {
        case TRAINER_CLASS_TEAM_GALACTIC:
            return MUS_DPP_VS_GALACTIC;
        case TRAINER_CLASS_GALACTIC_COMMANDER: // test 128: the commanders get their own theme
            return MUS_DPP_VS_GALACTIC_ADMIN;
        case TRAINER_CLASS_BOSS_FRLG: // Cyrus
            return MUS_DPP_VS_CYRUS;
        case TRAINER_CLASS_CHAMPION:  // Cynthia
            return MUS_DPP_VS_CYNTHIA;
        // test 128: DPPt's own themes for the rest
        case TRAINER_CLASS_LEADER:
            return MUS_DPP_VS_GYM_LEADER;
        case TRAINER_CLASS_ELITE_FOUR:
            return MUS_DPP_VS_ELITE_FOUR;
        case TRAINER_CLASS_PKMN_TRAINER_1: // ASH, DAWN and LUCAS
        case TRAINER_CLASS_RIVAL:
            return MUS_DPP_VS_RIVAL;
        case TRAINER_CLASS_AQUA_LEADER: // the bosses keep their own themes in the war
        case TRAINER_CLASS_MAGMA_LEADER:
        case TRAINER_CLASS_TEAM_AQUA:
        case TRAINER_CLASS_TEAM_MAGMA:
        case TRAINER_CLASS_AQUA_ADMIN:
        case TRAINER_CLASS_MAGMA_ADMIN:
        case TRAINER_CLASS_CHAMPION_FRLG:  // BLUE keeps the Kanto champion theme
        case TRAINER_CLASS_LEADER_FRLG:    // Kanto leaders keep theirs
        case TRAINER_CLASS_ELITE_FOUR_FRLG:
        case TRAINER_CLASS_SALON_MAIDEN:   // and the Frontier Brains theirs
        case TRAINER_CLASS_DOME_ACE:
        case TRAINER_CLASS_PALACE_MAVEN:
        case TRAINER_CLASS_ARENA_TYCOON:
        case TRAINER_CLASS_FACTORY_HEAD:
        case TRAINER_CLASS_PIKE_QUEEN:
        case TRAINER_CLASS_PYRAMID_KING:
            return MUS_NONE;
        default:
            return MUS_DPP_VS_TRAINER;
        }
    }
}

u16 FourRegions_GetVictoryMusic(bool32 trainer, u32 trainerClass)
{
    enum Region region = GetCurrentRegion();

    if (!trainer)
    {
        switch (region)
        {
        case REGION_KANTO: return MUS_RG_VICTORY_WILD;
        case REGION_JOHTO: return MUS_HG_VICTORY_WILD;
        case REGION_HOENN: return MUS_VICTORY_WILD;
        default:           return MUS_DPP_VICTORY_WILD;
        }
    }

    if (region == REGION_SINNOH)
    {
        // test 128: DPPt's victory themes
        switch (trainerClass)
        {
        case TRAINER_CLASS_TEAM_GALACTIC:
        case TRAINER_CLASS_GALACTIC_COMMANDER:
        case TRAINER_CLASS_BOSS_FRLG:
            return MUS_DPP_VICTORY_GALACTIC;
        case TRAINER_CLASS_TEAM_AQUA:
        case TRAINER_CLASS_TEAM_MAGMA:
        case TRAINER_CLASS_AQUA_ADMIN:
        case TRAINER_CLASS_AQUA_LEADER:
        case TRAINER_CLASS_MAGMA_ADMIN:
        case TRAINER_CLASS_MAGMA_LEADER:
            return MUS_VICTORY_AQUA_MAGMA;
        case TRAINER_CLASS_LEADER:
        case TRAINER_CLASS_LEADER_FRLG:
            return MUS_DPP_VICTORY_GYM_LEADER;
        case TRAINER_CLASS_ELITE_FOUR:
        case TRAINER_CLASS_ELITE_FOUR_FRLG:
            return MUS_DPP_VICTORY_ELITE_FOUR;
        case TRAINER_CLASS_CHAMPION:
        case TRAINER_CLASS_CHAMPION_FRLG:
            return MUS_DPP_VICTORY_CHAMPION;
        default:
            return MUS_DPP_VICTORY_TRAINER;
        }
    }

    switch (trainerClass)
    {
    case TRAINER_CLASS_TEAM_GALACTIC:
    case TRAINER_CLASS_GALACTIC_COMMANDER:
        return MUS_DPP_VICTORY_GALACTIC;
    case TRAINER_CLASS_TEAM_AQUA:
    case TRAINER_CLASS_TEAM_MAGMA:
    case TRAINER_CLASS_AQUA_ADMIN:
    case TRAINER_CLASS_AQUA_LEADER:
    case TRAINER_CLASS_MAGMA_ADMIN:
    case TRAINER_CLASS_MAGMA_LEADER:
        return MUS_VICTORY_AQUA_MAGMA;
    case TRAINER_CLASS_BOSS_FRLG:
        if (region == REGION_SINNOH)
            return MUS_DPP_VICTORY_GALACTIC;
        // fallthrough
    case TRAINER_CLASS_LEADER:
    case TRAINER_CLASS_LEADER_FRLG:
    case TRAINER_CLASS_ELITE_FOUR:
    case TRAINER_CLASS_ELITE_FOUR_FRLG:
    case TRAINER_CLASS_CHAMPION:
    case TRAINER_CLASS_CHAMPION_FRLG:
        if (region == REGION_KANTO)
            return MUS_RG_VICTORY_GYM_LEADER;
        if (region == REGION_JOHTO)
            return MUS_HG_VICTORY_GYM_LEADER;
        if (trainerClass == TRAINER_CLASS_LEADER || trainerClass == TRAINER_CLASS_LEADER_FRLG
         || trainerClass == TRAINER_CLASS_BOSS_FRLG)
            return MUS_VICTORY_GYM_LEADER;
        return MUS_VICTORY_LEAGUE;
    default:
        if (region == REGION_KANTO)
            return MUS_RG_VICTORY_TRAINER;
        if (region == REGION_JOHTO)
            return MUS_HG_VICTORY_TRAINER;
        return MUS_VICTORY_TRAINER;
    }
}

// "Eyes meet" music. MUS_NONE: use the usual (Emerald) choice.
u16 FourRegions_GetEncounterMusic(u32 musicId, u32 trainerClass)
{
    switch (GetCurrentRegion())
    {
    case REGION_KANTO:
        switch (musicId)
        {
        case TRAINER_ENCOUNTER_MUSIC_FEMALE:
        case TRAINER_ENCOUNTER_MUSIC_GIRL:
        case TRAINER_ENCOUNTER_MUSIC_TWINS:
            return MUS_RG_ENCOUNTER_GIRL;
        case TRAINER_ENCOUNTER_MUSIC_SUSPICIOUS:
        case TRAINER_ENCOUNTER_MUSIC_AQUA:
        case TRAINER_ENCOUNTER_MUSIC_MAGMA:
            return MUS_RG_ENCOUNTER_ROCKET;
        default:
            return MUS_RG_ENCOUNTER_BOY;
        }
    case REGION_JOHTO:
        if (trainerClass == TRAINER_CLASS_SAGE)
            return MUS_HG_ENCOUNTER_SAGE;
        switch (musicId)
        {
        case TRAINER_ENCOUNTER_MUSIC_MALE:
            return MUS_HG_ENCOUNTER_BOY_1;
        case TRAINER_ENCOUNTER_MUSIC_COOL:
        case TRAINER_ENCOUNTER_MUSIC_INTENSE:
        case TRAINER_ENCOUNTER_MUSIC_RICH:
            return MUS_HG_ENCOUNTER_BOY_2;
        case TRAINER_ENCOUNTER_MUSIC_FEMALE:
            return MUS_HG_ENCOUNTER_GIRL_1;
        case TRAINER_ENCOUNTER_MUSIC_GIRL:
        case TRAINER_ENCOUNTER_MUSIC_TWINS:
            return MUS_HG_ENCOUNTER_GIRL_2;
        case TRAINER_ENCOUNTER_MUSIC_HIKER:
        case TRAINER_ENCOUNTER_MUSIC_SWIMMER:
            return MUS_HG_ENCOUNTER_SUSPICIOUS_2;
        default:
            return MUS_HG_ENCOUNTER_SUSPICIOUS_1;
        }
    case REGION_SINNOH:
        if (musicId == TRAINER_ENCOUNTER_MUSIC_AQUA)
            return MUS_DPP_ENCOUNTER_GALACTIC;
        // test 128: DPPt's "eyes meet" themes by trainer class (the closest one where DPPt has none)
        switch (trainerClass)
        {
        case TRAINER_CLASS_TEAM_GALACTIC:
        case TRAINER_CLASS_GALACTIC_COMMANDER:
            return MUS_DPP_ENCOUNTER_GALACTIC;
        case TRAINER_CLASS_YOUNGSTER: case TRAINER_CLASS_CAMPER: case TRAINER_CLASS_NINJA_BOY: case TRAINER_CLASS_TUBER_M:
        case TRAINER_CLASS_SCHOOL_KID: case TRAINER_CLASS_POKE_KID: case TRAINER_CLASS_BUG_CATCHER: case TRAINER_CLASS_JOGGER:
        case TRAINER_CLASS_BIRD_KEEPER:
            return MUS_DPP_ENCOUNTER_YOUNGSTER;
        case TRAINER_CLASS_LASS: case TRAINER_CLASS_PICNICKER: case TRAINER_CLASS_TUBER_F: case TRAINER_CLASS_PARASOL_LADY:
        case TRAINER_CLASS_COWGIRL: case TRAINER_CLASS_MAID:
            return MUS_DPP_ENCOUNTER_LASS;
        case TRAINER_CLASS_TWINS: case TRAINER_CLASS_YOUNG_COUPLE: case TRAINER_CLASS_SIS_AND_BRO: case TRAINER_CLASS_DOUBLE_TEAM:
        case TRAINER_CLASS_BELLE_AND_PA:
            return MUS_DPP_ENCOUNTER_TWINS;
        case TRAINER_CLASS_ACE_TRAINER: case TRAINER_CLASS_COOLTRAINER: case TRAINER_CLASS_COOLTRAINER_2: case TRAINER_CLASS_VETERAN:
        case TRAINER_CLASS_DRAGON_TAMER: case TRAINER_CLASS_PKMN_RANGER: case TRAINER_CLASS_EXPERT: case TRAINER_CLASS_SKIER:
        case TRAINER_CLASS_TRIATHLETE:
            return MUS_DPP_ENCOUNTER_ACE_TRAINER;
        case TRAINER_CLASS_HIKER: case TRAINER_CLASS_WORKER: case TRAINER_CLASS_RUIN_MANIAC: case TRAINER_CLASS_RANCHER:
            return MUS_DPP_ENCOUNTER_HIKER;
        case TRAINER_CLASS_BLACK_BELT: case TRAINER_CLASS_BATTLE_GIRL:
            return MUS_DPP_ENCOUNTER_BLACK_BELT;
        case TRAINER_CLASS_AROMA_LADY: case TRAINER_CLASS_BEAUTY: case TRAINER_CLASS_LADY: case TRAINER_CLASS_SOCIALITE:
        case TRAINER_CLASS_PKMN_BREEDER:
            return MUS_DPP_ENCOUNTER_AROMA_LADY;
        case TRAINER_CLASS_ARTIST: case TRAINER_CLASS_PSYCHIC: case TRAINER_CLASS_HEX_MANIAC: case TRAINER_CLASS_SAGE:
            return MUS_DPP_ENCOUNTER_ARTIST;
        case TRAINER_CLASS_CYCLIST: case TRAINER_CLASS_GUITARIST: case TRAINER_CLASS_KINDLER: case TRAINER_CLASS_FIREBREATHER:
            return MUS_DPP_ENCOUNTER_BIKER;
        case TRAINER_CLASS_COLLECTOR: case TRAINER_CLASS_RICH_BOY: case TRAINER_CLASS_GENTLEMAN: case TRAINER_CLASS_SCIENTIST:
        case TRAINER_CLASS_POLICEMAN: case TRAINER_CLASS_PI: case TRAINER_CLASS_POKEMANIAC: case TRAINER_CLASS_BUG_MANIAC:
            return MUS_DPP_ENCOUNTER_COLLECTOR;
        case TRAINER_CLASS_POKEFAN:
            return MUS_DPP_ENCOUNTER_GAMBLER;
        case TRAINER_CLASS_SAILOR: case TRAINER_CLASS_FISHERMAN: case TRAINER_CLASS_SWIMMER_M: case TRAINER_CLASS_SWIMMER_F:
            return MUS_DPP_ENCOUNTER_SAILOR;
        case TRAINER_CLASS_ELITE_FOUR:
            return MUS_DPP_ENCOUNTER_ELITE_FOUR;
        case TRAINER_CLASS_CHAMPION:
            return MUS_DPP_ENCOUNTER_CHAMPION;
        default:
            return MUS_NONE;
        }
    default:
        return MUS_NONE;
    }
}

u16 FourRegions_GetSurfMusic(void)
{
    switch (GetCurrentRegion())
    {
    case REGION_KANTO: return MUS_RG_SURF;
    case REGION_JOHTO: return MUS_HG_SURF;
    case REGION_HOENN: return MUS_SURF;
    default:           return MUS_DPP_SURF;  // test 128: DPPt's, from the author's pack
    }
}

u16 FourRegions_GetCyclingMusic(void)
{
    switch (GetCurrentRegion())
    {
    case REGION_KANTO: return MUS_RG_CYCLING;
    case REGION_JOHTO: return MUS_HG_CYCLING;
    case REGION_HOENN: return MUS_CYCLING;
    default:           return MUS_DPP_CYCLING;
    }
}

// ---------------------------------------------------------------------------
// HMs from the bag: owning the TM/HM for a field move (plus the region's
// badge for it) lets any Pokemon in the party use it, without knowing it.
// ---------------------------------------------------------------------------

bool32 FourRegions_HasFieldMoveItem(enum Move move)
{
    enum Item item = GetTMHMItemIdFromMoveId(move);
    return item != ITEM_NONE && CheckBagHasItem(item, 1);
}

// Who may use a TM/HM field move from the bag: anyone who could learn it - plus
// Gyarados, which can fly you places without Fly.
bool32 FourRegions_CanUseFieldMove(enum Species species, enum Move move)
{
    if (move == MOVE_FLY && (species == SPECIES_GYARADOS || species == SPECIES_GYARADOS_MEGA))
        return TRUE;
    return CanLearnTeachableMove(species, move);
}

// The party slot that uses a field move from the bag: the first Pokemon
// that isn't an Egg and could learn the move (the author: it needn't know
// it, but it has to be able to). -1 if the bag doesn't have it or nobody can.
s32 FourRegions_GetBagFieldMoveUser(enum Move move)
{
    if (!FourRegions_HasFieldMoveItem(move))
        return -1;
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        enum Species species = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES);
        if (species == SPECIES_NONE)
            break;
        if (!GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG) && FourRegions_CanUseFieldMove(species, move))
            return i;
    }
    return -1;
}

// Field moves that are only used from the party menu (the rest start by
// pressing A at a tree, rock, boulder or water). These get added to every
// Pokemon's menu when the bag has them.
bool32 FourRegions_IsMenuOnlyFieldMove(enum FieldMove fieldMove)
{
    return fieldMove == FIELD_MOVE_FLY || fieldMove == FIELD_MOVE_FLASH || fieldMove == FIELD_MOVE_DEFOG;
}

// specialvar VAR_RESULT, FourRegions_GetLeadMonSlot: the first party Pokemon that
// isn't an Egg (used to name who headbutts a tree).
u16 FourRegions_GetLeadMonSlot(void)
{
    u32 i;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG);
        if (species != SPECIES_NONE && species != SPECIES_EGG)
            return i;
    }
    return 0;
}

// Four Regions: a region's name, for the Town Map title and the {REGION} placeholder.
const u8 *FourRegions_GetRegionName(enum Region region)
{
    switch (region)
    {
    case REGION_KANTO: return gText_Kanto;
    case REGION_JOHTO: return gText_JohtoRegion;
    case REGION_HOENN: return gText_HoennRegion;
    default:           return gText_Hoenn; // "SINNOH"
    }
}

// specialvar VAR_RESULT, FourRegions_TopUpRareCandies: the author's Rare Candy computer
// in Oak's lab fills the bag up to 999 Rare Candies. FALSE if there were already 999
// (or the bag had no room). Level caps still stop them at the region's cap.
u16 FourRegions_TopUpRareCandies(void)
{
    u32 have = CountTotalItemQuantityInBag(ITEM_RARE_CANDY);
    if (have >= 999)
        return FALSE;
    return AddBagItem(ITEM_RARE_CANDY, 999 - have);
}

// Four Regions: Johto's trainers have no rematch teams of their own (Heart & Soul
// used phone calls), so a VS Seeker rematch brings their team up to just under
// Johto's level cap (60 once the Johto League is beaten), keeping the gaps between
// their Pokemon, evolving them where the new level allows and refreshing their moves.
// Age of Legends: ferry travel opens one region at a time:
// Johto after Kanto's Champion, Hoenn after Johto's, Sinnoh after Steven at
// Meteor Falls. Kanto is always open, and a region stays open once reached.
static bool32 IsFerryRegionOpen(u16 frRegion)
{
    switch (frRegion)
    {
    case FR_REGION_KANTO:
        return TRUE;
    case FR_REGION_JOHTO:
        // Age of Legends: you walk into Johto the first time,
        // through the League Reception Gate west of Viridian (Elm meets you
        // there). The ship to Olivine runs once you've started in Johto.
        return FlagGet(FLAG_JOHTO_STARTER_RECEIVED);
    case FR_REGION_HOENN:
        return IsRegionChampionDefeated(REGION_JOHTO) || FlagGet(FLAG_HOENN_STARTER_RECEIVED);
    case FR_REGION_SINNOH:
        return FlagGet(FLAG_DEFEATED_METEOR_FALLS_STEVEN) || FlagGet(FLAG_SINNOH_STARTER_RECEIVED);
    }
    return FALSE;
}

// Age of Legends: ferry ports. When a region opens, only its
// first port can be sailed to (Vermilion, Olivine, Mr. Briney's dock, Sandgem).
// Every other port has to be reached on foot first. Vermilion follows the same
// rule: no ferry to Kanto until you've been to Vermilion.
static bool32 IsFerryPortOpen(u16 ferryId)
{
    switch (ferryId)
    {
    case FR_FERRY_TO_KANTO:
        return IsFerryRegionOpen(FR_REGION_KANTO) && FlagGet(FLAG_WORLD_MAP_VERMILION_CITY);
    case FR_FERRY_TO_JOHTO:
        // test 134: Johto's gyms go in order, so OLIVINE is like any other port now:
        // the ship only sails there once you've walked there.
        return IsFerryRegionOpen(FR_REGION_JOHTO) && FlagGet(FLAG_VISITED_OLIVINE_CITY);
    case FR_FERRY_TO_HOENN:
        return IsFerryRegionOpen(FR_REGION_HOENN);
    case FR_FERRY_TO_SINNOH:
        return IsFerryRegionOpen(FR_REGION_SINNOH);
    case FR_FERRY_TO_SLATEPORT:
        return IsFerryRegionOpen(FR_REGION_HOENN) && FlagGet(FLAG_VISITED_SLATEPORT_CITY);
    case FR_FERRY_TO_CANALAVE:
        return IsFerryRegionOpen(FR_REGION_SINNOH) && FlagGet(FLAG_VISITED_CANALAVE_CITY);
    case FR_FERRY_TO_SNOWPOINT:
        return IsFerryRegionOpen(FR_REGION_SINNOH) && FlagGet(FLAG_VISITED_SNOWPOINT_CITY);
    // the World Tournament grounds, once Brendan has announced it and Red (whose team has Mewtwo) is ready
    // (every desk but Lilycove's listed it straight after the funeral, past Mom, Oak and Cerulean Cave)
    case FR_FERRY_TO_TOURNAMENT:
        return FlagGet(FLAG_AOL_FUNERAL_DONE) && (FlagGet(FLAG_AOL_RED_CAUGHT_MEWTWO) || FlagGet(FLAG_AOL_WT_OPENED));
    }
    return FALSE;
}

static u16 FerryPortRegion(u16 ferryId)
{
    switch (ferryId)
    {
    case FR_FERRY_TO_KANTO:     return FR_REGION_KANTO;
    case FR_FERRY_TO_JOHTO:     return FR_REGION_JOHTO;
    case FR_FERRY_TO_HOENN:
    case FR_FERRY_TO_SLATEPORT: return FR_REGION_HOENN;
    case FR_FERRY_TO_TOURNAMENT: return 0; // its own place: offered from every port
    default:                    return FR_REGION_SINNOH;
    }
}

// VAR_0x8005 = FR_FERRY_TO_* port, VAR_0x8008 = the region this port is in.
// TRUE if the port can be sailed to from here (ports in your own region aren't offered).
bool16 FourRegions_IsFerryPortOpen(void)
{
    if (FerryPortRegion(gSpecialVar_0x8005) == gSpecialVar_0x8008)
        return FALSE;
    return IsFerryPortOpen(gSpecialVar_0x8005);
}

// VAR_0x8005 = FR_REGION_* to check
bool16 FourRegions_IsFerryRegionOpen(void)
{
    return IsFerryRegionOpen(gSpecialVar_0x8005);
}

// Age of Legends: the Reception Gate on Route 22 lets you into Johto once
// Kanto's Champion is beaten.
bool16 FourRegions_IsKantoChampionDefeated(void)
{
    return IsRegionChampionDefeated(REGION_KANTO);
}

// TRUE when Johto is open but you haven't been yet: the ferry sends you to
// the Reception Gate instead.
bool16 FourRegions_JohtoWaitsAtGate(void)
{
    return IsRegionChampionDefeated(REGION_KANTO) && !FlagGet(FLAG_JOHTO_STARTER_RECEIVED);
}

// VAR_0x8008 = this port's FR_REGION_*; TRUE if the ferry can sail anywhere
bool16 FourRegions_AnyFerryDestinationOpen(void)
{
    u16 p;
    for (p = FR_FERRY_TO_KANTO; p <= FR_FERRY_TO_TOURNAMENT; p++)
    {
        if (FerryPortRegion(p) != gSpecialVar_0x8008 && IsFerryPortOpen(p))
            return TRUE;
    }
    return FALSE;
}

// Age of Legends: species of the Kanto starter picked in Oak's lab
// (VAR_STARTER_MON: 0 Bulbasaur, 1 Squirtle, 2 Charmander). The Emerald special
// GetStarterPokemon takes an argument that scripts can't pass, so it named a
// Sinnoh starter in Kanto dialogue.
u16 FourRegions_GetKantoStarterSpecies(void)
{
    static const u16 sKantoStarters[] = {SPECIES_BULBASAUR, SPECIES_SQUIRTLE, SPECIES_CHARMANDER};
    u16 i = VarGet(VAR_STARTER_MON);
    return sKantoStarters[i < ARRAY_COUNT(sKantoStarters) ? i : 0];
}

void FourRegions_ScaleRematchParty(struct Pokemon *party, u32 trainerId)
{
    u32 i, maxLevel = 0, target;

    if (trainerId < JOHTO_TRAINERS_START || trainerId >= JOHTO_TRAINERS_START + TRAINERS_COUNT_JOHTO)
        return;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&party[i], MON_DATA_SPECIES) == SPECIES_NONE)
            continue;
        if (GetMonData(&party[i], MON_DATA_LEVEL) > maxLevel)
            maxLevel = GetMonData(&party[i], MON_DATA_LEVEL);
    }

    if (IsRegionChampionDefeated(REGION_JOHTO))
        target = 55; // test 128: was 60 (scaled with Johto's caps)
    else
        target = GetRegionLevelCap(REGION_JOHTO) - 2;
    if (maxLevel == 0 || maxLevel >= target)
        return;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 species = GetMonData(&party[i], MON_DATA_SPECIES);
        u32 level, evolutions;

        if (species == SPECIES_NONE)
            continue;
        level = GetMonData(&party[i], MON_DATA_LEVEL) + (target - maxLevel);
        if (level > MAX_LEVEL)
            level = MAX_LEVEL;
        SetMonData(&party[i], MON_DATA_EXP, &gExperienceTables[gSpeciesInfo[species].growthRate][level]);
        CalculateMonStats(&party[i]);

        for (evolutions = 0; evolutions < 2; evolutions++)
        {
            u32 evolved = GetEvolutionTargetSpecies(&party[i], EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO);
            if (evolved == SPECIES_NONE)
                break;
            SetMonData(&party[i], MON_DATA_SPECIES, &evolved);
            CalculateMonStats(&party[i]);
        }
        GiveMonInitialMoveset(&party[i]);
    }
}


// Four Regions: you reach Hoenn by ferry with Birch's starter, so Emerald's
// Littleroot intro never runs. The first time you set foot in Hoenn, set what
// the intro would have left behind: otherwise the twins in Littleroot won't let
// you leave town, Oldale blocks the way to Route 102, and Birch stays frozen
// mid-chase on Route 101. These flags and vars are only read by Hoenn's maps.
extern const u8 EventScript_SplitBerryTreesOldSave[];
extern const u8 AoL_EventScript_PlantKantoJohtoBerryTreesOnce[];

// Age of Legends: you sail into Sandgem as an outsider, so Lider's Twinleaf
// opening never happens (home, Barry, Lake Verity, Rowan's lab, Dawn's
// catching tutorial, the Jubilife school). Rowan hands you a starter at the
// dock instead. Move the Sinnoh story on to the Poketch campaign in Jubilife,
// hide the NPCs who would start those scenes, and hand over what they gave.
static void SkipSinnohIntro(void)
{
    FlagSet(FLAG_SINNOH_INTRO_SKIPPED);
    if (VarGet(VAR_SINNOH_STORY) < 15)
        VarSet(VAR_SINNOH_STORY, 15);
    VarSet(VAR_SINNOH_HAS_POKEMON, 1); // Route 201 / Lake Verity grass blocks
    FlagSet(FLAG_SYS_POKEMON_GET);
    FlagSet(FLAG_SYS_B_DASH);
    FlagSet(FLAG_HIDE_LAKE_VERITY_ROWAN); // Cyrus's lakeside intro
    FlagSet(FLAG_HIDE_SANDGEM_DAWN);      // escort to Rowan's lab
    FlagSet(FLAG_HIDE_SANDGEM_ROWAN);
    FlagSet(FLAG_HIDE_ROUTE201_ROWAN);
    FlagSet(FLAG_HIDE_SCHOOL_BARRY);
    FlagSet(FLAG_HIDE_JUBILIFE_DAWN);
    if (!CheckBagHasItem(ITEM_TOWN_MAP, 1)) // the school scene's gift
        AddBagItem(ITEM_TOWN_MAP, 1);
}


// Age of Legends: Ash's scenes run in order (one var per region). If a player
// slips past one scene's trigger, the next scene's map bumps the var forward
// once they have the badges for it, so later scenes still fire.
struct AshSceneCatchUp { u16 map; u8 step; u8 minBadges; };
static const struct AshSceneCatchUp sAshKantoCatchUp[] = {
    { MAP_CERULEAN_CITY, 1, 1 }, { MAP_VERMILION_CITY, 2, 2 }, { MAP_CELADON_CITY, 3, 3 },
    { MAP_FUCHSIA_CITY, 4, 4 }, { MAP_CINNABAR_ISLAND, 5, 6 }, { MAP_INDIGO_PLATEAU, 6, 8 },
};
// Johto (27 Nov): New Bark intro is step 0, then the route order from Violet.
static const struct AshSceneCatchUp sAshJohtoCatchUp[] = {
    { MAP_GOLDENROD_CITY, 1, 2 }, { MAP_ECRUTEAK_CITY, 2, 3 }, { MAP_OLIVINE_CITY, 3, 4 }, { MAP_LAKE_OF_RAGE, 4, 6 },
    { MAP_ICE_PATH_1F, 5, 7 }, { MAP_BLACKTHORN_CITY, 6, 7 }, { MAP_INDIGO_PLATEAU_POKEMON_CENTER_1F, 7, 8 },
};

static const struct AshSceneCatchUp sAshHoennCatchUp[] = {
    { MAP_RUSTBORO_CITY, 1, 0 }, { MAP_DEWFORD_TOWN, 2, 1 }, { MAP_MAUVILLE_CITY, 3, 2 }, { MAP_PETALBURG_CITY, 4, 4 },
    { MAP_FORTREE_CITY, 5, 5 }, { MAP_LILYCOVE_CITY, 6, 6 }, { MAP_SOOTOPOLIS_CITY, 7, 7 },
    { MAP_EVER_GRANDE_CITY_POKEMON_LEAGUE_1F, 8, 8 },
};
static const struct AshSceneCatchUp sAshSinnohCatchUp[] = {
    { MAP_JUBILIFE_CITY, 1, 0 }, { MAP_OREBURGH_CITY, 2, 0 }, { MAP_ETERNA_CITY, 3, 1 }, { MAP_HEARTHOME_CITY, 4, 2 },
    { MAP_SOLACEON_TOWN, 5, 3 }, { MAP_VEILSTONE_CITY, 6, 3 }, { MAP_PASTORIA_CITY, 7, 4 }, { MAP_CANALAVE_CITY, 8, 5 },
    { MAP_SNOWPOINT_CITY, 9, 6 }, { MAP_SUNYSHORE_CITY, 10, 7 }, { MAP_POKEMON_LEAGUE_NORTH_POKEMON_CENTER_1F, 11, 8 },
};

static u32 CountBadgeFlags(u16 firstFlag)
{
    u32 i, n = 0;
    for (i = 0; i < 8; i++)
        n += FlagGet(firstFlag + i) ? 1 : 0;
    return n;
}

static void AshCatchUp(const struct AshSceneCatchUp *table, u32 count, u16 var, u16 firstBadge)
{
    u32 i;
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    for (i = 0; i < count; i++)
    {
        if (table[i].map == map && VarGet(var) < table[i].step && CountBadgeFlags(firstBadge) >= table[i].minBadges)
            VarSet(var, table[i].step);
    }
}

void FourRegions_OnMapLoad(void)
{
    AoL_UpdateRematchObjects(); // Age of Legends test 152

    // Age of Legends test 140: the handover's legendary stats apply to legends
    // already in the party.
    for (u32 aolMon = 0; aolMon < PARTY_SIZE; aolMon++)
    {
        enum Species aolSpecies = GetMonData(&gPlayerParty[aolMon], MON_DATA_SPECIES);
        if ((AoL_IsHandoverLegend(aolSpecies) || AoL_HasPerfectIVs(aolSpecies))
         && !GetMonData(&gPlayerParty[aolMon], MON_DATA_IS_EGG))
            CalculateMonStats(&gPlayerParty[aolMon]);
    }

    // Event-only Pokemon (Lugia, the bird trios, Latias, Latios) only ever appear through addobject.
    FlagSet(FLAG_AOL_HIDE_LEGEND_EVENT_MONS);
    // the author: Lugia roams Johto from the very start (it only comes to you while Articuno,
    // Zapdos and Moltres are in your party). Johto opens when Oak sends you on after the Kanto League.
    if (VarGet(VAR_AOL_KANTO_STORY) >= 5)
        FlagSet(FLAG_AOL_LUGIA_ROAMING);
    // Hoenn's berry trees (and two of Floaroma's) got their own save slots in
    // test 14. On older saves those slots are empty, so plant them once.
    if (!FlagGet(FLAG_HOENN_BERRY_TREES_SPLIT))
        RunScriptImmediately(EventScript_SplitBerryTreesOldSave);
    // Age of Legends: Kanto and Johto berry trees (added 27 Nov) for saves that predate them.
    if (!FlagGet(FLAG_AOL_KJ_BERRY_TREES_PLANTED))
        RunScriptImmediately(AoL_EventScript_PlantKantoJohtoBerryTreesOnce);

    // Age of Legends test 109: MOM gives you the POKeNAV before your first POKeMON. Saves
    // from before that (or that never reached Rustboro/Jubilife) get it here.
    if (FlagGet(FLAG_SYS_POKEMON_GET) && !FlagGet(FLAG_SYS_POKENAV_GET))
        FlagSet(FLAG_SYS_POKENAV_GET);

    // Older saves only have the shared game-clear flag: give it to the
    // regions whose Champion has actually been beaten.
    if (FlagGet(FLAG_SYS_GAME_CLEAR))
    {
        if (IsRegionChampionDefeated(REGION_KANTO))
            FlagSet(FLAG_KANTO_GAME_CLEAR);
        if (IsRegionChampionDefeated(REGION_HOENN))
            FlagSet(FLAG_HOENN_GAME_CLEAR);
        if (IsRegionChampionDefeated(REGION_SINNOH))
            FlagSet(FLAG_SN_GAME_CLEAR);
    }

    // Age of Legends: Barry has been cut (Ash is the rival). Every Barry object
    // uses this flag; setting it on load also covers saves made before the cut.
    FlagSet(FLAG_AOL_HIDE_BARRY);
    // Age of Legends test 112: SCOTT is cut. He recruited you for the
    // BATTLE FRONTIER all over HOENN, which gave away the WORLD TOURNAMENT before BRENDAN announces it.
    // Every SCOTT object is hidden, his PETALBURG and SLATEPORT scenes are marked done and his calls are off.
    {
        static const u16 sScottFlags[] = {
            FLAG_HIDE_PETALBURG_CITY_SCOTT, FLAG_HIDE_RUSTBORO_CITY_POKEMON_SCHOOL_SCOTT,
            FLAG_HIDE_SLATEPORT_CITY_SCOTT, FLAG_HIDE_MAUVILLE_CITY_SCOTT, FLAG_HIDE_VERDANTURF_TOWN_SCOTT,
            FLAG_HIDE_FALLARBOR_TOWN_BATTLE_TENT_SCOTT, FLAG_HIDE_ROUTE_119_SCOTT, FLAG_HIDE_LILYCOVE_MOTEL_SCOTT,
            FLAG_HIDE_MOSSDEEP_CITY_SCOTT, FLAG_HIDE_EVER_GRANDE_POKEMON_CENTER_1F_SCOTT,
            FLAG_HIDE_SS_TIDAL_CORRIDOR_SCOTT, FLAG_HIDE_BATTLE_FRONTIER_RECEPTION_GATE_SCOTT,
        };
        u32 i;
        for (i = 0; i < ARRAY_COUNT(sScottFlags); i++)
            FlagSet(sScottFlags[i]);
        if (VarGet(VAR_SCOTT_PETALBURG_ENCOUNTER) == 0)
            VarSet(VAR_SCOTT_PETALBURG_ENCOUNTER, 1);
        if (VarGet(VAR_SLATEPORT_OUTSIDE_MUSEUM_STATE) == 1 || VarGet(VAR_SLATEPORT_OUTSIDE_MUSEUM_STATE) == 2)
            VarSet(VAR_SLATEPORT_OUTSIDE_MUSEUM_STATE, 3);
        FlagClear(FLAG_ENABLE_SCOTT_MATCH_CALL);
        FlagClear(FLAG_SCOTT_CALL_FORTREE_GYM);
        FlagClear(FLAG_SCOTT_CALL_BATTLE_FRONTIER);
    }
    // Test 113: Wally, his dad at the
    // Gym, his uncle and the Mauville/Verdanturf/Victory Road scenes never show. NORMAN gives you SURF
    // after his badge (PetalburgCity_Gym). Old saves part-way through his scenes are moved past them.
    {
        static const u16 sWallyFlags[] = {
            FLAG_HIDE_PETALBURG_CITY_WALLY, FLAG_HIDE_PETALBURG_GYM_WALLY, FLAG_HIDE_PETALBURG_CITY_WALLYS_DAD,
            FLAG_HIDE_PETALBURG_GYM_WALLYS_DAD, FLAG_HIDE_MAUVILLE_CITY_WALLY, FLAG_HIDE_MAUVILLE_CITY_WALLYS_UNCLE,
            FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLY, FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLYS_UNCLE,
            FLAG_HIDE_VICTORY_ROAD_ENTRANCE_WALLY, FLAG_HIDE_VICTORY_ROAD_EXIT_WALLY,
        };
        u32 i;
        for (i = 0; i < ARRAY_COUNT(sWallyFlags); i++)
            FlagSet(sWallyFlags[i]);
        if (VarGet(VAR_PETALBURG_GYM_STATE) == 1)
            VarSet(VAR_PETALBURG_GYM_STATE, 2);
        if (VarGet(VAR_PETALBURG_CITY_STATE) == 2)
            VarSet(VAR_PETALBURG_CITY_STATE, 3);
        if (VarGet(VAR_VICTORY_ROAD_1F_STATE) == 0)
            VarSet(VAR_VICTORY_ROAD_1F_STATE, 3);
    }
    // Test 114: more of the old games' story taken out.
    // S13 "the og pokedex that oak give you should be able to do this from the start": no ROUTE 218 upgrade scene.
    FlagSet(FLAG_SN_R218_SCIENTIST_DONE);
    // H5 "this doesnt feel like a neccesary part of the story lets cut this. castform should just be a wild
    // encounter": no TEAM AQUA at the WEATHER INSTITUTE (or on ROUTE 119), no CASTFORM gift.
    FlagSet(FLAG_HIDE_ROUTE_119_TEAM_AQUA);
    FlagSet(FLAG_HIDE_WEATHER_INSTITUTE_2F_AQUA_GRUNT_M);
    FlagSet(FLAG_RECEIVED_CASTFORM);
    if (VarGet(VAR_WEATHER_INSTITUTE_STATE) < 2)
    {
        VarSet(VAR_WEATHER_INSTITUTE_STATE, 2);
        FlagSet(FLAG_HIDE_WEATHER_INSTITUTE_2F_WORKERS);
    }
    FlagClear(FLAG_HIDE_WEATHER_INSTITUTE_1F_WORKERS);   // test 228: every time (a new game hid them again, so the ground floor was empty)
    // H9: STEVEN leaves no BELDUM (it's wild in METEOR FALLS); his letter is new.
    FlagSet(FLAG_HIDE_MOSSDEEP_CITY_STEVENS_HOUSE_BELDUM_POKEBALL);
    // S2 "no use for taking over valley windworks anymore": no GALACTIC at the WINDWORKS, the FLOAROMA meadow or the
    // ROUTE 205 bridge, and the girl who lost her papa isn't on ROUTE 205. The story steps they gave go by at once.
    {
        static const u16 sWindworksFlags[] = {
            FLAG_HIDE_FLOAROMA_GRUNTS, FLAG_HIDE_MEADOW_GRUNTS, FLAG_HIDE_WINDWORKS_DOOR_GRUNT, FLAG_HIDE_WINDWORKS_TEAM,
            FLAG_HIDE_ROUTE205_GRUNTS, FLAG_SN_WW_DOOR_GRUNT_DONE, FLAG_SN_HIDE_WW_DOOR_GRUNT, FLAG_HIDE_WINDWORKS_LOOKER,
        };
        u32 i;
        for (i = 0; i < ARRAY_COUNT(sWindworksFlags); i++)
            FlagSet(sWindworksFlags[i]);
        if (VarGet(VAR_SINNOH_STORY) == 20 || VarGet(VAR_SINNOH_STORY) == 21)
            VarSet(VAR_SINNOH_STORY, 22);
    }
    // S1: a rockslide on ROUTE 204 instead of GALACTIC and ROWAN at JUBILIFE's north exit.
    FlagSet(FLAG_HIDE_JUBILIFE_GRUNTS);
    if (VarGet(VAR_SINNOH_STORY) >= 20)
        FlagSet(FLAG_AOL_HIDE_JUB_ROCKSLIDE);
    // S5: no GALACTIC in ETERNA's building, no
    // JUPITER, no bike gift; the cycle shop's owner is just at his shop. The step JUPITER's defeat gave goes by.
    // The building stays open but empty (its items and ROTOM's appliance room are still in there).
    FlagSet(FLAG_HIDE_ETERNA_GALACTIC);
    FlagSet(FLAG_HIDE_GALACTIC_BUILDING_HOSTAGES);
    FlagClear(FLAG_HIDE_CYCLE_SHOP_OWNER);
    if (VarGet(VAR_SINNOH_STORY) == 27)
        VarSet(VAR_SINNOH_STORY, 28);
    // Ash's route scenes spawn him with addobject; keep the objects hidden otherwise.
    FlagSet(FLAG_AOL_HIDE_ASH_SCENE);
    // Test 118: "cut looker from the game completely". Every LOOKER object uses this flag, and
    // JUBILIFE's LOOKER scene (the VS RECORDER) goes by. JESSIE, JAMES and MEOWTH only appear in their scenes.
    FlagSet(FLAG_AOL_HIDE_LOOKER);
    FlagSet(FLAG_HIDE_JUBILIFE_LOOKER);
    if (VarGet(VAR_SINNOH_LOOKER) == 0)
        VarSet(VAR_SINNOH_LOOKER, 1);
    FlagSet(FLAG_AOL_HIDE_SCOUTS);
    // Age of Legends: your family lives in Pallet Town. Emerald's Mom in
    // Littleroot (and Dad, who is MAY's dad NORMAN here) stay out of sight,
    // and neither of them is in the POKENAV (older saves may have them).
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_MOM);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MOM);
    FlagSet(FLAG_HIDE_PLAYERS_HOUSE_DAD);
    FlagClear(FLAG_ENABLE_MOM_MATCH_CALL);
    FlagClear(FLAG_ENABLE_NORMAN_MATCH_CALL);
    // Age of Legends: Emerald's rival is cut. ASH is your Hoenn
    // rival, travelling with BROCK and MAY. May/Brendan never wait on a route.
    FlagSet(FLAG_HIDE_ROUTE_103_RIVAL);
    FlagSet(FLAG_HIDE_OLDALE_TOWN_RIVAL);
    FlagSet(FLAG_HIDE_RUSTBORO_CITY_RIVAL);
    FlagSet(FLAG_HIDE_ROUTE_104_RIVAL);
    FlagSet(FLAG_HIDE_ROUTE_110_RIVAL);
    FlagSet(FLAG_HIDE_ROUTE_110_RIVAL_ON_BIKE);
    FlagSet(FLAG_HIDE_LAVARIDGE_TOWN_RIVAL);
    FlagSet(FLAG_HIDE_LAVARIDGE_TOWN_RIVAL_ON_BIKE);
    FlagSet(FLAG_HIDE_ROUTE_119_RIVAL);
    FlagSet(FLAG_HIDE_ROUTE_119_RIVAL_ON_BIKE);
    FlagSet(FLAG_HIDE_LILYCOVE_CITY_RIVAL);
    FlagSet(FLAG_HIDE_CHAMPIONS_ROOM_RIVAL);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_BEDROOM);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_BEDROOM);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_BRENDAN);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MAY);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F_POKE_BALL);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_2F_POKE_BALL);
    // Age of Legends: the villains collect all the Plates (18 since test 137)
    // across the four regions (their hideouts show it), so Platinum's Plates
    // are no longer lying around Sinnoh to be picked up.
    FlagSet(FLAG_ITEM_AMITYSQUARE_SPOOKY_PLATE);
    FlagSet(FLAG_HIDDEN_ITEM_GREATMARSH_TOXIC_PLATE);
    FlagSet(FLAG_HIDDEN_ITEM_IRONISLAND_B2F_LEFT_IRON_PLATE);
    FlagSet(FLAG_ITEM_OLDCHATEAU_2F_DREAD_PLATE);
    FlagSet(FLAG_ITEM_OREBURGHGATE_B1F_EARTH_PLATE);
    FlagSet(FLAG_SN_HIDDEN_ITEM_ROUTE_210_NORTH_MEADOW_PLATE);
    FlagSet(FLAG_SN_HIDDEN_ITEM_ETERNA_CITY_DRACO_PLATE);
    FlagSet(FLAG_SN_ITEM_ROUTE_220_SPLASH_PLATE);
    FlagSet(FLAG_SN_HIDDEN_ITEM_ETERNA_FOREST_INSECT_PLATE);
    FlagSet(FLAG_HIDDEN_ITEM_MTCORONET_4F_ROOM1_STONE_PLATE);
    FlagSet(FLAG_SN_HIDDEN_ITEM_POKMON_LEAGUE_SKY_PLATE);
    FlagSet(FLAG_HIDDEN_ITEM_STARKMOUNTAIN_ROOM2_FLAME_PLATE);
    // Test 125. MT. CHIMNEY is where MAGMA digs out the FLAME PLATE now, so
    // Emerald's METEORITE chain goes: no MAGMA/AQUA/COZMO scene in METEOR FALLS, no grunts blocking ROUTE 112's
    // cable car, COZMO's at home in FALLARBOR, and AQUA isn't on MT. CHIMNEY. GROUDON and KYOGRE are never
    // shown asleep: they're awake, hiding in the magma and the deep, until an ORB calls them up.
    FlagSet(FLAG_HIDE_METEOR_FALLS_TEAM_MAGMA);
    FlagSet(FLAG_HIDE_METEOR_FALLS_TEAM_AQUA);
    FlagSet(FLAG_HIDE_METEOR_FALLS_1F_1R_COZMO);
    if (VarGet(VAR_METEOR_FALLS_STATE) == 0)
        VarSet(VAR_METEOR_FALLS_STATE, 1);
    FlagSet(FLAG_HIDE_ROUTE_112_TEAM_MAGMA);
    FlagClear(FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO);
    FlagSet(FLAG_HIDE_MT_CHIMNEY_TEAM_AQUA);
    FlagSet(FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON_ASLEEP);
    FlagSet(FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE_ASLEEP);
    FlagSet(FLAG_SN_ITEM_ROUTE_215_FIST_PLATE);
    FlagSet(FLAG_ITEM_SOLACEONRUINS_ROOM7_MIND_PLATE);
    FlagSet(FLAG_HIDDEN_ITEM_SUNYSHORECITY_ZAP_PLATE);
    FlagClear(FLAG_ENABLE_RIVAL_MATCH_CALL);
    FlagClear(FLAG_REGISTER_RIVAL_POKENAV);
    // Littleroot: the house Emerald gave you is a rest house for visiting
    // Trainers; the other is PROF. BIRCH's, where his wife and younger son live.
    if (gSaveBlock2Ptr->playerGender == MALE)
    {
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_MOM);
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_SIBLING);
        FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_MOM);
        FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_SIBLING);
    }
    else
    {
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_MOM);
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_SIBLING);
        FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_MOM);
        FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_SIBLING);
    }
    // Lavaridge: FLANNERY hands over the GO-GOGGLES now. Old saves left waiting
    // for the rival's visit skip it.
    if (VarGet(VAR_LAVARIDGE_TOWN_STATE) == 1)
        VarSet(VAR_LAVARIDGE_TOWN_STATE, 2);
    AshCatchUp(sAshKantoCatchUp, ARRAY_COUNT(sAshKantoCatchUp), VAR_AOL_ASH_KANTO, FLAG_KANTO_BADGE01_GET);
    AshCatchUp(sAshJohtoCatchUp, ARRAY_COUNT(sAshJohtoCatchUp), VAR_AOL_ASH_JOHTO, FLAG_JOHTO_BADGE01_GET);
    AshCatchUp(sAshHoennCatchUp, ARRAY_COUNT(sAshHoennCatchUp), VAR_AOL_ASH_HOENN, FLAG_HOENN_BADGE01_GET);
    AshCatchUp(sAshSinnohCatchUp, ARRAY_COUNT(sAshSinnohCatchUp), VAR_AOL_ASH_SINNOH, FLAG_BADGE01_GET);

    if (GetCurrentRegion() == REGION_SINNOH && !FlagGet(FLAG_SINNOH_INTRO_SKIPPED))
        SkipSinnohIntro();

    if (GetCurrentRegion() == REGION_HOENN && !FlagGet(FLAG_HOENN_INTRO_SKIPPED))
    {
        FlagSet(FLAG_HOENN_INTRO_SKIPPED);
        FlagSet(FLAG_ADVENTURE_STARTED);
        FlagSet(FLAG_RESCUED_BIRCH);
        FlagSet(FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE);
        FlagSet(FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG);
        FlagSet(FLAG_HIDE_ROUTE_101_ZIGZAGOON);
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_TRUCK);
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_TRUCK);
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_1);
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_2);
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_RIVAL);
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BIRCH);
        // Age of Legends: Mr. Briney is home and sails from
        // the start (no Peeko rescue). The ferry docks at his pier.
        if (VarGet(VAR_BRINEY_LOCATION) == 0 && !FlagGet(FLAG_MR_BRINEY_SAILING_INTRO))
        {
            FlagClear(FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY);
            FlagClear(FLAG_HIDE_BRINEYS_HOUSE_PEEKO);
            FlagClear(FLAG_HIDE_ROUTE_104_MR_BRINEY_BOAT);
            VarSet(VAR_BRINEY_LOCATION, 1);
        }
        VarSet(VAR_ROUTE101_STATE, 3);
        VarSet(VAR_LITTLEROOT_TOWN_STATE, 4);
        VarSet(VAR_LITTLEROOT_INTRO_STATE, 7);
        VarSet(VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 2);
        VarSet(VAR_LITTLEROOT_HOUSES_STATE_MAY, 2);
        VarSet(VAR_LITTLEROOT_RIVAL_STATE, 4);
        VarSet(VAR_OLDALE_TOWN_STATE, 1);
        // Wanda and her boyfriend only appear in Rusturf Tunnel after Devon's
        // story, but coming from Slateport you'll smash the boulders first, and
        // the reunion scene would play with both of them invisible.
        if (!FlagGet(FLAG_RUSTURF_TUNNEL_OPENED))
        {
            FlagClear(FLAG_HIDE_RUSTURF_TUNNEL_WANDA);
            FlagClear(FLAG_HIDE_RUSTURF_TUNNEL_WANDAS_BOYFRIEND);
        }
    }
}

// Age of Legends: sacred Pokemon can't be caught with a ball (26 Nov handoff): temporary alliances happen in scripts
// and balls just don't work on them. Test 138: after the war, beating one makes it join you (see below).
bool32 FourRegions_IsSacredSpecies(u16 species)
{
    switch (GET_BASE_SPECIES_ID(species))
    {
    case SPECIES_HO_OH:
    case SPECIES_GROUDON:
    case SPECIES_KYOGRE:
    case SPECIES_RAYQUAZA:
    case SPECIES_JIRACHI:
    case SPECIES_DIALGA:
    case SPECIES_PALKIA:
    case SPECIES_GIRATINA:
    case SPECIES_REGIGIGAS:
    // Test 139: "yes they should join you after you beat them"
    case SPECIES_UXIE:
    case SPECIES_MESPRIT:
    case SPECIES_AZELF:
        // Test 138: never caught with a ball; beat one after the war and it accepts you as its
        // Trainer and goes into your Poke Ball (AoL_GiveDefeatedLegend, after the battle).
        return TRUE;
    case SPECIES_ARCEUS:
        // Test 138: never caught. Beat it in the Hall of Origin and it joins you as a friend.
        return TRUE;
    default:
        return FALSE;
    }
}

// Age of Legends (handoff 02, item 5): Kurt moves a party Pokemon into another
// Poke Ball from the bag. Only the ball changes; the ball used is his fee.
// Master Balls are refused (the player can't own one in this game anyway).
void FourRegions_KurtOpenBallBag(void)
{
    gSpecialVar_Result = FALSE;
    gSpecialVar_ItemId = ITEM_NONE;
    GoToBagMenu(ITEMMENULOCATION_QUIZ_LADY, POCKET_POKE_BALLS, CB2_ReturnToFieldContinueScript);
}

// VAR_0x8004 = party slot. Result: 0 ok, 1 not a ball, 2 Master Ball, 3 already in that ball, 4 egg.
// Buffers the Pokemon's name in STR_VAR_1 and the ball in STR_VAR_2.
u16 FourRegions_KurtCheckBall(void)
{
    struct Pokemon *mon = &gPlayerParty[gSpecialVar_0x8004];
    enum Item item = gSpecialVar_ItemId;
    if (GetMonData(mon, MON_DATA_IS_EGG))
        return 4;
    GetMonNickname(mon, gStringVar1);
    CopyItemName(item, gStringVar2);
    if (item == ITEM_NONE || GetItemPocket(item) != POCKET_POKE_BALLS)
        return 1;
    if (item == ITEM_MASTER_BALL)
        return 2;
    if (GetMonData(mon, MON_DATA_POKEBALL) == ItemIdToBallId(item))
        return 3;
    return 0;
}

void FourRegions_KurtSwapBall(void)
{
    struct Pokemon *mon = &gPlayerParty[gSpecialVar_0x8004];
    u32 ball = ItemIdToBallId(gSpecialVar_ItemId);
    SetMonData(mon, MON_DATA_POKEBALL, &ball);
    RemoveBagItem(gSpecialVar_ItemId, 1);
}

// ---------------------------------------------------------------------------
// Age of Legends: a clean level curve. Each map on the story
// path has an area level (tools/four_regions/level_curve.py lists the maps in
// travel order and generates the table). Wild Pokemon are shifted so the top
// of the table in use sits at the map's wild level; ordinary trainers so their
// best Pokemon sits at the map's trainer level, evolving by level where they
// now can. Leaders, Elite Four, Champions, rivals, team bosses and the Age of
// Legends story trainers keep the levels they were written with.
struct LevelCurveEntry { u16 map; u8 wild; u8 trainer; };
static const struct LevelCurveEntry sLevelCurve[] = {
#include "data/level_curve.h"
};

static const struct LevelCurveEntry *GetLevelCurveEntry(void)
{
    u32 i;
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;

    // test 134: ROUTE 36's strip between VIOLET and the fallen tree is open from the start, so until
    // WHITNEY's badge (when the tree goes) its grass uses VIOLET's levels, not the rest of ROUTE 36's.
    if (map == ((MAP_GROUP(MAP_ROUTE36) << 8) | MAP_NUM(MAP_ROUTE36))
     && gSaveBlock1Ptr->pos.x >= 42 && !FlagGet(FLAG_JOHTO_BADGE03_GET))
        map = (MAP_GROUP(MAP_VIOLET_CITY) << 8) | MAP_NUM(MAP_VIOLET_CITY);

    for (i = 0; i < ARRAY_COUNT(sLevelCurve); i++)
    {
        if (sLevelCurve[i].map == map)
            return &sLevelCurve[i];
    }
    return NULL;
}

// Test 227 (the WINSTRATES were Lv24 when your cap could still be 21): the curve assumes a region's Gyms in order, but some can be done out of order (sail past BRAWLY to
// MAUVILLE). So the badges you really hold have the last word: in order, ordinary trainers top out 2 under the cap and
// wild Pokemon 4 under it, and now they never go over that; leaders, rivals and bosses never go over the cap itself.
#define AOL_TRAINERS_UNDER_CAP 2
#define AOL_WILD_UNDER_CAP     4
#define AOL_LV100_TEAM         90

static u32 GetCurvedTopLevel(u32 entryLevel, u32 underCap)
{
    return min(entryLevel, GetCurrentRegionLevelCap() - underCap);
}

// This map is meant for later in the region than your badges say.
static bool32 IsMapAheadOfBadges(void)
{
    const struct LevelCurveEntry *entry = GetLevelCurveEntry();
    return entry != NULL && entry->wild > GetCurrentRegionLevelCap() - AOL_WILD_UNDER_CAP;
}

// ...so its wild Pokemon are too low for some evolutions: those walk back down their line, as trainers' do (test 136).
u32 FourRegions_WildSpeciesForLevel(u32 species, u32 level)
{
    if (!IsMapAheadOfBadges())
        return species;
    while (level < FourRegions_MinNaturalLevel(species) && GetSpeciesPreEvolution(species) != SPECIES_NONE)
        species = GetSpeciesPreEvolution(species);
    return species;
}

// Mass outbreaks (the TV's) come at the area's level.
u32 FourRegions_OutbreakLevel(u32 level)
{
    const struct LevelCurveEntry *entry = GetLevelCurveEntry();
    if (entry != NULL && entry->wild != 0)
        return GetCurvedTopLevel(entry->wild, AOL_WILD_UNDER_CAP);
    return min(level, GetCurrentRegionLevelCap());
}

// The level a wild Pokemon rolled from this table should have on this map.
u32 FourRegions_CurveWildLevel(const struct WildPokemon *wildPokemon, u32 area, u32 level)
{
    const struct LevelCurveEntry *entry = GetLevelCurveEntry();
    u32 i, count, tableMax = 0;
    s32 newLevel;

    if (entry == NULL || entry->wild == 0 || wildPokemon == NULL)
        return min(level, GetCurrentRegionLevelCap());
    switch (area)
    {
    case WILD_AREA_LAND:    count = NUM_LAND_MONS_ENCOUNTER_SLOTS; break;
    case WILD_AREA_WATER:   count = NUM_WATER_MONS_ENCOUNTER_SLOTS; break;
    case WILD_AREA_ROCKS:   count = NUM_ROCK_SMASH_MONS_ENCOUNTER_SLOTS; break;
    case WILD_AREA_FISHING: count = 10; break;
    default:                return min(level, GetCurrentRegionLevelCap());
    }
    for (i = 0; i < count; i++)
    {
        u32 top = max(wildPokemon[i].minLevel, wildPokemon[i].maxLevel);
        if (top > tableMax)
            tableMax = top;
    }
    newLevel = (s32)level + (s32)GetCurvedTopLevel(entry->wild, AOL_WILD_UNDER_CAP) - (s32)tableMax;
    if (newLevel < 2)
        newLevel = 2;
    if (newLevel > MAX_LEVEL)
        newLevel = MAX_LEVEL;
    return newLevel;
}

static bool32 IsTrainerOffLevelCurve(u32 trainerId)
{
    // Age of Legends story trainers (test 129's new Johto trainers come after them but are ordinary)
    if (trainerId >= TRAINER_JOHTO_AOL_ASH_OLIVINE && !(trainerId >= TRAINER_JOHTO_T129_FIRST && trainerId <= TRAINER_JOHTO_T129_LAST))
        return TRUE;
    switch (GetTrainerClassFromId(trainerId))
    {
    case TRAINER_CLASS_LEADER:
    case TRAINER_CLASS_LEADER_FRLG:
    case TRAINER_CLASS_ELITE_FOUR:
    case TRAINER_CLASS_ELITE_FOUR_FRLG:
    case TRAINER_CLASS_CHAMPION:
    case TRAINER_CLASS_CHAMPION_FRLG:
    case TRAINER_CLASS_RIVAL:
    case TRAINER_CLASS_RIVAL_EARLY_FRLG:
    case TRAINER_CLASS_RIVAL_LATE_FRLG:
    case TRAINER_CLASS_PKMN_TRAINER_1:
    case TRAINER_CLASS_PKMN_TRAINER_2:
    case TRAINER_CLASS_AQUA_LEADER:
    case TRAINER_CLASS_MAGMA_LEADER:
    case TRAINER_CLASS_BOSS_FRLG:
    case TRAINER_CLASS_GALACTIC_COMMANDER:
        return TRUE;
    default:
        return FALSE;
    }
}

// Age of Legends test 129: about half the route trainers in Kanto, Hoenn and Sinnoh were cut to shorten the game
// (tools/four_regions/trim_trainers.py), so the ordinary trainers there pay double and your money per region stays
// about the same. Johto lost none, so it pays as before. Leaders, rivals, bosses and story trainers are unchanged.
bool32 FourRegions_DoubleTrainerMoney(u16 trainerId)
{
    return !IsTrainerOffLevelCurve(trainerId) && GetCurrentRegion() != REGION_JOHTO;
}

// Age of Legends test 130: Kanto road blocks. Until Sabrina's badge a storm covers the sea south of Kanto (Routes
// 19-21, Cinnabar's waters), so you can't SURF out from Fuchsia's beach or Pallet's shore and reach Blaine early.
// Test 131: you keep SURF from Kanto, so the same storm also covers
//   Johto: the strait between OLIVINE and CIANWOOD (Routes 40 and 41) until MORTY's badge;
//   Hoenn: the western sea and the inlets that join it until NORMAN's badge (test 132: ponds and rivers are fine).
// Returns which region's sea it is (SEA_ROUGH_*), or SEA_CALM.
static bool32 IsHereIn(const u16 *maps, u32 count)
{
    u16 here = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    u32 i;
    for (i = 0; i < count; i++)
    {
        if (here == maps[i])
            return TRUE;
    }
    return FALSE;
}

static const u16 sKantoStormMaps[] = {MAP_PALLET_TOWN, MAP_ROUTE19, MAP_ROUTE20, MAP_ROUTE21_NORTH, MAP_ROUTE21_SOUTH,
                                      MAP_CINNABAR_ISLAND};
static const u16 sJohtoStormMaps[] = {MAP_ROUTE40, MAP_ROUTE41, MAP_OLIVINE_CITY, MAP_OLIVINE_CITY_PORT_OUTSIDE,
                                      MAP_CIANWOOD_CITY};
// Hoenn: until NORMAN a storm covers the western sea
// (Routes 104-109, DEWFORD, SLATEPORT; you only cross it on MR. BRINEY's boat) and the three inlets that lead off it
// (Route 103 to Route 110, Route 115 to METEOR FALLS, Route 118 to Route 119 and FORTREE). Every pond and river
// works from the start; tools/four_regions/hm_scout.py finds only PETALBURG's pond items (MAX REVIVE, ETHER) early.
// The first five get a thunderstorm, the rest rain.
static const u16 sHoennStormMaps[] = {MAP_ROUTE105, MAP_ROUTE106, MAP_ROUTE107, MAP_ROUTE108, MAP_ROUTE109,
                                      MAP_ROUTE104, MAP_DEWFORD_TOWN, MAP_SLATEPORT_CITY, MAP_ROUTE103, MAP_ROUTE115,
                                      MAP_ROUTE118};

// Sinnoh: the channel on ROUTE 218 (the sea way into CANALAVE) until CRASHER WAKE's badge, Platinum's SURF badge.
static const u16 sSinnohStormMaps[] = {MAP_ROUTE218};

u32 FourRegions_SeaRoughKind(void)
{
    if (!FlagGet(FLAG_KANTO_BADGE06_GET) && IsHereIn(sKantoStormMaps, ARRAY_COUNT(sKantoStormMaps)))
    {
        // Test 137: with Koga's badge the sea is calm from
        // Fuchsia down Route 19 to Seafoam's east side (Route 20, x >= 66). West of Seafoam, out to Cinnabar,
        // stays stormy until Sabrina, and a line of breakers at x = 52 turns you back if you surf round the island.
        u16 here = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
        if (FlagGet(FLAG_KANTO_BADGE05_GET)
         && (here == MAP_ROUTE19 || (here == MAP_ROUTE20 && gSaveBlock1Ptr->pos.x >= 66)))
            return SEA_CALM;
        return SEA_ROUGH_KANTO;
    }
    if (!FlagGet(FLAG_JOHTO_BADGE04_GET) && IsHereIn(sJohtoStormMaps, ARRAY_COUNT(sJohtoStormMaps)))
        return SEA_ROUGH_JOHTO;
    if (!FlagGet(FLAG_HOENN_BADGE05_GET) && IsHereIn(sHoennStormMaps, ARRAY_COUNT(sHoennStormMaps)))
        return SEA_ROUGH_HOENN;
    if (!FlagGet(FLAG_BADGE05_GET) && IsHereIn(sSinnohStormMaps, ARRAY_COUNT(sSinnohStormMaps)))
        return SEA_ROUGH_SINNOH;
    return SEA_CALM;
}

bool32 FourRegions_SeaTooRough(void)
{
    return FourRegions_SeaRoughKind() != SEA_CALM;
}

// Test 133: the "too rough" script for
// where you are, or NULL on calm water. Used both when you press A at the water and when you pick SURF from a
// Pokemon's own menu (party_menu.c), which used to skip the storm.
const u8 *FourRegions_SeaTooRoughScript(void)
{
    switch (FourRegions_SeaRoughKind())
    {
    case SEA_ROUGH_KANTO:  return AoL_EventScript_KantoBlock_SeaTooRough;
    case SEA_ROUGH_JOHTO:  return AoL_EventScript_JohtoSeaTooRough;
    case SEA_ROUGH_HOENN:  return AoL_EventScript_HoennSeaTooRough;
    case SEA_ROUGH_SINNOH: return AoL_EventScript_SinnohSeaTooRough;
    }
    return NULL;
}

// The storm you can see (Johto's strait and Hoenn's sea), set on the map header before its weather loads.
// Kanto's storm is set by each map's ON_TRANSITION script (test 130).
static void SetStormWeatherIfRough(void)
{
    u16 here = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;

    if (!FlagGet(FLAG_JOHTO_BADGE04_GET) && IsHereIn(sJohtoStormMaps, ARRAY_COUNT(sJohtoStormMaps)))
        gMapHeader.weather = (here == MAP_OLIVINE_CITY || here == MAP_OLIVINE_CITY_PORT_OUTSIDE) ? WEATHER_RAIN : WEATHER_RAIN_THUNDERSTORM;
    else if (!FlagGet(FLAG_HOENN_BADGE05_GET) && IsHereIn(sHoennStormMaps, ARRAY_COUNT(sHoennStormMaps)))
        gMapHeader.weather = (here >= MAP_ROUTE105 && here <= MAP_ROUTE109) ? WEATHER_RAIN_THUNDERSTORM : WEATHER_RAIN;
    else if (!FlagGet(FLAG_BADGE05_GET) && IsHereIn(sSinnohStormMaps, ARRAY_COUNT(sSinnohStormMaps)))
        gMapHeader.weather = WEATHER_RAIN_THUNDERSTORM;
}

void FourRegions_ApplyLevelCurveToTrainerParty(struct Pokemon *party, u32 trainerId)
{
    const struct LevelCurveEntry *entry = GetLevelCurveEntry();
    const struct Trainer *trainer = GetTrainerStructFromId(trainerId);
    u32 i, maxLevel = 0;
    s32 delta;
    bool32 customMoves;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&party[i], MON_DATA_SPECIES) != SPECIES_NONE && GetMonData(&party[i], MON_DATA_LEVEL) > maxLevel)
            maxLevel = GetMonData(&party[i], MON_DATA_LEVEL);
    }
    if (maxLevel == 0)
        return;
    if (entry == NULL || entry->trainer == 0 || IsTrainerOffLevelCurve(trainerId))
    {
        // They keep their written levels, up to your cap. The Lv100 teams (rematches, RED on MT. SILVER) stay as they are.
        if (maxLevel >= AOL_LV100_TEAM || maxLevel <= GetCurrentRegionLevelCap())
            return;
        delta = (s32)GetCurrentRegionLevelCap() - (s32)maxLevel;
    }
    else
    {
        delta = (s32)GetCurvedTopLevel(entry->trainer, AOL_TRAINERS_UNDER_CAP) - (s32)maxLevel;
    }
    if (delta == 0)
        return;
    customMoves = trainer->party != NULL && trainer->party[0].moves[0] != MOVE_NONE;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 species = GetMonData(&party[i], MON_DATA_SPECIES);
        u32 evolutions, hp;
        s32 level;
        bool32 evolvedAny = FALSE;

        if (species == SPECIES_NONE)
            continue;
        level = (s32)GetMonData(&party[i], MON_DATA_LEVEL) + delta;
        if (level < 2)
            level = 2;
        if (level > MAX_LEVEL)
            level = MAX_LEVEL;
        SetMonData(&party[i], MON_DATA_EXP, &gExperienceTables[gSpeciesInfo[species].growthRate][level]);
        CalculateMonStats(&party[i]);
        if (delta > 0)
        {
            for (evolutions = 0; evolutions < 2; evolutions++)
            {
                u32 evolved = GetEvolutionTargetSpecies(&party[i], EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO);
                if (evolved == SPECIES_NONE)
                    break;
                // Delta playtest: the name follows too (a Trainer's Butterfree used to be called Caterpie)
                {
                    u8 nick[POKEMON_NAME_LENGTH + 1];
                    GetMonData(&party[i], MON_DATA_NICKNAME, nick);
                    if (StringCompare(nick, GetSpeciesName(GetMonData(&party[i], MON_DATA_SPECIES))) == 0)
                        SetMonData(&party[i], MON_DATA_NICKNAME, GetSpeciesName(evolved));
                }
                SetMonData(&party[i], MON_DATA_SPECIES, &evolved);
                CalculateMonStats(&party[i]);
                evolvedAny = TRUE;
            }
        }
        if (!customMoves || evolvedAny)
            GiveMonInitialMoveset(&party[i]);
        hp = GetMonData(&party[i], MON_DATA_MAX_HP);
        SetMonData(&party[i], MON_DATA_HP, &hp);
    }
}

// ---------------------------------------------------------------------------
// Age of Legends test 136: "Make it so no one can have pokemon that the level they're at
// wouldn't naturally allow them to have." Every trainer's party is checked once it's built (after the level curve):
// a Pokemon too low for its evolution is walked back down its line, and moves it couldn't know are swapped out.
//   level evolutions:      their level (no Pidgeot below 36)
//   babies' evolutions:    any level (Pichu to Pikachu, Cleffa to Clefairy...), unless they're by level (Tyrogue 20)
//   needs a known move:    the level it learns that move at, if it learns it by level up (Yanmega 33)
//   stones, friendship and other conditions:  20 for a 2nd stage, 30 for a 3rd
//   trades:                30 for a 2nd stage, 40 for a 3rd
static const u16 sAoLBabySpecies[] = {
    SPECIES_PICHU, SPECIES_CLEFFA, SPECIES_IGGLYBUFF, SPECIES_TOGEPI, SPECIES_TYROGUE, SPECIES_SMOOCHUM,
    SPECIES_ELEKID, SPECIES_MAGBY, SPECIES_AZURILL, SPECIES_WYNAUT, SPECIES_BUDEW, SPECIES_CHINGLING,
    SPECIES_BONSLY, SPECIES_MIME_JR, SPECIES_HAPPINY, SPECIES_MUNCHLAX, SPECIES_RIOLU, SPECIES_MANTYKE,
};

static bool32 AoL_IsBaby(u32 species)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sAoLBabySpecies); i++)
    {
        if (sAoLBabySpecies[i] == species)
            return TRUE;
    }
    return FALSE;
}

static const struct Evolution *AoL_EvolutionInto(u32 pre, u32 species)
{
    const struct Evolution *evos = GetSpeciesEvolutions(pre);
    u32 i;
    if (evos == NULL)
        return NULL;
    for (i = 0; evos[i].method != EVOLUTIONS_END; i++)
    {
        if (SanitizeSpeciesId(evos[i].targetSpecies) == species)
            return &evos[i];
    }
    return NULL;
}

static u32 AoL_LevelUpLevelOf(u32 species, u32 move)
{
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(species);
    u32 i;
    for (i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (learnset[i].move == move)
            return learnset[i].level ? learnset[i].level : 1;
    }
    return 0;
}

static u32 AoL_EvolutionStage(u32 species)
{
    u32 stage = 0, pre = GetSpeciesPreEvolution(species);
    while (pre != SPECIES_NONE && stage < 3)
    {
        stage++;
        pre = GetSpeciesPreEvolution(pre);
    }
    return stage;
}

// The lowest level this species could naturally have.
u32 FourRegions_MinNaturalLevel(u32 species)
{
    u32 pre = GetSpeciesPreEvolution(species), need, stage, i, preNeed;
    const struct Evolution *evo;

    if (pre == SPECIES_NONE)
        return 1;
    preNeed = FourRegions_MinNaturalLevel(pre);
    evo = AoL_EvolutionInto(pre, species);
    stage = AoL_EvolutionStage(species);   // 1 = second stage, 2 = third
    if (evo == NULL)
        return preNeed;
    switch (evo->method)
    {
    case EVO_LEVEL:
    case EVO_LEVEL_BATTLE_ONLY:
        if (evo->param > 0)
        {
            need = evo->param;
            break;
        }
        need = AoL_IsBaby(pre) ? 1 : (stage >= 2 ? 30 : 20);
        for (i = 0; evo->params != NULL && evo->params[i].condition != CONDITIONS_END; i++)
        {
            if (evo->params[i].condition == IF_KNOWS_MOVE)
            {
                u32 learned = AoL_LevelUpLevelOf(pre, evo->params[i].arg1);
                if (learned > need)
                    need = learned;
            }
        }
        break;
    case EVO_ITEM:
        need = AoL_IsBaby(pre) ? 1 : (stage >= 2 ? 30 : 20);
        break;
    case EVO_SPLIT_FROM_EVO:
        need = 20;
        break;
    case EVO_TRADE:
    default:
        need = AoL_IsBaby(pre) ? 1 : (stage >= 2 ? 40 : 30);
        break;
    }
    return need > preNeed ? need : preNeed;
}

static bool32 AoL_CouldKnowMove(u32 species, u32 level, u32 move)
{
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(species);
    const u16 *eggMoves = GetSpeciesEggMoves(species);
    u32 i;

    for (i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (learnset[i].move == move && learnset[i].level <= level)
            return TRUE;
    }
    if (CanLearnTeachableMove(species, move))
        return TRUE;
    for (i = 0; eggMoves[i] != MOVE_UNAVAILABLE; i++)
    {
        if (eggMoves[i] == move)
            return TRUE;
    }
    return FALSE;
}

// Swap out moves this (walked-back) species couldn't know at this level for its strongest level-up moves.
static void AoL_FixMoves(struct Pokemon *mon, u32 species, u32 level)
{
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(species);
    u16 moves[MAX_MON_MOVES];
    u32 i, j, k, count = 0;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u32 move = GetMonData(mon, MON_DATA_MOVE1 + i);
        if (move != MOVE_NONE && AoL_CouldKnowMove(species, level, move))
            moves[count++] = move;
    }
    while (count < MAX_MON_MOVES)
    {
        u32 best = MOVE_NONE, bestPower = 0;
        for (j = 0; learnset[j].move != LEVEL_UP_MOVE_END; j++)
        {
            u32 move = learnset[j].move;
            bool32 known = FALSE;
            if (learnset[j].level > level)
                continue;
            for (k = 0; k < count; k++)
            {
                if (moves[k] == move)
                    known = TRUE;
            }
            if (known)
                continue;
            if (best == MOVE_NONE || GetMovePower(move) > bestPower)
            {
                best = move;
                bestPower = GetMovePower(move);
            }
        }
        if (best == MOVE_NONE)
            break;
        moves[count++] = best;
    }
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u32 move = i < count ? moves[i] : MOVE_NONE;
        u32 pp = move != MOVE_NONE ? GetMovePP(move) : 0;
        SetMonData(mon, MON_DATA_MOVE1 + i, &move);
        SetMonData(mon, MON_DATA_PP1 + i, &pp);
    }
}

void FourRegions_MakeTrainerPartyLegal(struct Pokemon *party, u32 trainerId)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 species = GetMonData(&party[i], MON_DATA_SPECIES), oldSpecies = species;
        u32 level = GetMonData(&party[i], MON_DATA_LEVEL), hp;
        u8 nick[POKEMON_NAME_LENGTH + 1];

        if (species == SPECIES_NONE || GetMonData(&party[i], MON_DATA_IS_EGG))
            continue;
        while (level < FourRegions_MinNaturalLevel(species))
        {
            u32 pre = GetSpeciesPreEvolution(species);
            if (pre == SPECIES_NONE)
                break;
            species = pre;
        }
        if (species == oldSpecies)
            continue;
        // a nickname that's just the old species' name follows the species
        GetMonData(&party[i], MON_DATA_NICKNAME, nick);
        SetMonData(&party[i], MON_DATA_SPECIES, &species);
        SetMonData(&party[i], MON_DATA_EXP, &gExperienceTables[gSpeciesInfo[species].growthRate][level]);
        if (StringCompare(nick, GetSpeciesName(oldSpecies)) == 0)
            SetMonData(&party[i], MON_DATA_NICKNAME, GetSpeciesName(species));
        CalculateMonStats(&party[i]);
        AoL_FixMoves(&party[i], species, level);
        hp = GetMonData(&party[i], MON_DATA_MAX_HP);
        SetMonData(&party[i], MON_DATA_HP, &hp);
    }
}

// ---------------------------------------------------------------------------
// Age of Legends roamers. Raikou, Entei and a second Suicune
// roam Johto's routes once Gold has shown you his Suicune at Slowpoke Well;
// Celebi joins them once you've met it at the Ilex shrine. Manaphy and Phione
// roam Sinnoh's sea routes (water only, so only once you can Surf there).
// They don't flee, and they keep roaming until caught. Their level is the
// player's level cap in their region (the author: every roamer in the game;
// see FourRegions_RoamerLevel). The save's five roamer slots belong to the birds,
// Cresselia and Mesprit, so these keep only a "caught" flag each and move in
// RAM: every time you change map, each one picks a new route.
// water: AOL_ROAM_LAND (grass and caves), AOL_ROAM_WATER (surfing) or AOL_ROAM_ANY.
#define AOL_ROAM_LAND  0
#define AOL_ROAM_WATER 1
#define AOL_ROAM_ANY   2
#define AOL_ROAM_ALL_REGIONS 0xFF   // region: a new region every time it moves (Mew)
struct AoLRoamer { u16 species; u16 caughtFlag; u16 activeFlag; u8 region; u8 water; };
static const struct AoLRoamer sAoLRoamers[] = {
    { SPECIES_RAIKOU,  FLAG_AOL_CAUGHT_ROAMER_RAIKOU,  FLAG_AOL_RAIKOU_ROAMING, REGION_JOHTO,  FALSE },
    { SPECIES_ENTEI,   FLAG_AOL_CAUGHT_ROAMER_ENTEI,   FLAG_AOL_ENTEI_ROAMING,  REGION_JOHTO,  FALSE },
    { SPECIES_SUICUNE, FLAG_AOL_CAUGHT_ROAMER_SUICUNE, FLAG_AOL_SUICUNE_ROAMING, REGION_JOHTO, FALSE },
    { SPECIES_CELEBI,  FLAG_AOL_CAUGHT_ROAMER_CELEBI,  FLAG_AOL_CELEBI_ROAMING, REGION_JOHTO,  FALSE },
    { SPECIES_MANAPHY, FLAG_AOL_CAUGHT_ROAMER_MANAPHY, FLAG_AOL_MANAPHY_ROAMING, REGION_SINNOH, TRUE  },
    { SPECIES_PHIONE,  FLAG_AOL_CAUGHT_ROAMER_PHIONE,  FLAG_AOL_MANAPHY_ROAMING, REGION_SINNOH, TRUE  },
    // Test 163: SHAYMIN roams SINNOH's land routes once you've read its tablet in Floaroma Meadow.
    { SPECIES_SHAYMIN, FLAG_AOL_CAUGHT_ROAMER_SHAYMIN, FLAG_AOL_SHAYMIN_TABLET, REGION_SINNOH, AOL_ROAM_LAND },
    // SPIRITOMB roams once the ODD KEYSTONE goes back in the HALLOWED TOWER on Route 209 (AoL_EventScript_HallowedTower).
    { SPECIES_SPIRITOMB, FLAG_AOL_CAUGHT_ROAMER_SPIRITOMB, FLAG_AOL_SPIRITOMB_ROAMING, REGION_SINNOH, AOL_ROAM_LAND },
    // Test 112: CRESSELIA and DARKRAI roam SINNOH's land routes once they've fought on
    // FULLMOON ISLAND and DARKRAI put you to sleep (FullmoonIsland_Forest).
    { SPECIES_CRESSELIA, FLAG_AOL_CAUGHT_ROAMER_CRESSELIA, FLAG_AOL_FULLMOON_DONE, REGION_SINNOH, AOL_ROAM_LAND },
    { SPECIES_DARKRAI,   FLAG_AOL_CAUGHT_ROAMER_DARKRAI,   FLAG_AOL_FULLMOON_DONE, REGION_SINNOH, AOL_ROAM_LAND },
    // 27 Nov: a second Articuno, Zapdos and Moltres roam Kanto once Red has landed
    // on his Articuno in Lavender Town (4th badge, Mr. Fuji rescued) and given you the
    // Sightings Reporter. More than one of each legendary exists.
    { SPECIES_ARTICUNO, FLAG_AOL_CAUGHT_ROAMER_ARTICUNO, FLAG_AOL_ARTICUNO_ROAMING, REGION_KANTO,  FALSE },
    { SPECIES_ZAPDOS,   FLAG_AOL_CAUGHT_ROAMER_ZAPDOS,   FLAG_AOL_ZAPDOS_ROAMING,   REGION_KANTO,  FALSE },
    { SPECIES_MOLTRES,  FLAG_AOL_CAUGHT_ROAMER_MOLTRES,  FLAG_AOL_MOLTRES_ROAMING,  REGION_KANTO,  FALSE },
    // 28 Nov: Regirock, Regice and Registeel only roam Hoenn (their tombs in Hoenn
    // and Sinnoh are empty). They start once Steven has told you about them on
    // Route 120, in the scene where he gives you the Devon Scope (Brendan's own
    // three were the first; these are another trio).
    { SPECIES_REGIROCK,  FLAG_AOL_CAUGHT_ROAMER_REGIROCK,  FLAG_AOL_REGIROCK_ROAMING,  REGION_HOENN, FALSE },
    { SPECIES_REGICE,    FLAG_AOL_CAUGHT_ROAMER_REGICE,    FLAG_AOL_REGICE_ROAMING,    REGION_HOENN, FALSE },
    { SPECIES_REGISTEEL, FLAG_AOL_CAUGHT_ROAMER_REGISTEEL, FLAG_AOL_REGISTEEL_ROAMING, REGION_HOENN, FALSE },
    // 28 Nov: Latias and Latios roam Hoenn after Brendan's ride with the flock on
    // Route 118 (5th Hoenn badge); a second Lugia roams Johto after Gold catches the first in the
    // Whirl Islands, and only comes to you while you carry the three birds. Met on land or surfing.
    { SPECIES_LATIAS, FLAG_AOL_CAUGHT_ROAMER_LATIAS, FLAG_AOL_LATIS_ROAMING, REGION_HOENN, AOL_ROAM_ANY },
    { SPECIES_LATIOS, FLAG_AOL_CAUGHT_ROAMER_LATIOS, FLAG_AOL_LATIS_ROAMING, REGION_HOENN, AOL_ROAM_ANY },
    { SPECIES_LUGIA,  FLAG_AOL_CAUGHT_ROAMER_LUGIA,  FLAG_AOL_LUGIA_ROAMING, REGION_JOHTO, AOL_ROAM_ANY },
    // Test 137: "Mew should be a roamer that roams all 4 regions after the war and there is
    // only 1 mew at all, meaning that there's only 1 quarter of a chance mew will be in your region at all." Red's
    // friend from the war ("Go on, Mew. See you around."). Each time it moves it picks one of the four regions at
    // random, then one of that region's land routes, so it's in your region a quarter of the time.
    { SPECIES_MEW, FLAG_AOL_CAUGHT_ROAMER_MEW, FLAG_AOL_WAR_OVER, AOL_ROAM_ALL_REGIONS, AOL_ROAM_LAND },
};
// Hoenn's land routes (the sea routes have no grass to meet them in).
static const u16 sAoLHoennRoamRoutes[] = {
    MAP_ROUTE101, MAP_ROUTE102, MAP_ROUTE103, MAP_ROUTE104, MAP_ROUTE110, MAP_ROUTE111, MAP_ROUTE112,
    MAP_ROUTE113, MAP_ROUTE114, MAP_ROUTE115, MAP_ROUTE116, MAP_ROUTE117, MAP_ROUTE118, MAP_ROUTE119,
    MAP_ROUTE120, MAP_ROUTE121, MAP_ROUTE123,
};
static const u16 sAoLKantoRoamRoutes[] = {
    MAP_ROUTE1, MAP_ROUTE2, MAP_ROUTE3, MAP_ROUTE4, MAP_ROUTE5, MAP_ROUTE6, MAP_ROUTE7, MAP_ROUTE8,
    MAP_ROUTE9, MAP_ROUTE10, MAP_ROUTE11, MAP_ROUTE12, MAP_ROUTE13, MAP_ROUTE14, MAP_ROUTE15, MAP_ROUTE16,
    MAP_ROUTE17, MAP_ROUTE18, MAP_ROUTE22, MAP_ROUTE24, MAP_ROUTE25,
};
static const u16 sAoLJohtoRoamRoutes[] = {
    MAP_ROUTE29, MAP_ROUTE30, MAP_ROUTE31, MAP_ROUTE32, MAP_ROUTE33, MAP_ROUTE34, MAP_ROUTE35, MAP_ROUTE36,
    MAP_ROUTE37, MAP_ROUTE38, MAP_ROUTE39, MAP_ROUTE42, MAP_ROUTE43, MAP_ROUTE44, MAP_ROUTE45, MAP_ROUTE46,
};
// Lugia also flies the open sea between Olivine, the Whirl Islands and Cianwood.
static const u16 sAoLLugiaRoamRoutes[] = {
    MAP_ROUTE29, MAP_ROUTE30, MAP_ROUTE31, MAP_ROUTE32, MAP_ROUTE33, MAP_ROUTE34, MAP_ROUTE35, MAP_ROUTE36,
    MAP_ROUTE37, MAP_ROUTE38, MAP_ROUTE39, MAP_ROUTE40, MAP_ROUTE41, MAP_ROUTE42, MAP_ROUTE43, MAP_ROUTE44,
    MAP_ROUTE45, MAP_ROUTE46,
};
static const u16 sAoLSinnohRoamRoutes[] = {
    MAP_ROUTE205_SOUTH, MAP_ROUTE212_SOUTH, MAP_ROUTE213, MAP_ROUTE218, MAP_ROUTE219, MAP_ROUTE220, MAP_ROUTE221,
    MAP_ROUTE222, MAP_ROUTE223,
};
// Test 112: SINNOH's grassy routes for the land roamers (CRESSELIA, DARKRAI). The list above is the sea
// routes MANAPHY and PHIONE swim. The BATTLE ZONE's routes are left out (you only reach them by ferry).
static const u16 sAoLSinnohLandRoamRoutes[] = {
    MAP_ROUTE201, MAP_ROUTE202, MAP_ROUTE203, MAP_ROUTE204, MAP_ROUTE205_SOUTH, MAP_ROUTE205_NORTH, MAP_ROUTE206,
    MAP_ROUTE207, MAP_ROUTE208, MAP_ROUTE209, MAP_ROUTE210_SOUTH, MAP_ROUTE210_NORTH, MAP_ROUTE211_EAST,
    MAP_ROUTE212_NORTH, MAP_ROUTE212_SOUTH, MAP_ROUTE213, MAP_ROUTE214, MAP_ROUTE215, MAP_ROUTE216, MAP_ROUTE217,
    MAP_ROUTE218, MAP_ROUTE221, MAP_ROUTE222,
};
EWRAM_DATA static u16 sAoLRoamerMap[ARRAY_COUNT(sAoLRoamers)] = {0};
EWRAM_DATA static u8 sAoLRoamerRegion[ARRAY_COUNT(sAoLRoamers)] = {0};   // where an all-regions roamer is right now
EWRAM_DATA static u8 sAoLRoamerInBattle = 0; // index + 1

// Test 137: every roamer now gets loose in its own story scene and has its own flag. Saves
// from before test 137 that are past where the old trigger was, and past that region's League (so the new scene
// can't still be ahead of them), keep the roamers they already had.
static bool32 IsAoLRoamerLegacyActive(u16 species)
{
    switch (species)
    {
    case SPECIES_ARTICUNO:
    case SPECIES_ZAPDOS:
    case SPECIES_MOLTRES:
        return FlagGet(FLAG_AOL_SIGHTINGS) && FlagGet(FLAG_KANTO_GAME_CLEAR);
    case SPECIES_RAIKOU:
    case SPECIES_ENTEI:
    case SPECIES_SUICUNE:
        return FlagGet(FLAG_AOL_BEASTS_ROAMING) && FlagGet(FLAG_JOHTO_CHAMPION_DEFEATED);
    case SPECIES_REGIROCK:
    case SPECIES_REGICE:
    case SPECIES_REGISTEEL:
        return FlagGet(FLAG_RECEIVED_DEVON_SCOPE) && FlagGet(FLAG_HOENN_GAME_CLEAR);
    case SPECIES_MANAPHY:
    case SPECIES_PHIONE:
        return FlagGet(FLAG_SN_GAME_CLEAR);
    }
    return FALSE;
}

static bool32 IsAoLRoamerActive(u32 i)
{
    if (FlagGet(sAoLRoamers[i].caughtFlag))
        return FALSE;
    return sAoLRoamers[i].activeFlag == 0 || FlagGet(sAoLRoamers[i].activeFlag)
        || IsAoLRoamerLegacyActive(sAoLRoamers[i].species);
}

// Called whenever the player changes map.
void FourRegions_MoveAoLRoamers(void)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sAoLRoamers); i++)
    {
        sAoLRoamerRegion[i] = sAoLRoamers[i].region;
        if (sAoLRoamers[i].region == AOL_ROAM_ALL_REGIONS)
        {
            switch (Random() % 4)
            {
            case 0:
                sAoLRoamerRegion[i] = REGION_KANTO;
                sAoLRoamerMap[i] = sAoLKantoRoamRoutes[Random() % ARRAY_COUNT(sAoLKantoRoamRoutes)];
                break;
            case 1:
                sAoLRoamerRegion[i] = REGION_JOHTO;
                sAoLRoamerMap[i] = sAoLJohtoRoamRoutes[Random() % ARRAY_COUNT(sAoLJohtoRoamRoutes)];
                break;
            case 2:
                sAoLRoamerRegion[i] = REGION_HOENN;
                sAoLRoamerMap[i] = sAoLHoennRoamRoutes[Random() % ARRAY_COUNT(sAoLHoennRoamRoutes)];
                break;
            default:
                sAoLRoamerRegion[i] = REGION_SINNOH;
                sAoLRoamerMap[i] = sAoLSinnohLandRoamRoutes[Random() % ARRAY_COUNT(sAoLSinnohLandRoamRoutes)];
                break;
            }
        }
        else if (sAoLRoamers[i].species == SPECIES_LUGIA)
            sAoLRoamerMap[i] = sAoLLugiaRoamRoutes[Random() % ARRAY_COUNT(sAoLLugiaRoamRoutes)];
        else if (sAoLRoamers[i].region == REGION_JOHTO)
            sAoLRoamerMap[i] = sAoLJohtoRoamRoutes[Random() % ARRAY_COUNT(sAoLJohtoRoamRoutes)];
        else if (sAoLRoamers[i].region == REGION_KANTO)
            sAoLRoamerMap[i] = sAoLKantoRoamRoutes[Random() % ARRAY_COUNT(sAoLKantoRoamRoutes)];
        else if (sAoLRoamers[i].region == REGION_HOENN)
            sAoLRoamerMap[i] = sAoLHoennRoamRoutes[Random() % ARRAY_COUNT(sAoLHoennRoamRoutes)];
        else if (sAoLRoamers[i].water == AOL_ROAM_LAND)
            sAoLRoamerMap[i] = sAoLSinnohLandRoamRoutes[Random() % ARRAY_COUNT(sAoLSinnohLandRoamRoutes)];
        else
            sAoLRoamerMap[i] = sAoLSinnohRoamRoutes[Random() % ARRAY_COUNT(sAoLSinnohRoamRoutes)];
        // Sightings Reporter: a roamer you could meet is listed in the Pokedex,
        // so its Area page (which highlights its current route) can be opened.
        if (FlagGet(FLAG_AOL_SIGHTINGS) && IsAoLRoamerActive(i))
            GetSetPokedexFlag(SpeciesToNationalPokedexNum(sAoLRoamers[i].species), FLAG_SET_SEEN);
    }
}

// Sightings Reporter: the Pokedex Area page highlights the route
// each roaming Pokemon is on, the way the original games show roamers. Returns
// the (group << 8 | num) map of the index-th active roamer of this species, or 0.
u16 FourRegions_GetAoLRoamerMap(u16 species, u32 index)
{
    u32 i;
    if (!FlagGet(FLAG_AOL_SIGHTINGS))
        return 0;
    for (i = 0; i < ARRAY_COUNT(sAoLRoamers); i++)
    {
        if (sAoLRoamers[i].species == species && IsAoLRoamerActive(i) && sAoLRoamerMap[i] != 0)
        {
            if (index == 0)
                return sAoLRoamerMap[i];
            index--;
        }
    }
    return 0;
}

// A wild encounter is about to start on land or water: returns the roamer's
// species if one of these is met instead (1 in 4 when it is on this route).
bool16 AoL_PartyHasBirdTrio(void);
bool16 AoL_PartyHasMewtwo(void);
u16 FourRegions_TryAoLRoamerEncounter(bool32 water, u8 *level)
{
    u32 i;
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;

    for (i = 0; i < ARRAY_COUNT(sAoLRoamers); i++)
    {
        if (sAoLRoamers[i].water != AOL_ROAM_ANY && sAoLRoamers[i].water != (water ? AOL_ROAM_WATER : AOL_ROAM_LAND))
            continue;
        if (sAoLRoamerMap[i] != map || !IsAoLRoamerActive(i) || (Random() % 4) != 0)
            continue;
        // the author: a roaming LUGIA only takes notice of you while you carry the three birds.
        if (sAoLRoamers[i].species == SPECIES_LUGIA && !AoL_PartyHasBirdTrio())
            continue;
        // the author: MEW only shows itself while you carry a MEWTWO (any form).
        if (sAoLRoamers[i].species == SPECIES_MEW && !AoL_PartyHasMewtwo())
            continue;
        *level = FourRegions_RoamerLevel(sAoLRoamerRegion[i]);
        sAoLRoamerInBattle = i + 1;
        return sAoLRoamers[i].species;
    }
    return SPECIES_NONE;
}

// VAR_RESULT = TRUE if Articuno, Zapdos and Moltres are all in the party (Lugia's waking, Whirl Islands).
// the author: walk onto the route where MEW is (with a MEWTWO in your party) and MEWTWO comes out,
// senses it, and MEW comes to you. Once per visit to that route; leaving and coming back asks again.
static EWRAM_DATA u16 sAoLMewSensedMap = 0;
void AoL_RoamerScenePrepare(bool32 vanilla);
static s32 AoLMewIndex(void)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sAoLRoamers); i++)
        if (sAoLRoamers[i].species == SPECIES_MEW)
            return i;
    return -1;
}
static bool32 AoL_MewSenseDue(void)
{
    u16 here = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    s32 i = AoLMewIndex();
    if (i < 0 || !IsAoLRoamerActive(i) || sAoLRoamerMap[i] != here)
    {
        sAoLMewSensedMap = 0;
        return FALSE;
    }
    if (sAoLMewSensedMap == here || !AoL_PartyHasMewtwo())
        return FALSE;
    sAoLMewSensedMap = here;
    return TRUE;
}
// special AoL_PrepareMewBattle
void AoL_PrepareMewBattle(void)
{
    s32 i = AoLMewIndex();
    if (i < 0)
        return;
    CreateWildMon(SPECIES_MEW, FourRegions_RoamerLevel(sAoLRoamerRegion[i]));
    FourRegions_GiveAoLRoamerMoves(&gEnemyParty[0]);
    sAoLRoamerInBattle = i + 1;
    AoL_RoamerScenePrepare(FALSE);
}

bool16 AoL_PartyHasMewtwo(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        switch (GetMonData(mon, MON_DATA_SPECIES))
        {
        case SPECIES_MEWTWO:
        case SPECIES_MEWTWO_ARMORED:
        case SPECIES_MEWTWO_MEGA_X:
        case SPECIES_MEWTWO_MEGA_Y:
            return TRUE;
        default:
            break;
        }
    }
    return FALSE;
}

bool16 AoL_PartyHasBirdTrio(void)
{
    u32 i, found = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        switch (GetMonData(mon, MON_DATA_SPECIES))
        {
        case SPECIES_ARTICUNO: found |= 1; break;
        case SPECIES_ZAPDOS:   found |= 2; break;
        case SPECIES_MOLTRES:  found |= 4; break;
        default: break;
        }
    }
    return found == 7;
}

// Age of Legends test 136 gave each roamer four fixed moves. Test 151 (the author
// 15 Dec, "smart and competitive and difficult to beat"): they now take their full competitive build (moves, nature,
// held item, EVs, level 100 once you're World Champion) from src/aol_legend_builds.c.
// A roamer never holds anything. Its moves, nature and EVs stay.
void FourRegions_GiveAoLRoamerMoves(struct Pokemon *mon)
{
    u16 item = ITEM_NONE;

    AoL_ApplyLegendBuild(mon);
    SetMonData(mon, MON_DATA_HELD_ITEM, &item);
}

// Playtest fix: roamers get the roaming AI (see AI_Roaming).
bool32 FourRegions_InAoLRoamerBattle(void)
{
    return sAoLRoamerInBattle != 0;
}

void FourRegions_AoLRoamerBattleEnded(u32 outcome)
{
    AoL_RoamerSceneBattleEnded();
    if (sAoLRoamerInBattle != 0 && outcome == B_OUTCOME_CAUGHT)
        FlagSet(sAoLRoamers[sAoLRoamerInBattle - 1].caughtFlag);
    sAoLRoamerInBattle = 0;
}

// Age of Legends. Roamers ignore the normal capture
// formula (their catch rate of 3, their level and the missing-badge penalty stacked up to 80+ failed Ultra Balls).
// Each throw is one fixed roll instead:
//   ball:   Poke Ball / any other ball 2%, Great Ball 4%, Ultra Ball 5%   (Master Ball still always works)
//   HP:     at or under half x1.5, at or under a quarter x2
//   status: asleep / frozen x2, paralysed / burned / poisoned x1.5
// so an Ultra Ball goes from 5% (full HP, no status) to 20% (a quarter HP and asleep), 15% if paralysed.
// Returns the chance in percent, or 0 when this isn't an Age of Legends roamer battle (normal formula).
u32 FourRegions_AoLRoamerCatchPercent(u32 hp, u32 maxHP, u32 status1, u16 ball)
{
    u32 pct;
    if (sAoLRoamerInBattle == 0)
        return 0;
    if (sAoLRoamers[sAoLRoamerInBattle - 1].species == SPECIES_SPIRITOMB) // no legendary: the normal formula
        return 0;
    if (ball == ITEM_ULTRA_BALL)
        pct = 50;
    else if (ball == ITEM_GREAT_BALL)
        pct = 40;
    else
        pct = 20;                       // tenths of a percent from here on
    if (hp * 4 <= maxHP)
        pct *= 2;
    else if (hp * 2 <= maxHP)
        pct = pct * 3 / 2;
    if (status1 & STATUS1_INCAPACITATED)
        pct *= 2;
    else if (status1 & STATUS1_CAN_MOVE)
        pct = pct * 3 / 2;
    return pct;                         // in tenths of a percent (50 = 5%)
}

// Age of Legends: Oak phones about Rowan once Steven is beaten
// and you are out of Meteor Falls, however you left (on foot, Fly, Escape Rope).
extern const u8 AoL_EventScript_OakCallAfterSteven[];
extern const u8 AoL_EventScript_OakCallChampion[];
extern const u8 AoL_EventScript_OakCallHoenn[];
extern const u8 AoL_EventScript_GoldCallAlph[];
extern const u8 AoL_EventScript_GoldCallBell[];
extern const u8 AoL_EventScript_CutGold[], AoL_EventScript_CutRedMew[], AoL_EventScript_CutHome[];
extern const u8 AoL_EventScript_WarOldSaveCall[];
extern const u8 AoL_EventScript_MewRoute124[], AoL_EventScript_MewEterna[], AoL_EventScript_MewtwoSensesMew[];
bool32 AoL_CameoMewDueFor(u32 which);
extern const u8 AoL_EventScript_CinnabarMoltres[];
extern const u8 AoL_EventScript_BrendanPetalburg[];
extern const u8 AoL_EventScript_SlateportSteven[];
extern const u8 AoL_EventScript_LucasTwinleaf[];
extern const u8 AoL_EventScript_R111Regirock[];
extern const u8 AoL_EventScript_MomCallJohto[];
extern const u8 AoL_EventScript_OakCallTower[];
extern const u8 AoL_EventScript_RowanCallRift[];
extern const u8 AoL_EventScript_GoldCallHoOh[];
extern const u8 AoL_EventScript_BrendanCallTitans[];
extern const u8 AoL_EventScript_RayquazaRoars[];
extern const u8 AoL_EventScript_BrendanCallDeoxys[];
extern const u8 AoL_EventScript_RowanCallLakes[];
extern const u8 AoL_EventScript_LucasCallGigas[];
extern const u8 AoL_EventScript_OakCallWar[];
extern const u8 AoL_EventScript_OakWarLab[];
extern const u8 AoL_EventScript_OakChampionLab[];
extern const u8 AoL_EventScript_BrendanLatias[];
extern const u8 AoL_EventScript_R27Meet[];
extern const u8 AoL_EventScript_MomCallHome[];
extern const u8 AoL_EventScript_Chapter2Field[];
extern const u8 AoL_EventScript_Chapter3Field[];
extern const u8 AoL_EventScript_Chapter4Field[];

// Age of Legends: no credits after the Kanto, Johto, Hoenn and Sinnoh Leagues. When the
// Hall of Fame screen closes you go straight to the continue point the Hall of Fame saved with (Pallet Town,
// BIRCH's lab or ROWAN's lab). The continue flag is cleared, as continuing a save would, so your next
// ordinary save loads where you made it.
void FourRegions_WarpAfterLeague(void)
{
    struct WarpData *warp = &gSaveBlock1Ptr->continueGameWarp;

    SetWarpDestination(warp->mapGroup, warp->mapNum, WARP_ID_NONE, warp->x, warp->y);
    ClearContinueGameWarpStatus();
    ResetInitialPlayerAvatarState();
    WarpIntoMap();
    gFieldCallback = NULL;
    SetMainCallback2(CB2_LoadMap);
}

// Test 138: the moment the Pokedex is complete (every POKeMON but ARCEUS), the
// AZURE FLUTE in your Bag plays by itself and its notes point you to Spear Pillar. Checking the whole Pokedex is
// too slow to do every frame, so it's only checked again after a new POKeMON is registered as caught (or once
// after the game is loaded): sAoLDexChecked goes back to FALSE then. My calls: it waits until you're a WORLD
// CHAMPION (the carved door needs that too); if you don't have the flute yet, it plays as soon as you pick it up.
EWRAM_DATA static bool8 sAoLDexChecked = FALSE;
extern const u8 AoL_EventScript_FluteCalls[];

void FourRegions_DexCaughtChanged(void)
{
    sAoLDexChecked = FALSE;
}

static bool32 AoL_FluteShouldCall(void)
{
    if (sAoLDexChecked || FlagGet(FLAG_AOL_FLUTE_CALLED) || FlagGet(FLAG_SN_DONE_ARCEUS))
        return FALSE;
    if (!FlagGet(FLAG_AOL_GOT_AZURE_FLUTE) || !FlagGet(FLAG_AOL_WORLD_CHAMPION))
        return FALSE;
    if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING | PLAYER_AVATAR_FLAG_UNDERWATER))
        return FALSE;
    sAoLDexChecked = TRUE;
    return AoL_HasAllCatchableMons();
}

// special AoL_IsSpeciesCaught (test 138): VAR_RESULT = is VAR_0x8004's species registered as caught
void AoL_IsSpeciesCaught(void)
{
    gSpecialVar_Result = GetSetPokedexFlag(SpeciesToNationalPokedexNum(gSpecialVar_0x8004), FLAG_GET_CAUGHT) != 0;
}

// Test 138: "Jirachi, regigigas, dialga, palkia, giratina, rayquaza, groudon, ho-oh, kyogre,
// should all accept you as their master after you defeat them, they shouldn't be catchable mid battle but they should
// go into your pokeball after you beat them in battle though. Arceus should accept you as his friend ... but not be
// catchable. He should function just like any other pokemon being in your party though."
// special AoL_LegendHasRoom: VAR_RESULT = is there space for one more POKeMON (party or PC)
void AoL_LegendHasRoom(void)
{
    gSpecialVar_Result = !IsPlayerPartyAndPokemonStorageFull();
}

// The enemy party is cleared as the battle ends, so the legend you just beat is kept here first (battle_main.c,
// just before ZeroEnemyPartyMons): a wild one-on-one battle you won against a POKeMON balls don't work on.
EWRAM_DATA static struct Pokemon sAoLDefeatedLegend = {0};

void FourRegions_StashDefeatedLegend(void)
{
    u32 species = GetMonData(&gEnemyParty[0], MON_DATA_SPECIES);

    if (gBattleOutcome != B_OUTCOME_WON || (gBattleTypeFlags & (BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK | BATTLE_TYPE_DOUBLE)))
        return;
    if (species == SPECIES_NONE || !FourRegions_IsSacredSpecies(species))
        return;
    CopyMon(&sAoLDefeatedLegend, &gEnemyParty[0], sizeof(sAoLDefeatedLegend));
}

// special AoL_GiveDefeatedLegend: the wild legend you just beat (kept by FourRegions_StashDefeatedLegend) joins you,
// healed, as if you'd caught it (your OT, Pokedex caught flag). 8004 = its ball (BALL_*; 0 = a Poke Ball).
// VAR_RESULT = MON_GIVEN_TO_PARTY / MON_GIVEN_TO_PC / MON_CANT_GIVE.
void AoL_GiveDefeatedLegend(void)
{
    struct Pokemon *mon = &sAoLDefeatedLegend;
    u32 ball = gSpecialVar_0x8004 ? gSpecialVar_0x8004 : BALL_POKE;
    u32 species = GetMonData(mon, MON_DATA_SPECIES);

    if (species == SPECIES_NONE)
    {
        gSpecialVar_Result = MON_CANT_GIVE;
        return;
    }
    // Test 192: a legend beaten in its Origin Forme comeback (src/aol_rifts.c) joins in its normal Forme, unless it
    // really holds the relic that keeps it in Origin Forme
    {
        u32 item = GetMonData(mon, MON_DATA_HELD_ITEM);
        u32 base = SPECIES_NONE;

        if (species == SPECIES_DIALGA_ORIGIN && item != ITEM_ADAMANT_CRYSTAL)
            base = SPECIES_DIALGA;
        else if (species == SPECIES_PALKIA_ORIGIN && item != ITEM_LUSTROUS_GLOBE)
            base = SPECIES_PALKIA;
        else if (species == SPECIES_GIRATINA_ORIGIN && item != ITEM_GRISEOUS_CORE && item != ITEM_GRISEOUS_ORB)
            base = SPECIES_GIRATINA_ALTERED;
        if (base != SPECIES_NONE)
        {
            species = base;
            SetMonData(mon, MON_DATA_SPECIES, &species);
            CalculateMonStats(mon);
        }
    }
    HealPokemon(mon);
    SetMonData(mon, MON_DATA_POKEBALL, &ball);
    VarSet(VAR_TEMP_TRANSFERRED_SPECIES, species);
    gSpecialVar_Result = GiveCapturedMonToPlayer(mon);
    if (gSpecialVar_Result != MON_CANT_GIVE)
    {
        HandleSetPokedexFlagFromMon(mon, FLAG_SET_SEEN);
        HandleSetPokedexFlagFromMon(mon, FLAG_SET_CAUGHT);
        ZeroMonData(mon);   // given once
    }
    CalculatePlayerPartyCount();
}

// ---------------------------------------------------------------------------
// Age of Legends test 164: "when you reach a gym thats open for taking on the gym leader,
// someone at the front of the gym will check if your pokemon in your team are underleveled and say something like,
// 'would you like to train them at the gym before taking on the leader?' if you select yes it will automatically raise
// them all to the level cap. that way you dont need to abuse the proffesor oak rare candies".
// The Gym's entrance map; the offer comes once per visit (walk out and back in to hear it again), only while you
// don't have that Gym's badge, and only after the Gym's own door checks have let you in (they run first, from the
// map's ON_FRAME table). Eggs are left alone.
// ---------------------------------------------------------------------------
extern const u8 AoL_EventScript_GymTrainOffer[];
static const u16 sAoLGymEntrances[REGIONS_COUNT][NUM_REGION_BADGES] =
{
    [REGION_KANTO]  = {MAP_PEWTER_CITY_GYM, MAP_CERULEAN_CITY_GYM, MAP_VERMILION_CITY_GYM, MAP_CELADON_CITY_GYM,
                       MAP_FUCHSIA_CITY_GYM, MAP_SAFFRON_CITY_GYM, MAP_CINNABAR_ISLAND_GYM, MAP_VIRIDIAN_CITY_GYM},
    [REGION_JOHTO]  = {MAP_VIOLET_CITY_GYM, MAP_AZALEA_TOWN_GYM, MAP_GOLDENROD_CITY_GYM, MAP_ECRUTEAK_CITY_GYM,
                       MAP_CIANWOOD_GYM, MAP_OLIVINE_CITY_GYM, MAP_MAHOGANY_TOWN_GYM, MAP_BLACKTHORN_CITY_GYM},
    [REGION_HOENN]  = {MAP_RUSTBORO_CITY_GYM, MAP_DEWFORD_TOWN_GYM, MAP_MAUVILLE_CITY_GYM, MAP_LAVARIDGE_TOWN_GYM_1F,
                       MAP_PETALBURG_CITY_GYM, MAP_FORTREE_CITY_GYM, MAP_MOSSDEEP_CITY_GYM, MAP_SOOTOPOLIS_CITY_GYM_1F},
    [REGION_SINNOH] = {MAP_OREBURGH_CITY_GYM, MAP_ETERNA_CITY_GYM, MAP_HEARTHOME_CITY_GYM, MAP_VEILSTONE_CITY_GYM,
                       MAP_PASTORIA_CITY_GYM, MAP_CANALAVE_CITY_GYM, MAP_SNOWPOINT_CITY_GYM_1F, MAP_SUNYSHORE_CITY_GYM},
};
static EWRAM_DATA u16 sAoLGymOfferedMapP1 = 0;   // the Gym map the offer was made in this visit, plus one
static EWRAM_DATA u8 sAoLGymEvoSlot = 0;
static EWRAM_DATA u16 sAoLGymEvoFrom = 0;

// which badge (region, index) this map is the Gym of; FALSE if it isn't a Gym entrance
static bool32 AoL_GymOfMap(u16 map, u32 *region, u32 *badge)
{
    u32 r, b;
    for (r = 0; r < REGIONS_COUNT; r++)
        for (b = 0; b < NUM_REGION_BADGES; b++)
            if (sAoLGymEntrances[r][b] == map && map != 0)
            {
                *region = r;
                *badge = b;
                return TRUE;
            }
    return FALSE;
}

static u32 AoL_PartyUnderCapCount(void)
{
    u32 i, n = 0, cap = GetCurrentLevelCap();
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        if (GetMonData(mon, MON_DATA_LEVEL) < cap)
            n++;
    }
    return n;
}

static bool32 AoL_GymTrainingDue(void)
{
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    u32 region, badge;

    if (!AoL_GymOfMap(map, &region, &badge))
    {
        sAoLGymOfferedMapP1 = 0;   // out of the Gym: the next visit asks again
        return FALSE;
    }
    if (sAoLGymOfferedMapP1 == map + 1)
        return FALSE;
    sAoLGymOfferedMapP1 = map + 1;
    if (FlagGet(GetRegionBadgeFlag(region, badge)) || IsRegionChampionDefeated(region))
        return FALSE;
    return AoL_PartyUnderCapCount() != 0;
}

// specialvar VAR_RESULT, AoL_GymTrainCheck: how many of your Pokemon are under the cap; STR_VAR_1 = the cap
u16 AoL_GymTrainCheck(void)
{
    ConvertIntToDecimalStringN(gStringVar1, GetCurrentLevelCap(), STR_CONV_MODE_LEFT_ALIGN, 3);
    return AoL_PartyUnderCapCount();
}

// specialvar VAR_RESULT, AoL_GymTrainParty: every Pokemon under the cap goes up to it. Level-up moves picked up on the
// way go into empty move slots (the rest can be learned at the summary screen's Move Reminder, as usual).
// Returns how many trained; VAR_0x8004 = TRUE if any of them can now evolve by level (AoL_GymTrainEvolve shows it).
u16 AoL_GymTrainParty(void)
{
    u32 i, n = 0, cap = GetCurrentLevelCap();
    bool32 evo = FALSE;
    ConvertIntToDecimalStringN(gStringVar1, cap, STR_CONV_MODE_LEFT_ALIGN, 3);
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES);
        u32 old, exp;
        const struct LevelUpMove *learnset;
        bool32 canStop;

        if (species == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        old = GetMonData(mon, MON_DATA_LEVEL);
        if (old < cap)
        {
            exp = gExperienceTables[gSpeciesInfo[species].growthRate][cap];
            SetMonData(mon, MON_DATA_EXP, &exp);
            CalculateMonStats(mon);
            learnset = GetSpeciesLevelUpLearnset(species);
            for (; learnset->move != LEVEL_UP_MOVE_END; learnset++)
                if (learnset->level > old && learnset->level <= cap)
                    GiveMoveToMon(mon, learnset->move);   // full or known: nothing happens
            n++;
        }
        if (GetEvolutionTargetSpecies(mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &canStop, CHECK_EVO) != SPECIES_NONE)
            evo = TRUE;
    }
    gSpecialVar_0x8004 = evo;
    return n;
}

// callnative AoL_GymTrainEvolve: each Pokemon that can now evolve by level does, with the usual scene (B stops it).
// A Pokemon that reaches a second stage at the new level evolves again; one you stop is left alone.
static void AoL_GymEvolveStep(void)
{
    gCB2_AfterEvolution = AoL_GymEvolveStep;
    while (sAoLGymEvoSlot < PARTY_SIZE)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][sAoLGymEvoSlot];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES);
        enum Species target;
        bool32 canStop = TRUE;

        if (sAoLGymEvoFrom != SPECIES_NONE && species == sAoLGymEvoFrom)
        {
            sAoLGymEvoFrom = SPECIES_NONE;   // stopped with B: leave it
            sAoLGymEvoSlot++;
            continue;
        }
        sAoLGymEvoFrom = SPECIES_NONE;
        if (species == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
        {
            sAoLGymEvoSlot++;
            continue;
        }
        target = GetEvolutionTargetSpecies(mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &canStop, CHECK_EVO);
        if (target == SPECIES_NONE)
        {
            sAoLGymEvoSlot++;
            continue;
        }
        GetEvolutionTargetSpecies(mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &canStop, DO_EVO);
        sAoLGymEvoFrom = species;
        BeginEvolutionScene(mon, target, canStop, sAoLGymEvoSlot);
        return;
    }
    SetMainCallback2(CB2_ReturnToFieldContinueScript);
}

void AoL_GymTrainEvolve(struct ScriptContext *ctx)
{
    ctx->waitAfterCallNative = TRUE;
    sAoLGymEvoSlot = 0;
    sAoLGymEvoFrom = SPECIES_NONE;
    AoL_GymEvolveStep();
}

// Age of Legends test 164: the Palkia rift. The further down the long land bridge you go (Seabreak Path South, North,
// then Flower Paradise), the more the whole screen is pulled towards a deep violet, up to 9/16 at the portal. Cheap
// enough to redo every frame, which also puts it back after a menu or a fade has reloaded the palettes.
#include "data/aol_ruins_rift_progress.h"

static EWRAM_DATA u8 sAoLGoldRamp = 0;
void AoL_HurricaneFrame(void);
u32 AoL_TurnbackRiftDepth(void);
void AoL_DistortionWaveSetAmp(u32 quarterPixels);

static void AoL_RiftTint(void)
{
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    s32 y = gSaveBlock1Ptr->pos.y, d, coeff;

    // test 165: Dialga's rift is the past: everything a little golden
    // test 170: the gold comes in over the first 20 frames after the screen fades in (it popped in all at once)
    // test 172: Turnback Cave coming apart while Giratina's rift is open: the map wavers and the colours sink towards
    // the Distortion World's, more in each room (and most at the altar room's portal, (12,15))
    {
        u32 depth = AoL_TurnbackRiftDepth();
        if (depth)
        {
            s32 amp = depth * 3, tint = depth;
            if (depth == 7)
            {
                s32 dx = gSaveBlock1Ptr->pos.x - 12, dy = gSaveBlock1Ptr->pos.y - 15;
                s32 near = 12 - (abs(dx) + abs(dy));
                if (near > 0)
                {
                    amp += near;
                    tint += near / 4;
                }
            }
            AoL_DistortionWaveSetAmp(amp);
            if (gPaletteFade.active)
            {
                sAoLGoldRamp = 0;
                return;
            }
            if (sAoLGoldRamp < 20)
                sAoLGoldRamp++;
            BlendPalettes(PALETTES_MAP | PALETTES_OBJECTS, tint * sAoLGoldRamp / 20, RGB(3, 6, 9));
            return;
        }
        AoL_DistortionWaveSetAmp(0);
    }
    // test 172: the Distortion World's waterfall flows
    if (map == MAP_AOL_DISTORTION_WORLD)
        return;   // (it runs from the V-blank, so it flows through scenes too: src/aol_rifts.c)
    // test 171: the hurricane over Sky Pillar while Rayquaza waits (aol_hurricane.c)
    if (map == MAP_SKY_PILLAR_TOP || map == MAP_SKY_PILLAR_OUTSIDE)
    {
        AoL_HurricaneFrame();
        return;
    }
    if (map == MAP_AOL_ANCIENT_SPEAR_PILLAR || map == MAP_AOL_TIME_RIFT)   // test 168: Spear Pillar long ago too
    {
        if (map == MAP_AOL_TIME_RIFT)
            AoL_TimeRiftFrame();    // test 167: the waterfall shimmering
        if (gPaletteFade.active)
        {
            sAoLGoldRamp = 0;
            return;
        }
        if (sAoLGoldRamp < 20)
            sAoLGoldRamp++;
        BlendPalettes(PALETTES_MAP | PALETTES_OBJECTS, sAoLGoldRamp / 4, RGB(31, 25, 12));
        return;
    }
    // test 167: in Celestic's ruins with Dialga's rift open, gold creeps in the nearer you are to the portal
    if (map == MAP_CELESTIC_TOWN_RUINS)
    {
        s32 x = gSaveBlock1Ptr->pos.x;
        if (!AoL_DialgaRiftOpen() || gPaletteFade.active || x < 0 || y < 0 || x >= 19 || y >= 24)
            return;
        coeff = sAoLRuinsRiftProgress[y][x] * 6 / 16;
        if (coeff > 0)
            BlendPalettes(PALETTES_MAP | PALETTES_OBJECTS, coeff, RGB(31, 24, 10));
        return;
    }
    if (!AoL_PalkiaRiftOpen())   // test 165: the bridge is only torn while the rift is open
        return;
    if (map == MAP_SEABREAK_PATH_SOUTH)
        d = 127 - y;
    else if (map == MAP_SEABREAK_PATH_NORTH)
        d = 128 + 127 - y;
    else if (map == MAP_FLOWER_PARADISE)
        d = 256 + 31 - y;
    else
        return;
    if (gPaletteFade.active || d < 90)
        return;
    coeff = (d - 90) * 9 / 190;
    if (coeff > 9)
        coeff = 9;
    if (coeff > 0)
        BlendPalettes(PALETTES_MAP | PALETTES_OBJECTS, coeff, RGB(6, 0, 12));
}

const u8 *FourRegions_GetPendingStoryScript(void)
{
    AoL_RiftTint();
    const u8 *nuzlocke = AoL_NuzlockeGetPendingScript(); // test 148: fallen Pokemon, Hardcore game over
    if (nuzlocke != NULL)
        return nuzlocke;
    if (AoL_FluteShouldCall())
        return AoL_EventScript_FluteCalls;
    // test 181: the war-start cutaways. Each one warps to the next; VAR_AOL_CUTAWAY says which.
    {
        u16 here = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
        switch (VarGet(VAR_AOL_CUTAWAY))
        {
        case 1: if (here == MAP_LAKE_OF_RAGE) return AoL_EventScript_CutGold; break;   // test 183: the Lake of Rage, no Lance
        case 3: if (here == MAP_CINNABAR_ISLAND) return AoL_EventScript_CutRedMew; break;
        case 4: if (here == MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB) return AoL_EventScript_CutHome; break;   // Rowan's lab
        }
    }
    // test 182: Red just misses Mew on the sea route to Mossdeep; Mew flies by in Eterna Forest
    if (AoL_MewSenseDue())
        return AoL_EventScript_MewtwoSensesMew;
    if (AoL_CameoMewDueFor(1))
        return AoL_EventScript_MewRoute124;
    if (AoL_CameoMewDueFor(3))
        return AoL_EventScript_MewEterna;
    // the author: a "Chapter N" card the first time you are in a new region (the ferries show it
    // themselves during the voyage; this catches arriving on foot, e.g. Route 26 into Johto). The League
    // maps Kanto and Johto share don't count, and a region whose starter you already have is an old save.
    if (!IsSharedLeagueMap())
    {
        switch (SanitizeRegion(gMapHeader.region))
        {
        case REGION_JOHTO:
            if (!FlagGet(FLAG_AOL_CHAPTER2))
            {
                if (!FlagGet(FLAG_JOHTO_STARTER_RECEIVED) && FlagGet(FLAG_KANTO_GAME_CLEAR))
                    return AoL_EventScript_Chapter2Field;
                if (FlagGet(FLAG_JOHTO_STARTER_RECEIVED))
                    FlagSet(FLAG_AOL_CHAPTER2);
            }
            break;
        case REGION_HOENN:
            if (!FlagGet(FLAG_AOL_CHAPTER3))
            {
                if (!FlagGet(FLAG_HOENN_STARTER_RECEIVED))
                    return AoL_EventScript_Chapter3Field;
                FlagSet(FLAG_AOL_CHAPTER3);
            }
            break;
        case REGION_SINNOH:
            // maps with no region tag count as Sinnoh, and every untagged OUTDOOR map really is Sinnoh
            if (!FlagGet(FLAG_AOL_CHAPTER4)
             && (gMapHeader.mapType == MAP_TYPE_TOWN || gMapHeader.mapType == MAP_TYPE_CITY || gMapHeader.mapType == MAP_TYPE_ROUTE))
            {
                if (!FlagGet(FLAG_SINNOH_STARTER_RECEIVED))
                    return AoL_EventScript_Chapter4Field;
                FlagSet(FLAG_AOL_CHAPTER4);
            }
            break;
        default:
            break;
        }
    }
    // the author: on Route 27's beach, walking into Johto after the Kanto League, Red and Gold
    // fly down and ask you along to Shamouti Island (your first meeting with Gold). Not once Ash has
    // started his Johto journey: by then he's left his Orange Islands team with Oak.
    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_ROUTE27)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_ROUTE27)
     && VarGet(VAR_AOL_KANTO_STORY) >= 5 && VarGet(VAR_AOL_ASH_JOHTO) == 0
     && !FlagGet(FLAG_AOL_SHAMOUTI_MET)
     && gSaveBlock1Ptr->pos.x >= 132 && gSaveBlock1Ptr->pos.x <= 143
     && gSaveBlock1Ptr->pos.y >= 25 && gSaveBlock1Ptr->pos.y <= 26
     && !TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING))
        return AoL_EventScript_R27Meet;
    // Test 137: the first time you're on dry land on Cinnabar with
    // Sabrina's badge, Rocket's drill wakes Moltres in the volcano (AoL_EventScript_CinnabarMoltres).
    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_CINNABAR_ISLAND)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_CINNABAR_ISLAND)
     && FlagGet(FLAG_KANTO_BADGE06_GET) && !FlagGet(FLAG_KANTO_GAME_CLEAR)
     && !FlagGet(FLAG_AOL_MOLTRES_ROAMING) && !FlagGet(FLAG_AOL_CAUGHT_ROAMER_MOLTRES)
     && !TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING))
        return AoL_EventScript_CinnabarMoltres;
    // Test 163 (pacing fix 5C): Brendan says hello the first time you're in Petalburg with your Hoenn starter.
    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_PETALBURG_CITY)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_PETALBURG_CITY)
     && FlagGet(FLAG_HOENN_STARTER_RECEIVED) && !FlagGet(FLAG_AOL_BRENDAN_PETALBURG) && !FlagGet(FLAG_HOENN_GAME_CLEAR)
     && !TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING))
        return AoL_EventScript_BrendanPetalburg;
    // Test 163 (pacing fix 5B): the first time you're in Slateport with Brawly's badge, Steven takes you to spy on
    // Giovanni, Maxie and Archie in the harbour.
    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_SLATEPORT_CITY)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_SLATEPORT_CITY)
     && FlagGet(FLAG_HOENN_BADGE02_GET) && !FlagGet(FLAG_AOL_SLATEPORT_SPY) && !FlagGet(FLAG_AOL_SLATEPORT_MEETING_DONE)
     && !FlagGet(FLAG_HOENN_GAME_CLEAR) && !TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING))
        return AoL_EventScript_SlateportSteven;
    // Test 163 (pacing fix 4D): Lucas welcomes you the first time you're in Twinleaf with your Sinnoh starter.
    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_TWINLEAF_TOWN)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_TWINLEAF_TOWN)
     && FlagGet(FLAG_SINNOH_STARTER_RECEIVED) && !FlagGet(FLAG_AOL_LUCAS_TWINLEAF) && !FlagGet(FLAG_SN_GAME_CLEAR)
     && !TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING))
        return AoL_EventScript_LucasTwinleaf;
    // Test 137: in Route 111's desert, near the Desert
    // Ruins, Magma's dig wakes Regirock (AoL_EventScript_R111Regirock).
    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_ROUTE111)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_ROUTE111)
     && !FlagGet(FLAG_AOL_REGIROCK_ROAMING) && !FlagGet(FLAG_AOL_CAUGHT_ROAMER_REGIROCK) && !FlagGet(FLAG_HOENN_GAME_CLEAR)
     // test 163 (pacing fix 5D): as soon as the desert opens after Lavaridge (Go-Goggles), the first step onto its sand
     && FlagGet(FLAG_RECEIVED_GO_GOGGLES)
     && MetatileBehavior_IsSandOrDeepSand(gObjectEvents[gPlayerAvatar.objectEventId].currentMetatileBehavior))
        return AoL_EventScript_R111Regirock;
    // the author: Brendan's ride with the Latias/Latios flock, the first time you're on dry land on
    // the east side of Route 118 with the 5th Hoenn badge (where ORAS gives you the Eon Pokemon).
    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_ROUTE118)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_ROUTE118)
     && FlagGet(FLAG_HOENN_BADGE05_GET) && !FlagGet(FLAG_AOL_BRENDAN_LATIAS_SEEN)
     && gSaveBlock1Ptr->pos.x >= 31
     && !TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING))
        return AoL_EventScript_BrendanLatias;
    if (FlagGet(FLAG_DEFEATED_METEOR_FALLS_STEVEN)
     && !FlagGet(FLAG_AOL_OAK_CALLED_SINNOH)
     && !FlagGet(FLAG_SINNOH_STARTER_RECEIVED)
     && gMapHeader.regionMapSectionId != MAPSEC_METEOR_FALLS
     && gMapHeader.regionMapSectionId != MAPSEC_METEOR_FALLS2)
        return AoL_EventScript_OakCallAfterSteven;
    // Test 122: after the 7th Johto badge Oak rings to send you to the Embedded Tower
    // (Route 47), where Team Rocket are copying the carvings and Steven and Brendan are on their way.
    if (FlagGet(FLAG_JOHTO_BADGE07_GET) && VarGet(VAR_AOL_JOHTO_STORY) == 0 && !FlagGet(FLAG_AOL_OAK_CALLED_TOWER)
     && !FlagGet(FLAG_JOHTO_CHAMPION_DEFEATED) && SanitizeRegion(gMapHeader.region) == REGION_JOHTO
     && (gMapHeader.mapType == MAP_TYPE_TOWN || gMapHeader.mapType == MAP_TYPE_CITY || gMapHeader.mapType == MAP_TYPE_ROUTE))
        return AoL_EventScript_OakCallTower;
    // Test 180: after Clair's badge, Gold rings: Rocket are rigging the Bell Tower's roof as their new
    // antenna (the scene ends with Ho-Oh choosing Gold). The Johto League waits for it (VAR_AOL_JOHTO_STORY 2).
    if (FlagGet(FLAG_JOHTO_BADGE08_GET) && VarGet(VAR_AOL_JOHTO_STORY) == 1 && !FlagGet(FLAG_AOL_GOLD_BELL_CALLED)
     && !FlagGet(FLAG_JOHTO_CHAMPION_DEFEATED) && SanitizeRegion(gMapHeader.region) == REGION_JOHTO
     && (gMapHeader.mapType == MAP_TYPE_TOWN || gMapHeader.mapType == MAP_TYPE_CITY || gMapHeader.mapType == MAP_TYPE_ROUTE))
        return AoL_EventScript_GoldCallBell;
    // Test 137 (J3): after the Radio Tower, Gold rings the first time you're outdoors in Johto and asks you to meet
    // him at the Ruins of Alph lab, where the Azure Flute scene plays (VAR_AOL_SILVER 4 -> 5).
    if (VarGet(VAR_AOL_SILVER) == 4 && !FlagGet(FLAG_AOL_GOLD_CALLED_ALPH) && SanitizeRegion(gMapHeader.region) == REGION_JOHTO
     && (gMapHeader.mapType == MAP_TYPE_TOWN || gMapHeader.mapType == MAP_TYPE_CITY || gMapHeader.mapType == MAP_TYPE_ROUTE))
        return AoL_EventScript_GoldCallAlph;
    // After the Johto League, Mom rings the first time you are outdoors, and Oak's call
    // follows straight on: Hoenn next, and Birch will meet your boat.
    if (FlagGet(FLAG_JOHTO_CHAMPION_DEFEATED) && !FlagGet(FLAG_AOL_OAK_CALLED_HOENN) && !FlagGet(FLAG_HOENN_STARTER_RECEIVED)
     && (gMapHeader.mapType == MAP_TYPE_TOWN || gMapHeader.mapType == MAP_TYPE_CITY || gMapHeader.mapType == MAP_TYPE_ROUTE))
        return FlagGet(FLAG_AOL_MOM_CALLED_JOHTO) ? AoL_EventScript_OakCallHoenn : AoL_EventScript_MomCallJohto;
    // test 186: the war starts in Rowan's lab straight after the Sinnoh League
    // (AoL_EventScript_RowanLabLeague), so nothing here starts it any more: not Oak's lab (test 136), not the first
    // step outdoors (tests 181-185). This is only for a save made in between under the old order: Rowan rings.
    if (FlagGet(FLAG_SN_GAME_CLEAR) && VarGet(VAR_AOL_WAR) == 0 && FlagGet(FLAG_AOL_ROWAN_LEAGUE_DONE) && VarGet(VAR_AOL_CUTAWAY) == 0
     && (gMapHeader.mapType == MAP_TYPE_TOWN || gMapHeader.mapType == MAP_TYPE_CITY || gMapHeader.mapType == MAP_TYPE_ROUTE))
        return AoL_EventScript_WarOldSaveCall;
    // the author: after STEVEN's funeral MOM phones (OAK told her everything) and wants you home right now.
    if (FlagGet(FLAG_AOL_FUNERAL_DONE) && !FlagGet(FLAG_AOL_MOM_CALLED)
     && (gMapHeader.mapType == MAP_TYPE_TOWN || gMapHeader.mapType == MAP_TYPE_CITY || gMapHeader.mapType == MAP_TYPE_ROUTE))
        return AoL_EventScript_MomCallHome;
    // World Champion epilogue: Oak rings as you step out of your house, then congratulates you in his lab.
    if (FlagGet(FLAG_AOL_WORLD_CHAMPION) && !FlagGet(FLAG_AOL_OAK_CHAMPION_TALK))
    {
        u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;

        if (map == MAP_PALLET_TOWN && !FlagGet(FLAG_AOL_OAK_CALLED_CHAMPION))
            return AoL_EventScript_OakCallChampion;
        if (map == MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB)
            return AoL_EventScript_OakChampionLab;
    }
    // test 164: the Gym training offer, once each time you walk into a Gym you haven't beaten yet
    // test 165: the post-game legends, each pointed to by someone. Red giving you MEWTWO
    // starts them; the first time you're out in Johto, Hoenn or Sinnoh after that, someone rings.
    {
        bool32 outdoors = gMapHeader.mapType == MAP_TYPE_TOWN || gMapHeader.mapType == MAP_TYPE_CITY
                       || gMapHeader.mapType == MAP_TYPE_ROUTE || gMapHeader.mapType == MAP_TYPE_OCEAN_ROUTE;
        enum Region here = SanitizeRegion(gMapHeader.region);
        bool32 mewtwo = FlagGet(FLAG_AOL_RED_GAVE_MEWTWO);
        u16 last = VarGet(VAR_AOL_LAST_REGION);

        if (last != here + 1)
        {
            // test 167: coming into Sinnoh from somewhere else (a save made before this build counts as just arrived)
            if (here == REGION_SINNOH && mewtwo)
                FlagSet(FLAG_AOL_SINNOH_ARRIVAL);
            VarSet(VAR_AOL_LAST_REGION, here + 1);
        }

        // test 167: "gold wont call you unless you have the 3 legendary dogs"
        if (outdoors && here == REGION_JOHTO && mewtwo && !FlagGet(FLAG_AOL_HOOH_TOLD)
         && FlagGet(FLAG_AOL_CAUGHT_ROAMER_RAIKOU) && FlagGet(FLAG_AOL_CAUGHT_ROAMER_ENTEI)
         && FlagGet(FLAG_AOL_CAUGHT_ROAMER_SUICUNE)
         && gMapHeader.regionMapSectionId != MAPSEC_AOL_MT_SILVER)
            return AoL_EventScript_GoldCallHoOh;                 // Ho-Oh waits on the Bell Tower roof
        if (outdoors && here == REGION_HOENN && mewtwo && !FlagGet(FLAG_AOL_HOENN_TITANS_TOLD))
            return AoL_EventScript_BrendanCallTitans;           // Groudon and Kyogre are home
        if (outdoors && here == REGION_HOENN && FlagGet(FLAG_AOL_PWT_GROUDON_DONE) && FlagGet(FLAG_AOL_PWT_KYOGRE_DONE)
         && !FlagGet(FLAG_AOL_RAYQUAZA_TOLD))
            return AoL_EventScript_RayquazaRoars;               // Rayquaza feels them and comes down to Sky Pillar
        if (outdoors && here == REGION_HOENN && FlagGet(FLAG_AOL_PWT_RAYQUAZA_DONE) && !FlagGet(FLAG_AOL_DEOXYS_TOLD)
         && gMapHeader.regionMapSectionId != MAPSEC_SKY_PILLAR)
            return AoL_EventScript_BrendanCallDeoxys;           // the island past Lilycove answers Rayquaza
        // test 167: Sinnoh goes by arrivals. Each time you come into Sinnoh from another region
        // after MEWTWO, the first outdoor map rings with one call, the first that applies:
        //  - you own Regirock, Regice and Registeel and haven't heard: LUCAS, Regigigas under Snowpoint Temple;
        //  - otherwise, not heard yet: ROWAN, the lake trio are back at the lakes;
        //  - the lake trio all yours, not heard yet: ROWAN, the rip in Celestic Town (then Cynthia and Lucas as before).
        if (outdoors && here == REGION_SINNOH && FlagGet(FLAG_AOL_SINNOH_ARRIVAL))
        {
            FlagClear(FLAG_AOL_SINNOH_ARRIVAL);
            if (FlagGet(FLAG_AOL_CAUGHT_ROAMER_REGIROCK) && FlagGet(FLAG_AOL_CAUGHT_ROAMER_REGICE)
             && FlagGet(FLAG_AOL_CAUGHT_ROAMER_REGISTEEL) && !FlagGet(FLAG_AOL_GIGAS_TOLD)
             && !FlagGet(FLAG_SN_DONE_REGIGIGAS))
                return AoL_EventScript_LucasCallGigas;          // Regigigas sleeps under Snowpoint Temple
            if (!FlagGet(FLAG_AOL_LAKES_TOLD))
                return AoL_EventScript_RowanCallLakes;          // the lake spirits are home with the relics
            if (FlagGet(FLAG_SN_DONE_UXIE) && FlagGet(FLAG_SN_DONE_MESPRIT) && FlagGet(FLAG_SN_DONE_AZELF)
             && !FlagGet(FLAG_AOL_RIFT_DIALGA_TOLD))
                return AoL_EventScript_RowanCallRift;           // a rip in Celestic Town (Dialga)
        }
    }
    if (AoL_GymTrainingDue())
        return AoL_EventScript_GymTrainOffer;
    return NULL;
}

// Age of Legends: a wild Pokemon whose last four level-up moves are all status moves (Viridian
// Forest Pikachu came with Tail Whip / Double Team / Growl / Thunder Wave) can't hurt anything.
// Give it the strongest damaging move it has learned by its level, in an empty slot or slot 1.
void FourRegions_EnsureAttackingMove(struct Pokemon *mon)
{
    u32 species = GetMonData(mon, MON_DATA_SPECIES);
    u32 level = GetMonData(mon, MON_DATA_LEVEL);
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(species);
    u32 i, best = MOVE_NONE, bestPower = 0, slot = 0;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u32 move = GetMonData(mon, MON_DATA_MOVE1 + i);
        if (move != MOVE_NONE && GetMoveCategory(move) != DAMAGE_CATEGORY_STATUS)
            return;
    }
    for (i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        u32 move = learnset[i].move;
        if (learnset[i].level > level || GetMoveCategory(move) == DAMAGE_CATEGORY_STATUS)
            continue;
        if (move == MOVE_SELF_DESTRUCT || move == MOVE_EXPLOSION || move == MOVE_MISTY_EXPLOSION)
            continue;
        if (best == MOVE_NONE || GetMovePower(move) > bestPower)
        {
            best = move;
            bestPower = GetMovePower(move);
        }
    }
    if (best == MOVE_NONE)
        return; // e.g. Magikarp before Tackle: Splash really is all it has
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (GetMonData(mon, MON_DATA_MOVE1 + i) == MOVE_NONE)
        {
            slot = i;
            break;
        }
    }
    SetMonMoveSlot(mon, best, slot);
}

// Age of Legends test 137: one bike all game. After Rydel's upgrade (FLAG_AOL_BIKE_UPGRADED) the
// Bicycle rides as a Mach or an Acro Bike; R switches between them while you're riding and standing still on
// plain ground (not on a rail, a bumpy slope or Cycling Road). The mode is remembered in FLAG_AOL_BIKE_ACRO_MODE.
bool8 FourRegions_TrySwitchBikeMode(void)
{
    struct ObjectEvent *player;
    u16 bikeFlags = gPlayerAvatar.flags & (PLAYER_AVATAR_FLAG_MACH_BIKE | PLAYER_AVATAR_FLAG_ACRO_BIKE);
    u16 behavior;

    if (!FlagGet(FLAG_AOL_BIKE_UPGRADED) || FlagGet(FLAG_SYS_CYCLING_ROAD))
        return FALSE;
    // the plain Bicycle sets both flags; a Mach or Acro ride sets exactly one
    if (bikeFlags != PLAYER_AVATAR_FLAG_MACH_BIKE && bikeFlags != PLAYER_AVATAR_FLAG_ACRO_BIKE)
        return FALSE;
    // Old saves can still own Emerald's separate Mach and Acro Bikes: only the upgraded Bicycle switches
    if (CheckBagHasItem(ITEM_MACH_BIKE, 1) || CheckBagHasItem(ITEM_ACRO_BIKE, 1))
    {
        if (!CheckBagHasItem(ITEM_BICYCLE, 1))
            return FALSE;
    }
    player = &gObjectEvents[gPlayerAvatar.objectEventId];
    behavior = player->currentMetatileBehavior;
    if (gPlayerAvatar.bikeSpeed != PLAYER_SPEED_STANDING || gPlayerAvatar.acroBikeState != ACRO_STATE_NORMAL
     || MetatileBehavior_IsBumpySlope(behavior) || MetatileBehavior_IsVerticalRail(behavior)
     || MetatileBehavior_IsHorizontalRail(behavior) || MetatileBehavior_IsIsolatedVerticalRail(behavior)
     || MetatileBehavior_IsIsolatedHorizontalRail(behavior) || MetatileBehavior_IsCrackedFloor(behavior)
     || MetatileBehavior_IsMuddySlope(behavior))
        return FALSE;
    if (bikeFlags == PLAYER_AVATAR_FLAG_MACH_BIKE)
    {
        FlagSet(FLAG_AOL_BIKE_ACRO_MODE);
        SetPlayerAvatarTransitionFlags(PLAYER_AVATAR_FLAG_ACRO_BIKE);
    }
    else
    {
        FlagClear(FLAG_AOL_BIKE_ACRO_MODE);
        SetPlayerAvatarTransitionFlags(PLAYER_AVATAR_FLAG_MACH_BIKE);
    }
    PlaySE(SE_BIKE_BELL);
    return TRUE;
}

// Age of Legends test 163: a Plate you were carrying is taken back by a villain
// (ZAP by MEWTWO at the Mansion, FIST by PROTON in the Radio Tower, SPOOKY by ARCHIE in the Aqua Hideout, INSECT by
// SATURN's MEWTWO at Lake Valor). special AoL_TakeStoryItem: VAR_0x8004 = the item. Takes one from the Bag; if it isn't
// there (you gave it to a POKeMON to hold), from the first POKeMON in your party holding it, then from the PC boxes.
// VAR_RESULT = TRUE if one was found (my call: selling it first just means there's nothing to take).
void AoL_TakeStoryItem(void)
{
    u16 item = gSpecialVar_0x8004;
    u16 none = ITEM_NONE;
    u32 i, j;

    gSpecialVar_Result = TRUE;
    if (CheckBagHasItem(item, 1))
    {
        RemoveBagItem(item, 1);
        return;
    }
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE
         && GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM) == item)
        {
            SetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM, &none);
            return;
        }
    }
    for (i = 0; i < TOTAL_BOXES_COUNT; i++)
    {
        for (j = 0; j < IN_BOX_COUNT; j++)
        {
            if (GetBoxMonDataAt(i, j, MON_DATA_SPECIES) != SPECIES_NONE
             && GetBoxMonDataAt(i, j, MON_DATA_HELD_ITEM) == item)
            {
                SetBoxMonDataAt(i, j, MON_DATA_HELD_ITEM, &none);
                return;
            }
        }
    }
    gSpecialVar_Result = FALSE;
}

// test 201: about fifty Sinnoh flags shared nine numbers between them, so walking into one town could mark another
// town's scene (or a TM lying on the ground) as done. They all have their own number now. A save from before that
// starts them empty, so work out once what this player really has.
// Test 207: no Pokeblock Case in this game at all. Saves from before the Contests closed could
// still carry one (item 722), registered to SELECT as well.
void AoL_RemoveOldCase(void)
{
    u32 i;

    for (i = 0; i < gBagPockets[POCKET_KEY_ITEMS].capacity; i++)
    {
        if (GetBagItemId(POCKET_KEY_ITEMS, i) == ITEM_UNUSED_722)
        {
            BagPocket_SetSlotItemIdAndCount(&gBagPockets[POCKET_KEY_ITEMS], i, ITEM_NONE, 0);
            CompactItemsInBagPocket(POCKET_KEY_ITEMS);
            break;
        }
    }
    if (gSaveBlock1Ptr->registeredItem == ITEM_UNUSED_722)
        gSaveBlock1Ptr->registeredItem = ITEM_NONE;
}

// Test 230: the key items pocket had 30 slots, and by the middle of Sinnoh there are more key items than that. A scene that
// gave one to a full pocket carried on without it: no Galactic Key means the HQ never opens, no Azure Flute means no ARCEUS.
// The pocket holds 60 now; a save that already went past one of those scenes gets its item back here.
void AoL_GiveBackLostKeyItems(void)
{
    static const struct { u16 given; enum Item item; } sGiven[] =
    {
        { FLAG_SN_VEIL_STORAGE_OPEN, ITEM_GALACTIC_KEY },
        { FLAG_AOL_GOT_AZURE_FLUTE, ITEM_AZURE_FLUTE },
        { FLAG_AOL_WORLD_CHAMPION, ITEM_WORLD_TROPHY },
        { FLAG_AOL_SHINY_CHARM_GIVEN, ITEM_SHINY_CHARM },
    };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sGiven); i++)
    {
        if (FlagGet(sGiven[i].given) && !CheckBagHasItem(sGiven[i].item, 1))
            AddBagItem(sGiven[i].item, 1);
    }
}

// 2 Jan 2027: the DexNav is Oak's gift with the Shiny Charm for a complete Pokedex, not part of the starting kit. Saves from before this lose it until they have earned it.
void AoL_DexNavIsOaksGift(void)
{
    if (FlagGet(FLAG_AOL_SHINY_CHARM_GIVEN))
        return;
    FlagClear(FLAG_DEXNAV_GET);
    FlagClear(FLAG_DEXNAV_SEARCHING);
    FlagClear(FLAG_DEXNAV_DETECTOR_MODE);
    VarSet(VAR_DEXNAV_SPECIES, 0);
}

void AoL_SplitSharedSinnohFlags(void)
{
    static const struct { u16 flag; enum Item item; } sItems[] =
    {
        { FLAG_ITEM_SN_CANALAVECITY_TM89, ITEM_TM_MISTY_EXPLOSION },
        { FLAG_ITEM_SN_MTCORONET_1F_NORTH_ROOM1_TM69, ITEM_TM_FLARE_BLITZ },
        { FLAG_ITEM_SN_MTCORONET_1F_NORTH_ROOM1_TM02, ITEM_TM_FOCUS_BLAST },
        { FLAG_ITEM_SN_RAVAGEDPATH_TM39, ITEM_TM_LUNGE },
        { FLAG_ITEM_SN_RAVAGEDPATH_TM03, ITEM_TM_MEGA_PUNCH },
        { FLAG_ITEM_SN_LAKEACUITY_TM14, ITEM_TM_HYDRO_PUMP },
        { FLAG_ITEM_SN_ETERNACITY_TM46, ITEM_TM_DRILL_RUN },
        { FLAG_ITEM_SN_LAKEVERITY_TM38, ITEM_TM_ICE_SPINNER },
        { FLAG_ITEM_SN_LAKEVALOR_TM25, ITEM_TM_BLAST_BURN },
        { FLAG_SN_RECEIVED_GRACIDEA, ITEM_GRACIDEA },
        { FLAG_SN_RECEIVED_COIN_CASE, ITEM_COIN_CASE },
    };
    u32 i;

    if (FlagGet(FLAG_AOL_SN_FLAGS_SPLIT))
        return;
    FlagSet(FLAG_AOL_SN_FLAGS_SPLIT);
    for (i = 0; i < ARRAY_COUNT(sItems); i++)
        if (CheckBagHasItem(sItems[i].item, 1))
            FlagSet(sItems[i].flag);
    if (FlagGet(FLAG_BADGE01_GET))
        FlagSet(FLAG_SN_ORE_BARRY_MET);
    if (FlagGet(FLAG_BADGE08_GET))
    {
        FlagSet(FLAG_SN_SUNYSHORE_BARRY);
        FlagSet(FLAG_SN_CELESTIC_PAINTING);
    }
}
