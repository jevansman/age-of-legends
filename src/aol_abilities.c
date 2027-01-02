// Age of Legends test 140: "Every Legendary and Mythical Pokemon must have
// all of its listed abilities active simultaneously." The species' main ability is its first one (in all three
// ability slots in src/data/pokemon/species_info); this table holds the others that work at the same time.
// The battle engine reads them through GetBattlerAbilities / BattlerHasAbility / ABILITY_MATCH (src/battle_util.c).
#include "global.h"
#include "aol_abilities.h"
#include "constants/abilities.h"
#include "constants/species.h"

static const struct
{
    u16 species;
    enum Ability extra[AOL_MAX_EXTRA_ABILITIES];
} sAoLExtraAbilities[] =
{
    // Kanto
    { SPECIES_ARTICUNO,          { ABILITY_SNOW_CLOAK } },
    { SPECIES_ZAPDOS,            { ABILITY_STATIC } },
    { SPECIES_MOLTRES,           { ABILITY_FLAME_BODY } },
    { SPECIES_MEWTWO,            { ABILITY_UNNERVE, ABILITY_STEADFAST, ABILITY_INSOMNIA } },
    { SPECIES_MEWTWO_ARMORED,    { ABILITY_UNNERVE } }, // test 141: the armour holds back Steadfast and Insomnia
    { SPECIES_PIKACHU_SINNOH,    { ABILITY_LIGHTNING_ROD } }, // test 144: Ash's World Tournament Pikachu (Static + Lightning Rod)
    // Johto
    { SPECIES_RAIKOU,            { ABILITY_INNER_FOCUS } },
    { SPECIES_ENTEI,             { ABILITY_INNER_FOCUS } },
    { SPECIES_SUICUNE,           { ABILITY_INNER_FOCUS } },
    { SPECIES_LUGIA,             { ABILITY_MULTISCALE } },
    { SPECIES_HO_OH,             { ABILITY_REGENERATOR } },
    // Hoenn
    { SPECIES_REGIROCK,          { ABILITY_STURDY } },
    { SPECIES_REGICE,            { ABILITY_ICE_BODY } },
    { SPECIES_REGISTEEL,         { ABILITY_LIGHT_METAL } },
    // Sinnoh
    { SPECIES_DIALGA,            { ABILITY_TELEPATHY } },
    { SPECIES_DIALGA_ORIGIN,     { ABILITY_TELEPATHY } },
    { SPECIES_PALKIA,            { ABILITY_TELEPATHY } },
    { SPECIES_PALKIA_ORIGIN,     { ABILITY_TELEPATHY } },
    { SPECIES_GIRATINA_ALTERED,  { ABILITY_TELEPATHY, ABILITY_LEVITATE } },
    { SPECIES_GIRATINA_ORIGIN,   { ABILITY_TELEPATHY, ABILITY_LEVITATE } },
    { SPECIES_SHAYMIN_LAND,      { ABILITY_SERENE_GRACE } },
    { SPECIES_SHAYMIN_SKY,       { ABILITY_SERENE_GRACE } },
};

static s32 FindEntry(enum Species species)
{
    for (u32 i = 0; i < ARRAY_COUNT(sAoLExtraAbilities); i++)
    {
        if (sAoLExtraAbilities[i].species == species)
            return i;
    }
    return -1;
}

u32 AoL_GetSpeciesExtraAbilities(enum Species species, enum Ability *out)
{
    s32 i = FindEntry(species);
    u32 n = 0;

    if (i < 0)
        return 0;
    for (u32 j = 0; j < AOL_MAX_EXTRA_ABILITIES; j++)
    {
        if (sAoLExtraAbilities[i].extra[j] != ABILITY_NONE)
            out[n++] = sAoLExtraAbilities[i].extra[j];
    }
    return n;
}

bool32 AoL_SpeciesHasExtraAbilities(enum Species species)
{
    return FindEntry(species) >= 0;
}

bool32 AoL_SpeciesHasExtraAbility(enum Species species, enum Ability ability)
{
    s32 i = FindEntry(species);

    if (i < 0 || ability == ABILITY_NONE)
        return FALSE;
    for (u32 j = 0; j < AOL_MAX_EXTRA_ABILITIES; j++)
    {
        if (sAoLExtraAbilities[i].extra[j] == ability)
            return TRUE;
    }
    return FALSE;
}

// Every species whose stats or abilities the 14 Dec handover set. Party Pokemon of these species get their
// stats worked out again on map load, so ones caught before test 140 pick up the new numbers straight away.
static const u16 sAoLHandoverSpecies[] =
{
    SPECIES_ARTICUNO, SPECIES_ZAPDOS, SPECIES_MOLTRES, SPECIES_MEWTWO, SPECIES_MEW,
    SPECIES_RAIKOU, SPECIES_ENTEI, SPECIES_SUICUNE, SPECIES_LUGIA, SPECIES_HO_OH, SPECIES_CELEBI,
    SPECIES_REGIROCK, SPECIES_REGICE, SPECIES_REGISTEEL, SPECIES_LATIAS, SPECIES_LATIOS,
    SPECIES_GROUDON, SPECIES_KYOGRE, SPECIES_RAYQUAZA, SPECIES_JIRACHI,
    SPECIES_DEOXYS_NORMAL, SPECIES_DEOXYS_ATTACK, SPECIES_DEOXYS_DEFENSE, SPECIES_DEOXYS_SPEED,
    SPECIES_UXIE, SPECIES_MESPRIT, SPECIES_AZELF,
    SPECIES_DIALGA, SPECIES_DIALGA_ORIGIN, SPECIES_PALKIA, SPECIES_PALKIA_ORIGIN,
    SPECIES_GIRATINA_ALTERED, SPECIES_GIRATINA_ORIGIN, SPECIES_REGIGIGAS, SPECIES_CRESSELIA,
    SPECIES_PHIONE, SPECIES_MANAPHY, SPECIES_DARKRAI, SPECIES_SHAYMIN_LAND, SPECIES_SHAYMIN_SKY,
};

bool32 AoL_IsHandoverLegend(enum Species species)
{
    for (u32 i = 0; i < ARRAY_COUNT(sAoLHandoverSpecies); i++)
    {
        if (sAoLHandoverSpecies[i] == species)
            return TRUE;
    }
    return FALSE;
}

// the author: perfect IVs (31 in every stat) for these legends only, every form included.
static const u16 sAoLPerfectIVSpecies[] =
{
    SPECIES_KYOGRE, SPECIES_GROUDON, SPECIES_RAYQUAZA,
    SPECIES_DIALGA, SPECIES_DIALGA_ORIGIN, SPECIES_PALKIA, SPECIES_PALKIA_ORIGIN,
    SPECIES_GIRATINA_ALTERED, SPECIES_GIRATINA_ORIGIN,
    SPECIES_HO_OH, SPECIES_REGIGIGAS, SPECIES_MEWTWO, SPECIES_MEWTWO_ARMORED, SPECIES_MEW, SPECIES_JIRACHI,
};

bool32 AoL_HasPerfectIVs(enum Species species)
{
    if (species == SPECIES_ARCEUS_NORMAL || (species >= SPECIES_ARCEUS_FIGHTING && species <= SPECIES_ARCEUS_FAIRY))
        return TRUE;
    for (u32 i = 0; i < ARRAY_COUNT(sAoLPerfectIVSpecies); i++)
    {
        if (sAoLPerfectIVSpecies[i] == species)
            return TRUE;
    }
    return FALSE;
}
