#include "global.h"
#include "test/battle.h"
#include "battle_ai_util.h"

// Test 149: Gold's, Brendan's and Lucas's World Tournament leads use their status moves when they can't simply
// knock the target out. The player's Pokemon have the stats of the test kit's L80 team.
// Flags: theirs (Smart Trainer / Prediction / HP Aware / Ace Pokemon) and plain Smart Trainer.

#define AOL_KIT_INFERNAPE Level(80); MaxHP(224); HP(224); Attack(181); Defense(155); SpAttack(177); SpDefense(107); Speed(181)
#define AOL_KIT_GARDEVOIR Level(80); MaxHP(205); HP(205); Attack(123); Defense(113); SpAttack(228); SpDefense(189); Speed(133)
#define AOL_KIT_GYARADOS  Level(80); MaxHP(264); HP(264); Attack(215); Defense(146); SpAttack(109); SpDefense(170); Speed(172)
#define AOL_KIT_LUCARIO   Level(80); MaxHP(222); HP(222); Attack(205); Defense(146); SpAttack(209); SpDefense(128); Speed(151)

AI_SINGLE_BATTLE_TEST("AoL WT Brendan: Sash Breloom opens with Spore")
{
    u64 flags;
    PARAMETRIZE { flags = AI_FLAG_SMART_TRAINER; }
    PARAMETRIZE { flags = AI_FLAG_SMART_TRAINER | AI_FLAG_PREDICTION | AI_FLAG_HP_AWARE | AI_FLAG_ACE_POKEMON; }
    GIVEN {
        AI_FLAGS(flags);
        PLAYER(SPECIES_INFERNAPE) { AOL_KIT_INFERNAPE; Moves(MOVE_FLARE_BLITZ, MOVE_ACROBATICS, MOVE_CALM_MIND, MOVE_RAGING_FURY); }
        PLAYER(SPECIES_GARCHOMP) { Speed(174); Level(80); }
        OPPONENT(SPECIES_BRELOOM) { Speed(262); Level(100); Item(ITEM_FOCUS_SASH); Ability(ABILITY_TECHNICIAN); Nature(NATURE_JOLLY); Moves(MOVE_SPORE, MOVE_SEED_BOMB, MOVE_MACH_PUNCH, MOVE_ROCK_TOMB); }
        OPPONENT(SPECIES_METAGROSS) { Speed(176); Level(100); }
        OPPONENT(SPECIES_LATIOS) { Speed(350); Level(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_CALM_MIND); EXPECT_MOVE(opponent, MOVE_SPORE); }
    }
}

AI_SINGLE_BATTLE_TEST("AoL WT Gold: Politoed uses Hypnosis when Scald won't knock out")
{
    u64 flags;
    PARAMETRIZE { flags = AI_FLAG_SMART_TRAINER; }
    PARAMETRIZE { flags = AI_FLAG_SMART_TRAINER | AI_FLAG_PREDICTION | AI_FLAG_HP_AWARE | AI_FLAG_ACE_POKEMON; }
    GIVEN {
        AI_FLAGS(flags);
        PLAYER(SPECIES_GARDEVOIR) { AOL_KIT_GARDEVOIR; Moves(MOVE_PSYCHIC, MOVE_MOONBLAST, MOVE_DREAM_EATER, MOVE_CALM_MIND); }
        PLAYER(SPECIES_GARCHOMP) { Speed(174); Level(80); }
        OPPONENT(SPECIES_POLITOED) { Speed(176); Level(100); Item(ITEM_DAMP_ROCK); Ability(ABILITY_DRIZZLE); Nature(NATURE_BOLD); Moves(MOVE_SCALD, MOVE_ICE_BEAM, MOVE_HYPNOSIS, MOVE_ENCORE); }
        OPPONENT(SPECIES_KINGDRA) { Speed(269); Level(100); }
        OPPONENT(SPECIES_LUGIA) { Speed(256); Level(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_CALM_MIND); EXPECT_MOVE(opponent, MOVE_HYPNOSIS); }
    }
}

