// Age of Legends test 152: "after beating blue the champion, i want all gym leaders to be
// rematchable with the same level cap as the one used for blue ... after the war i want all the level caps to be
// brought up to 100". Each rematch trainer is a pool of everything that character owns (src/data/trainers_johto.party,
// TRAINER_JOHTO_AOL_RM_*); six are drawn each battle and set to the current rematch level here.
#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "four_regions.h"
#include "aol_rematch.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/opponents.h"
#include "constants/vars.h"
#include "constants/songs.h"

#include "data/aol_raid_doors.h"

bool32 AoL_RematchTierReached(enum AoLRematchTier tier)
{
    switch (tier)
    {
    case AOL_RM_KANTO:  return IsRegionChampionDefeated(REGION_KANTO);
    case AOL_RM_JOHTO:  return IsRegionChampionDefeated(REGION_JOHTO);
    case AOL_RM_HOENN:  return IsRegionChampionDefeated(REGION_HOENN);
    case AOL_RM_SINNOH: return IsRegionChampionDefeated(REGION_SINNOH);
    case AOL_RM_WAR:    return FlagGet(FLAG_AOL_WAR_OVER);
    case AOL_RM_WT:     return FlagGet(FLAG_AOL_WORLD_CHAMPION);
    }
    return FALSE;
}

// The level cap of the last League you cleared (each region's Champion level), then 100 once the war is over.
u32 AoL_RematchLevel(void)
{
    if (AoL_RematchTierReached(AOL_RM_WAR) || AoL_RematchTierReached(AOL_RM_WT))
        return MAX_LEVEL;
    if (AoL_RematchTierReached(AOL_RM_SINNOH))
        return GetRegionFinalLevelCap(REGION_SINNOH);
    if (AoL_RematchTierReached(AOL_RM_HOENN))
        return GetRegionFinalLevelCap(REGION_HOENN);
    if (AoL_RematchTierReached(AOL_RM_JOHTO))
        return GetRegionFinalLevelCap(REGION_JOHTO);
    return GetRegionFinalLevelCap(REGION_KANTO);
}

bool32 AoL_IsRematchTrainer(u32 trainerId)
{
    return (trainerId >= TRAINER_JOHTO_AOL_RM_FIRST && trainerId <= TRAINER_JOHTO_AOL_RM_LAST)
        || trainerId == TRAINER_JOHTO_AOL_H_MAY_REMATCH;
}

void AoL_ScaleRematchParty(struct Pokemon *party, u32 trainerId)
{
    u32 i, level, value;

    if (!AoL_IsRematchTrainer(trainerId))
        return;
    level = AoL_RematchLevel();
    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 species = GetMonData(&party[i], MON_DATA_SPECIES);
        if (species == SPECIES_NONE)
            continue;
        value = gExperienceTables[gSpeciesInfo[species].growthRate][level];
        SetMonData(&party[i], MON_DATA_EXP, &value);
        SetMonData(&party[i], MON_DATA_LEVEL, &level);
        CalculateMonStats(&party[i]);
        value = GetMonData(&party[i], MON_DATA_MAX_HP);
        SetMonData(&party[i], MON_DATA_HP, &value);
    }
}

// Age of Legends test 188: "Make them look under raid ... Put gym leaders battling in every city against
// grunts enemy teams." On from the moment Rowan sends you up Mt. Coronet until the war is over; not during the
// war-start cutaways (Red's is on Cinnabar, a gym city).
bool32 AoL_RaidsOn(void)
{
    u16 war = VarGet(VAR_AOL_WAR);
    return war >= 1 && war <= 6 && !FlagGet(FLAG_AOL_WAR_OVER) && VarGet(VAR_AOL_CUTAWAY) == 0;
}

static void ShowIf(u32 hideFlag, bool32 show)
{
    if (show)
        FlagClear(hideFlag);
    else
        FlagSet(hideFlag);
}

