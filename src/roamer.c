#include "global.h"
#include "event_data.h"
#include "ow_abilities.h"
#include "pokemon.h"
#include "random.h"
#include "roamer.h"
#include "four_regions.h"
#include "constants/regions.h"

// Four Regions: each roamer roams the region it was released in, using that
// region's own routes (FireRed's for Kanto, Emerald's for Hoenn, the Sinnoh
// hack's for Sinnoh, and a Heart & Soul-style set for Johto). The region is
// kept in the roamer's save data; 0 (saves from before this) means Sinnoh.

enum
{
    MAP_GRP, // map group
    MAP_NUM, // map number
};

#define ROAMER(index) (&gSaveBlock1Ptr->roamer[index])
EWRAM_DATA static u8 sLocationHistory[ROAMER_COUNT][3][2] = {0};
EWRAM_DATA static u8 sRoamerLocation[ROAMER_COUNT][2] = {0};
EWRAM_DATA u8 gEncounteredRoamerIndex = 0;

#define R(map) { MAP_GROUP(map), MAP_NUM(map) }
#define ___ { MAP_GROUP(MAP_UNDEFINED), MAP_NUM(MAP_UNDEFINED) } // For empty spots in the location tables
#define NUM_LOCATIONS_PER_SET 7

// Each set starts with a map; a roamer on that map moves to one of the others.
// Every set needs at least 3 different maps, and each table at least 2 sets
// that start with different maps (see RoamerMove / RoamerMoveToOtherLocationSet).
static const u8 sKantoRoamerLocations[][NUM_LOCATIONS_PER_SET][2] =
{
    { R(MAP_ROUTE1), R(MAP_ROUTE2), R(MAP_ROUTE21_NORTH), R(MAP_ROUTE22), ___, ___, ___ },
    { R(MAP_ROUTE2), R(MAP_ROUTE1), R(MAP_ROUTE3), R(MAP_ROUTE22), ___, ___, ___ },
    { R(MAP_ROUTE3), R(MAP_ROUTE2), R(MAP_ROUTE4), ___, ___, ___, ___ },
    { R(MAP_ROUTE4), R(MAP_ROUTE3), R(MAP_ROUTE5), R(MAP_ROUTE9), R(MAP_ROUTE24), ___, ___ },
    { R(MAP_ROUTE5), R(MAP_ROUTE4), R(MAP_ROUTE6), R(MAP_ROUTE7), R(MAP_ROUTE8), R(MAP_ROUTE9), R(MAP_ROUTE24) },
    { R(MAP_ROUTE6), R(MAP_ROUTE5), R(MAP_ROUTE7), R(MAP_ROUTE8), R(MAP_ROUTE11), ___, ___ },
    { R(MAP_ROUTE7), R(MAP_ROUTE5), R(MAP_ROUTE6), R(MAP_ROUTE8), R(MAP_ROUTE16), ___, ___ },
    { R(MAP_ROUTE8), R(MAP_ROUTE5), R(MAP_ROUTE6), R(MAP_ROUTE7), R(MAP_ROUTE10), R(MAP_ROUTE12), ___ },
    { R(MAP_ROUTE9), R(MAP_ROUTE4), R(MAP_ROUTE5), R(MAP_ROUTE10), R(MAP_ROUTE24), ___, ___ },
    { R(MAP_ROUTE10), R(MAP_ROUTE8), R(MAP_ROUTE9), R(MAP_ROUTE12), ___, ___, ___ },
    { R(MAP_ROUTE11), R(MAP_ROUTE6), R(MAP_ROUTE12), ___, ___, ___, ___ },
    { R(MAP_ROUTE12), R(MAP_ROUTE10), R(MAP_ROUTE11), R(MAP_ROUTE13), ___, ___, ___ },
    { R(MAP_ROUTE13), R(MAP_ROUTE12), R(MAP_ROUTE14), ___, ___, ___, ___ },
    { R(MAP_ROUTE14), R(MAP_ROUTE13), R(MAP_ROUTE15), ___, ___, ___, ___ },
    { R(MAP_ROUTE15), R(MAP_ROUTE14), R(MAP_ROUTE18), R(MAP_ROUTE19), ___, ___, ___ },
    { R(MAP_ROUTE16), R(MAP_ROUTE7), R(MAP_ROUTE17), ___, ___, ___, ___ },
    { R(MAP_ROUTE17), R(MAP_ROUTE16), R(MAP_ROUTE18), ___, ___, ___, ___ },
    { R(MAP_ROUTE18), R(MAP_ROUTE15), R(MAP_ROUTE17), R(MAP_ROUTE19), ___, ___, ___ },
    { R(MAP_ROUTE19), R(MAP_ROUTE15), R(MAP_ROUTE18), R(MAP_ROUTE20), ___, ___, ___ },
    { R(MAP_ROUTE20), R(MAP_ROUTE19), R(MAP_ROUTE21_NORTH), ___, ___, ___, ___ },
    { R(MAP_ROUTE21_NORTH), R(MAP_ROUTE1), R(MAP_ROUTE20), ___, ___, ___, ___ },
    { R(MAP_ROUTE22), R(MAP_ROUTE1), R(MAP_ROUTE2), R(MAP_ROUTE23), ___, ___, ___ },
    { R(MAP_ROUTE23), R(MAP_ROUTE22), R(MAP_ROUTE2), ___, ___, ___, ___ },
    { R(MAP_ROUTE24), R(MAP_ROUTE4), R(MAP_ROUTE5), R(MAP_ROUTE9), ___, ___, ___ },
    { R(MAP_ROUTE25), R(MAP_ROUTE24), R(MAP_ROUTE9), ___, ___, ___, ___ },
};

