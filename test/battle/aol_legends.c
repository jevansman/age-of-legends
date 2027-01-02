#include "global.h"
#include "test/battle.h"
#include "aol_abilities.h"

// Age of Legends test 140: the author's legendary handover (14 Dec).
// Every listed legend has all of its abilities working at the same time, the stats are the handover's,
// and there's no Mega Evolution or Primal Reversion. Every test name starts with "AoL" so
// `make check TESTS="AoL"` runs just these.

// ---------------------------------------------------------------------------------------------
// Stats and stored abilities
// ---------------------------------------------------------------------------------------------

struct AoLStatSpec { u16 species; u8 hp, atk, def, spa, spd, spe; u16 primary; };

static const struct AoLStatSpec sAoLStatSpecs[] =
{
    { SPECIES_ARTICUNO,          90,  85, 100,  95, 125,  85, ABILITY_PRESSURE },
    { SPECIES_ZAPDOS,            90,  90,  85, 125,  90, 100, ABILITY_PRESSURE },
    { SPECIES_MOLTRES,           90, 100,  90, 125,  85,  90, ABILITY_PRESSURE },
    { SPECIES_MEWTWO,           106, 190, 100, 194, 120, 140, ABILITY_PRESSURE },
    { SPECIES_MEW,              100, 100, 100, 100, 100, 100, ABILITY_SYNCHRONIZE },
    { SPECIES_RAIKOU,            90,  85,  75, 115, 100, 115, ABILITY_PRESSURE },
    { SPECIES_ENTEI,            115, 115,  85,  90,  75, 100, ABILITY_PRESSURE },
    { SPECIES_SUICUNE,          100,  75, 115,  90, 115,  85, ABILITY_PRESSURE },
    { SPECIES_LUGIA,            106,  90, 130,  90, 154, 110, ABILITY_PRESSURE },
    { SPECIES_HO_OH,            106, 130,  90, 110, 154,  90, ABILITY_PRESSURE },
    { SPECIES_CELEBI,           100, 100, 100, 100, 100, 100, ABILITY_NATURAL_CURE },
    { SPECIES_REGIROCK,          80, 100, 200,  50, 100,  50, ABILITY_CLEAR_BODY },
    { SPECIES_REGICE,            80,  50, 100, 100, 200,  50, ABILITY_CLEAR_BODY },
    { SPECIES_REGISTEEL,         80,  75, 150,  75, 150,  50, ABILITY_CLEAR_BODY },
    { SPECIES_LATIAS,            80,  80,  90, 110, 130, 110, ABILITY_LEVITATE },
    { SPECIES_LATIOS,            80,  90,  80, 130, 110, 110, ABILITY_LEVITATE },
    { SPECIES_GROUDON,          100, 180, 160, 150,  90,  90, ABILITY_DESOLATE_LAND },
    { SPECIES_KYOGRE,           100, 150,  90, 180, 160,  90, ABILITY_PRIMORDIAL_SEA },
    { SPECIES_RAYQUAZA,         105, 180, 100, 180, 100, 115, ABILITY_DELTA_STREAM },
    { SPECIES_JIRACHI,          100, 100, 100, 100, 100, 100, ABILITY_SERENE_GRACE },
    { SPECIES_DEOXYS_NORMAL,     50, 150,  50, 150,  50, 150, ABILITY_PRESSURE },
    { SPECIES_DEOXYS_ATTACK,     50, 180,  20, 180,  20, 150, ABILITY_PRESSURE },
    { SPECIES_DEOXYS_DEFENSE,    50,  70, 160,  70, 160,  90, ABILITY_PRESSURE },
    { SPECIES_DEOXYS_SPEED,      50,  95,  90,  95,  90, 180, ABILITY_PRESSURE },
    { SPECIES_UXIE,              75,  75, 130,  75, 130,  95, ABILITY_LEVITATE },
    { SPECIES_MESPRIT,           80, 105, 105, 105, 105,  80, ABILITY_LEVITATE },
    { SPECIES_AZELF,             75, 125,  70, 125,  70, 115, ABILITY_LEVITATE },
    { SPECIES_DIALGA,           116, 136, 136, 166, 116, 110, ABILITY_PRESSURE },
    { SPECIES_DIALGA_ORIGIN,    116, 113, 136, 166, 139, 110, ABILITY_PRESSURE },
    { SPECIES_PALKIA,           106, 136, 116, 166, 136, 120, ABILITY_PRESSURE },
    { SPECIES_PALKIA_ORIGIN,    106, 113, 116, 166, 136, 144, ABILITY_PRESSURE },
    { SPECIES_GIRATINA_ALTERED, 166, 116, 136, 116, 136, 110, ABILITY_PRESSURE },
    { SPECIES_GIRATINA_ORIGIN,  166, 139, 113, 139, 113, 110, ABILITY_PRESSURE },
    { SPECIES_REGIGIGAS,        110, 160, 110,  80, 110, 100, ABILITY_SLOW_START },
    { SPECIES_CRESSELIA,        120,  70, 120,  75, 130,  85, ABILITY_LEVITATE },
    { SPECIES_PHIONE,            80,  80,  80,  80,  80,  80, ABILITY_HYDRATION },
    { SPECIES_MANAPHY,          100, 100, 100, 100, 100, 100, ABILITY_HYDRATION },
    { SPECIES_DARKRAI,           70,  90,  90, 135,  90, 125, ABILITY_BAD_DREAMS },
    { SPECIES_SHAYMIN_LAND,     100, 100, 100, 100, 100, 100, ABILITY_NATURAL_CURE },
    { SPECIES_SHAYMIN_SKY,      100, 103,  75, 120,  75, 127, ABILITY_NATURAL_CURE },
};