AI_SINGLE_BATTLE_TEST("AoL WT Lucas: Hippowdon lays Stealth Rock or Yawns when Earthquake won't knock out")
{
    u64 flags;
    PARAMETRIZE { flags = AI_FLAG_SMART_TRAINER; }
    PARAMETRIZE { flags = AI_FLAG_SMART_TRAINER | AI_FLAG_PREDICTION | AI_FLAG_HP_AWARE | AI_FLAG_ACE_POKEMON; }
    GIVEN {
        AI_FLAGS(flags);
        PLAYER(SPECIES_GYARADOS) { AOL_KIT_GYARADOS; Moves(MOVE_HYDRO_PUMP, MOVE_HURRICANE, MOVE_DRAGON_DANCE, MOVE_THRASH); }
        PLAYER(SPECIES_GARCHOMP) { Speed(174); Level(80); }
        OPPONENT(SPECIES_HIPPOWDON) { Speed(130); Level(100); Item(ITEM_LEFTOVERS); Ability(ABILITY_SAND_STREAM); Nature(NATURE_IMPISH); Moves(MOVE_STEALTH_ROCK, MOVE_EARTHQUAKE, MOVE_SLACK_OFF, MOVE_YAWN); }
        OPPONENT(SPECIES_GARCHOMP) { Speed(174); Level(100); }
        OPPONENT(SPECIES_LUCARIO) { Speed(279); Level(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_DRAGON_DANCE); EXPECT_MOVES(opponent, MOVE_STEALTH_ROCK, MOVE_YAWN); }
    }
}

AI_SINGLE_BATTLE_TEST("AoL WT Lucas: Togekiss paralyses what it can't knock out")
{
    u64 flags;
    PARAMETRIZE { flags = AI_FLAG_SMART_TRAINER; }
    PARAMETRIZE { flags = AI_FLAG_SMART_TRAINER | AI_FLAG_PREDICTION | AI_FLAG_HP_AWARE | AI_FLAG_ACE_POKEMON; }
    GIVEN {
        AI_FLAGS(flags);
        PLAYER(SPECIES_LUCARIO) { AOL_KIT_LUCARIO; Moves(MOVE_METEOR_MASH, MOVE_DRAGON_PULSE, MOVE_EXTREME_SPEED, MOVE_SWORDS_DANCE); }
        PLAYER(SPECIES_GARCHOMP) { Speed(174); Level(80); }
        OPPONENT(SPECIES_TOGEKISS) { Speed(284); Level(100); Item(ITEM_LEFTOVERS); Ability(ABILITY_SERENE_GRACE); Nature(NATURE_TIMID); Moves(MOVE_AIR_SLASH, MOVE_DAZZLING_GLEAM, MOVE_THUNDER_WAVE, MOVE_ROOST); }
        OPPONENT(SPECIES_GARCHOMP) { Speed(174); Level(100); }
        OPPONENT(SPECIES_LUCARIO) { Speed(279); Level(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_SWORDS_DANCE); EXPECT_MOVE(opponent, MOVE_THUNDER_WAVE); }
    }
}

// The set-up sweepers: the AI knocks out what it can (Blaziken, Salamence, Lucario and co. usually can), and sets
// up when it can't, as here against bulky walls.
#define AOL_BULKY_BLISSEY  Level(80); MaxHP(560); HP(560); Attack(60); Defense(70); SpAttack(150); SpDefense(250); Speed(130)
#define AOL_BULKY_SKARMORY Level(80); MaxHP(260); HP(260); Attack(180); Defense(320); SpAttack(80); SpDefense(150); Speed(150)
#define AOL_SETUP_TEST(name, playerMon, playerStats, playerMoves, playerMove, oppMon, oppSpeed, oppItem, oppAbility, oppNature, oppMoves, expected) \
AI_SINGLE_BATTLE_TEST(name) \
{ \
    u64 flags; \
    PARAMETRIZE { flags = AI_FLAG_SMART_TRAINER; } \
    PARAMETRIZE { flags = AI_FLAG_SMART_TRAINER | AI_FLAG_PREDICTION | AI_FLAG_HP_AWARE | AI_FLAG_ACE_POKEMON; } \
    GIVEN { \
        AI_FLAGS(flags); \
        PLAYER(playerMon) { playerStats; Moves playerMoves; } \
        PLAYER(SPECIES_GARCHOMP) { Speed(174); Level(80); } \
        OPPONENT(oppMon) { Speed(oppSpeed); Level(100); Item(oppItem); Ability(oppAbility); Nature(oppNature); Moves oppMoves; } \
        OPPONENT(SPECIES_METAGROSS) { Speed(176); Level(100); } \
    } WHEN { \
        TURN { MOVE(player, playerMove); EXPECT_MOVES expected; } \
    } \
}

AOL_SETUP_TEST("AoL WT Gold: Omastar Shell Smashes", SPECIES_GYARADOS, AOL_KIT_GYARADOS,
    (MOVE_HYDRO_PUMP, MOVE_HURRICANE, MOVE_DRAGON_DANCE, MOVE_THRASH), MOVE_DRAGON_DANCE,
    SPECIES_OMASTAR, 209, ITEM_WHITE_HERB, ABILITY_SWIFT_SWIM, NATURE_MODEST,
    (MOVE_SHELL_SMASH, MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_EARTH_POWER), (opponent, MOVE_SHELL_SMASH))

