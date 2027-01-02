#ifndef GUARD_AOL_DEOXYS_H
#define GUARD_AOL_DEOXYS_H

// Age of Legends test 171: DEOXYS's forme shift with the METEORITE (src/aol_deoxys.c)
#define AOL_DEOXYS_NORMAL  0
#define AOL_DEOXYS_ATTACK  1
#define AOL_DEOXYS_DEFENSE 2
#define AOL_DEOXYS_SPEED   3
#define AOL_DEOXYS_FORMES  4

s32 AoL_DeoxysFormeIndex(u16 species);
u16 AoL_DeoxysFormeSpecies(u32 index);
const u8 *AoL_DeoxysFormeName(u32 index);
bool32 AoL_IsMeteoriteDeoxys(enum BattlerId battler);
bool32 AoL_PlayerPicksDeoxysForme(enum BattlerId battler);
u32 AoL_DeoxysMenuStartIndex(enum BattlerId battler);
u32 AoL_DeoxysChooseForme(enum BattlerId battler);
bool32 AoL_TryDeoxysShift(enum BattlerId battler);

#endif // GUARD_AOL_DEOXYS_H