static const u8 sJohtoRoamerLocations[][NUM_LOCATIONS_PER_SET][2] =
{
    { R(MAP_ROUTE29), R(MAP_ROUTE30), R(MAP_ROUTE46), R(MAP_ROUTE27), ___, ___, ___ },
    { R(MAP_ROUTE30), R(MAP_ROUTE29), R(MAP_ROUTE31), R(MAP_ROUTE46), ___, ___, ___ },
    { R(MAP_ROUTE31), R(MAP_ROUTE30), R(MAP_ROUTE32), R(MAP_ROUTE36), R(MAP_ROUTE46), ___, ___ },
    { R(MAP_ROUTE32), R(MAP_ROUTE31), R(MAP_ROUTE33), R(MAP_ROUTE36), ___, ___, ___ },
    { R(MAP_ROUTE33), R(MAP_ROUTE32), R(MAP_ROUTE34), R(MAP_ROUTE31), ___, ___, ___ },
    { R(MAP_ROUTE34), R(MAP_ROUTE35), R(MAP_ROUTE33), R(MAP_ROUTE36), ___, ___, ___ },
    { R(MAP_ROUTE35), R(MAP_ROUTE34), R(MAP_ROUTE36), R(MAP_ROUTE37), ___, ___, ___ },
    { R(MAP_ROUTE36), R(MAP_ROUTE31), R(MAP_ROUTE32), R(MAP_ROUTE35), R(MAP_ROUTE37), ___, ___ },
    { R(MAP_ROUTE37), R(MAP_ROUTE36), R(MAP_ROUTE38), R(MAP_ROUTE42), R(MAP_ROUTE35), ___, ___ },
    { R(MAP_ROUTE38), R(MAP_ROUTE37), R(MAP_ROUTE39), R(MAP_ROUTE42), ___, ___, ___ },
    { R(MAP_ROUTE39), R(MAP_ROUTE38), R(MAP_ROUTE37), R(MAP_ROUTE42), ___, ___, ___ },
    { R(MAP_ROUTE42), R(MAP_ROUTE37), R(MAP_ROUTE38), R(MAP_ROUTE43), R(MAP_ROUTE44), ___, ___ },
    { R(MAP_ROUTE43), R(MAP_ROUTE42), R(MAP_ROUTE44), R(MAP_ROUTE38), ___, ___, ___ },
    { R(MAP_ROUTE44), R(MAP_ROUTE42), R(MAP_ROUTE43), R(MAP_ROUTE45), ___, ___, ___ },
    { R(MAP_ROUTE45), R(MAP_ROUTE44), R(MAP_ROUTE46), R(MAP_ROUTE42), ___, ___, ___ },
    { R(MAP_ROUTE46), R(MAP_ROUTE29), R(MAP_ROUTE31), R(MAP_ROUTE45), ___, ___, ___ },
};

