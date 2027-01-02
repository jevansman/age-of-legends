#ifndef GUARD_AOL_ABILITIES_H
#define GUARD_AOL_ABILITIES_H

#include "constants/abilities.h"
#include "constants/battle_util.h"
#include "constants/species.h"

// Age of Legends test 140: Pokemon with several abilities active at once.
// A species' first ability (it fills all three ability slots, so it can't be changed by Ability Capsules or eggs)
// is its main one, kept in gBattleMons[].ability as usual; the others listed here are active alongside it.

#define AOL_MAX_EXTRA_ABILITIES 3
#define AOL_MAX_ABILITIES (1 + AOL_MAX_EXTRA_ABILITIES)

u32 AoL_GetSpeciesExtraAbilities(enum Species species, enum Ability *out);
bool32 AoL_SpeciesHasExtraAbilities(enum Species species);
bool32 AoL_SpeciesHasExtraAbility(enum Species species, enum Ability ability);
bool32 AoL_IsHandoverLegend(enum Species species);
bool32 AoL_HasPerfectIVs(enum Species species);

// battle side (src/battle_util.c)
bool32 AoL_BattlerHasExtraAbilities(enum BattlerId battler);
bool32 AoL_ExtraAbilityActive(enum BattlerId battler, enum Ability passed, enum Ability wanted);
u32 GetBattlerAbilities(enum BattlerId battler, enum Ability *out);
u32 GetBattlerAbilitiesInternal(enum BattlerId battler, enum Ability *out, bool32 ignoreMoldBreaker, bool32 noAbilityShield);
bool32 BattlerHasAbility(enum BattlerId battler, enum Ability ability);
bool32 BattlerHasAbilityInternal(enum BattlerId battler, enum Ability ability, bool32 ignoreMoldBreaker, bool32 noAbilityShield);
bool32 BattlerHasAbilityIgnoreMoldBreaker(enum BattlerId battler, enum Ability ability);
bool32 BattlerHasAbilityNoAbilityShield(enum BattlerId battler, enum Ability ability);
bool32 AoL_AbilityLocked(enum BattlerId battler);
u32 AoL_AbilityEffectsPending(enum BattlerId battler, enum AbilityEffect caseID); // more of its abilities still to try for this trigger
enum Ability AoL_ResolveAbility(enum BattlerId battler, enum Ability passed, enum Ability wanted); // the ability that actually matched
u32 AoL_AbilityListFor(enum BattlerId battler, enum Ability passed, enum Ability *out);

// `value` is an ability the code already looked up for `battler` (GetBattlerAbility and friends). True if it's
// `wanted`, or if `battler` has `wanted` as one of its other active abilities.
// Runs the statement that follows (a switch on the ability) once for each of `battler`'s abilities, with `var` set.
#define FOR_EACH_ABILITY(var, battler, passed) \
    enum Ability var##List[AOL_MAX_ABILITIES]; \
    u32 var##Count = AOL_QUICK_EXTRAS(battler) ? AoL_AbilityListFor((battler), (passed), var##List) \
                                               : (var##List[0] = (passed), 1); \
    for (u32 var##Index = 0; var##Index < var##Count && ((var) = var##List[var##Index], TRUE); var##Index++)

extern bool8 gAoLMultiInBattle;
void AoL_ScanBattleForMultiAbilities(void);
extern u16 gAoLCacheSpecies[];
extern u16 gAoLCacheAbility[];
extern bool8 gAoLCacheResult[];
// Quick answer to AoL_BattlerHasExtraAbilities from its per-battler cache, so ordinary Pokemon cost two compares.
#define AOL_QUICK_EXTRAS(battler) \
    (!gAoLMultiInBattle ? FALSE \
     : (((u32)(battler) < MAX_BATTLERS_COUNT && gMain.inBattle \
         && gAoLCacheSpecies[(battler)] == gBattleMons[(battler)].species \
         && gAoLCacheAbility[(battler)] == gBattleMons[(battler)].ability) \
        ? gAoLCacheResult[(battler)] : AoL_BattlerHasExtraAbilities(battler)))
#define ABILITY_MATCH(battler, value, wanted) \
    ((value) == (wanted) || (AOL_QUICK_EXTRAS(battler) && AoL_ExtraAbilityActive((battler), (value), (wanted))))

#endif // GUARD_AOL_ABILITIES_H
