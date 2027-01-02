#include "global.h"
#include "badge_box.h"
#include "four_regions.h"
#include "main.h"
#include "credits.h"
#include "event_data.h"
#include "hall_of_fame.h"
#include "hall_of_fame_frlg.h"
#include "load_save.h"
#include "overworld.h"
#include "script_pokemon_util.h"
#include "tv.h"
#include "constants/heal_locations.h"

// Age of Legends: TRUE when the Hall of Fame just shown should roll the credits (the World Tournament).
EWRAM_DATA bool8 gAoLHofRollsCredits = FALSE;

static void SetContinueWarpToMap(s8 mapGroup, s8 mapNum, s8 x, s8 y)
{
    gSaveBlock1Ptr->continueGameWarp.mapGroup = mapGroup;
    gSaveBlock1Ptr->continueGameWarp.mapNum = mapNum;
    gSaveBlock1Ptr->continueGameWarp.warpId = WARP_ID_NONE;
    gSaveBlock1Ptr->continueGameWarp.x = x;
    gSaveBlock1Ptr->continueGameWarp.y = y;
}

// Age of Legends: each region's first League win keeps its own time. A win from before this was recorded stays without one (a rematch's
// time would be wrong), so this looks at the region's game-clear flag before it is set.
static void AoL_RecordLeagueTime(u32 stat, u32 clearFlag)
{
    if (!FlagGet(clearFlag) && GetGameStat(stat) == 0)
    {
        SetGameStat(stat, (gSaveBlock2Ptr->playTimeHours << 16) | (gSaveBlock2Ptr->playTimeMinutes << 8) | gSaveBlock2Ptr->playTimeSeconds);
        AoL_SaveTeamPhoto(TEAM_PHOTO_KANTO + stat - GAME_STAT_AOL_HOF_TIME_KANTO);   // and the team, for the Badge Box
    }
}