static const u8 sHoennRoamerLocations[][NUM_LOCATIONS_PER_SET][2] =
{
    { R(MAP_ROUTE110), R(MAP_ROUTE111), R(MAP_ROUTE117), R(MAP_ROUTE118), R(MAP_ROUTE134), ___, ___ },
    { R(MAP_ROUTE111), R(MAP_ROUTE110), R(MAP_ROUTE117), R(MAP_ROUTE118), ___, ___, ___ },
    { R(MAP_ROUTE117), R(MAP_ROUTE111), R(MAP_ROUTE110), R(MAP_ROUTE118), ___, ___, ___ },
    { R(MAP_ROUTE118), R(MAP_ROUTE117), R(MAP_ROUTE110), R(MAP_ROUTE111), R(MAP_ROUTE119), R(MAP_ROUTE123), ___ },
    { R(MAP_ROUTE119), R(MAP_ROUTE118), R(MAP_ROUTE120), ___, ___, ___, ___ },
    { R(MAP_ROUTE120), R(MAP_ROUTE119), R(MAP_ROUTE121), ___, ___, ___, ___ },
    { R(MAP_ROUTE121), R(MAP_ROUTE120), R(MAP_ROUTE122), R(MAP_ROUTE123), ___, ___, ___ },
    { R(MAP_ROUTE122), R(MAP_ROUTE121), R(MAP_ROUTE123), ___, ___, ___, ___ },
    { R(MAP_ROUTE123), R(MAP_ROUTE122), R(MAP_ROUTE118), ___, ___, ___, ___ },
    { R(MAP_ROUTE124), R(MAP_ROUTE121), R(MAP_ROUTE125), R(MAP_ROUTE126), ___, ___, ___ },
    { R(MAP_ROUTE125), R(MAP_ROUTE124), R(MAP_ROUTE127), ___, ___, ___, ___ },
    { R(MAP_ROUTE126), R(MAP_ROUTE124), R(MAP_ROUTE127), ___, ___, ___, ___ },
    { R(MAP_ROUTE127), R(MAP_ROUTE125), R(MAP_ROUTE126), R(MAP_ROUTE128), ___, ___, ___ },
    { R(MAP_ROUTE128), R(MAP_ROUTE127), R(MAP_ROUTE129), ___, ___, ___, ___ },
    { R(MAP_ROUTE129), R(MAP_ROUTE128), R(MAP_ROUTE130), ___, ___, ___, ___ },
    { R(MAP_ROUTE130), R(MAP_ROUTE129), R(MAP_ROUTE131), ___, ___, ___, ___ },
    { R(MAP_ROUTE131), R(MAP_ROUTE130), R(MAP_ROUTE132), ___, ___, ___, ___ },
    { R(MAP_ROUTE132), R(MAP_ROUTE131), R(MAP_ROUTE133), ___, ___, ___, ___ },
    { R(MAP_ROUTE133), R(MAP_ROUTE132), R(MAP_ROUTE134), ___, ___, ___, ___ },
    { R(MAP_ROUTE134), R(MAP_ROUTE133), R(MAP_ROUTE110), ___, ___, ___, ___ },
};

