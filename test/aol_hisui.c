#include "global.h"
#include "aol_hisui.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "constants/region_map_sections.h"
#include "test/test.h"

// Weekend playtest: Hisuian lines follow where the Pokemon was caught, its summary says
// Hisuian, and a Hisuian family isn't a dupe of the normal one.

static enum Species EvolveFrom(enum Species species, u32 level, u32 metLocation)
{
    struct Pokemon mon;
    CreateMon(&mon, species, level, 0, OTID_STRUCT_PRESET(0));
    SetMonData(&mon, MON_DATA_MET_LOCATION, &metLocation);
    return GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO);
}

TEST("AoL Quilava caught in Sinnoh becomes Hisuian Typhlosion, one caught in Kanto the normal one")
{
    EXPECT_EQ(EvolveFrom(SPECIES_QUILAVA, 40, MAPSEC_ROUTE_201), SPECIES_TYPHLOSION_HISUI);
    EXPECT_EQ(EvolveFrom(SPECIES_QUILAVA, 40, MAPSEC_PALLET_TOWN), SPECIES_TYPHLOSION);
}

TEST("AoL Hisuian-only lines and Hisuian forms evolve Hisuian wherever they were caught")
{
    EXPECT_EQ(EvolveFrom(SPECIES_RUFFLET, 60, MAPSEC_PALLET_TOWN), SPECIES_BRAVIARY_HISUI);
    EXPECT_EQ(EvolveFrom(SPECIES_DEWOTT, 40, MAPSEC_NEW_BARK_TOWN), SPECIES_SAMUROTT_HISUI);
    EXPECT_EQ(EvolveFrom(SPECIES_ZORUA_HISUI, 35, MAPSEC_PALLET_TOWN), SPECIES_ZOROARK_HISUI);
}

TEST("AoL summary: Sinnoh-caught Cyndaquil and Hisuian forms are Hisuian, a Kanto Cyndaquil isn't")
{
    struct Pokemon mon;
    u32 loc;
    CreateMon(&mon, SPECIES_CYNDAQUIL, 5, 0, OTID_STRUCT_PRESET(0));
    loc = MAPSEC_ROUTE_201; SetMonData(&mon, MON_DATA_MET_LOCATION, &loc);
    EXPECT(AoL_IsMonHisuian(&mon));
    loc = MAPSEC_PALLET_TOWN; SetMonData(&mon, MON_DATA_MET_LOCATION, &loc);
    EXPECT(!AoL_IsMonHisuian(&mon));
    CreateMon(&mon, SPECIES_SNEASEL_HISUI, 5, 0, OTID_STRUCT_PRESET(0));
    EXPECT(AoL_IsMonHisuian(&mon));
    CreateMon(&mon, SPECIES_SNEASEL, 5, 0, OTID_STRUCT_PRESET(0));
    loc = MAPSEC_ROUTE_201; SetMonData(&mon, MON_DATA_MET_LOCATION, &loc);
    EXPECT(!AoL_IsMonHisuian(&mon));
}

TEST("AoL dupes clause: a Hisuian Sneasel family and a normal Sneasel family are counted apart")
{
    struct Pokemon mon;
    gPokemonStoragePtr->aolHisuiFamilies = 0;
    EXPECT_EQ(AoL_HisuiFamilyCaught(SPECIES_SNEASEL, FALSE), -1);
    CreateMon(&mon, SPECIES_SNEASEL_HISUI, 5, 0, OTID_STRUCT_PRESET(0));
    AoL_HisuiNoteCaught(&mon, FALSE);
    EXPECT_EQ(AoL_HisuiFamilyCaught(SPECIES_WEAVILE, TRUE), TRUE);
    EXPECT_EQ(AoL_HisuiFamilyCaught(SPECIES_SNEASEL, FALSE), FALSE);
    EXPECT_EQ(AoL_HisuiFamilyCaught(SPECIES_SNEASLER, TRUE), TRUE);
    gPokemonStoragePtr->aolHisuiFamilies = 0;
}
