#ifndef GUARD_AOL_ARCEUS_H
#define GUARD_AOL_ARCEUS_H

// Age of Legends test 123: ARCEUS's phase 2 "Absolute Multitype" and the AZURE FLUTE (src/aol_arceus.c)
bool32 AoL_IsAbsoluteMultitype(enum BattlerId battler);
bool32 AoL_TryAbsoluteMultitype(enum BattlerId battler, enum Move move);
enum Type AoL_AbsoluteMultitypeMoveType(enum BattlerId battler, enum Move move);
const u16 *AoL_MultitypeBattlePalette(enum BattlerId battler, bool32 isShiny, u32 personality);
bool8 AoL_AzureFluteCanCallArceus(void);
bool8 AoL_AzureFluteCanCallStairs(void); // test 190
bool8 AoL_IsArceusPhase2(void);
bool32 AoL_PlayerPicksArceusType(enum BattlerId battler, enum Move move);
u32 AoL_MultitypeCount(void);
enum Type AoL_MultitypeTypeAt(u32 index);
u32 AoL_MultitypeIndexOf(enum Type type);
enum Type AoL_LegendPlateBestType(enum BattlerId attacker, enum BattlerId target);
u32 AoL_ArceusMenuStartIndex(enum BattlerId battler);

#endif // GUARD_AOL_ARCEUS_H