static const u8 sSinnohRoamerLocations[][NUM_LOCATIONS_PER_SET][2] =
{
    { R(MAP_ROUTE201), R(MAP_ROUTE202), R(MAP_ROUTE203), R(MAP_ROUTE204), ___, ___, ___ },
    { R(MAP_ROUTE202), R(MAP_ROUTE201), R(MAP_ROUTE203), R(MAP_ROUTE204), ___, ___, ___ },
    { R(MAP_ROUTE203), R(MAP_ROUTE202), R(MAP_ROUTE204), R(MAP_ROUTE207), ___, ___, ___ },
    { R(MAP_ROUTE204), R(MAP_ROUTE203), R(MAP_ROUTE205_SOUTH), R(MAP_ROUTE207), ___, ___, ___ },
    { R(MAP_ROUTE205_SOUTH), R(MAP_ROUTE204), R(MAP_ROUTE206), R(MAP_ROUTE211_EAST), ___, ___, ___ },
    { R(MAP_ROUTE206), R(MAP_ROUTE205_SOUTH), R(MAP_ROUTE207), R(MAP_ROUTE208), ___, ___, ___ },
    { R(MAP_ROUTE207), R(MAP_ROUTE206), R(MAP_ROUTE208), R(MAP_ROUTE211_EAST), ___, ___, ___ },
    { R(MAP_ROUTE208), R(MAP_ROUTE207), R(MAP_ROUTE209), R(MAP_ROUTE210_SOUTH), ___, ___, ___ },
    { R(MAP_ROUTE209), R(MAP_ROUTE208), R(MAP_ROUTE210_SOUTH), R(MAP_ROUTE215), ___, ___, ___ },
    { R(MAP_ROUTE210_SOUTH), R(MAP_ROUTE209), R(MAP_ROUTE213), R(MAP_ROUTE214), R(MAP_ROUTE215), ___, ___ },
    { R(MAP_ROUTE211_EAST), R(MAP_ROUTE205_SOUTH), R(MAP_ROUTE207), R(MAP_ROUTE216), ___, ___, ___ },
    { R(MAP_ROUTE212_NORTH), R(MAP_ROUTE213), R(MAP_ROUTE214), R(MAP_ROUTE221), ___, ___, ___ },
    { R(MAP_ROUTE213), R(MAP_ROUTE210_SOUTH), R(MAP_ROUTE212_NORTH), R(MAP_ROUTE214), R(MAP_ROUTE222), ___, ___ },
    { R(MAP_ROUTE214), R(MAP_ROUTE210_SOUTH), R(MAP_ROUTE213), R(MAP_ROUTE215), ___, ___, ___ },
    { R(MAP_ROUTE215), R(MAP_ROUTE209), R(MAP_ROUTE210_SOUTH), R(MAP_ROUTE214), ___, ___, ___ },
    { R(MAP_ROUTE216), R(MAP_ROUTE211_EAST), R(MAP_ROUTE217), R(MAP_ROUTE218), ___, ___, ___ },
    { R(MAP_ROUTE217), R(MAP_ROUTE216), R(MAP_ROUTE218), R(MAP_ROUTE211_EAST), ___, ___, ___ },
    { R(MAP_ROUTE218), R(MAP_ROUTE221), R(MAP_ROUTE212_NORTH), R(MAP_ROUTE219), ___, ___, ___ },
    { R(MAP_ROUTE219), R(MAP_ROUTE218), R(MAP_ROUTE220), R(MAP_ROUTE221), ___, ___, ___ },
    { R(MAP_ROUTE220), R(MAP_ROUTE219), R(MAP_ROUTE221), R(MAP_ROUTE222), ___, ___, ___ },
    { R(MAP_ROUTE221), R(MAP_ROUTE218), R(MAP_ROUTE220), R(MAP_ROUTE212_NORTH), ___, ___, ___ },
    { R(MAP_ROUTE222), R(MAP_ROUTE213), R(MAP_ROUTE221), R(MAP_ROUTE212_NORTH), ___, ___, ___ },
};

#undef ___
#undef R

struct RoamerLocationTable
{
    const u8 (*sets)[NUM_LOCATIONS_PER_SET][2];
    u8 count;
};

static const struct RoamerLocationTable sRoamerLocationTables[] =
{
    [REGION_KANTO]  = { sKantoRoamerLocations,  ARRAY_COUNT(sKantoRoamerLocations) },
    [REGION_JOHTO]  = { sJohtoRoamerLocations,  ARRAY_COUNT(sJohtoRoamerLocations) },
    [REGION_HOENN]  = { sHoennRoamerLocations,  ARRAY_COUNT(sHoennRoamerLocations) },
    [REGION_SINNOH] = { sSinnohRoamerLocations, ARRAY_COUNT(sSinnohRoamerLocations) },
};