TEST("AoL legends have the handover's base stats and one fixed main ability")
{
    u32 i, slot;
    for (i = 0; i < ARRAY_COUNT(sAoLStatSpecs); i++)
    {
        const struct AoLStatSpec *e = &sAoLStatSpecs[i];
        const struct SpeciesInfo *info = &gSpeciesInfo[e->species];
        EXPECT_EQ(info->baseHP, e->hp);
        EXPECT_EQ(info->baseAttack, e->atk);
        EXPECT_EQ(info->baseDefense, e->def);
        EXPECT_EQ(info->baseSpAttack, e->spa);
        EXPECT_EQ(info->baseSpDefense, e->spd);
        EXPECT_EQ(info->baseSpeed, e->spe);
        for (slot = 0; slot < NUM_ABILITY_SLOTS; slot++)
            EXPECT_EQ(info->abilities[slot], e->primary); // nothing to pick between
    }
}

TEST("AoL legends' extra abilities are the handover's")
{
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_ARTICUNO, ABILITY_SNOW_CLOAK));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_ZAPDOS, ABILITY_STATIC));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_MOLTRES, ABILITY_FLAME_BODY));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_MEWTWO, ABILITY_UNNERVE));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_MEWTWO, ABILITY_STEADFAST));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_MEWTWO, ABILITY_INSOMNIA));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_RAIKOU, ABILITY_INNER_FOCUS));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_ENTEI, ABILITY_INNER_FOCUS));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_SUICUNE, ABILITY_INNER_FOCUS));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_LUGIA, ABILITY_MULTISCALE));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_HO_OH, ABILITY_REGENERATOR));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_REGIROCK, ABILITY_STURDY));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_REGICE, ABILITY_ICE_BODY));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_REGISTEEL, ABILITY_LIGHT_METAL));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_DIALGA, ABILITY_TELEPATHY));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_DIALGA_ORIGIN, ABILITY_TELEPATHY));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_PALKIA, ABILITY_TELEPATHY));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_PALKIA_ORIGIN, ABILITY_TELEPATHY));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_GIRATINA_ALTERED, ABILITY_TELEPATHY));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_GIRATINA_ALTERED, ABILITY_LEVITATE));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_GIRATINA_ORIGIN, ABILITY_TELEPATHY));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_GIRATINA_ORIGIN, ABILITY_LEVITATE));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_SHAYMIN_LAND, ABILITY_SERENE_GRACE));
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_SHAYMIN_SKY, ABILITY_SERENE_GRACE));
    // single-ability legends and everything else get nothing extra
    EXPECT(!AoL_SpeciesHasExtraAbilities(SPECIES_MEW));
    EXPECT(!AoL_SpeciesHasExtraAbilities(SPECIES_LATIAS));
    EXPECT(!AoL_SpeciesHasExtraAbilities(SPECIES_GROUDON));
    EXPECT(!AoL_SpeciesHasExtraAbilities(SPECIES_DARKRAI));
    EXPECT(!AoL_SpeciesHasExtraAbilities(SPECIES_PIKACHU));
    EXPECT(!AoL_SpeciesHasExtraAbilities(SPECIES_WOBBUFFET));
}

TEST("AoL perfect IVs for the god legends, Mewtwo, Mew, Jirachi and Arceus only")
{
    struct Pokemon mon;
    u32 i, j;
    static const u16 perfect[] =
    {
        SPECIES_KYOGRE, SPECIES_GROUDON, SPECIES_RAYQUAZA, SPECIES_DIALGA, SPECIES_DIALGA_ORIGIN,
        SPECIES_PALKIA, SPECIES_PALKIA_ORIGIN, SPECIES_GIRATINA_ALTERED, SPECIES_GIRATINA_ORIGIN,
        SPECIES_HO_OH, SPECIES_REGIGIGAS, SPECIES_MEWTWO, SPECIES_MEWTWO_ARMORED, SPECIES_MEW, SPECIES_JIRACHI,
        SPECIES_ARCEUS_NORMAL, SPECIES_ARCEUS_FIRE, SPECIES_ARCEUS_FAIRY,
    };
    static const u16 random[] = { SPECIES_LUGIA, SPECIES_ZAPDOS, SPECIES_LATIOS, SPECIES_MANAPHY, SPECIES_SHAYMIN_SKY, SPECIES_WOBBUFFET };
    for (i = 0; i < ARRAY_COUNT(perfect); i++)
    {
        CreateMonWithIVs(&mon, perfect[i], 50, 0, OTID_STRUCT_PLAYER_ID, 0); // asked for all-zero IVs
        for (j = 0; j < NUM_STATS; j++)
            EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_IV + j), MAX_PER_STAT_IVS);
        CreateMonWithIVs(&mon, perfect[i], 50, 0, OTID_STRUCT_PLAYER_ID, USE_RANDOM_IVS); // random IVs
        for (j = 0; j < NUM_STATS; j++)
            EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_IV + j), MAX_PER_STAT_IVS);
    }
    for (i = 0; i < ARRAY_COUNT(random); i++)
    {
        CreateMonWithIVs(&mon, random[i], 50, 0, OTID_STRUCT_PLAYER_ID, 0);
        for (j = 0; j < NUM_STATS; j++)
            EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_IV + j), 0);
    }
}