AOL_SETUP_TEST("AoL WT Gold: Lugia Calm Minds", SPECIES_BLISSEY, AOL_BULKY_BLISSEY,
    (MOVE_SEISMIC_TOSS, MOVE_SOFT_BOILED, MOVE_CALM_MIND, MOVE_ICE_BEAM), MOVE_CALM_MIND,
    SPECIES_LUGIA, 256, ITEM_LEFTOVERS, ABILITY_PRESSURE, NATURE_BOLD,
    (MOVE_CALM_MIND, MOVE_AEROBLAST, MOVE_EARTH_POWER, MOVE_ROOST), (opponent, MOVE_CALM_MIND))

AOL_SETUP_TEST("AoL WT Lucas: Manaphy Tail Glows", SPECIES_BLISSEY, AOL_BULKY_BLISSEY,
    (MOVE_SEISMIC_TOSS, MOVE_SOFT_BOILED, MOVE_CALM_MIND, MOVE_ICE_BEAM), MOVE_CALM_MIND,
    SPECIES_MANAPHY, 328, ITEM_LEFTOVERS, ABILITY_HYDRATION, NATURE_TIMID,
    (MOVE_TAIL_GLOW, MOVE_SURF, MOVE_ICE_BEAM, MOVE_ENERGY_BALL), (opponent, MOVE_TAIL_GLOW))

AOL_SETUP_TEST("AoL WT Lucas: Garchomp Swords Dances", SPECIES_SKARMORY, AOL_BULKY_SKARMORY,
    (MOVE_BRAVE_BIRD, MOVE_ROOST, MOVE_SPIKES, MOVE_WHIRLWIND), MOVE_SPIKES,
    SPECIES_GARCHOMP, 333, ITEM_LIFE_ORB, ABILITY_ROUGH_SKIN, NATURE_JOLLY,
    (MOVE_SWORDS_DANCE, MOVE_EARTHQUAKE, MOVE_OUTRAGE, MOVE_STONE_EDGE), (opponent, MOVE_SWORDS_DANCE))

// Test 150 (Gen 9 weather): rain lasts 5 turns (8 with Damp Rock), so Gold's Zapdos carries Thunderbolt for when
// the rain is gone. The AI picks the move that knocks out in the fewest hits and breaks ties on accuracy: outside
// rain Thunderbolt wins whenever it knocks out as fast as Thunder (70% there); in rain Thunder is sure-hit.
AI_SINGLE_BATTLE_TEST("AoL WT Gold: Zapdos uses Thunderbolt outside rain and Thunder in rain")
{
    enum Species species;
    enum Ability ability;
    enum Move expected;
    PARAMETRIZE { species = SPECIES_PELIPPER; ability = ABILITY_KEEN_EYE; expected = MOVE_THUNDERBOLT; } // no rain, both knock out
    PARAMETRIZE { species = SPECIES_POLITOED; ability = ABILITY_DRIZZLE; expected = MOVE_THUNDER; }      // rain, a wall Thunder hurts more
    GIVEN {
        AI_FLAGS(AI_FLAG_SMART_TRAINER | AI_FLAG_PREDICTION | AI_FLAG_HP_AWARE | AI_FLAG_ACE_POKEMON);
        if (species == SPECIES_PELIPPER)
            PLAYER(SPECIES_PELIPPER) { Level(80); Speed(150); Ability(ABILITY_KEEN_EYE); Moves(MOVE_SURF, MOVE_HURRICANE, MOVE_ROOST, MOVE_U_TURN); }
        else
            PLAYER(SPECIES_POLITOED) { Level(80); MaxHP(560); HP(560); Defense(250); SpDefense(400); Speed(150); Ability(ABILITY_DRIZZLE); Moves(MOVE_SCALD, MOVE_ICE_BEAM, MOVE_ROOST, MOVE_ENCORE); }
        PLAYER(SPECIES_GARCHOMP) { Speed(174); Level(80); }
        OPPONENT(SPECIES_ZAPDOS) { Speed(328); Level(100); Item(ITEM_LIFE_ORB); Ability(ABILITY_PRESSURE); Nature(NATURE_TIMID); Moves(MOVE_THUNDER, MOVE_THUNDERBOLT, MOVE_HURRICANE, MOVE_ROOST); }
        OPPONENT(SPECIES_LUGIA) { Speed(256); Level(100); }
    } WHEN {
        if (species == SPECIES_PELIPPER)
            TURN { MOVE(player, MOVE_ROOST); EXPECT_MOVE(opponent, expected); SEND_OUT(player, 1); }
        else
            TURN { MOVE(player, MOVE_ROOST); EXPECT_MOVE(opponent, expected); }
    }
}
