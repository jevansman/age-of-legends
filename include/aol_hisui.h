#ifndef GUARD_AOL_HISUI_H
#define GUARD_AOL_HISUI_H

// Age of Legends: "Sinnoh Pokemon caught in Sinnoh will evolve into Sinnoh forms wherever
// they are and ones caught outside of Sinnoh will evolve into non-Sinnoh forms ... in their summary ... it says that
// they are Hisuian ... This might also help with the dupe clause paradox on Nuzlocke mode."
bool32 AoL_IsMonHisuian(struct Pokemon *mon);
bool32 AoL_IsWildMonHisuian(struct Pokemon *mon);
bool32 AoL_HisuiEvoAllowed(struct Pokemon *mon, enum Species target);
void AoL_HisuiNoteCaught(struct Pokemon *mon, bool32 wild);
s32 AoL_HisuiFamilyCaught(enum Species species, bool32 hisuian); // -1: not a Hisuian line, else TRUE/FALSE

#endif // GUARD_AOL_HISUI_H
