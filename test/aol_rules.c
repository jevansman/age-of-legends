#include "global.h"
#include "aol_rules.h"
#include "battle.h"
#include "caps.h"
#include "item.h"
#include "random.h"
#include "constants/items.h"
#include "event_data.h"
#include "four_regions.h"
#include "main.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "constants/region_map_sections.h"
#include "wild_encounter.h"
#include "battle_setup.h"
#include "constants/maps.h"
#include "constants/opponents.h"
#include "test/test.h"

// Age of Legends test 148: the game rules. Every test name starts with "AoL"
// so `make check TESTS="AoL"` runs them with the rest.

// The PC storage (where the rules live) isn't cleared between tests, so every test here puts the rules
// back to an old save's values when it ends. Otherwise the next test in the same runner plays with them.
static void AoLRulesReset(void)
{
    u32 i;

    gPokemonStoragePtr->aolRules = 0;
    gPokemonStoragePtr->aolMemorialBoxes = 0;
    for (i = 0; i < AOL_NUZ_AREA_BYTES; i++)
        gPokemonStoragePtr->aolNuzAreas[i] = 0;
    for (i = 0; i < NUM_DEX_FLAG_BYTES; i++)
        gSaveBlock1Ptr->dexCaught[i] = 0;
    FlagClear(FLAG_AOL_WORLD_CHAMPION);
    FlagClear(FLAG_AOL_LAKE_SHINY_CAUGHT);
    gSaveBlock1Ptr->location.mapGroup = 0;
    gSaveBlock1Ptr->location.mapNum = 0;
    gBattleTypeFlags = 0;
    gMain.inBattle = FALSE;
    gMapHeader.regionMapSectionId = 0;
}

static void AoLWild(enum Species species, bool32 shiny)
{
    CreateMon(&gParties[B_TRAINER_OPPONENT_A][0], species, 20, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    SetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_IS_SHINY, &shiny);
    AoL_NuzlockeOnBattleStart();
}

TEST("AoL rules: an old save (every bit 0) plays the way the game did before")
{
    AoLRulesReset();
    EXPECT_EQ(AoL_PlayerCanUseBagInBattle(), FALSE);
    EXPECT_EQ(AoL_TrainersUseBagItems(), FALSE);
    EXPECT_EQ(AoL_LevelCapsHard(), TRUE);
    EXPECT_EQ(AoL_HardMode(), FALSE);
    EXPECT_EQ(AoL_FastBattles(), FALSE);
    EXPECT_EQ(AoL_ExtraShinyRolls(), 1);
    EXPECT_EQ(AoL_WildHiddenAbilities(), FALSE);
    EXPECT_EQ(AoL_AutoRun(), FALSE);
    EXPECT_EQ(AoL_ScaleEncounterRate(100), 100);
    EXPECT_EQ(AoL_NuzlockeActive(), FALSE);
    EXPECT_EQ(AoL_NuzlockeCanThrowBall(), TRUE);
    AoLRulesReset();
}

TEST("AoL rules: each rule keeps its own value")
{
    AoLRulesReset();
    AoL_SetRule(AOL_RULE_BAG_IN_BATTLE, 1);
    AoL_SetRule(AOL_RULE_LEVEL_CAPS, AOL_LEVEL_CAPS_OFF);
    AoL_SetRule(AOL_RULE_ENCOUNTERS, AOL_ENCOUNTERS_HIGH);
    AoL_SetRule(AOL_RULE_SHINY_ODDS, 1);
    EXPECT_EQ(AoL_GetRule(AOL_RULE_BAG_IN_BATTLE), 1);
    EXPECT_EQ(AoL_GetRule(AOL_RULE_LEVEL_CAPS), AOL_LEVEL_CAPS_OFF);
    EXPECT_EQ(AoL_GetRule(AOL_RULE_ENCOUNTERS), AOL_ENCOUNTERS_HIGH);
    EXPECT_EQ(AoL_GetRule(AOL_RULE_HARD_MODE), 0);
    EXPECT_EQ(AoL_PlayerCanUseBagInBattle(), TRUE);
    EXPECT_EQ(AoL_TrainersUseBagItems(), TRUE);
    EXPECT_EQ(AoL_LevelCapsHard(), FALSE);
    EXPECT_EQ(AoL_LevelCapWall(), MAX_LEVEL);
    EXPECT_EQ(AoL_ScaleEncounterRate(100), 200);
    EXPECT_EQ(AoL_ExtraShinyRolls(), 15);
    AoL_SetRule(AOL_RULE_ENCOUNTERS, AOL_ENCOUNTERS_LOW);
    EXPECT_EQ(AoL_ScaleEncounterRate(100), 50);
    AoLRulesReset();
}