static const struct RoamerLocationTable *GetRoamerTable(u32 roamerIndex)
{
    u32 region = ROAMER(roamerIndex)->region;

    if (region >= ARRAY_COUNT(sRoamerLocationTables) || sRoamerLocationTables[region].sets == NULL)
        region = REGION_SINNOH;
    return &sRoamerLocationTables[region];
}

static bool32 IsUndefinedMap(const u8 *map)
{
    return map[MAP_GRP] == MAP_GROUP(MAP_UNDEFINED) && map[MAP_NUM] == MAP_NUM(MAP_UNDEFINED);
}

static void SetRoamerLocation(u32 roamerIndex, const u8 *map)
{
    sRoamerLocation[roamerIndex][MAP_GRP] = map[MAP_GRP];
    sRoamerLocation[roamerIndex][MAP_NUM] = map[MAP_NUM];
}

void DeactivateAllRoamers(void)
{
    u32 i;

    for (i = 0; i < ROAMER_COUNT; i++)
        SetRoamerInactive(i);
}

static void ClearRoamerLocationHistory(u32 roamerIndex)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sLocationHistory[roamerIndex]); i++)
    {
        sLocationHistory[roamerIndex][i][MAP_GRP] = 0;
        sLocationHistory[roamerIndex][i][MAP_NUM] = 0;
    }
}

void MoveAllRoamersToOtherLocationSets(void)
{
    u32 i;

    FourRegions_MoveAoLRoamers();

    for (i = 0; i < ROAMER_COUNT; i++)
        RoamerMoveToOtherLocationSet(i);
}

void MoveAllRoamers(void)
{
    u32 i;

    FourRegions_MoveAoLRoamers();

    for (i = 0; i < ROAMER_COUNT; i++)
        RoamerMove(i);
}

static void CreateInitialRoamerMon(u8 index, enum Species species, u8 level)
{
    ClearRoamerLocationHistory(index);
    u32 personality = GetMonPersonality(species,
        GetSynchronizedGender(ROAMER_ORIGIN, species),
        GetSynchronizedNature(ROAMER_ORIGIN, species),
        RANDOM_UNOWN_LETTER);
    CreateMonWithIVs(&gParties[B_TRAINER_OPPONENT_A][0], species, level, personality, OTID_STRUCT_PLAYER_ID, USE_RANDOM_IVS);
    GiveMonInitialMoveset(&gParties[B_TRAINER_OPPONENT_A][0]);
    ROAMER(index)->ivs = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_IVS);
    ROAMER(index)->personality = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_PERSONALITY);
    ROAMER(index)->species = species;
    ROAMER(index)->level = level;
    ROAMER(index)->statusA = 0;
    ROAMER(index)->statusB = 0;
    ROAMER(index)->hp = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_MAX_HP);
    ROAMER(index)->cool = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_COOL);
    ROAMER(index)->beauty = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_BEAUTY);
    ROAMER(index)->cute = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_CUTE);
    ROAMER(index)->smart = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SMART);
    ROAMER(index)->tough = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_TOUGH);
    ROAMER(index)->shiny = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_IS_SHINY);
    ROAMER(index)->active = TRUE;
    ROAMER(index)->region = GetCurrentRegion();
    SetRoamerLocation(index, GetRoamerTable(index)->sets[Random() % GetRoamerTable(index)->count][0]);
}

static u8 GetFirstInactiveRoamerIndex(void)
{
    u32 i;

    for (i = 0; i < ROAMER_COUNT; i++)
    {
        if (!ROAMER(i)->active)
            return i;
    }
    return ROAMER_COUNT;
}

bool8 TryAddRoamer(enum Species species, u8 level)
{
    u8 index = GetFirstInactiveRoamerIndex();

    if (index < ROAMER_COUNT)
    {
        // Create the roamer and stop searching
        CreateInitialRoamerMon(index, species, level);
        return TRUE;
    }

    // Maximum active roamers found: do nothing and let the calling function know
    return FALSE;
}