int GameClear(void)
{
    int i;
    bool32 ribbonGet;
    enum Region region;
    struct RibbonCounter {
        u8 partyIndex;
        u8 count;
    } ribbonCounts[6];

    HealPlayerParty();

    if (FlagGet(FLAG_SYS_GAME_CLEAR) == TRUE)
    {
        gHasHallOfFameRecords = TRUE;
    }
    else
    {
        gHasHallOfFameRecords = FALSE;
        FlagSet(FLAG_SYS_GAME_CLEAR);
    }
    // Age of Legends: read the region once. The shared League flips from Kanto to Johto when Kanto is cleared.
    region = GetCurrentRegion();
    // Four Regions: each region's post-game follows its own League.
    switch (region)
    {
    case REGION_KANTO:
        AoL_RecordLeagueTime(GAME_STAT_AOL_HOF_TIME_KANTO, FLAG_KANTO_GAME_CLEAR);
        FlagSet(FLAG_KANTO_GAME_CLEAR);
        break;
    case REGION_JOHTO:
        AoL_RecordLeagueTime(GAME_STAT_AOL_HOF_TIME_JOHTO, FLAG_JOHTO_CHAMPION_DEFEATED);
        FlagSet(FLAG_JOHTO_CHAMPION_DEFEATED);
        break;
    case REGION_HOENN:
        AoL_RecordLeagueTime(GAME_STAT_AOL_HOF_TIME_HOENN, FLAG_HOENN_GAME_CLEAR);
        FlagSet(FLAG_HOENN_GAME_CLEAR);
        break;
    default:
        AoL_RecordLeagueTime(GAME_STAT_AOL_HOF_TIME_SINNOH, FLAG_SN_GAME_CLEAR);
        FlagSet(FLAG_SN_GAME_CLEAR);
        break;
    }

    if (GetGameStat(GAME_STAT_FIRST_HOF_PLAY_TIME) == 0)
        SetGameStat(GAME_STAT_FIRST_HOF_PLAY_TIME, (gSaveBlock2Ptr->playTimeHours << 16) | (gSaveBlock2Ptr->playTimeMinutes << 8) | gSaveBlock2Ptr->playTimeSeconds);

    SetContinueGameWarpStatus();

    // Age of Legends: the World Tournament ending (the only one with credits now). Wake up in your own
    // bedroom in Pallet Town.
    gAoLHofRollsCredits = (VarGet(VAR_AOL_WT_ROOM) == 3);
    if (VarGet(VAR_AOL_WT_ROOM) == 3)
    {
        if (GetGameStat(GAME_STAT_AOL_HOF_TIME_WORLD) == 0)
            SetGameStat(GAME_STAT_AOL_HOF_TIME_WORLD, (gSaveBlock2Ptr->playTimeHours << 16) | (gSaveBlock2Ptr->playTimeMinutes << 8) | gSaveBlock2Ptr->playTimeSeconds);
        if (!AoL_HasTeamPhoto(TEAM_PHOTO_DOME))     // (each stage's is taken on the way in)
            AoL_SaveTeamPhoto(TEAM_PHOTO_DOME);
        VarSet(VAR_AOL_WT_ROOM, 0);
        gSaveBlock1Ptr->continueGameWarp.mapGroup = MAP_GROUP(MAP_PALLET_TOWN_PLAYERS_HOUSE_2F);
        gSaveBlock1Ptr->continueGameWarp.mapNum = MAP_NUM(MAP_PALLET_TOWN_PLAYERS_HOUSE_2F);
        gSaveBlock1Ptr->continueGameWarp.warpId = WARP_ID_NONE;
        gSaveBlock1Ptr->continueGameWarp.x = 3;     // test 214: beside your bed (was the middle of the room)
        gSaveBlock1Ptr->continueGameWarp.y = 6;
    }
    else

    // Four Regions: Sinnoh's Hall of Fame uses this too.
    // Age of Legends: no credits after a regional League. The Hall of Fame takes you
    // straight to where the story picks up (FourRegions_WarpAfterLeague): Hoenn to PROF. BIRCH's lab and
    // Sinnoh to PROF. ROWAN's lab, where they congratulate you and OAK and MOM phone. The same spot is the
    // continue point, so turning off after the Hall of Fame save still lands you there.
    if (region == REGION_HOENN)
    {
        SetContinueWarpToMap(MAP_GROUP(MAP_LITTLEROOT_TOWN_BIRCHS_LAB), MAP_NUM(MAP_LITTLEROOT_TOWN_BIRCHS_LAB), 6, 11);
        if (!FlagGet(FLAG_AOL_BIRCH_LEAGUE_DONE))
            VarSet(VAR_AOL_POST_LEAGUE, 1);
    }
    else if (region == REGION_KANTO || region == REGION_JOHTO)
    {
        SetContinueGameWarpToHealLocation(HEAL_LOCATION_PALLET_TOWN);
    }
    else
    {
        // test 186: Rowan's lab again, where the war starts (AoL_EventScript_RowanLabLeague).
        // (9 Dec to 17 Dec this was your own front door in Pallet Town.)
        SetContinueWarpToMap(MAP_GROUP(MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB), MAP_NUM(MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB), 6, 11);
        if (!FlagGet(FLAG_AOL_ROWAN_LEAGUE_DONE))
            VarSet(VAR_AOL_POST_LEAGUE, 2);
    }

    ribbonGet = FALSE;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        ribbonCounts[i].partyIndex = i;
        ribbonCounts[i].count = 0;

        if (GetMonData(mon, MON_DATA_SANITY_HAS_SPECIES)
         && !GetMonData(mon, MON_DATA_SANITY_IS_EGG)
         && !GetMonData(mon, MON_DATA_CHAMPION_RIBBON))
        {
            u8 val[1] = {TRUE};
            SetMonData(mon, MON_DATA_CHAMPION_RIBBON, val);
            ribbonCounts[i].count = GetRibbonCount(mon);
            ribbonGet = TRUE;
        }
    }

    if (ribbonGet == TRUE)
    {
        IncrementGameStat(GAME_STAT_RECEIVED_RIBBONS);
        FlagSet(FLAG_SYS_RIBBON_GET);

        for (i = 1; i < 6; i++)
        {
            if (ribbonCounts[i].count > ribbonCounts[0].count)
            {
                struct RibbonCounter prevBest = ribbonCounts[0];
                ribbonCounts[0] = ribbonCounts[i];
                ribbonCounts[i] = prevBest;
            }
        }

        if (ribbonCounts[0].count > NUM_CUTIES_RIBBONS)
        {
            TryPutSpotTheCutiesOnAir(&gParties[B_TRAINER_PLAYER][ribbonCounts[0].partyIndex], MON_DATA_CHAMPION_RIBBON);
        }
    }

    SetMainCallback2(CB2_DoHallOfFameScreen);
    return 0;
}

