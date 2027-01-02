// Age of Legends test 151: "I want all the legendaries to be smart and competitive and difficult
// to beat." Form: "Full competitive", "No aura", and "Legendaries aren't available until after the world tournament so
// all level 100".
//  - Every legend battle (one-off legends and the roamers) gets the same AI as Red and Ash (AOL_LEGEND_AI_FLAGS),
//    decided by the species of the wild Pokemon: see AoL_IsLegendBattle.
//  - Each legend gets a hand-built set: moves from any generation (checked with aol146/anygen.py), a competitive
//    nature, a held item and full EVs. It keeps all of that when it joins you or you catch it. IVs are untouched
//.
//  - Once you're World Champion every legend battle is level 100.
//  - A legend that already holds something (the lake trio's relics) keeps it. Arceus keeps its Serious nature
//.
#include "global.h"
#include "aol_legend_builds.h"
#include "battle.h"
#include "event_data.h"
#include "pokemon.h"
#include "script.h"
#include "task.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/pokemon.h"

#define AOL_KEEP_NATURE  0xFF
#define AOL_KEEP_ABILITY 0xFF

struct AoLLegendBuild
{
    u16 species;
    u16 item;
    u8 nature;
    u8 abilityNum;
    u8 evs[NUM_STATS]; // HP, Atk, Def, Speed, Sp. Atk, Sp. Def
    u16 moves[MAX_MON_MOVES];
};