TEST("AoL Nuzlocke: the first encounter in an area can be caught, the next can't")
{
    AoLRulesReset();
    AoL_SetRule(AOL_RULE_NUZLOCKE, AOL_NUZLOCKE_NORMAL);
    gMapHeader.regionMapSectionId = MAPSEC_ROUTE_201;
    AoLWild(SPECIES_BIDOOF, FALSE);
    EXPECT_EQ(AoL_NuzlockeCanThrowBall(), TRUE);
    AoLWild(SPECIES_STARLY, FALSE);
    EXPECT_EQ(AoL_NuzlockeCanThrowBall(), FALSE);
    gMapHeader.regionMapSectionId = MAPSEC_ROUTE_202;
    AoLWild(SPECIES_STARLY, FALSE);
    EXPECT_EQ(AoL_NuzlockeCanThrowBall(), TRUE);
    AoLRulesReset();
}

TEST("AoL Nuzlocke: a shiny can always be caught and doesn't use the area")
{
    AoLRulesReset();
    AoL_SetRule(AOL_RULE_NUZLOCKE, AOL_NUZLOCKE_NORMAL);
    gMapHeader.regionMapSectionId = MAPSEC_ROUTE_201;
    AoLWild(SPECIES_BIDOOF, TRUE);
    EXPECT_EQ(AoL_NuzlockeCanThrowBall(), TRUE);
    AoLWild(SPECIES_STARLY, FALSE);
    EXPECT_EQ(AoL_NuzlockeCanThrowBall(), TRUE);   // the area was still free
    AoLWild(SPECIES_SHINX, TRUE);
    EXPECT_EQ(AoL_NuzlockeCanThrowBall(), TRUE);   // used now, but shinies still count
    AoLRulesReset();
}

TEST("AoL Nuzlocke: the Lake of Rage gives one shiny Magikarp or Gyarados, not any number")
{
    AoLRulesReset();
    AoL_SetRule(AOL_RULE_NUZLOCKE, AOL_NUZLOCKE_NORMAL);
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_MAGIKARP), FLAG_SET_CAUGHT);
    gMapHeader.regionMapSectionId = MAPSEC_ROUTE_201;
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_LAKE_OF_RAGE);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_LAKE_OF_RAGE);
    AoLWild(SPECIES_MAGIKARP, FALSE);
    EXPECT_EQ(AoL_NuzlockeCanThrowBall(), FALSE);  // an ordinary one is a dupe
    AoLWild(SPECIES_GYARADOS, TRUE);
    EXPECT_EQ(AoL_NuzlockeCanThrowBall(), TRUE);   // the first shiny
    AoLWild(SPECIES_MAGIKARP, TRUE);
    EXPECT_EQ(AoL_NuzlockeCanThrowBall(), TRUE);   // it only counts once it's caught
    AoL_NuzlockeOnBallCatch(&gParties[B_TRAINER_OPPONENT_A][0]);
    AoLWild(SPECIES_GYARADOS, TRUE);
    EXPECT_EQ(AoL_NuzlockeCanThrowBall(), FALSE);
    AoLWild(SPECIES_MAGIKARP, TRUE);
    EXPECT_EQ(AoL_NuzlockeCanThrowBall(), FALSE);
    AoLWild(SPECIES_BIDOOF, TRUE);
    EXPECT_EQ(AoL_NuzlockeCanThrowBall(), TRUE);   // any other shiny there still counts
    gSaveBlock1Ptr->location.mapNum = 0;
    gSaveBlock1Ptr->location.mapGroup = 0;
    AoLWild(SPECIES_MAGIKARP, TRUE);
    EXPECT_EQ(AoL_NuzlockeCanThrowBall(), TRUE);   // and a shiny Magikarp anywhere else
    AoLRulesReset();
}

