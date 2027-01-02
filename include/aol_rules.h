#ifndef GUARD_AOL_RULES_H
#define GUARD_AOL_RULES_H

// Age of Legends test 148: game rules picked on Oak's rules screen at the start
// and changed later in Options. Every rule is 0 on saves made before test 148, which is how the game
// played until then.

enum AoLRule
{
    AOL_RULE_BAG_IN_BATTLE,   // 0 off, 1 on (you and trainers)
    AOL_RULE_LEVEL_CAPS,      // 0 hard, 1 soft, 2 off
    AOL_RULE_HARD_MODE,       // 0 off, 1 on (every trainer gets the smart AI)
    AOL_RULE_EXP_SHARE,       // FLAG_EXP_SHARE_ON (not stored in the bits)
    AOL_RULE_FAST_BATTLES,    // 0 off, 1 on
    AOL_RULE_SHINY_ODDS,      // 0 normal, 1 boosted
    AOL_RULE_HIDDEN_ABILITY,  // 0 off, 1 on (wild Pokemon: every ability equally likely)
    AOL_RULE_AUTO_RUN,        // 0 off, 1 on
    AOL_RULE_ENCOUNTERS,      // 0 normal, 1 low, 2 high
    AOL_RULE_TEXT_SPEED,      // optionsTextSpeed (not stored in the bits)
    AOL_RULE_NUZLOCKE,        // 0 off, 1 Nuzlocke, 2 Hardcore Nuzlocke (picked at the start only)
    AOL_RULE_COUNT,
};

#define AOL_LEVEL_CAPS_HARD 0
#define AOL_LEVEL_CAPS_SOFT 1
#define AOL_LEVEL_CAPS_OFF  2

#define AOL_ENCOUNTERS_NORMAL 0
#define AOL_ENCOUNTERS_LOW    1
#define AOL_ENCOUNTERS_HIGH   2

#define AOL_NUZLOCKE_OFF      0
#define AOL_NUZLOCKE_NORMAL   1
#define AOL_NUZLOCKE_HARDCORE 2

u32 AoL_GetRule(enum AoLRule rule);
void AoL_SetRule(enum AoLRule rule, u32 value);
u32 AoL_RuleValueCount(enum AoLRule rule);

// Answers for the rest of the game
bool32 AoL_PlayerCanUseBagInBattle(void);
bool32 AoL_TrainersUseBagItems(void);
u32 AoL_ExpCapType(void);           // EXP_CAP_HARD / EXP_CAP_SOFT / EXP_CAP_NONE
bool32 AoL_LevelCapsHard(void);
bool32 AoL_HardMode(void);
bool32 AoL_FastBattles(void);
u32 AoL_ExtraShinyRolls(void);
bool32 AoL_WildHiddenAbilities(void);
bool32 AoL_AutoRun(void);
u32 AoL_ScaleEncounterRate(u32 rate);
bool32 AoL_ForceSetBattleStyle(void);

// Nuzlocke
bool32 AoL_NuzlockeActive(void);    // picked, not ended, World Tournament not won yet
bool32 AoL_NuzlockeAreaOpen(void);   // rules on, and this area's one Pokemon still to come
bool32 AoL_HardcoreActive(void);
bool32 AoL_IsMemorialBox(u32 boxId);
bool32 AoL_MemorialLocked(void);
void AoL_NuzlockeOnBattleStart(void);
void AoL_NuzlockeNoteFaint(u32 battler);
bool32 AoL_NuzlockeCanThrowBall(void);
void AoL_NuzlockeOnBallCatch(struct Pokemon *mon);
void AoL_NuzlockeOnMonGiven(void);
void AoL_NuzlockeOnWhiteOut(void);
const u8 *AoL_NuzlockeGetPendingScript(void);
void AoL_HealBetweenBattles(void);
u32 AoL_NuzlockeTakeFallenCount(void);
const u8 *AoL_HardcoreWhiteOutScript(void);   // the game-over script once, after a Hardcore whiteout

// Rules screen
void AoL_OpenRulesMenu(bool32 fromIntro, void (*returnCallback)(void));
void AoL_BeginIntroRules(void);
void AoL_ApplyIntroRules(void);     // called at the end of NewGameInitData

extern const u8 gText_AoL_NoBallNuzlocke[];

#endif // GUARD_AOL_RULES_H