// gSpecialVar_0x8004 here corresponds to the options in the multichoice MULTI_TV_LATI (0 for 'Red', 1 for 'Blue')
// Proyecto Sinnoh: VAR_0x8004 = especie, VAR_0x8005 = nivel
void SinnohAddRoamer(void)
{
    TryAddRoamer(gSpecialVar_0x8004, gSpecialVar_0x8005);
}

void InitRoamer(void)
{
    if (gSpecialVar_0x8004 == 0) // Red
        TryAddRoamer(SPECIES_LATIAS, 40);
    else
        TryAddRoamer(SPECIES_LATIOS, 40);
}

void UpdateLocationHistoryForRoamer(void)
{
    u32 i;

    for (i = 0; i < ROAMER_COUNT; i++)
    {
        sLocationHistory[i][2][MAP_GRP] = sLocationHistory[i][1][MAP_GRP];
        sLocationHistory[i][2][MAP_NUM] = sLocationHistory[i][1][MAP_NUM];

        sLocationHistory[i][1][MAP_GRP] = sLocationHistory[i][0][MAP_GRP];
        sLocationHistory[i][1][MAP_NUM] = sLocationHistory[i][0][MAP_NUM];

        sLocationHistory[i][0][MAP_GRP] = gSaveBlock1Ptr->location.mapGroup;
        sLocationHistory[i][0][MAP_NUM] = gSaveBlock1Ptr->location.mapNum;
    }
}

void RoamerMoveToOtherLocationSet(u32 roamerIndex)
{
    const struct RoamerLocationTable *table;
    const u8 *map;

    if (!ROAMER(roamerIndex)->active)
        return;

    // Choose a location set that starts with a map
    // different from the roamer's current map
    table = GetRoamerTable(roamerIndex);
    do
    {
        map = table->sets[Random() % table->count][0];
    } while (map[MAP_GRP] == sRoamerLocation[roamerIndex][MAP_GRP] && map[MAP_NUM] == sRoamerLocation[roamerIndex][MAP_NUM]);
    SetRoamerLocation(roamerIndex, map);
}

void RoamerMove(u32 roamerIndex)
{
    const struct RoamerLocationTable *table;
    u32 locSet;

    if (!ROAMER(roamerIndex)->active)
        return;

    if ((Random() % 16) == 0)
    {
        RoamerMoveToOtherLocationSet(roamerIndex);
        return;
    }

    table = GetRoamerTable(roamerIndex);
    for (locSet = 0; locSet < table->count; locSet++)
    {
        // Find the location set that starts with the roamer's current map
        if (table->sets[locSet][0][MAP_GRP] == sRoamerLocation[roamerIndex][MAP_GRP]
         && table->sets[locSet][0][MAP_NUM] == sRoamerLocation[roamerIndex][MAP_NUM])
        {
            const u8 *map;
            // Choose a new map (excluding the first) within this set
            // Also exclude a map if the player was there 2 moves ago
            do
            {
                map = table->sets[locSet][(Random() % (NUM_LOCATIONS_PER_SET - 1)) + 1];
            } while ((sLocationHistory[roamerIndex][2][MAP_GRP] == map[MAP_GRP]
                    && sLocationHistory[roamerIndex][2][MAP_NUM] == map[MAP_NUM])
                    || IsUndefinedMap(map));
            SetRoamerLocation(roamerIndex, map);
            return;
        }
    }

    // Not on any of its region's routes (e.g. just after loading a save,
    // when the location isn't known yet): start from a random set.
    RoamerMoveToOtherLocationSet(roamerIndex);
}

bool8 IsRoamerAt(u32 roamerIndex, u8 mapGroup, u8 mapNum)
{
    if (ROAMER(roamerIndex)->active && mapGroup == sRoamerLocation[roamerIndex][MAP_GRP] && mapNum == sRoamerLocation[roamerIndex][MAP_NUM])
        return TRUE;
    else
        return FALSE;
}