TEST("AoL Nuzlocke: dupes (any of a caught Pokemon's family) can't be caught and don't use the area")
{
    AoLRulesReset();
    AoL_SetRule(AOL_RULE_NUZLOCKE, AOL_NUZLOCKE_NORMAL);
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_STARLY), FLAG_SET_CAUGHT);
    gMapHeader.regionMapSectionId = MAPSEC_ROUTE_201;
    AoLWild(SPECIES_STARAVIA, FALSE);
    EXPECT_EQ(AoL_NuzlockeCanThrowBall(), FALSE);
    AoLWild(SPECIES_STARAPTOR, FALSE);
    EXPECT_EQ(AoL_NuzlockeCanThrowBall(), FALSE);
    AoLWild(SPECIES_BIDOOF, FALSE);
    EXPECT_EQ(AoL_NuzlockeCanThrowBall(), TRUE);   // the dupes didn't use the area
    AoLRulesReset();
}

TEST("AoL Nuzlocke: gifts use the area up too")
{
    AoLRulesReset();
    AoL_SetRule(AOL_RULE_NUZLOCKE, AOL_NUZLOCKE_NORMAL);
    gMapHeader.regionMapSectionId = MAPSEC_ROUTE_201;
    AoL_NuzlockeOnMonGiven();
    AoLWild(SPECIES_BIDOOF, FALSE);
    EXPECT_EQ(AoL_NuzlockeCanThrowBall(), FALSE);
    AoLRulesReset();
}

TEST("AoL Nuzlocke: trainer battles aren't touched")
{
    AoLRulesReset();
    AoL_SetRule(AOL_RULE_NUZLOCKE, AOL_NUZLOCKE_NORMAL);
    gMapHeader.regionMapSectionId = MAPSEC_ROUTE_201;
    AoLWild(SPECIES_BIDOOF, FALSE);
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    AoLWild(SPECIES_STARLY, FALSE);
    EXPECT_EQ(AoL_NuzlockeCanThrowBall(), TRUE);
    AoLRulesReset();
}

TEST("AoL Nuzlocke: the rules lift once you win the World Tournament")
{
    AoLRulesReset();
    AoL_SetRule(AOL_RULE_NUZLOCKE, AOL_NUZLOCKE_HARDCORE);
    EXPECT_EQ(AoL_NuzlockeActive(), TRUE);
    EXPECT_EQ(AoL_HardcoreActive(), TRUE);
    FlagSet(FLAG_AOL_WORLD_CHAMPION);
    EXPECT_EQ(AoL_NuzlockeActive(), FALSE);
    EXPECT_EQ(AoL_HardcoreActive(), FALSE);
    gMapHeader.regionMapSectionId = MAPSEC_ROUTE_201;
    AoLWild(SPECIES_BIDOOF, FALSE);
    AoLWild(SPECIES_STARLY, FALSE);
    EXPECT_EQ(AoL_NuzlockeCanThrowBall(), TRUE);
    AoLRulesReset();
}