// the author: armoured Mewtwo now has Giratina (Origin)'s base stat total in this game (780).
TEST("AoL armoured Mewtwo has a 780 base stat total with only Pressure and Unnerve")
{
    const struct SpeciesInfo *info = &gSpeciesInfo[SPECIES_MEWTWO_ARMORED];
    const struct SpeciesInfo *gir = &gSpeciesInfo[SPECIES_GIRATINA_ORIGIN];
    u32 slot;
    EXPECT_EQ(info->baseHP, 120);
    EXPECT_EQ(info->baseAttack, 110);
    EXPECT_EQ(info->baseDefense, 130);
    EXPECT_EQ(info->baseSpAttack, 160);
    EXPECT_EQ(info->baseSpDefense, 130);
    EXPECT_EQ(info->baseSpeed, 130);
    EXPECT_EQ(info->baseHP + info->baseAttack + info->baseDefense + info->baseSpAttack + info->baseSpDefense + info->baseSpeed,
              gir->baseHP + gir->baseAttack + gir->baseDefense + gir->baseSpAttack + gir->baseSpDefense + gir->baseSpeed);
    for (slot = 0; slot < NUM_ABILITY_SLOTS; slot++)
        EXPECT_EQ(info->abilities[slot], ABILITY_PRESSURE);
    EXPECT(AoL_SpeciesHasExtraAbility(SPECIES_MEWTWO_ARMORED, ABILITY_UNNERVE));
    EXPECT(!AoL_SpeciesHasExtraAbility(SPECIES_MEWTWO_ARMORED, ABILITY_STEADFAST));
    EXPECT(!AoL_SpeciesHasExtraAbility(SPECIES_MEWTWO_ARMORED, ABILITY_INSOMNIA));
}

SINGLE_BATTLE_TEST("AoL armoured Mewtwo: Unnerve and Pressure, but no Insomnia")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_SPORE) == EFFECT_NON_VOLATILE_STATUS);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_MEWTWO_ARMORED);
    } WHEN {
        TURN { MOVE(player, MOVE_SPORE); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_UNNERVE);
        ABILITY_POPUP(opponent, ABILITY_PRESSURE);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SPORE, player);
        NOT ABILITY_POPUP(opponent, ABILITY_INSOMNIA);
    } THEN {
        EXPECT(opponent->status1 & STATUS1_SLEEP);
    }
}

SINGLE_BATTLE_TEST("AoL armoured Mewtwo: no Steadfast boost when it flinches")
{
    GIVEN {
        ASSUME(MoveHasAdditionalEffectWithChance(MOVE_FAKE_OUT, MOVE_EFFECT_FLINCH, 100));
        PLAYER(SPECIES_MEWTWO_ARMORED) { Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(2); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_FAKE_OUT); MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        NOT ABILITY_POPUP(player, ABILITY_STEADFAST);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
    }
}

// ---------------------------------------------------------------------------------------------
// All abilities at once
// ---------------------------------------------------------------------------------------------

SINGLE_BATTLE_TEST("AoL Zapdos: Pressure costs extra PP while Static paralyses on contact")
{
    GIVEN {
        ASSUME(MoveMakesContact(MOVE_SCRATCH));
        PLAYER(SPECIES_WOBBUFFET) { MovesWithPP({MOVE_SCRATCH, 35}); }
        OPPONENT(SPECIES_ZAPDOS);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_PRESSURE);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ABILITY_POPUP(opponent, ABILITY_STATIC);
        STATUS_ICON(player, paralysis: TRUE);
    } THEN {
        EXPECT_EQ(player->pp[0], 33);
    }
}

SINGLE_BATTLE_TEST("AoL Moltres: Flame Body burns on contact alongside Pressure")
{
    GIVEN {
        ASSUME(MoveMakesContact(MOVE_SCRATCH));
        PLAYER(SPECIES_WOBBUFFET) { MovesWithPP({MOVE_SCRATCH, 35}); }
        OPPONENT(SPECIES_MOLTRES);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ABILITY_POPUP(opponent, ABILITY_FLAME_BODY);
        STATUS_ICON(player, burn: TRUE);
    } THEN {
        EXPECT_EQ(player->pp[0], 33);
    }
}

SINGLE_BATTLE_TEST("AoL Articuno: Snow Cloak raises evasion in hail")
{
    PASSES_RANDOMLY(4, 5, RNG_ACCURACY);
    GIVEN {
        ASSUME(GetMoveAccuracy(MOVE_POUND) == 100);
        PLAYER(SPECIES_ARTICUNO);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_HAIL); }
        TURN { MOVE(opponent, MOVE_POUND); }
    } SCENE {
        HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("AoL Mewtwo: Pressure and Unnerve both announce themselves on entry")
{
    GIVEN {
        PLAYER(SPECIES_MEWTWO);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_UNNERVE); // the engine announces Unnerve in its own earlier step
        ABILITY_POPUP(player, ABILITY_PRESSURE);
    }
}

SINGLE_BATTLE_TEST("AoL Mewtwo: Unnerve stops the foe eating its berry")
{
    GIVEN {
        ASSUME(gItemsInfo[ITEM_RAWST_BERRY].holdEffect == HOLD_EFFECT_CURE_BRN);
        PLAYER(SPECIES_MEWTWO);
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_RAWST_BERRY); Status1(STATUS1_BURN); }
    } WHEN {
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_UNNERVE);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_HELD_ITEM_EFFECT, opponent);
        HP_BAR(opponent);
    }
}