static const struct AoLLegendBuild sAoLLegendBuilds[] =
{
    { SPECIES_HO_OH, ITEM_LEFTOVERS, NATURE_ADAMANT, AOL_KEEP_ABILITY, { 252, 252, 0, 0, 0, 4 }, { MOVE_SACRED_FIRE, MOVE_BRAVE_BIRD, MOVE_EARTHQUAKE, MOVE_RECOVER } },
    { SPECIES_LUGIA, ITEM_LEFTOVERS, NATURE_BOLD, AOL_KEEP_ABILITY, { 252, 0, 252, 0, 4, 0 }, { MOVE_CALM_MIND, MOVE_AEROBLAST, MOVE_EARTH_POWER, MOVE_ROOST } },
    { SPECIES_GROUDON, ITEM_LIFE_ORB, NATURE_ADAMANT, AOL_KEEP_ABILITY, { 252, 252, 0, 0, 0, 4 }, { MOVE_SWORDS_DANCE, MOVE_PRECIPICE_BLADES, MOVE_STONE_EDGE, MOVE_FIRE_PUNCH } },
    { SPECIES_KYOGRE, ITEM_LEFTOVERS, NATURE_MODEST, AOL_KEEP_ABILITY, { 252, 0, 0, 0, 252, 4 }, { MOVE_CALM_MIND, MOVE_ORIGIN_PULSE, MOVE_THUNDER, MOVE_ICE_BEAM } },
    { SPECIES_RAYQUAZA, ITEM_LIFE_ORB, NATURE_ADAMANT, AOL_KEEP_ABILITY, { 4, 252, 0, 252, 0, 0 }, { MOVE_DRAGON_DANCE, MOVE_DRAGON_ASCENT, MOVE_EXTREME_SPEED, MOVE_EARTHQUAKE } },
    { SPECIES_JIRACHI, ITEM_LEFTOVERS, NATURE_JOLLY, AOL_KEEP_ABILITY, { 252, 4, 0, 252, 0, 0 }, { MOVE_IRON_HEAD, MOVE_BODY_SLAM, MOVE_FIRE_PUNCH, MOVE_WISH } },
    { SPECIES_REGIGIGAS, ITEM_LEFTOVERS, NATURE_ADAMANT, AOL_KEEP_ABILITY, { 252, 252, 0, 0, 0, 4 }, { MOVE_SUBSTITUTE, MOVE_PROTECT, MOVE_BODY_SLAM, MOVE_KNOCK_OFF } },
    { SPECIES_GIRATINA_ALTERED, ITEM_LEFTOVERS, NATURE_BOLD, AOL_KEEP_ABILITY, { 252, 0, 252, 0, 4, 0 }, { MOVE_CALM_MIND, MOVE_SHADOW_BALL, MOVE_DRAGON_PULSE, MOVE_PAIN_SPLIT } },
    { SPECIES_DIALGA, ITEM_LIFE_ORB, NATURE_MODEST, AOL_KEEP_ABILITY, { 4, 0, 0, 252, 252, 0 }, { MOVE_DRACO_METEOR, MOVE_FLASH_CANNON, MOVE_FIRE_BLAST, MOVE_THUNDERBOLT } },
    { SPECIES_PALKIA, ITEM_LIFE_ORB, NATURE_MODEST, AOL_KEEP_ABILITY, { 4, 0, 0, 252, 252, 0 }, { MOVE_SPACIAL_REND, MOVE_HYDRO_PUMP, MOVE_FIRE_BLAST, MOVE_THUNDER } },
    { SPECIES_UXIE, ITEM_LEFTOVERS, NATURE_BOLD, AOL_KEEP_ABILITY, { 252, 0, 252, 0, 4, 0 }, { MOVE_CALM_MIND, MOVE_PSYCHIC, MOVE_THUNDERBOLT, MOVE_YAWN } },
    { SPECIES_MESPRIT, ITEM_LEFTOVERS, NATURE_MODEST, AOL_KEEP_ABILITY, { 252, 0, 0, 0, 252, 4 }, { MOVE_CALM_MIND, MOVE_PSYCHIC, MOVE_ICE_BEAM, MOVE_THUNDERBOLT } },
    { SPECIES_AZELF, ITEM_LIFE_ORB, NATURE_TIMID, AOL_KEEP_ABILITY, { 4, 0, 0, 252, 252, 0 }, { MOVE_NASTY_PLOT, MOVE_PSYCHIC, MOVE_FLAMETHROWER, MOVE_DAZZLING_GLEAM } },
    { SPECIES_HEATRAN, ITEM_LEFTOVERS, NATURE_MODEST, 0, { 252, 0, 0, 0, 252, 4 }, { MOVE_MAGMA_STORM, MOVE_EARTH_POWER, MOVE_FLASH_CANNON, MOVE_TAUNT } },
    { SPECIES_DEOXYS_NORMAL, ITEM_METEORITE, NATURE_TIMID, AOL_KEEP_ABILITY, { 4, 0, 0, 252, 252, 0 }, { MOVE_PSYCHO_BOOST, MOVE_ICE_BEAM, MOVE_FOCUS_BLAST, MOVE_RECOVER } },
    { SPECIES_ARCEUS_NORMAL, ITEM_LEFTOVERS, AOL_KEEP_NATURE, AOL_KEEP_ABILITY, { 252, 4, 0, 0, 252, 0 }, { MOVE_JUDGMENT, MOVE_CALM_MIND, MOVE_RECOVER, MOVE_EXTREME_SPEED } },
    { SPECIES_MEWTWO, ITEM_LIFE_ORB, NATURE_TIMID, AOL_KEEP_ABILITY, { 4, 0, 0, 252, 252, 0 }, { MOVE_NASTY_PLOT, MOVE_PSYSTRIKE, MOVE_ICE_BEAM, MOVE_AURA_SPHERE } },
    { SPECIES_MEW, ITEM_LEFTOVERS, NATURE_TIMID, AOL_KEEP_ABILITY, { 252, 0, 0, 252, 4, 0 }, { MOVE_NASTY_PLOT, MOVE_PSYCHIC, MOVE_AURA_SPHERE, MOVE_ROOST } },
    { SPECIES_SHAYMIN_LAND, ITEM_LEFTOVERS, NATURE_MODEST, AOL_KEEP_ABILITY, { 252, 0, 0, 0, 252, 4 }, { MOVE_SEED_FLARE, MOVE_EARTH_POWER, MOVE_SYNTHESIS, MOVE_LEECH_SEED } },
    { SPECIES_DARKRAI, ITEM_LIFE_ORB, NATURE_TIMID, AOL_KEEP_ABILITY, { 4, 0, 0, 252, 252, 0 }, { MOVE_DARK_VOID, MOVE_NASTY_PLOT, MOVE_DARK_PULSE, MOVE_FOCUS_BLAST } },
    { SPECIES_CRESSELIA, ITEM_LEFTOVERS, NATURE_BOLD, AOL_KEEP_ABILITY, { 252, 0, 252, 0, 4, 0 }, { MOVE_CALM_MIND, MOVE_PSYSHOCK, MOVE_MOONBLAST, MOVE_MOONLIGHT } },
    { SPECIES_MANAPHY, ITEM_LEFTOVERS, NATURE_TIMID, AOL_KEEP_ABILITY, { 4, 0, 0, 252, 252, 0 }, { MOVE_TAIL_GLOW, MOVE_SURF, MOVE_ICE_BEAM, MOVE_ENERGY_BALL } },
    { SPECIES_PHIONE, ITEM_LEFTOVERS, NATURE_BOLD, AOL_KEEP_ABILITY, { 252, 0, 252, 0, 4, 0 }, { MOVE_TAKE_HEART, MOVE_SCALD, MOVE_ICE_BEAM, MOVE_REST } },
    { SPECIES_ARTICUNO, ITEM_LEFTOVERS, NATURE_MODEST, AOL_KEEP_ABILITY, { 252, 0, 0, 0, 252, 4 }, { MOVE_FREEZE_DRY, MOVE_HURRICANE, MOVE_ROOST, MOVE_HAZE } },
    { SPECIES_ZAPDOS, ITEM_LIFE_ORB, NATURE_TIMID, AOL_KEEP_ABILITY, { 4, 0, 0, 252, 252, 0 }, { MOVE_THUNDERBOLT, MOVE_HURRICANE, MOVE_HEAT_WAVE, MOVE_ROOST } },
    { SPECIES_MOLTRES, ITEM_LEFTOVERS, NATURE_MODEST, AOL_KEEP_ABILITY, { 252, 0, 0, 0, 252, 4 }, { MOVE_FIRE_BLAST, MOVE_HURRICANE, MOVE_WILL_O_WISP, MOVE_ROOST } },
    { SPECIES_RAIKOU, ITEM_LEFTOVERS, NATURE_TIMID, AOL_KEEP_ABILITY, { 4, 0, 0, 252, 252, 0 }, { MOVE_CALM_MIND, MOVE_THUNDERBOLT, MOVE_SHADOW_BALL, MOVE_SCALD } },
    { SPECIES_ENTEI, ITEM_CHOICE_BAND, NATURE_ADAMANT, AOL_KEEP_ABILITY, { 4, 252, 0, 252, 0, 0 }, { MOVE_SACRED_FIRE, MOVE_EXTREME_SPEED, MOVE_STONE_EDGE, MOVE_CRUNCH } },
    { SPECIES_SUICUNE, ITEM_LEFTOVERS, NATURE_BOLD, AOL_KEEP_ABILITY, { 252, 0, 252, 0, 4, 0 }, { MOVE_CALM_MIND, MOVE_SCALD, MOVE_ICE_BEAM, MOVE_REST } },
    { SPECIES_CELEBI, ITEM_LEFTOVERS, NATURE_MODEST, AOL_KEEP_ABILITY, { 252, 0, 0, 0, 252, 4 }, { MOVE_NASTY_PLOT, MOVE_GIGA_DRAIN, MOVE_EARTH_POWER, MOVE_RECOVER } },
    { SPECIES_LATIAS, ITEM_SOUL_DEW, NATURE_TIMID, AOL_KEEP_ABILITY, { 4, 0, 0, 252, 252, 0 }, { MOVE_CALM_MIND, MOVE_MIST_BALL, MOVE_DRAGON_PULSE, MOVE_RECOVER } },
    { SPECIES_LATIOS, ITEM_SOUL_DEW, NATURE_TIMID, AOL_KEEP_ABILITY, { 4, 0, 0, 252, 252, 0 }, { MOVE_DRACO_METEOR, MOVE_LUSTER_PURGE, MOVE_SURF, MOVE_RECOVER } },
    { SPECIES_REGIROCK, ITEM_LEFTOVERS, NATURE_IMPISH, AOL_KEEP_ABILITY, { 252, 0, 252, 0, 0, 4 }, { MOVE_IRON_DEFENSE, MOVE_BODY_PRESS, MOVE_STONE_EDGE, MOVE_DRAIN_PUNCH } },
    { SPECIES_REGICE, ITEM_LEFTOVERS, NATURE_MODEST, AOL_KEEP_ABILITY, { 252, 0, 0, 0, 252, 4 }, { MOVE_ROCK_POLISH, MOVE_ICE_BEAM, MOVE_THUNDERBOLT, MOVE_FOCUS_BLAST } },
    // test 229: SPIRITOMB roams Sinnoh once it's out of the HALLOWED TOWER, so it plays (and flees) like the other roamers
    { SPECIES_SPIRITOMB, ITEM_NONE, NATURE_CALM, AOL_KEEP_ABILITY, { 252, 0, 4, 0, 0, 252 }, { MOVE_DARK_PULSE, MOVE_SHADOW_BALL, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT } },
    { SPECIES_REGISTEEL, ITEM_LEFTOVERS, NATURE_IMPISH, AOL_KEEP_ABILITY, { 252, 0, 252, 0, 0, 4 }, { MOVE_IRON_DEFENSE, MOVE_BODY_PRESS, MOVE_IRON_HEAD, MOVE_REST } },
};