TEST("AoL Hardcore Nuzlocke forces hard caps, no bag in battle and the Set style")
{
    AoLRulesReset();
    AoL_SetRule(AOL_RULE_BAG_IN_BATTLE, 1);
    AoL_SetRule(AOL_RULE_LEVEL_CAPS, AOL_LEVEL_CAPS_OFF);
    AoL_SetRule(AOL_RULE_NUZLOCKE, AOL_NUZLOCKE_HARDCORE);
    EXPECT_EQ(AoL_PlayerCanUseBagInBattle(), FALSE);
    EXPECT_EQ(AoL_TrainersUseBagItems(), TRUE);       // trainers keep theirs
    EXPECT_EQ(AoL_LevelCapsHard(), TRUE);
    EXPECT_EQ(AoL_ForceSetBattleStyle(), TRUE);
    AoL_SetRule(AOL_RULE_NUZLOCKE, AOL_NUZLOCKE_NORMAL);
    EXPECT_EQ(AoL_PlayerCanUseBagInBattle(), TRUE);
    EXPECT_EQ(AoL_LevelCapsHard(), FALSE);
    EXPECT_EQ(AoL_ForceSetBattleStyle(), FALSE);
    AoLRulesReset();
}

TEST("AoL Hardcore Nuzlocke: a whiteout gives the game-over script once; a light one doesn't")
{
    AoLRulesReset();
    AoL_SetRule(AOL_RULE_NUZLOCKE, AOL_NUZLOCKE_NORMAL);
    AoL_NuzlockeOnWhiteOut();
    EXPECT(AoL_HardcoreWhiteOutScript() == NULL);
    AoL_SetRule(AOL_RULE_NUZLOCKE, AOL_NUZLOCKE_HARDCORE);
    AoL_NuzlockeOnWhiteOut();
    EXPECT(AoL_HardcoreWhiteOutScript() != NULL);
    EXPECT(AoL_HardcoreWhiteOutScript() == NULL);
    AoLRulesReset();
}

static u32 CountShinies(u32 tries)
{
    u32 n = 0;
    for (u32 i = 0; i < tries; i++)
        n += ComputePlayerShinyOdds(Random32(), 0x12345678);
    return n;
}

TEST("AoL Shiny Charm: ten times the odds you chose, on Normal and on Boosted")
{
    u32 boosted, plain, charm;
    PARAMETRIZE { boosted = 0; }
    PARAMETRIZE { boosted = 1; }

    AoLRulesReset();
    AoL_SetRule(AOL_RULE_SHINY_ODDS, boosted);
    RemoveBagItem(ITEM_SHINY_CHARM, 1);
    plain = CountShinies(boosted ? 20480 : 40960);      // 1 in 512 -> about 40; 1 in 4096 -> about 10
    AddBagItem(ITEM_SHINY_CHARM, 1);
    charm = CountShinies(boosted ? 2048 : 8192);        // 1 in 51 -> about 40; 1 in 410 -> about 20
    DebugPrintf("shinies: plain %d, with the charm %d", plain, charm);
    EXPECT_GT(plain, boosted ? 20 : 1);
    EXPECT_LT(plain, boosted ? 64 : 24);
    EXPECT_GT(charm, boosted ? 20 : 6);
    EXPECT_LT(charm, boosted ? 64 : 38);
    RemoveBagItem(ITEM_SHINY_CHARM, 1);
    AoLRulesReset();
}

extern const u8 AoL_EventScript_NuzlockeFromPC[];
extern const u8 AoL_EventScript_NuzlockeRunOver[];