bool8 SetCB2WhiteOut(void)
{
    SetMainCallback2(CB2_WhiteOut);
    return FALSE;
}

bool8 EnterHallOfFame(void)
{
    bool8 ribbonState;
    bool8 *r7;
    int i;
    bool8 gaveAtLeastOneRibbon;
    bool32 johtoRun;
    HealPlayerParty();
    if (FlagGet(FLAG_SYS_GAME_CLEAR) == TRUE)
    {
        gHasHallOfFameRecords = TRUE;
    }
    else
    {
        gHasHallOfFameRecords = FALSE;
        FlagSet(FLAG_SYS_GAME_CLEAR);
    }
    // Age of Legends: one League for Kanto and Johto. The first time through this Hall of Fame is
    // Kanto's; once Kanto is cleared it is Johto's (HeartGold set). Either way it takes you home to
    // Pallet Town.
    johtoRun = FlagGet(FLAG_KANTO_GAME_CLEAR);
    if (johtoRun)
    {
        AoL_RecordLeagueTime(GAME_STAT_AOL_HOF_TIME_JOHTO, FLAG_JOHTO_CHAMPION_DEFEATED);
        FlagSet(FLAG_JOHTO_CHAMPION_DEFEATED);
    }
    AoL_RecordLeagueTime(GAME_STAT_AOL_HOF_TIME_KANTO, FLAG_KANTO_GAME_CLEAR);
    FlagSet(FLAG_KANTO_GAME_CLEAR); // Four Regions: FireRed's Hall of Fame is Kanto's
    if (GetGameStat(GAME_STAT_FIRST_HOF_PLAY_TIME) == 0)
    {
        SetGameStat(GAME_STAT_FIRST_HOF_PLAY_TIME, (gSaveBlock2Ptr->playTimeHours << 16) | (gSaveBlock2Ptr->playTimeMinutes << 8) | gSaveBlock2Ptr->playTimeSeconds);
    }
    SetContinueGameWarpStatus();
    // Test 121: after the Kanto League you wake up in your own bedroom; MOM
    // congratulates you downstairs and OAK phones you to his lab. After Johto's it's Pallet Town as before.
    if (!johtoRun)
        SetContinueWarpToMap(MAP_GROUP(MAP_PALLET_TOWN_PLAYERS_HOUSE_2F), MAP_NUM(MAP_PALLET_TOWN_PLAYERS_HOUSE_2F), 6, 6);
    else
        SetContinueGameWarpToHealLocation(HEAL_LOCATION_PALLET_TOWN);
    gaveAtLeastOneRibbon = FALSE;
    for (i = 0, r7 = &ribbonState; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SANITY_HAS_SPECIES) && !GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SANITY_IS_EGG))
        {
            if (!GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_CHAMPION_RIBBON))
            {
                *r7 = TRUE;
                SetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_CHAMPION_RIBBON, &ribbonState);
                gaveAtLeastOneRibbon = TRUE;
            }
        }
    }
    if (gaveAtLeastOneRibbon == TRUE)
    {
        IncrementGameStat(GAME_STAT_RECEIVED_RIBBONS);
        FlagSet(FLAG_SYS_RIBBON_GET);
    }
    SetMainCallback2(CB2_DoHallOfFameScreenFrlg);
    return FALSE;
}