SINGLE_BATTLE_TEST("AoL Mewtwo: Steadfast raises Speed when it flinches")
{
    GIVEN {
        ASSUME(MoveHasAdditionalEffectWithChance(MOVE_FAKE_OUT, MOVE_EFFECT_FLINCH, 100));
        PLAYER(SPECIES_MEWTWO) { Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(2); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_FAKE_OUT); MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_STEADFAST);
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("AoL Mewtwo: Insomnia stops sleep")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_SPORE) == EFFECT_NON_VOLATILE_STATUS);
        PLAYER(SPECIES_MEWTWO);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SPORE); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_INSOMNIA);
        NOT STATUS_ICON(player, sleep: TRUE);
    } THEN {
        EXPECT_EQ(player->status1, 0);
    }
}

SINGLE_BATTLE_TEST("AoL Raikou, Entei, Suicune: Inner Focus stops flinching")
{
    u32 species;
    PARAMETRIZE { species = SPECIES_RAIKOU; }
    PARAMETRIZE { species = SPECIES_ENTEI; }
    PARAMETRIZE { species = SPECIES_SUICUNE; }
    GIVEN {
        ASSUME(MoveHasAdditionalEffectWithChance(MOVE_FAKE_OUT, MOVE_EFFECT_FLINCH, 100));
        PLAYER(species) { Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(2); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_FAKE_OUT); MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FAKE_OUT, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
    }
}

SINGLE_BATTLE_TEST("AoL Lugia: Multiscale halves damage at full HP", s16 damage)
{
    u32 hp;
    PARAMETRIZE { hp = 400; }
    PARAMETRIZE { hp = 399; }
    GIVEN {
        PLAYER(SPECIES_LUGIA) { MaxHP(400); HP(hp); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[1].damage, Q_4_12(0.5), results[0].damage);
    }
}

SINGLE_BATTLE_TEST("AoL Ho-Oh: Regenerator heals a third on switching out")
{
    GIVEN {
        PLAYER(SPECIES_HO_OH) { HP(1); MaxHP(300); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { SWITCH(player, 1); }
        TURN { SWITCH(player, 0); }
    } THEN {
        EXPECT_EQ(player->hp, 101);
    }
}

SINGLE_BATTLE_TEST("AoL Regirock: Sturdy holds on at full HP")
{
    GIVEN {
        PLAYER(SPECIES_REGIROCK) { MaxHP(100); HP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SEISMIC_TOSS); }
    } SCENE {
        HP_BAR(player, hp: 1);
        ABILITY_POPUP(player, ABILITY_STURDY);
    } THEN {
        EXPECT_EQ(player->hp, 1);
    }
}

SINGLE_BATTLE_TEST("AoL Regirock: Clear Body still blocks stat drops")
{
    GIVEN {
        PLAYER(SPECIES_REGIROCK);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_GROWL); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_CLEAR_BODY);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("AoL Regice: Ice Body heals in hail")
{
    GIVEN {
        PLAYER(SPECIES_REGICE) { HP(1); MaxHP(160); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_HAIL); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_ICE_BODY);
        HP_BAR(player, damage: -10);
    }
}

SINGLE_BATTLE_TEST("AoL Registeel: Light Metal halves its weight", s16 damage)
{
    bool32 suppressed;
    PARAMETRIZE { suppressed = FALSE; } // 102.5 kg -> Low Kick 100 power
    PARAMETRIZE { suppressed = TRUE; }  // 205 kg -> Low Kick 120 power
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_GASTRO_ACID) == EFFECT_GASTRO_ACID);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_REGISTEEL);
    } WHEN {
        TURN { MOVE(player, suppressed ? MOVE_GASTRO_ACID : MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_LOW_KICK); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LOW_KICK, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_LT(results[0].damage, results[1].damage);
    }
}

DOUBLE_BATTLE_TEST("AoL Dialga and Palkia: Telepathy dodges a partner's Earthquake")
{
    u32 species;
    PARAMETRIZE { species = SPECIES_ELGYEM; } // an ordinary Telepathy Pokemon, for comparison
    PARAMETRIZE { species = SPECIES_DIALGA; }
    PARAMETRIZE { species = SPECIES_PALKIA; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(species) { if (species == SPECIES_ELGYEM) Ability(ABILITY_TELEPATHY); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_EARTHQUAKE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EARTHQUAKE, playerLeft);
        NOT HP_BAR(playerRight);
    } THEN {
        EXPECT_EQ(playerRight->hp, playerRight->maxHP);
    }
}

SINGLE_BATTLE_TEST("AoL Giratina: Levitate and Pressure in both forms")
{
    u32 species;
    PARAMETRIZE { species = SPECIES_GIRATINA_ALTERED; }
    PARAMETRIZE { species = SPECIES_GIRATINA_ORIGIN; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { MovesWithPP({MOVE_EARTHQUAKE, 10}); }
        OPPONENT(species);
    } WHEN {
        TURN { MOVE(player, MOVE_EARTHQUAKE); }
    } SCENE {
        NOT HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(opponent->hp, opponent->maxHP);
        EXPECT_EQ(player->pp[0], 8);
    }
}

