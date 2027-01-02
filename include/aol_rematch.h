#ifndef GUARD_AOL_REMATCH_H
#define GUARD_AOL_REMATCH_H

// Age of Legends test 152: rematches with every Gym Leader, Elite Four and Champion,
// stepped up as you clear each League, and level 100 for everyone after the war.

enum AoLRematchTier
{
    AOL_RM_KANTO,   // Blue beaten as Kanto's Champion
    AOL_RM_JOHTO,   // Lance beaten
    AOL_RM_HOENN,   // Wallace beaten
    AOL_RM_SINNOH,  // Cynthia beaten
    AOL_RM_WAR,     // the final war is over
    AOL_RM_WT,      // the World Tournament is won
};

bool32 AoL_RematchTierReached(enum AoLRematchTier tier);
u32 AoL_RematchLevel(void);
bool32 AoL_RaidsOn(void);
u16 AoL_RaidMusic(u8 mapGroup, u8 mapNum);
bool32 AoL_IsRematchTrainer(u32 trainerId);
void AoL_ScaleRematchParty(struct Pokemon *party, u32 trainerId);
void AoL_UpdateRematchObjects(void);
u16 AoL_RematchUnlocked(void);
const u8 *AoL_DoorInterceptScript(s16 x, s16 y);

#endif // GUARD_AOL_REMATCH_H
