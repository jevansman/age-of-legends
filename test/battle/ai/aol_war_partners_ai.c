#include "global.h"
#include "test/battle.h"
#include "battle_ai_main.h"
#include "battle_ai_util.h"

// Age of Legends test 211: "Make them not use moves that will hurt your pokemon". The engine lets an AI
// attack its ally on purpose to set off a helpful ability. A partner beside the player never does.
AI_MULTI_BATTLE_TEST("AoL war partner never attacks the player's Pokemon to set off its ability")
{
    enum Ability ability;
    enum Species species, foe;
    enum Move move;

    PARAMETRIZE { species = SPECIES_JOLTEON;  ability = ABILITY_VOLT_ABSORB;   move = MOVE_THUNDERBOLT; foe = SPECIES_SWAMPERT; }
    PARAMETRIZE { species = SPECIES_LUCARIO;  ability = ABILITY_JUSTIFIED;     move = MOVE_CRUNCH;      foe = SPECIES_REGISTEEL; }

    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_MON_CHOICES | AI_FLAG_HP_AWARE);
        PLAYER(species) { Ability(ability); Moves(MOVE_CELEBRATE, MOVE_THUNDERBOLT, MOVE_AURA_SPHERE); HP(150); MaxHP(300); }
        PARTNER(SPECIES_RAIKOU) { Moves(move); }
        OPPONENT_A(foe) { Moves(MOVE_CELEBRATE); }
        OPPONENT_B(foe) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_CELEBRATE); EXPECT_MOVE(playerRight, move); }
        TURN { MOVE(playerLeft, MOVE_CELEBRATE); EXPECT_MOVE(playerRight, move); }
    } SCENE {
        NONE_OF {
            HP_BAR(playerLeft);
            ABILITY_POPUP(playerLeft, ability);
        }
    } THEN {
        EXPECT_EQ(gAiBattleData->finalScore[B_BATTLER_2][B_BATTLER_0][0], 0);
    }
}