SINGLE_BATTLE_TEST("AoL Shaymin: Serene Grace doubles Seed Flare's drop to 80%")
{
    PASSES_RANDOMLY(80, 100, RNG_SECONDARY_EFFECT);
    GIVEN {
        ASSUME(GetMovePower(MOVE_SEED_FLARE) == 120);
        ASSUME(GetMoveAccuracy(MOVE_SEED_FLARE) == 85);
        PLAYER(SPECIES_SHAYMIN_LAND);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SEED_FLARE, hit: TRUE); }
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE - 2);
    }
}

SINGLE_BATTLE_TEST("AoL Shaymin-Sky: Serene Grace makes Air Slash flinch 60% of the time")
{
    PASSES_RANDOMLY(60, 100, RNG_SECONDARY_EFFECT);
    GIVEN {
        PLAYER(SPECIES_SHAYMIN_SKY) { Speed(2); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_AIR_SLASH, hit: TRUE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
    }
}

SINGLE_BATTLE_TEST("AoL Shaymin: Natural Cure still cures on switching out")
{
    GIVEN {
        PLAYER(SPECIES_SHAYMIN_LAND) { Status1(STATUS1_POISON); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { SWITCH(player, 1); }
        TURN { SWITCH(player, 0); }
    } THEN {
        EXPECT_EQ(player->status1, 0);
    }
}

SINGLE_BATTLE_TEST("AoL Jirachi: Iron Head flinches 60% of the time")
{
    PASSES_RANDOMLY(60, 100, RNG_SECONDARY_EFFECT);
    GIVEN {
        ASSUME(MoveHasAdditionalEffectWithChance(MOVE_IRON_HEAD, MOVE_EFFECT_FLINCH, 30));
        PLAYER(SPECIES_JIRACHI) { Speed(2); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_IRON_HEAD); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
    }
}

SINGLE_BATTLE_TEST("AoL: Skill Swap fails against a Pokemon with several abilities")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_SKILL_SWAP) == EFFECT_SKILL_SWAP);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_ZAPDOS);
    } WHEN {
        TURN { MOVE(player, MOVE_SKILL_SWAP); }
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_SKILL_SWAP, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ABILITY_POPUP(opponent, ABILITY_STATIC);
    }
}

SINGLE_BATTLE_TEST("AoL: Gastro Acid switches off every ability at once")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_GASTRO_ACID) == EFFECT_GASTRO_ACID);
        PLAYER(SPECIES_WOBBUFFET) { MovesWithPP({MOVE_GASTRO_ACID, 20}, {MOVE_SCRATCH, 35}); }
        OPPONENT(SPECIES_ZAPDOS);
    } WHEN {
        TURN { MOVE(player, MOVE_GASTRO_ACID); }
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        NOT ABILITY_POPUP(opponent, ABILITY_STATIC);
    } THEN {
        EXPECT_EQ(player->pp[1], 34); // no Pressure either
        EXPECT_EQ(player->status1, 0);
    }
}

SINGLE_BATTLE_TEST("AoL Lugia: Mold Breaker gets past Multiscale but Pressure still works", s16 damage)
{
    u32 ability;
    PARAMETRIZE { ability = ABILITY_MOLD_BREAKER; }
    PARAMETRIZE { ability = ABILITY_HYPER_CUTTER; }
    GIVEN {
        PLAYER(SPECIES_PINSIR) { Ability(ability); MovesWithPP({MOVE_SCRATCH, 35}); }
        OPPONENT(SPECIES_LUGIA);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } THEN {
        EXPECT_EQ(player->pp[0], 33);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(0.5), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("AoL Zapdos: Neutralizing Gas switches off Pressure and Static together")
{
    GIVEN {
        ASSUME(MoveMakesContact(MOVE_TACKLE));
        PLAYER(SPECIES_WEEZING) { Ability(ABILITY_NEUTRALIZING_GAS); MovesWithPP({MOVE_TACKLE, 35}); }
        OPPONENT(SPECIES_ZAPDOS);
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
        NOT ABILITY_POPUP(opponent, ABILITY_STATIC);
    } THEN {
        EXPECT_EQ(player->pp[0], 34);
        EXPECT_EQ(player->status1, 0);
    }
}

SINGLE_BATTLE_TEST("AoL: Transform copies all of a legend's abilities")
{
    GIVEN {
        ASSUME(MoveMakesContact(MOVE_SCRATCH));
        PLAYER(SPECIES_DITTO) { Speed(10); Moves(MOVE_TRANSFORM, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_ZAPDOS) { Speed(5); Moves(MOVE_SCRATCH, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(5); } // AoL test 150: Gen 9 Electric types can't be paralysed, so a non-Electric mon makes the contact
    } WHEN {
        TURN { MOVE(player, MOVE_TRANSFORM); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(opponent, 1); MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TRANSFORM, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        ABILITY_POPUP(player, ABILITY_STATIC);
        STATUS_ICON(opponent, paralysis: TRUE);
    }
}

// ---------------------------------------------------------------------------------------------
// The weather legends, no Mega, no Primal
// ---------------------------------------------------------------------------------------------

SINGLE_BATTLE_TEST("AoL Groudon: Desolate Land is its own, no Red Orb needed")
{
    GIVEN {
        PLAYER(SPECIES_GROUDON);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_WATER_GUN); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_DESOLATE_LAND);
        NOT HP_BAR(player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_GROUDON);
        EXPECT_EQ(player->hp, player->maxHP);
    }
}

SINGLE_BATTLE_TEST("AoL Kyogre: Primordial Sea is its own, no Blue Orb needed")
{
    GIVEN {
        PLAYER(SPECIES_KYOGRE);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_EMBER); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_PRIMORDIAL_SEA);
        NOT HP_BAR(player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_KYOGRE);
    }
}

SINGLE_BATTLE_TEST("AoL Groudon and Kyogre: holding their orbs doesn't cause Primal Reversion")
{
    u32 species, item;
    PARAMETRIZE { species = SPECIES_GROUDON; item = ITEM_RED_ORB; }
    PARAMETRIZE { species = SPECIES_KYOGRE; item = ITEM_BLUE_ORB; }
    GIVEN {
        PLAYER(species) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } THEN {
        EXPECT_EQ(player->species, species);
    }
}

SINGLE_BATTLE_TEST("AoL Rayquaza: Delta Stream on entry, Dragon Ascent never Mega Evolves")
{
    GIVEN {
        ASSUME(GetMovePower(MOVE_DRAGON_ASCENT) == 120);
        ASSUME(GetMoveAccuracy(MOVE_DRAGON_ASCENT) == 100);
        PLAYER(SPECIES_RAYQUAZA) { Moves(MOVE_DRAGON_ASCENT); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_DRAGON_ASCENT); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_DELTA_STREAM);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DRAGON_ASCENT, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_RAYQUAZA);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE - 1);
    }
}

