#ifndef GUARD_AOL_LEGEND_BUILDS_H
#define GUARD_AOL_LEGEND_BUILDS_H

#include "constants/battle_ai.h"

// Test 151: every legend battle uses Red's and Ash's World Tournament AI.
#define AOL_LEGEND_AI_FLAGS (AI_FLAG_SMART_TRAINER | AI_FLAG_PREDICTION | AI_FLAG_HP_AWARE)

bool32 AoL_HasLegendBuild(u32 species);
void AoL_ApplyLegendBuild(struct Pokemon *mon);
bool32 AoL_IsLegendBattle(void);
bool32 AoL_LegendSkipBattleIfWaiting(void);
void AoL_LegendSetWaiting(void);

#endif // GUARD_AOL_LEGEND_BUILDS_H