// Only a Pokemon at or under the level cap comes out of the PC when your team is gone.
TEST("AoL Nuzlocke: a team that's all gone only gets a PC Pokemon within the level cap, or the run is over")
{
    struct Pokemon mon;
    u32 cap, box, pos, lowInPc;

    PARAMETRIZE { lowInPc = FALSE; }
    PARAMETRIZE { lowInPc = TRUE; }

    AoLRulesReset();
    for (box = 0; box < 3; box++)
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
            ZeroBoxMonData(GetBoxedMonPtr(box, pos));
    ZeroPlayerPartyMons();
    AoL_SetRule(AOL_RULE_LEVEL_CAPS, 0); // hard, the default
    AoL_SetRule(AOL_RULE_NUZLOCKE, AOL_NUZLOCKE_NORMAL);
    cap = GetCurrentRegionLevelCap();
    EXPECT_LT(cap, 40);

    // PC: one far over the cap first, then (or not) one at the cap. Memorial box: an old one over the cap, then a low one.
    CreateMon(&mon, SPECIES_VENOMOTH, 44, 0, OTID_STRUCT_PLAYER_ID);
    *GetBoxedMonPtr(0, 0) = mon.box;
    if (lowInPc)
    {
        CreateMon(&mon, SPECIES_SENTRET, cap, 0, OTID_STRUCT_PLAYER_ID);
        *GetBoxedMonPtr(0, 1) = mon.box;
    }
    gPokemonStoragePtr->aolMemorialBoxes = 1 << 2;
    CreateMon(&mon, SPECIES_SNORLAX, 50, 0, OTID_STRUCT_PLAYER_ID);
    *GetBoxedMonPtr(2, 0) = mon.box;
    CreateMon(&mon, SPECIES_TOTODILE, 9, 0, OTID_STRUCT_PLAYER_ID);
    *GetBoxedMonPtr(2, 1) = mon.box;

    AoL_NuzlockeOnWhiteOut();
    if (lowInPc)
    {
        EXPECT(AoL_NuzlockeGetPendingScript() == AoL_EventScript_NuzlockeFromPC);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_SENTRET);
        EXPECT(AoL_NuzlockeActive());
    }
    else
    {
        EXPECT(AoL_NuzlockeGetPendingScript() == AoL_EventScript_NuzlockeRunOver);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_TOTODILE);
        EXPECT(!AoL_NuzlockeActive());
    }
    EXPECT_EQ(gPartiesCount[B_TRAINER_PLAYER], 1);
    EXPECT_EQ(GetBoxMonData(GetBoxedMonPtr(0, 0), MON_DATA_SPECIES), SPECIES_VENOMOTH); // still in the PC
    for (box = 0; box < 3; box++)
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
            ZeroBoxMonData(GetBoxedMonPtr(box, pos));
    AoLRulesReset();
}

// ---------------------------------------------------------------------------
// Test 227: the WINSTRATES were Lv24 with a cap of 21
static void AoLPutPlayerOn(u32 map, enum Region region, u32 badges)
{
    u32 i;
    gSaveBlock1Ptr->location.mapGroup = map >> 8;
    gSaveBlock1Ptr->location.mapNum = map & 0xFF;
    gMapHeader.region = region;
    for (i = 0; i < 8; i++)
    {
        if (i < badges)
            FlagSet(GetRegionBadgeFlag(region, i));
        else
            FlagClear(GetRegionBadgeFlag(region, i));
    }
}

// The test ROM has no real Trainers, so the party is made by hand: "ordinary" goes on the curve, "story" doesn't.
#define AOL_TEST_ORDINARY 15  // a BLACK BELT
#define AOL_TEST_STORY    TRAINER_JOHTO_AOL_ASH_OLIVINE
static u32 AoLTopLevelOf(u32 trainer, enum Species species, u32 written)
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    ZeroEnemyPartyMons();
    CreateMon(mon, species, written, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    FourRegions_ApplyLevelCurveToTrainerParty(gParties[B_TRAINER_OPPONENT_A], trainer);
    FourRegions_MakeTrainerPartyLegal(gParties[B_TRAINER_OPPONENT_A], trainer);
    EXPECT_GE(GetMonData(mon, MON_DATA_LEVEL), FourRegions_MinNaturalLevel(GetMonData(mon, MON_DATA_SPECIES)));
    return GetMonData(mon, MON_DATA_LEVEL);
}