// ---------------------------------------------------------------------------------------------
// Signature moves (data checks plus the ones worth playing out)
// ---------------------------------------------------------------------------------------------

TEST("AoL signature move data matches the handover")
{
    EXPECT_EQ(GetMovePower(MOVE_AEROBLAST), 100);
    EXPECT_EQ(GetMoveAccuracy(MOVE_AEROBLAST), 95);
    EXPECT_EQ(GetMoveCriticalHitStage(MOVE_AEROBLAST), 2); // test 146: strongest version (Gen 2's +2), was the handover's 1
    EXPECT_EQ(GetMovePower(MOVE_SACRED_FIRE), 100);
    EXPECT_EQ(GetMoveAccuracy(MOVE_SACRED_FIRE), 95);
    EXPECT(MoveHasAdditionalEffectWithChance(MOVE_SACRED_FIRE, MOVE_EFFECT_BURN, 50));
    EXPECT_EQ(GetMovePower(MOVE_MIST_BALL), 95); // test 146: strongest version (Gen 9), was the handover's 70
    EXPECT_EQ(GetMoveAccuracy(MOVE_MIST_BALL), 100);
    EXPECT(MoveHasAdditionalEffectWithChance(MOVE_MIST_BALL, MOVE_EFFECT_STAT_MINUS, 50));
    EXPECT_EQ(GetMovePower(MOVE_LUSTER_PURGE), 95); // test 146: strongest version (Gen 9), was the handover's 70
    EXPECT_EQ(GetMoveAccuracy(MOVE_LUSTER_PURGE), 100);
    EXPECT(MoveHasAdditionalEffectWithChance(MOVE_LUSTER_PURGE, MOVE_EFFECT_STAT_MINUS, 50));
    EXPECT_EQ(GetMovePower(MOVE_DOOM_DESIRE), 140);
    EXPECT_EQ(GetMoveAccuracy(MOVE_DOOM_DESIRE), 100);
    EXPECT_EQ(GetMovePower(MOVE_PSYCHO_BOOST), 140);
    EXPECT_EQ(GetMoveAccuracy(MOVE_PSYCHO_BOOST), 90);
    EXPECT_EQ(GetMovePower(MOVE_ROAR_OF_TIME), 150);
    EXPECT_EQ(GetMoveAccuracy(MOVE_ROAR_OF_TIME), 90);
    EXPECT_EQ(GetMovePower(MOVE_SPACIAL_REND), 100);
    EXPECT_EQ(GetMoveAccuracy(MOVE_SPACIAL_REND), 95);
    EXPECT_EQ(GetMoveCriticalHitStage(MOVE_SPACIAL_REND), 1);
    EXPECT_EQ(GetMovePower(MOVE_SHADOW_FORCE), 120);
    EXPECT_EQ(GetMoveAccuracy(MOVE_SHADOW_FORCE), 100);
    EXPECT_EQ(GetMovePower(MOVE_CRUSH_GRIP), 120);
    EXPECT_EQ(GetMoveAccuracy(MOVE_DARK_VOID), 80);
    EXPECT_EQ(GetMovePower(MOVE_SEED_FLARE), 120);
    EXPECT_EQ(GetMoveAccuracy(MOVE_SEED_FLARE), 85);
    EXPECT(MoveHasAdditionalEffectWithChance(MOVE_SEED_FLARE, MOVE_EFFECT_STAT_MINUS, 40));
    EXPECT(MoveHasAdditionalEffectWithChance(MOVE_IRON_HEAD, MOVE_EFFECT_FLINCH, 30));
}

SINGLE_BATTLE_TEST("AoL Ho-Oh: Sacred Fire burns half the time")
{
    PASSES_RANDOMLY(50, 100, RNG_SECONDARY_EFFECT);
    GIVEN {
        PLAYER(SPECIES_HO_OH);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SACRED_FIRE, hit: TRUE); }
    } THEN {
        EXPECT(opponent->status1 & STATUS1_BURN);
    }
}

