#ifndef GUARD_FOUR_REGIONS_H
#define GUARD_FOUR_REGIONS_H

#include "constants/regions.h"
#include "constants/field_move.h"
#include "constants/moves.h"

// Four Regions: Kanto, Johto, Hoenn and Sinnoh in one game, each with its
// own 8 badges and a PokeMMO-style level cap.

enum Region GetCurrentRegion(void);
u16 FourRegions_GetCurrentRegion(void);
const u8 *FourRegions_GetPCCreatorName(void);
void FourRegions_BufferPCCreatorName(void);
bool32 FourRegions_DoubleTrainerMoney(u16 trainerId);
bool32 FourRegions_SeaTooRough(void);
const u8 *FourRegions_SeaTooRoughScript(void);
enum { SEA_CALM, SEA_ROUGH_KANTO, SEA_ROUGH_JOHTO, SEA_ROUGH_HOENN, SEA_ROUGH_SINNOH };
u32 FourRegions_SeaRoughKind(void);
bool32 FourRegions_IsGraveyardMap(void);
u16 FourRegions_CanDepositWholeParty(void);
void FourRegions_DepositWholeParty(void);
void AoL_SplitSharedSinnohFlags(void);
void AoL_DexNavIsOaksGift(void);
void AoL_RemoveOldCase(void);
void AoL_GiveBackLostKeyItems(void);
u16 GetRegionBadgeFlag(enum Region region, u32 badgeIndex);
u32 GetRegionBadgeCount(enum Region region);
u32 GetCurrentRegionBadgeCount(void);
bool32 IsRegionChampionDefeated(enum Region region);
u32 GetRegionLevelCap(enum Region region);
u32 GetRegionFinalLevelCap(enum Region region);
u32 GetCurrentRegionLevelCap(void);
u32 FourRegions_RoamerLevel(u32 region);
bool32 IsMonOverRegionLevelCap(struct Pokemon *mon, enum Region region);
bool32 FourRegions_IsSacredSpecies(u16 species);
void FourRegions_DexCaughtChanged(void);
void FourRegions_StashDefeatedLegend(void);
bool32 IsBoxMonOverCurrentLevelCap(struct BoxPokemon *boxMon);

// Met Locations are 8-bit, but map sections are 16-bit since Johto came in.
// Sections past 252 record the region's name instead.
u8 MapSecToMetLocation(u32 mapsec);

// Runs every time a map loads (overworld.c LoadCurrentMapData).
void FourRegions_OnMapLoad(void);
void FourRegions_AdjustMapHeader(void);
bool32 FourRegions_IsShamoutiStoryOnIsland(void);

// Specials for the regional ferry (see data/scripts/four_regions_ferry.inc).
void FourRegions_CheckFerryParty(void);
void FourRegions_DepositOverCapMons(void);
void FourRegions_BufferRegionCap(void);
u16 FourRegions_GetRegionBadgeCount(void);
u16 FourRegions_GetLeadMonSlot(void);
u16 FourRegions_TopUpRareCandies(void);
u16 FourRegions_GetKantoStarterSpecies(void);
void FourRegions_KurtOpenBallBag(void);
u16 FourRegions_KurtCheckBall(void);
void FourRegions_KurtSwapBall(void);
bool16 FourRegions_IsFerryRegionOpen(void);
bool16 FourRegions_IsFerryPortOpen(void);
bool16 FourRegions_AnyFerryDestinationOpen(void);
bool16 FourRegions_IsKantoChampionDefeated(void);
bool16 FourRegions_JohtoWaitsAtGate(void);
void FourRegions_ScaleRematchParty(struct Pokemon *party, u32 trainerId);
struct WildPokemon;
u32 FourRegions_CurveWildLevel(const struct WildPokemon *wildPokemon, u32 area, u32 level);
void FourRegions_ApplyLevelCurveToTrainerParty(struct Pokemon *party, u32 trainerId);
void FourRegions_MakeTrainerPartyLegal(struct Pokemon *party, u32 trainerId);
u32 FourRegions_MinNaturalLevel(u32 species);
u32 FourRegions_WildSpeciesForLevel(u32 species, u32 level);
u32 FourRegions_OutbreakLevel(u32 level);
void FourRegions_MoveAoLRoamers(void);
u16 FourRegions_TryAoLRoamerEncounter(bool32 water, u8 *level);
void FourRegions_EnsureAttackingMove(struct Pokemon *mon);
void FourRegions_GiveAoLRoamerMoves(struct Pokemon *mon);
void FourRegions_AoLRoamerBattleEnded(u32 outcome);
u32 FourRegions_AoLRoamerCatchPercent(u32 hp, u32 maxHP, u32 status1, u16 ball);
bool32 AoL_TryStartRoamerScene(bool32 vanilla);
void AoL_RoamerSceneBattleEnded(void);
u16 FourRegions_GetAoLRoamerMap(u16 species, u32 index);
const u8 *FourRegions_GetPendingStoryScript(void);
// Age of Legends test 108: the Hall of Fame's exit when there are no credits (every League but the
// World Tournament). Warps to the continue point GameClear/EnterHallOfFame set.
void FourRegions_WarpAfterLeague(void);
extern bool8 gAoLHofRollsCredits;
const u8 *FourRegions_GetRegionName(enum Region region);

// Battle music for the region you're in.
u16 FourRegions_GetWildBattleMusic(void);
u16 FourRegions_GetTrainerBattleMusic(u32 trainerClass);
u16 FourRegions_GetVictoryMusic(bool32 trainer, u32 trainerClass);
u16 FourRegions_GetGiovanniMusic(u16 trainerId, bool32 victory);
u16 FourRegions_GetEncounterMusic(u32 musicId, u32 trainerClass);
u16 FourRegions_GetSurfMusic(void);
u16 FourRegions_GetCyclingMusic(void);
bool8 FourRegions_TrySwitchBikeMode(void);

// HMs from the bag.
bool32 FourRegions_HasFieldMoveItem(enum Move move);
s32 FourRegions_GetBagFieldMoveUser(enum Move move);
bool32 FourRegions_CanUseFieldMove(enum Species species, enum Move move);
bool32 FourRegions_IsMenuOnlyFieldMove(enum FieldMove fieldMove);

#endif // GUARD_FOUR_REGIONS_H