TEST("AoL level curve: Trainers and wild Pokemon never go over the cap your badges give you")
{
    static const struct WildPokemon sTable[NUM_LAND_MONS_ENCOUNTER_SLOTS] = {[0 ... NUM_LAND_MONS_ENCOUNTER_SLOTS - 1] = {20, 22, SPECIES_TRAPINCH}};

    AoLRulesReset();
    // ROUTE 111 in order (two badges and three): the curve's own levels
    AoLPutPlayerOn(MAP_ROUTE111, REGION_HOENN, 3);
    EXPECT_EQ(GetCurrentRegionLevelCap(), 35);
    EXPECT_EQ(AoLTopLevelOf(AOL_TEST_ORDINARY, SPECIES_ZIGZAGOON, 16), 24);
    EXPECT_EQ(FourRegions_CurveWildLevel(sTable, WILD_AREA_LAND, 22), 22);
    AoLPutPlayerOn(MAP_ROUTE111, REGION_HOENN, 2);
    EXPECT_EQ(AoLTopLevelOf(AOL_TEST_ORDINARY, SPECIES_ZIGZAGOON, 16), 24);
    // past BRAWLY with one badge
    AoLPutPlayerOn(MAP_ROUTE111, REGION_HOENN, 1);
    EXPECT_EQ(GetCurrentRegionLevelCap(), 21);
    EXPECT_EQ(AoLTopLevelOf(AOL_TEST_ORDINARY, SPECIES_ZIGZAGOON, 16), 19);
    EXPECT_EQ(FourRegions_CurveWildLevel(sTable, WILD_AREA_LAND, 22), 17);
    // leaders, rivals and bosses stop at the cap, and keep their own levels under it; the Lv100 teams are left alone
    AoLPutPlayerOn(MAP_MAUVILLE_CITY_GYM, REGION_HOENN, 1);
    EXPECT_EQ(AoLTopLevelOf(AOL_TEST_STORY, SPECIES_MANECTRIC, 26), 21);
    AoLPutPlayerOn(MAP_MAUVILLE_CITY_GYM, REGION_HOENN, 2);
    EXPECT_EQ(AoLTopLevelOf(AOL_TEST_STORY, SPECIES_MANECTRIC, 26), 26);
    EXPECT_EQ(AoLTopLevelOf(AOL_TEST_STORY, SPECIES_MANECTRIC, 100), 100);
    AoLPutPlayerOn(MAP_ROUTE111, REGION_HOENN, 0);
    gMapHeader.region = 0;
    AoLRulesReset();
}

TEST("AoL level curve: wild Pokemon held down to your cap aren't evolved past their level")
{
    AoLRulesReset();
    AoLPutPlayerOn(MAP_ROUTE27, REGION_JOHTO, 0);
    FlagSet(FLAG_JOHTO_STARTER_RECEIVED);
    EXPECT_EQ(FourRegions_WildSpeciesForLevel(SPECIES_DODRIO, 11), SPECIES_DODUO);
    AoLPutPlayerOn(MAP_ROUTE27, REGION_JOHTO, 8);
    EXPECT_EQ(FourRegions_WildSpeciesForLevel(SPECIES_DODRIO, 48), SPECIES_DODRIO);
    AoLPutPlayerOn(MAP_ROUTE27, REGION_JOHTO, 0);
    FlagClear(FLAG_JOHTO_STARTER_RECEIVED);
    gMapHeader.region = 0;
    AoLRulesReset();
}

TEST("AoL trainers: a Trainer's Pokemon has full friendship, or none if it knows Frustration")
{
    // the test ROM's trainer 15 has a WYNAUT with no friendship written
    AoL_CreateTrainerParty(gParties[B_TRAINER_OPPONENT_A], 15);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_FRIENDSHIP), MAX_FRIENDSHIP);
}

TEST("AoL roamers: a roaming legendary has its strong moves but never a held item")
{
    CreateMon(&gParties[B_TRAINER_OPPONENT_A][0], SPECIES_LATIAS, 43, 0, OTID_STRUCT_PLAYER_ID);
    FourRegions_GiveAoLRoamerMoves(&gParties[B_TRAINER_OPPONENT_A][0]);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_MOVE1), MOVE_CALM_MIND);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_HELD_ITEM), ITEM_NONE);
}
