// Age of Legends: Hisuian lines follow where the Pokemon was caught, not where you are.
// - A Pokemon caught (met) in Sinnoh evolves into the Hisuian form anywhere; one met outside Sinnoh into the normal
//   form, even in Sinnoh. A Pokemon that is already a Hisuian form (Hisuian Growlithe, Zorua, Sneasel...) and the
//   lines that are Hisuian-only are Hisuian.
// - Its summary says "Hisuian" (src/pokemon_summary_screen.c).
// - Nuzlocke dupes clause: a Hisuian family counts apart from the normal one (bits in gPokemonStoragePtr).
// - The Pokedex still has one entry per species.
#include "global.h"
#include "aol_hisui.h"
#include "four_regions.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "region_map.h"
#include "regions.h"
#include "constants/species.h"

struct HisuiLine { u16 base; bool8 hisuiOnly; bool8 byForm; };

// byForm: the Hisuian line is its own wild form (its Hisuian-ness is the species itself)
static const struct HisuiLine sLines[] =
{
    { SPECIES_CYNDAQUIL, FALSE, FALSE },
    { SPECIES_GROWLITHE, FALSE, TRUE },
    { SPECIES_VOLTORB,   FALSE, TRUE },
    { SPECIES_QWILFISH,  FALSE, TRUE },
    { SPECIES_SNEASEL,   FALSE, TRUE },
    { SPECIES_ZORUA,     FALSE, TRUE },
    { SPECIES_BASCULIN,  FALSE, TRUE },
    { SPECIES_OSHAWOTT,  TRUE,  FALSE },
    { SPECIES_PETILIL,   TRUE,  FALSE },
    { SPECIES_RUFFLET,   TRUE,  FALSE },
    { SPECIES_GOOMY,     TRUE,  FALSE },
    { SPECIES_BERGMITE,  TRUE,  FALSE },
    { SPECIES_ROWLET,    TRUE,  FALSE },
};

static enum Species FamilyBase(enum Species species)
{
    enum Species pre;
    u32 guard = 0;
    species = GET_BASE_SPECIES_ID(species);
    while ((pre = GetSpeciesPreEvolution(species)) != SPECIES_NONE && guard++ < 4)
        species = GET_BASE_SPECIES_ID(pre);
    return species;
}

static s32 LineIndex(enum Species species)
{
    u32 i;
    enum Species base = FamilyBase(species);
    for (i = 0; i < ARRAY_COUNT(sLines); i++)
        if (sLines[i].base == base)
            return i;
    return -1;
}

static bool32 SpeciesIsHisuianForm(enum Species species)
{
#if P_HISUIAN_FORMS
    if (gSpeciesInfo[species].isHisuianForm)
        return TRUE;
#endif
    return species == SPECIES_BASCULIN_WHITE_STRIPED || species == SPECIES_SNEASLER || species == SPECIES_OVERQWIL
        || species == SPECIES_BASCULEGION_M || species == SPECIES_BASCULEGION_F;
}

static bool32 IsHisuian(enum Species species, bool32 sinnohOrigin)
{
    s32 line;
    if (SpeciesIsHisuianForm(species))
        return TRUE;
    line = LineIndex(species);
    if (line < 0 || sLines[line].byForm)
        return FALSE;
    return sLines[line].hisuiOnly || sinnohOrigin;
}

bool32 AoL_IsMonHisuian(struct Pokemon *mon)
{
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    return IsHisuian(species, GetMapSecRegion(GetMonData(mon, MON_DATA_MET_LOCATION)) == REGION_SINNOH);
}

// a wild Pokemon in battle: its met location isn't set yet, so where you are is where it's from
bool32 AoL_IsWildMonHisuian(struct Pokemon *mon)
{
    return IsHisuian(GetMonData(mon, MON_DATA_SPECIES), GetCurrentRegion() == REGION_SINNOH);
}

bool32 AoL_HisuiEvoAllowed(struct Pokemon *mon, enum Species target)
{
    if (!SpeciesIsHisuianForm(target))
        return TRUE;
    return mon == NULL || AoL_IsMonHisuian(mon);
}

// two bits per line: bit 2i = a normal one caught, bit 2i+1 = a Hisuian one caught
void AoL_HisuiNoteCaught(struct Pokemon *mon, bool32 wild)
{
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    s32 line = LineIndex(species);
    bool32 h;
    if (line < 0)
        return;
    h = wild ? AoL_IsWildMonHisuian(mon) : AoL_IsMonHisuian(mon);
    gPokemonStoragePtr->aolHisuiFamilies |= 1u << (line * 2 + (h ? 1 : 0));
}

s32 AoL_HisuiFamilyCaught(enum Species species, bool32 hisuian)
{
    s32 line = LineIndex(species);
    u32 bits;
    if (line < 0)
        return -1;
    bits = (gPokemonStoragePtr->aolHisuiFamilies >> (line * 2)) & 3;
    if (bits == 0)
        return -1;   // nothing recorded (a save from before this): the Pokedex decides, as before
    return (bits >> (hisuian ? 1 : 0)) & 1;
}
