#include "global.h"
#include "test/battle.h"
#include "battle_ai_util.h"
#include "aol_legend_builds.h"
#include "event_data.h"
#include "four_regions.h"

// Test 151: "I want all the legendaries to be smart and competitive and difficult to beat."
// Every legend battle uses AOL_LEGEND_AI_FLAGS (Red's and Ash's AI) and a hand-built set from
// src/aol_legend_builds.c, at level 100 once you're World Champion.

#define AOL_WALL_BLISSEY   Level(80); MaxHP(560); HP(560); Attack(60); Defense(70); SpAttack(150); SpDefense(400); Speed(130)
#define AOL_WALL_HIPPOWDON Level(80); MaxHP(420); HP(420); Attack(200); Defense(420); SpAttack(100); SpDefense(220); Speed(100)

TEST("AoL test 151: a legend gets its competitive build, and level 100 after the World Tournament")
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];

    FlagClear(FLAG_AOL_WORLD_CHAMPION);
    CreateMon(mon, SPECIES_HO_OH, 70, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    AoL_ApplyLegendBuild(mon);
    EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), 70);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1), MOVE_SACRED_FIRE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE2), MOVE_BRAVE_BIRD);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE3), MOVE_EARTHQUAKE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE4), MOVE_RECOVER);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HELD_ITEM), ITEM_LEFTOVERS);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HIDDEN_NATURE), NATURE_ADAMANT);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HP_EV), 252);
    EXPECT_EQ(GetMonData(mon, MON_DATA_ATK_EV), 252);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HP), GetMonData(mon, MON_DATA_MAX_HP));

    FlagSet(FLAG_AOL_WORLD_CHAMPION);
    CreateMon(mon, SPECIES_HO_OH, 70, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    AoL_ApplyLegendBuild(mon);
    EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), 100);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HP), GetMonData(mon, MON_DATA_MAX_HP));
    EXPECT_EQ(FourRegions_RoamerLevel(REGION_KANTO), 100);
    FlagClear(FLAG_AOL_WORLD_CHAMPION);
    EXPECT_EQ(FourRegions_RoamerLevel(REGION_KANTO), 15);
}

TEST("AoL test 151: the lake trio keep their relics, Arceus keeps its nature, ordinary Pokemon are untouched")
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 item = ITEM_GRISEOUS_ORB, nature;

    CreateMon(mon, SPECIES_UXIE, 70, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    SetMonData(mon, MON_DATA_HELD_ITEM, &item);
    AoL_ApplyLegendBuild(mon);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HELD_ITEM), ITEM_GRISEOUS_ORB);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1), MOVE_CALM_MIND);

    CreateMon(mon, SPECIES_ARCEUS, 100, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    nature = GetNature(mon);
    AoL_ApplyLegendBuild(mon);
    EXPECT_EQ(GetNature(mon), nature);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1), MOVE_JUDGMENT);

    EXPECT(AoL_HasLegendBuild(SPECIES_GIRATINA_ORIGIN));
    EXPECT(AoL_HasLegendBuild(SPECIES_DEOXYS_ATTACK));
    EXPECT(!AoL_HasLegendBuild(SPECIES_ELECTRODE));
    EXPECT(!AoL_HasLegendBuild(SPECIES_MISDREAVUS));
    EXPECT(AoL_HasLegendBuild(SPECIES_SPIRITOMB)); // test 229: it roams Sinnoh
}

AI_SINGLE_BATTLE_TEST("AoL legends: Lugia Calm Minds against a wall it can't knock out")
{
    GIVEN {
        AI_FLAGS(AOL_LEGEND_AI_FLAGS);
        PLAYER(SPECIES_BLISSEY) { AOL_WALL_BLISSEY; Moves(MOVE_SEISMIC_TOSS, MOVE_SOFT_BOILED, MOVE_CALM_MIND, MOVE_ICE_BEAM); }
        OPPONENT(SPECIES_LUGIA) { Level(100); Speed(256); Item(ITEM_LEFTOVERS); Nature(NATURE_BOLD); Moves(MOVE_CALM_MIND, MOVE_AEROBLAST, MOVE_EARTH_POWER, MOVE_ROOST); }
    } WHEN {
        TURN { MOVE(player, MOVE_CALM_MIND); EXPECT_MOVE(opponent, MOVE_CALM_MIND); }
    }
}

AI_SINGLE_BATTLE_TEST("AoL legends: Groudon Swords Dances against a wall it can't knock out")
{
    GIVEN {
        AI_FLAGS(AOL_LEGEND_AI_FLAGS);
        PLAYER(SPECIES_HIPPOWDON) { AOL_WALL_HIPPOWDON; Ability(ABILITY_SAND_STREAM); Moves(MOVE_SLACK_OFF, MOVE_STEALTH_ROCK, MOVE_YAWN, MOVE_WHIRLWIND); }
        OPPONENT(SPECIES_GROUDON) { Level(100); Speed(216); Item(ITEM_LIFE_ORB); Nature(NATURE_ADAMANT); Moves(MOVE_SWORDS_DANCE, MOVE_PRECIPICE_BLADES, MOVE_STONE_EDGE, MOVE_FIRE_PUNCH); }
    } WHEN {
        TURN { MOVE(player, MOVE_STEALTH_ROCK); EXPECT_MOVE(opponent, MOVE_SWORDS_DANCE); }
    }
}

AI_SINGLE_BATTLE_TEST("AoL legends: Darkrai puts a wall to sleep or sets up instead of chipping at it")
{
    GIVEN {
        AI_FLAGS(AOL_LEGEND_AI_FLAGS);
        PLAYER(SPECIES_BLISSEY) { AOL_WALL_BLISSEY; Moves(MOVE_SEISMIC_TOSS, MOVE_SOFT_BOILED, MOVE_CALM_MIND, MOVE_ICE_BEAM); }
        OPPONENT(SPECIES_DARKRAI) { Level(100); Speed(383); Item(ITEM_LIFE_ORB); Nature(NATURE_TIMID); Moves(MOVE_DARK_VOID, MOVE_NASTY_PLOT, MOVE_DARK_PULSE, MOVE_FOCUS_BLAST); }
    } WHEN {
        TURN { MOVE(player, MOVE_CALM_MIND); EXPECT_MOVES(opponent, MOVE_DARK_VOID, MOVE_NASTY_PLOT); }
    }
}

AI_SINGLE_BATTLE_TEST("AoL legends: Dialga takes the sure knockout (Flash Cannon) over Draco Meteor's Sp. Atk drop")
{
    GIVEN {
        AI_FLAGS(AOL_LEGEND_AI_FLAGS);
        PLAYER(SPECIES_GARCHOMP) { Level(80); Speed(200); Moves(MOVE_EARTHQUAKE, MOVE_SWORDS_DANCE, MOVE_OUTRAGE, MOVE_STONE_EDGE); }
        OPPONENT(SPECIES_DIALGA) { Level(100); Speed(306); Item(ITEM_LIFE_ORB); Nature(NATURE_MODEST); Moves(MOVE_DRACO_METEOR, MOVE_FLASH_CANNON, MOVE_FIRE_BLAST, MOVE_THUNDERBOLT); }
    } WHEN {
        TURN { MOVE(player, MOVE_SWORDS_DANCE); EXPECT_MOVE(opponent, MOVE_FLASH_CANNON); }
    }
}
