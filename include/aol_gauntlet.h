#ifndef GUARD_AOL_GAUNTLET_H
#define GUARD_AOL_GAUNTLET_H

// Age of Legends test 101: the war's tag-team gauntlet (src/aol_gauntlet.c)
void AoL_GauntletStart(void);
void AoL_GauntletEnd(void);
void AoL_GauntletRefill(void);
void AoL_GauntletSecondSlide(void);
bool32 AoL_GauntletTagIn(enum BattlerId battler);

#endif // GUARD_AOL_GAUNTLET_H