SINGLE_BATTLE_TEST("AoL Dialga: Roar of Time needs a recharge turn")
{
    GIVEN {
        PLAYER(SPECIES_DIALGA);
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(999); HP(999); }
    } WHEN {
        TURN { MOVE(player, MOVE_ROAR_OF_TIME, hit: TRUE); }
        TURN { SKIP_TURN(player); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ROAR_OF_TIME, player);
        MESSAGE("Dialga must recharge!");
    }
}

SINGLE_BATTLE_TEST("AoL Giratina: Shadow Force goes through Protect")
{
    GIVEN {
        PLAYER(SPECIES_GIRATINA_ORIGIN) { Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(2); }
    } WHEN {
        TURN { MOVE(player, MOVE_SHADOW_FORCE); }
        TURN { SKIP_TURN(player); MOVE(opponent, MOVE_PROTECT); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PROTECT, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SHADOW_FORCE, player);
        HP_BAR(opponent);
    }
}

SINGLE_BATTLE_TEST("AoL Deoxys: Psycho Boost drops its own Sp. Atk by 2")
{
    GIVEN {
        PLAYER(SPECIES_DEOXYS_NORMAL);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_PSYCHO_BOOST, hit: TRUE); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE - 2);
    }
}

SINGLE_BATTLE_TEST("AoL Manaphy: Tail Glow raises Sp. Atk by 3")
{
    GIVEN {
        PLAYER(SPECIES_MANAPHY);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TAIL_GLOW); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 3);
    }
}

SINGLE_BATTLE_TEST("AoL Manaphy: Heart Swap swaps stat changes")
{
    GIVEN {
        PLAYER(SPECIES_MANAPHY) { Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(2); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SWORDS_DANCE); MOVE(player, MOVE_HEART_SWAP); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 2);
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("AoL Cresselia: Lunar Dance heals the next Pokemon fully, PP included")
{
    GIVEN {
        PLAYER(SPECIES_CRESSELIA);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); Status1(STATUS1_POISON); MovesWithPP({MOVE_SCRATCH, 5}); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_LUNAR_DANCE); SEND_OUT(player, 1); }
    } THEN {
        EXPECT_EQ(player->hp, player->maxHP);
        EXPECT_EQ(player->status1, 0);
        EXPECT_EQ(player->pp[0], 35);
    }
}

SINGLE_BATTLE_TEST("AoL Regigigas: Slow Start halves its Attack at first", s16 damage)
{
    u32 turns;
    PARAMETRIZE { turns = 0; }
    PARAMETRIZE { turns = 5; }
    GIVEN {
        PLAYER(SPECIES_REGIGIGAS);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        if (turns == 5) {
            TURN {}
            TURN {}
            TURN {}
            TURN {}
            TURN {}
        }
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[1].damage, Q_4_12(0.5), results[0].damage);
    }
}

SINGLE_BATTLE_TEST("AoL Darkrai: Dark Void keeps 80% accuracy")
{
    PASSES_RANDOMLY(80, 100, RNG_ACCURACY);
    GIVEN {
        PLAYER(SPECIES_DARKRAI);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_DARK_VOID); }
    } THEN {
        EXPECT(opponent->status1 & STATUS1_SLEEP);
    }
}

// ---------------------------------------------------------------------------------------------
// Everyone else is untouched
// ---------------------------------------------------------------------------------------------