// Age of Legends: roamers are met at the player's level cap in
// their region. When the cap has moved since last time, the roamer's level follows
// and its remaining HP keeps the same share of its new maximum.
static void AoL_ScaleRoamerLevel(u32 roamerIndex)
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 newLevel = FourRegions_RoamerLevel(ROAMER(roamerIndex)->region);
    u32 oldMaxHP, newMaxHP, hp;

    if (newLevel == ROAMER(roamerIndex)->level || newLevel < 1 || newLevel > MAX_LEVEL)
        return;
    CreateMonWithIVsPersonality(mon, ROAMER(roamerIndex)->species, ROAMER(roamerIndex)->level, ROAMER(roamerIndex)->ivs, ROAMER(roamerIndex)->personality);
    oldMaxHP = GetMonData(mon, MON_DATA_MAX_HP);
    CreateMonWithIVsPersonality(mon, ROAMER(roamerIndex)->species, newLevel, ROAMER(roamerIndex)->ivs, ROAMER(roamerIndex)->personality);
    newMaxHP = GetMonData(mon, MON_DATA_MAX_HP);
    hp = ROAMER(roamerIndex)->hp;
    if (oldMaxHP != 0)
    {
        hp = hp * newMaxHP / oldMaxHP;
        if (hp == 0 && ROAMER(roamerIndex)->hp != 0)
            hp = 1;
    }
    if (hp > newMaxHP)
        hp = newMaxHP;
    ROAMER(roamerIndex)->level = newLevel;
    ROAMER(roamerIndex)->hp = hp;
}

void CreateRoamerMonInstance(u32 roamerIndex)
{
    u32 status;
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    ZeroEnemyPartyMons();
    AoL_ScaleRoamerLevel(roamerIndex);
    ZeroEnemyPartyMons();
    status = ROAMER(roamerIndex)->statusA + (ROAMER(roamerIndex)->statusB << 8);
    CreateMonWithIVsPersonality(mon, ROAMER(roamerIndex)->species, ROAMER(roamerIndex)->level, ROAMER(roamerIndex)->ivs, ROAMER(roamerIndex)->personality);
    SetMonData(mon, MON_DATA_STATUS, &status);
    SetMonData(mon, MON_DATA_HP, &ROAMER(roamerIndex)->hp);
    SetMonData(mon, MON_DATA_COOL, &ROAMER(roamerIndex)->cool);
    SetMonData(mon, MON_DATA_BEAUTY, &ROAMER(roamerIndex)->beauty);
    SetMonData(mon, MON_DATA_CUTE, &ROAMER(roamerIndex)->cute);
    SetMonData(mon, MON_DATA_SMART, &ROAMER(roamerIndex)->smart);
    SetMonData(mon, MON_DATA_TOUGH, &ROAMER(roamerIndex)->tough);
    SetMonData(mon, MON_DATA_IS_SHINY, &ROAMER(roamerIndex)->shiny);
}

bool8 TryStartRoamerEncounter(void)
{
    u32 i;

    for (i = 0; i < ROAMER_COUNT; i++)
    {
        if (IsRoamerAt(i, gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum) == TRUE && (Random() % 4) == 0)
        {
            CreateRoamerMonInstance(i);
            gEncounteredRoamerIndex = i;
            return TRUE;
        }
    }
    return FALSE;
}

void UpdateRoamerHPStatus(struct Pokemon *mon)
{
    u32 status = GetMonData(mon, MON_DATA_STATUS);

    ROAMER(gEncounteredRoamerIndex)->hp = GetMonData(mon, MON_DATA_HP);
    ROAMER(gEncounteredRoamerIndex)->statusA = status;
    ROAMER(gEncounteredRoamerIndex)->statusB = status >> 8;

    RoamerMoveToOtherLocationSet(gEncounteredRoamerIndex);
}

void SetRoamerInactive(u32 roamerIndex)
{
    ROAMER(roamerIndex)->active = FALSE;
}

void GetRoamerLocation(u32 roamerIndex, u8 *mapGroup, u8 *mapNum)
{
    *mapGroup = sRoamerLocation[roamerIndex][MAP_GRP];
    *mapNum = sRoamerLocation[roamerIndex][MAP_NUM];
}