static const struct AoLLegendBuild *FindLegendBuild(u32 species)
{
    u32 i, base;

    if (species == SPECIES_NONE)
        return NULL;
    for (i = 0; i < ARRAY_COUNT(sAoLLegendBuilds); i++)
    {
        if (sAoLLegendBuilds[i].species == species)
            return &sAoLLegendBuilds[i];
    }
    base = GET_BASE_SPECIES_ID(species);
    for (i = 0; i < ARRAY_COUNT(sAoLLegendBuilds); i++)
    {
        if (GET_BASE_SPECIES_ID(sAoLLegendBuilds[i].species) == base)
            return &sAoLLegendBuilds[i];
    }
    return NULL;
}

bool32 AoL_HasLegendBuild(u32 species)
{
    return FindLegendBuild(species) != NULL;
}

void AoL_ApplyLegendBuild(struct Pokemon *mon)
{
    u32 species = GetMonData(mon, MON_DATA_SPECIES);
    const struct AoLLegendBuild *build = FindLegendBuild(species);
    u32 i, value;

    if (build == NULL)
        return;

    if (FlagGet(FLAG_AOL_WORLD_CHAMPION) && GetMonData(mon, MON_DATA_LEVEL) < MAX_LEVEL)
    {
        value = gExperienceTables[gSpeciesInfo[species].growthRate][MAX_LEVEL];
        SetMonData(mon, MON_DATA_EXP, &value);
        value = MAX_LEVEL;
        SetMonData(mon, MON_DATA_LEVEL, &value);
    }

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        value = build->moves[i];
        SetMonData(mon, MON_DATA_MOVE1 + i, &value);
        value = GetMovePP(build->moves[i]);
        SetMonData(mon, MON_DATA_PP1 + i, &value);
    }
    value = 0;
    SetMonData(mon, MON_DATA_PP_BONUSES, &value);

    if (build->item != ITEM_NONE && GetMonData(mon, MON_DATA_HELD_ITEM) == ITEM_NONE)
    {
        value = build->item;
        SetMonData(mon, MON_DATA_HELD_ITEM, &value);
    }
    if (build->nature != AOL_KEEP_NATURE)
    {
        value = build->nature;
        SetMonData(mon, MON_DATA_HIDDEN_NATURE, &value);
    }
    if (build->abilityNum != AOL_KEEP_ABILITY)
    {
        value = build->abilityNum;
        SetMonData(mon, MON_DATA_ABILITY_NUM, &value);
    }
    for (i = 0; i < NUM_STATS; i++)
    {
        value = build->evs[i];
        SetMonData(mon, MON_DATA_HP_EV + i, &value);
    }

    CalculateMonStats(mon);
    value = GetMonData(mon, MON_DATA_MAX_HP);
    SetMonData(mon, MON_DATA_HP, &value);
}

