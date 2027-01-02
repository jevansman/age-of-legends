#include "global.h"
#include "test/battle.h"

// Age of Legends test 158: the Gen 9 items the rematch teams now hold (the engine has no tests for these two).

SINGLE_BATTLE_TEST("AoL test 158: Loaded Dice makes a multi-hit move hit at least 4 times")
{
    PASSES_RANDOMLY(100, 100, RNG_HITS);
    GIVEN {
        ASSUME(IsMultiHitMove(MOVE_BULLET_SEED));
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_LOADED_DICE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_BULLET_SEED); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BULLET_SEED, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BULLET_SEED, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BULLET_SEED, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BULLET_SEED, player);
    }
}

SINGLE_BATTLE_TEST("AoL test 158: Punching Glove punches don't make contact (no Rocky Helmet damage)")
{
    GIVEN {
        ASSUME(IsPunchingMove(MOVE_MACH_PUNCH));
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_PUNCHING_GLOVE); }
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_ROCKY_HELMET); }
    } WHEN {
        TURN { MOVE(player, MOVE_MACH_PUNCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_MACH_PUNCH, player);
        HP_BAR(opponent);
        NOT HP_BAR(player);
    }
}
