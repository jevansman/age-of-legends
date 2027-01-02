#include "global.h"
#include "test/battle.h"
#include "battle_ai_util.h"

// Test 144: with no switch predicted, Ash's Choice Band Staraptor picks Brave Bird into Infernape.
// (In game, AI_FLAG_PREDICTION guesses a switch half the time and may pick for the predicted switch-in.)
AI_SINGLE_BATTLE_TEST("AoL WT Ash: Band Staraptor picks Brave Bird into Infernape")
{
    u64 flags;
    PARAMETRIZE { flags = AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_TRY_TO_FAINT | AI_FLAG_CHECK_VIABILITY; }
    PARAMETRIZE { flags = AI_FLAG_SMART_TRAINER; }
    PARAMETRIZE { flags = AI_FLAG_SMART_TRAINER | AI_FLAG_PREDICTION | AI_FLAG_HP_AWARE | AI_FLAG_ACE_POKEMON; }
    GIVEN {
        AI_FLAGS(flags);
        PLAYER(SPECIES_INFERNAPE) { Level(80); MaxHP(224); HP(224); Moves(MOVE_FLARE_BLITZ, MOVE_ACROBATICS, MOVE_CALM_MIND, MOVE_RAGING_FURY); }
        PLAYER(SPECIES_GARCHOMP) { Level(80); }
        PLAYER(SPECIES_LUCARIO) { Level(80); }
        PLAYER(SPECIES_GYARADOS) { Level(80); }
        PLAYER(SPECIES_GARDEVOIR) { Level(80); }
        PLAYER(SPECIES_STARAPTOR) { Level(80); }
        OPPONENT(SPECIES_STARAPTOR) { Level(100); Item(ITEM_CHOICE_BAND); Ability(ABILITY_RECKLESS); Nature(NATURE_JOLLY); Moves(MOVE_BRAVE_BIRD, MOVE_DOUBLE_EDGE, MOVE_CLOSE_COMBAT, MOVE_U_TURN); }
        OPPONENT(SPECIES_GLISCOR) { Level(100); }
        OPPONENT(SPECIES_PIKACHU_SINNOH) { Level(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_CALM_MIND); EXPECT_MOVE(opponent, MOVE_BRAVE_BIRD); SEND_OUT(player, 1); }
    }
}