// A wild battle against one of the legends above (never a trainer's Pokemon): it gets the legend AI.
bool32 AoL_IsLegendBattle(void)
{
    if (gBattleTypeFlags & (BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK | BATTLE_TYPE_SAFARI | BATTLE_TYPE_FIRST_BATTLE
                          | BATTLE_TYPE_RECORDED | BATTLE_TYPE_DOUBLE))
        return FALSE;
    return FindLegendBuild(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES)) != NULL;
}

// ---------------------------------------------------------------------------
// test 170 ( (design note)
// companionship before they enter your pokeball"). Say no and it waits where it is (MY CALL): its flag is set, and the
// next time its scene runs the battle is skipped (the outcome reads as a win) so it goes straight to the offer.
// ---------------------------------------------------------------------------
static const u16 sAoLWaitSpecies[] = {
    SPECIES_HO_OH, SPECIES_GROUDON, SPECIES_KYOGRE, SPECIES_RAYQUAZA, SPECIES_JIRACHI, SPECIES_UXIE,
    SPECIES_MESPRIT, SPECIES_AZELF, SPECIES_DIALGA, SPECIES_PALKIA, SPECIES_GIRATINA, SPECIES_REGIGIGAS,
    SPECIES_ARCEUS,
};

static s32 AoL_WaitIndex(u16 species)
{
    u32 i;
    species = GET_BASE_SPECIES_ID(species);
    for (i = 0; i < ARRAY_COUNT(sAoLWaitSpecies); i++)
        if (sAoLWaitSpecies[i] == species)
            return i;
    return -1;
}

// special AoL_LegendSetWaiting: 8004 species, 8005 TRUE waiting / FALSE not
void AoL_LegendSetWaiting(void)
{
    s32 i = AoL_WaitIndex(gSpecialVar_0x8004);
    if (i < 0)
        return;
    if (gSpecialVar_0x8005)
        FlagSet(FLAG_AOL_LEGEND_WAITING_0 + i);
    else
        FlagClear(FLAG_AOL_LEGEND_WAITING_0 + i);
}

static void Task_AoLSkippedBattle(u8 taskId)
{
    DestroyTask(taskId);
    ScriptContext_Enable();
}

// called first thing by the scripted wild/legendary battle setups: TRUE = no battle, the script carries on as won
bool32 AoL_LegendSkipBattleIfWaiting(void)
{
    s32 i = AoL_WaitIndex(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES));
    if (i < 0 || !FlagGet(FLAG_AOL_LEGEND_WAITING_0 + i))
        return FALSE;
    gBattleOutcome = B_OUTCOME_WON;
    CreateTask(Task_AoLSkippedBattle, 80);
    return TRUE;
}