// Called on every map load. Pewter: Brock's father Flint from Kanto's Hall of Fame until the war is over.
// Cerulean: Misty's sister Daisy until Lance is beaten. Then the new rematch spots.
void AoL_UpdateRematchObjects(void)
{
    bool32 kanto = AoL_RematchTierReached(AOL_RM_KANTO);
    bool32 johto = AoL_RematchTierReached(AOL_RM_JOHTO);
    bool32 war = AoL_RematchTierReached(AOL_RM_WAR);
    bool32 wt = AoL_RematchTierReached(AOL_RM_WT);

    ShowIf(FLAG_AOL_HIDE_RAIDS, AoL_RaidsOn()); // test 188
    ShowIf(FLAG_AOL_RAID_HIDES_POKEMON, !AoL_RaidsOn()); // test 215
    ShowIf(FLAG_AOL_HIDE_RM_PEWTER_BROCK, !kanto || war);
    ShowIf(FLAG_AOL_HIDE_RM_PEWTER_FLINT, kanto && !war);
    ShowIf(FLAG_AOL_HIDE_RM_CERULEAN_MISTY, !kanto || johto);
    ShowIf(FLAG_AOL_HIDE_RM_CERULEAN_DAISY, kanto && !johto);
    FlagSet(FLAG_AOL_HIDE_RM_MAY_DOOR); // test 153: May only shows while she steps out of the Contest Hall
    ShowIf(FLAG_AOL_HIDE_RM_ASH, wt);
    ShowIf(FLAG_AOL_HIDE_RM_GOLD, wt);
    ShowIf(FLAG_AOL_HIDE_RM_LUCAS, wt);
    ShowIf(FLAG_AOL_HIDE_RM_BRENDAN, wt);
    if (wt)
    {
        FlagSet(FLAG_AOL_HIDE_LAKE_GOLD); // the Johto story's Gold stood on the same shore tile
        FlagSet(FLAG_AOL_HIDE_ASH_K8);    // and Kanto's Ash outside his house
    }
}

// test 188: a raided city plays its invaders' music instead of its own (overworld.c, GetLocationMusic)
u16 AoL_RaidMusic(u8 mapGroup, u8 mapNum)
{
    static const u16 sMusic[] = {
        [RAID_ROCKET] = MUS_HG_ROCKET_TAKEOVER,
        [RAID_HOENN] = MUS_AQUA_MAGMA_HIDEOUT,
        [RAID_GALACTIC] = MUS_DPP_GALACTIC_BUILDING,
    };
    u32 i;
    u16 map = (mapGroup << 8) | mapNum;

    if (!AoL_RaidsOn())
        return MUS_NONE;
    for (i = 0; i < ARRAY_COUNT(sRaidCities); i++)
    {
        if (sRaidCities[i].map == map)
            return sMusic[sRaidCities[i].team];
    }
    return MUS_NONE;
}

// specialvar: VAR_0x8004 = enum AoLRematchTier; returns TRUE once that rematch is open
u16 AoL_RematchUnlocked(void)
{
    return AoL_RematchTierReached(gSpecialVar_0x8004);
}

// Age of Legends test 153: Dawn's and May's rematches are at the Contest Halls. Trying to go in
// (holding Up into the door) has them come out and push you back. Hearthome's hall is always shut (its door has no
// warp; before the war you get the notice). Lilycove's lobby opens as normal until Wallace is beaten.
extern const u8 AoL_EventScript_HallDoorSign[];
extern const u8 AoL_EventScript_MayDoor[];
extern const u8 AoL_EventScript_RaidGymDoor[];
const u8 *AoL_DoorInterceptScript(s16 x, s16 y)
{
    u8 group = gSaveBlock1Ptr->location.mapGroup, num = gSaveBlock1Ptr->location.mapNum;
    // test 188: a raided city's Gym is locked while its Leader is outside fighting
    if (AoL_RaidsOn())
    {
        u32 i;
        u16 map = (group << 8) | num;
        for (i = 0; i < ARRAY_COUNT(sRaidCities); i++)
        {
            if (sRaidCities[i].map == map && sRaidCities[i].x == x && sRaidCities[i].y == y)
                return AoL_EventScript_RaidGymDoor;
        }
    }
    if (group == MAP_GROUP(MAP_HEARTHOME_CITY) && num == MAP_NUM(MAP_HEARTHOME_CITY) && x == 29 && y == 12)
        return AoL_EventScript_HallDoorSign;
    if (group == MAP_GROUP(MAP_LILYCOVE_CITY) && num == MAP_NUM(MAP_LILYCOVE_CITY) && x == 23 && y == 33
     && AoL_RematchTierReached(AOL_RM_HOENN))
        return AoL_EventScript_MayDoor;
    return NULL;
}