SINGLE_BATTLE_TEST("AoL: an ordinary Pokemon keeps just its one ability")
{
    GIVEN {
        ASSUME(MoveMakesContact(MOVE_SCRATCH));
        PLAYER(SPECIES_WOBBUFFET) { MovesWithPP({MOVE_SCRATCH, 35}); }
        OPPONENT(SPECIES_PIKACHU) { Ability(ABILITY_LIGHTNING_ROD); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        NOT ABILITY_POPUP(opponent, ABILITY_STATIC);
    } THEN {
        EXPECT_EQ(player->pp[0], 34);
        EXPECT_EQ(player->status1, 0);
    }
}

// Test 144: Ash's World Tournament Pikachu
TEST("AoL Ash's Pikachu: Raichu's bulk and Speed with Light Ball power, other Pikachu unchanged")
{
    const struct SpeciesInfo *ash = &gSpeciesInfo[SPECIES_PIKACHU_SINNOH];
    const struct SpeciesInfo *pika = &gSpeciesInfo[SPECIES_PIKACHU];
    const struct SpeciesInfo *rai = &gSpeciesInfo[SPECIES_RAICHU];
    EXPECT_EQ(ash->baseHP, rai->baseHP);
    EXPECT_EQ(ash->baseDefense, rai->baseDefense);
    EXPECT_EQ(ash->baseSpDefense, rai->baseSpDefense);
    EXPECT_EQ(ash->baseSpeed, rai->baseSpeed);
    EXPECT_EQ(ash->baseAttack, 180);
    EXPECT_EQ(ash->baseSpAttack, 180);
    EXPECT_EQ(ash->abilities[0], ABILITY_STATIC);
    EXPECT_EQ(ash->abilities[1], ABILITY_STATIC);
    EXPECT_EQ(ash->abilities[2], ABILITY_STATIC);
    EXPECT_EQ(ash->frontPic, pika->frontPic);
    EXPECT_EQ(ash->genderRatio, MON_MALE);
    EXPECT_EQ(pika->baseHP, 35);
    EXPECT_EQ(pika->baseAttack, 55);
    EXPECT_EQ(pika->abilities[0], ABILITY_STATIC);
    EXPECT_EQ(pika->abilities[2], ABILITY_LIGHTNING_ROD);
}

SINGLE_BATTLE_TEST("AoL Ash's Pikachu: Lightning Rod soaks Electric moves and Static still paralyses on contact")
{
    GIVEN {
        ASSUME(MoveMakesContact(MOVE_SCRATCH));
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_PIKACHU_SINNOH) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_THUNDER_SHOCK); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_SCRATCH); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_LIGHTNING_ROD);
        NOT HP_BAR(opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ABILITY_POPUP(opponent, ABILITY_STATIC);
        STATUS_ICON(player, paralysis: TRUE);
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("AoL Ash's Pikachu: a held Light Ball adds nothing (it's built in)", s16 damage)
{
    u32 item;
    PARAMETRIZE { item = ITEM_NONE; }
    PARAMETRIZE { item = ITEM_LIGHT_BALL; }
    GIVEN {
        PLAYER(SPECIES_PIKACHU_SINNOH) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_THUNDERBOLT); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

// Test 146: strongest version of every rule from Gen 1 to 9
SINGLE_BATTLE_TEST("AoL rules: Crabhammer with a Scope Lens is always a critical hit")
{
    GIVEN {
        ASSUME(GetMoveCriticalHitStage(MOVE_CRABHAMMER) == 2);
        PLAYER(SPECIES_KINGLER) { Item(ITEM_SCOPE_LENS); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(999); HP(999); }
    } WHEN {
        TURN { MOVE(player, MOVE_CRABHAMMER); }
        TURN { MOVE(player, MOVE_CRABHAMMER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CRABHAMMER, player);
        MESSAGE("A critical hit!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CRABHAMMER, player);
        MESSAGE("A critical hit!");
    }
}

TEST("AoL rules: moves use their strongest version from any generation")
{
    EXPECT_EQ(GetMovePower(MOVE_KNOCK_OFF), 65);
    EXPECT_EQ(GetMovePower(MOVE_THUNDERBOLT), 95);
    EXPECT_EQ(GetMovePower(MOVE_FIRE_BLAST), 120);
    EXPECT(MoveHasAdditionalEffectWithChance(MOVE_FIRE_BLAST, MOVE_EFFECT_BURN, 30));
    EXPECT_EQ(GetMovePower(MOVE_BLIZZARD), 120);
    EXPECT_EQ(GetMoveAccuracy(MOVE_BLIZZARD), 70); // AoL test 150: the author's pick, 120 power with 70% accuracy
    EXPECT_EQ(GetMovePower(MOVE_LEECH_LIFE), 80);
    EXPECT_EQ(GetMoveCriticalHitStage(MOVE_SLASH), 2);
    EXPECT_EQ(GetMoveCriticalHitStage(MOVE_STONE_EDGE), 1);
    EXPECT(MoveHasAdditionalEffectWithChance(MOVE_PSYCHIC, MOVE_EFFECT_STAT_MINUS, 33));
}

TEST
{
    EXPECT_EQ(GetMovePP(MOVE_RECOVER), 5);
    EXPECT_EQ(GetMovePP(MOVE_ROOST), 5);
    EXPECT_EQ(GetMovePP(MOVE_SLACK_OFF), 5);
    EXPECT_EQ(GetMovePP(MOVE_SOFT_BOILED), 5);
    EXPECT_EQ(GetMovePP(MOVE_MILK_DRINK), 5);
    EXPECT_EQ(GetMovePP(MOVE_REST), 5);
    EXPECT_EQ(GetMovePP(MOVE_SHORE_UP), 5);
    EXPECT_EQ(GetMovePP(MOVE_LUNAR_BLESSING), 5);
    EXPECT_EQ(GetMoveTarget(MOVE_COTTON_SPORE), TARGET_BOTH);
    EXPECT_EQ(GetMoveTarget(MOVE_HOWL), TARGET_USER_AND_ALLY);
    EXPECT_EQ(GetMovePower(MOVE_BUZZY_BUZZ), 60);
    EXPECT_EQ(GetMovePower(MOVE_BADDY_BAD), 80);
    EXPECT_EQ(GetMoveAccuracy(MOVE_SPARKLY_SWIRL), 85);
    EXPECT_EQ(GetMovePP(MOVE_ZIPPY_ZAP), 10);
    EXPECT(!MoveAlwaysCrits(MOVE_ZIPPY_ZAP));
    // and the ones he kept
    EXPECT_EQ(GetMovePower(MOVE_HYDRO_PUMP), 120);
    EXPECT_EQ(GetMovePower(MOVE_DRACO_METEOR), 140);
    EXPECT_EQ(GetMovePP(MOVE_SWORDS_DANCE), 30);
    EXPECT_EQ(GetMovePriority(MOVE_ROAR), 0);
}

SINGLE_BATTLE_TEST("AoL test 150: String Shot sharply lowers Speed (Gen 9)")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_STRING_SHOT); }
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_SPEED], DEFAULT_STAT_STAGE - 2);
    }
}

SINGLE_BATTLE_TEST("AoL test 150: Drizzle rain lasts 5 turns (Gen 9 weather)")
{
    GIVEN {
        PLAYER(SPECIES_POLITOED) { Ability(ABILITY_DRIZZLE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
        TURN {}
        TURN {}
        TURN {}
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_DRIZZLE);
        MESSAGE("The rain stopped.");
    }
}
