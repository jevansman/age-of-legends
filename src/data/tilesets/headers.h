#include "fieldmap.h"

// Whether a palette has a night version, located at ((x + 9) % 16).pal
#define SWAP_PAL(x) ((x) < NUM_PALS_IN_PRIMARY ? 1 << (x) : 1 << ((x) - NUM_PALS_IN_PRIMARY))

const struct Tileset gTileset_SecretBase =
{
    .isCompressed = FALSE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_SecretBase,
    .palettes = gTilesetPalettes_SecretBase,
    .metatiles = gMetatiles_SecretBasePrimary,
    .metatileAttributes = gMetatileAttributes_SecretBasePrimary,
    .callback = NULL,
};

const struct Tileset gTileset_SecretBaseRedCave =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SecretBaseRedCave,
    .palettes = gTilesetPalettes_SecretBaseRedCave,
    .metatiles = gMetatiles_SecretBaseSecondary,
    .metatileAttributes = gMetatileAttributes_SecretBaseSecondary,
    .callback = NULL,
};

const struct Tileset *const gTilesetPointer_SecretBase = &gTileset_SecretBase;
const struct Tileset *const gTilesetPointer_SecretBaseRedCave = &gTileset_SecretBaseRedCave;

#if !IS_FRLG

const struct Tileset gTileset_General =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_General,
    .palettes = gTilesetPalettes_General,
    .metatiles = gMetatiles_General,
    .metatileAttributes = gMetatileAttributes_General,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_Petalburg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Petalburg,
    .palettes = gTilesetPalettes_Petalburg,
    .metatiles = gMetatiles_Petalburg,
    .metatileAttributes = gMetatileAttributes_Petalburg,
    .callback = InitTilesetAnim_Petalburg,
};

const struct Tileset gTileset_Rustboro =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Rustboro,
    .palettes = gTilesetPalettes_Rustboro,
    .metatiles = gMetatiles_Rustboro,
    .metatileAttributes = gMetatileAttributes_Rustboro,
    .callback = InitTilesetAnim_Rustboro,
};

const struct Tileset gTileset_Dewford =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Dewford,
    .palettes = gTilesetPalettes_Dewford,
    .metatiles = gMetatiles_Dewford,
    .metatileAttributes = gMetatileAttributes_Dewford,
    .callback = InitTilesetAnim_Dewford,
};

const struct Tileset gTileset_Slateport =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Slateport,
    .palettes = gTilesetPalettes_Slateport,
    .metatiles = gMetatiles_Slateport,
    .metatileAttributes = gMetatileAttributes_Slateport,
    .callback = InitTilesetAnim_Slateport,
};

const struct Tileset gTileset_Mauville =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Mauville,
    .palettes = gTilesetPalettes_Mauville,
    .metatiles = gMetatiles_Mauville,
    .metatileAttributes = gMetatileAttributes_Mauville,
    .callback = InitTilesetAnim_Mauville,
};

const struct Tileset gTileset_Lavaridge =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Lavaridge,
    .palettes = gTilesetPalettes_Lavaridge,
    .metatiles = gMetatiles_Lavaridge,
    .metatileAttributes = gMetatileAttributes_Lavaridge,
    .callback = InitTilesetAnim_Lavaridge,
};

const struct Tileset gTileset_Fallarbor =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Fallarbor,
    .palettes = gTilesetPalettes_Fallarbor,
    .metatiles = gMetatiles_Fallarbor,
    .metatileAttributes = gMetatileAttributes_Fallarbor,
    .callback = InitTilesetAnim_Fallarbor,
};

const struct Tileset gTileset_Fortree =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Fortree,
    .palettes = gTilesetPalettes_Fortree,
    .metatiles = gMetatiles_Fortree,
    .metatileAttributes = gMetatileAttributes_Fortree,
    .callback = InitTilesetAnim_Fortree,
};

const struct Tileset gTileset_Lilycove =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Lilycove,
    .palettes = gTilesetPalettes_Lilycove,
    .metatiles = gMetatiles_Lilycove,
    .metatileAttributes = gMetatileAttributes_Lilycove,
    .callback = InitTilesetAnim_Lilycove,
};

const struct Tileset gTileset_Mossdeep =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Mossdeep,
    .palettes = gTilesetPalettes_Mossdeep,
    .metatiles = gMetatiles_Mossdeep,
    .metatileAttributes = gMetatileAttributes_Mossdeep,
    .callback = InitTilesetAnim_Mossdeep,
};

const struct Tileset gTileset_EverGrande =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EverGrande,
    .palettes = gTilesetPalettes_EverGrande,
    .metatiles = gMetatiles_EverGrande,
    .metatileAttributes = gMetatileAttributes_EverGrande,
    .callback = InitTilesetAnim_EverGrande,
};

const struct Tileset gTileset_Pacifidlog =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Pacifidlog,
    .palettes = gTilesetPalettes_Pacifidlog,
    .metatiles = gMetatiles_Pacifidlog,
    .metatileAttributes = gMetatileAttributes_Pacifidlog,
    .callback = InitTilesetAnim_Pacifidlog,
};

const struct Tileset gTileset_Sootopolis =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Sootopolis,
    .palettes = gTilesetPalettes_Sootopolis,
    .metatiles = gMetatiles_Sootopolis,
    .metatileAttributes = gMetatileAttributes_Sootopolis,
    .callback = InitTilesetAnim_Sootopolis,
};

const struct Tileset gTileset_BattleFrontierOutsideWest =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleFrontierOutsideWest,
    .palettes = gTilesetPalettes_BattleFrontierOutsideWest,
    .metatiles = gMetatiles_BattleFrontierOutsideWest,
    .metatileAttributes = gMetatileAttributes_BattleFrontierOutsideWest,
    .callback = InitTilesetAnim_BattleFrontierOutsideWest,
};

const struct Tileset gTileset_BattleFrontierOutsideEast =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleFrontierOutsideEast,
    .palettes = gTilesetPalettes_BattleFrontierOutsideEast,
    .metatiles = gMetatiles_BattleFrontierOutsideEast,
    .metatileAttributes = gMetatileAttributes_BattleFrontierOutsideEast,
    .callback = InitTilesetAnim_BattleFrontierOutsideEast,
};

const struct Tileset gTileset_Building =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_InsideBuilding,
    .palettes = gTilesetPalettes_InsideBuilding,
    .metatiles = gMetatiles_InsideBuilding,
    .metatileAttributes = gMetatileAttributes_InsideBuilding,
    .callback = InitTilesetAnim_Building,
};

const struct Tileset gTileset_Shop =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Shop,
    .palettes = gTilesetPalettes_Shop,
    .metatiles = gMetatiles_Shop,
    .metatileAttributes = gMetatileAttributes_Shop,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonCenter =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonCenter,
    .palettes = gTilesetPalettes_PokemonCenter,
    .metatiles = gMetatiles_PokemonCenter,
    .metatileAttributes = gMetatileAttributes_PokemonCenter,
    .callback = NULL,
};

const struct Tileset gTileset_Cave =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Cave,
    .palettes = gTilesetPalettes_Cave,
    .metatiles = gMetatiles_Cave,
    .metatileAttributes = gMetatileAttributes_Cave,
    .callback = InitTilesetAnim_Cave,
};

const struct Tileset gTileset_PokemonSchool =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonSchool,
    .palettes = gTilesetPalettes_PokemonSchool,
    .metatiles = gMetatiles_PokemonSchool,
    .metatileAttributes = gMetatileAttributes_PokemonSchool,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonFanClub =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonFanClub,
    .palettes = gTilesetPalettes_PokemonFanClub,
    .metatiles = gMetatiles_PokemonFanClub,
    .metatileAttributes = gMetatileAttributes_PokemonFanClub,
    .callback = NULL,
};

const struct Tileset gTileset_Unused1 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Unused1,
    .palettes = gTilesetPalettes_Unused1,
    .metatiles = gMetatiles_Unused1,
    .metatileAttributes = gMetatileAttributes_Unused1,
    .callback = NULL,
};

const struct Tileset gTileset_MeteorFalls =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MeteorFalls,
    .palettes = gTilesetPalettes_MeteorFalls,
    .metatiles = gMetatiles_MeteorFalls,
    .metatileAttributes = gMetatileAttributes_MeteorFalls,
    .callback = NULL,
};

const struct Tileset gTileset_OceanicMuseum =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_OceanicMuseum,
    .palettes = gTilesetPalettes_OceanicMuseum,
    .metatiles = gMetatiles_OceanicMuseum,
    .metatileAttributes = gMetatileAttributes_OceanicMuseum,
    .callback = NULL,
};

const struct Tileset gTileset_CableClub =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CableClub,
    .palettes = gTilesetPalettes_CableClub,
    .metatiles = gMetatiles_CableClub,
    .metatileAttributes = gMetatileAttributes_CableClub,
    .callback = NULL,
};

const struct Tileset gTileset_SeashoreHouse =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeashoreHouse,
    .palettes = gTilesetPalettes_SeashoreHouse,
    .metatiles = gMetatiles_SeashoreHouse,
    .metatileAttributes = gMetatileAttributes_SeashoreHouse,
    .callback = NULL,
};

const struct Tileset gTileset_PrettyPetalFlowerShop =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PrettyPetalFlowerShop,
    .palettes = gTilesetPalettes_PrettyPetalFlowerShop,
    .metatiles = gMetatiles_PrettyPetalFlowerShop,
    .metatileAttributes = gMetatileAttributes_PrettyPetalFlowerShop,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonDayCare =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonDayCare,
    .palettes = gTilesetPalettes_PokemonDayCare,
    .metatiles = gMetatiles_PokemonDayCare,
    .metatileAttributes = gMetatileAttributes_PokemonDayCare,
    .callback = NULL,
};

const struct Tileset gTileset_Facility =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Facility,
    .palettes = gTilesetPalettes_Facility,
    .metatiles = gMetatiles_Facility,
    .metatileAttributes = gMetatileAttributes_Facility,
    .callback = NULL,
};

const struct Tileset gTileset_BikeShop =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BikeShop,
    .palettes = gTilesetPalettes_BikeShop,
    .metatiles = gMetatiles_BikeShop,
    .metatileAttributes = gMetatileAttributes_BikeShop,
    .callback = InitTilesetAnim_BikeShop,
};

const struct Tileset gTileset_RusturfTunnel =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RusturfTunnel,
    .palettes = gTilesetPalettes_RusturfTunnel,
    .metatiles = gMetatiles_RusturfTunnel,
    .metatileAttributes = gMetatileAttributes_RusturfTunnel,
    .callback = NULL,
};

const struct Tileset gTileset_SecretBaseBrownCave =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SecretBaseBrownCave,
    .palettes = gTilesetPalettes_SecretBaseBrownCave,
    .metatiles = gMetatiles_SecretBaseSecondary,
    .metatileAttributes = gMetatileAttributes_SecretBaseSecondary,
    .callback = NULL,
};

const struct Tileset gTileset_SecretBaseTree =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SecretBaseTree,
    .palettes = gTilesetPalettes_SecretBaseTree,
    .metatiles = gMetatiles_SecretBaseSecondary,
    .metatileAttributes = gMetatileAttributes_SecretBaseSecondary,
    .callback = NULL,
};

const struct Tileset gTileset_SecretBaseShrub =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SecretBaseShrub,
    .palettes = gTilesetPalettes_SecretBaseShrub,
    .metatiles = gMetatiles_SecretBaseSecondary,
    .metatileAttributes = gMetatileAttributes_SecretBaseSecondary,
    .callback = NULL,
};

const struct Tileset gTileset_SecretBaseBlueCave =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SecretBaseBlueCave,
    .palettes = gTilesetPalettes_SecretBaseBlueCave,
    .metatiles = gMetatiles_SecretBaseSecondary,
    .metatileAttributes = gMetatileAttributes_SecretBaseSecondary,
    .callback = NULL,
};

const struct Tileset gTileset_SecretBaseYellowCave =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SecretBaseYellowCave,
    .palettes = gTilesetPalettes_SecretBaseYellowCave,
    .metatiles = gMetatiles_SecretBaseSecondary,
    .metatileAttributes = gMetatileAttributes_SecretBaseSecondary,
    .callback = NULL,
};

const struct Tileset gTileset_InsideOfTruck =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_InsideOfTruck,
    .palettes = gTilesetPalettes_InsideOfTruck,
    .metatiles = gMetatiles_InsideOfTruck,
    .metatileAttributes = gMetatileAttributes_InsideOfTruck,
    .callback = NULL,
};

const struct Tileset gTileset_Unused2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Unused2,
    .palettes = gTilesetPalettes_Unused2,
    .metatiles = gMetatiles_Unused2,
    .metatileAttributes = gMetatileAttributes_Unused2,
    .callback = NULL,
};

const struct Tileset gTileset_Contest =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Contest,
    .palettes = gTilesetPalettes_Contest,
    .metatiles = gMetatiles_Contest,
    .metatileAttributes = gMetatileAttributes_Contest,
    .callback = NULL,
};

const struct Tileset gTileset_LilycoveMuseum =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_LilycoveMuseum,
    .palettes = gTilesetPalettes_LilycoveMuseum,
    .metatiles = gMetatiles_LilycoveMuseum,
    .metatileAttributes = gMetatileAttributes_LilycoveMuseum,
    .callback = NULL,
};

const struct Tileset gTileset_BrendansMaysHouse =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BrendansMaysHouse,
    .palettes = gTilesetPalettes_BrendansMaysHouse,
    .metatiles = gMetatiles_BrendansMaysHouse,
    .metatileAttributes = gMetatileAttributes_BrendansMaysHouse,
    .callback = NULL,
};

const struct Tileset gTileset_Lab =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Lab,
    .palettes = gTilesetPalettes_Lab,
    .metatiles = gMetatiles_Lab,
    .metatileAttributes = gMetatileAttributes_Lab,
    .callback = NULL,
};

const struct Tileset gTileset_Underwater =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Underwater,
    .palettes = gTilesetPalettes_Underwater,
    .metatiles = gMetatiles_Underwater,
    .metatileAttributes = gMetatileAttributes_Underwater,
    .callback = InitTilesetAnim_Underwater,
};

const struct Tileset gTileset_PetalburgGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PetalburgGym,
    .palettes = gTilesetPalettes_PetalburgGym,
    .metatiles = gMetatiles_PetalburgGym,
    .metatileAttributes = gMetatileAttributes_PetalburgGym,
    .callback = NULL,
};

const struct Tileset gTileset_SootopolisGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SootopolisGym,
    .palettes = gTilesetPalettes_SootopolisGym,
    .metatiles = gMetatiles_SootopolisGym,
    .metatileAttributes = gMetatileAttributes_SootopolisGym,
    .callback = InitTilesetAnim_SootopolisGym,
};

const struct Tileset gTileset_GenericBuilding =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_GenericBuilding,
    .palettes = gTilesetPalettes_GenericBuilding,
    .metatiles = gMetatiles_GenericBuilding,
    .metatileAttributes = gMetatileAttributes_GenericBuilding,
    .callback = NULL,
};

const struct Tileset gTileset_MauvilleGameCorner =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MauvilleGameCorner,
    .palettes = gTilesetPalettes_MauvilleGameCorner,
    .metatiles = gMetatiles_MauvilleGameCorner,
    .metatileAttributes = gMetatileAttributes_MauvilleGameCorner,
    .callback = NULL,
};

const struct Tileset gTileset_RustboroGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RustboroGym,
    .palettes = gTilesetPalettes_RustboroGym,
    .metatiles = gMetatiles_RustboroGym,
    .metatileAttributes = gMetatileAttributes_RustboroGym,
    .callback = NULL,
};

const struct Tileset gTileset_DewfordGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_DewfordGym,
    .palettes = gTilesetPalettes_DewfordGym,
    .metatiles = gMetatiles_DewfordGym,
    .metatileAttributes = gMetatileAttributes_DewfordGym,
    .callback = NULL,
};

const struct Tileset gTileset_MauvilleGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MauvilleGym,
    .palettes = gTilesetPalettes_MauvilleGym,
    .metatiles = gMetatiles_MauvilleGym,
    .metatileAttributes = gMetatileAttributes_MauvilleGym,
    .callback = InitTilesetAnim_MauvilleGym,
};

const struct Tileset gTileset_LavaridgeGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_LavaridgeGym,
    .palettes = gTilesetPalettes_LavaridgeGym,
    .metatiles = gMetatiles_LavaridgeGym,
    .metatileAttributes = gMetatileAttributes_LavaridgeGym,
    .callback = NULL,
};

const struct Tileset gTileset_TrickHousePuzzle =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TrickHousePuzzle,
    .palettes = gTilesetPalettes_TrickHousePuzzle,
    .metatiles = gMetatiles_TrickHousePuzzle,
    .metatileAttributes = gMetatileAttributes_TrickHousePuzzle,
    .callback = NULL,
};

const struct Tileset gTileset_FortreeGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_FortreeGym,
    .palettes = gTilesetPalettes_FortreeGym,
    .metatiles = gMetatiles_FortreeGym,
    .metatileAttributes = gMetatileAttributes_FortreeGym,
    .callback = NULL,
};

const struct Tileset gTileset_MossdeepGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MossdeepGym,
    .palettes = gTilesetPalettes_MossdeepGym,
    .metatiles = gMetatiles_MossdeepGym,
    .metatileAttributes = gMetatileAttributes_MossdeepGym,
    .callback = NULL,
};

const struct Tileset gTileset_InsideShip =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_InsideShip,
    .palettes = gTilesetPalettes_InsideShip,
    .metatiles = gMetatiles_InsideShip,
    .metatileAttributes = gMetatileAttributes_InsideShip,
    .callback = NULL,
};

const struct Tileset gTileset_EliteFour =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EliteFour,
    .palettes = gTilesetPalettes_EliteFour,
    .metatiles = gMetatiles_EliteFour,
    .metatileAttributes = gMetatileAttributes_EliteFour,
    .callback = InitTilesetAnim_EliteFour,
};

const struct Tileset gTileset_BattleFrontier =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleFrontier,
    .palettes = gTilesetPalettes_BattleFrontier,
    .metatiles = gMetatiles_BattleFrontier,
    .metatileAttributes = gMetatileAttributes_BattleFrontier,
    .callback = NULL,
};

const struct Tileset gTileset_BattlePalace =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattlePalace,
    .palettes = gTilesetPalettes_BattlePalace,
    .metatiles = gMetatiles_BattlePalace,
    .metatileAttributes = gMetatileAttributes_BattlePalace,
    .callback = NULL,
};

const struct Tileset gTileset_BattleDome =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleDome,
    .palettes = gTilesetPalettes_BattleDome,
    .metatiles = gMetatiles_BattleDome,
    .metatileAttributes = gMetatileAttributes_BattleDome,
    .callback = InitTilesetAnim_BattleDome,
};

const struct Tileset gTileset_BattleFactory =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleFactory,
    .palettes = gTilesetPalettes_BattleFactory,
    .metatiles = gMetatiles_BattleFactory,
    .metatileAttributes = gMetatileAttributes_BattleFactory,
    .callback = NULL,
};

const struct Tileset gTileset_BattlePike =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattlePike,
    .palettes = gTilesetPalettes_BattlePike,
    .metatiles = gMetatiles_BattlePike,
    .metatileAttributes = gMetatileAttributes_BattlePike,
    .callback = NULL,
};

const struct Tileset gTileset_BattleArena =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleArena,
    .palettes = gTilesetPalettes_BattleArena,
    .metatiles = gMetatiles_BattleArena,
    .metatileAttributes = gMetatileAttributes_BattleArena,
    .callback = NULL,
};

const struct Tileset gTileset_BattlePyramid =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattlePyramid,
    .palettes = gTilesetPalettes_BattlePyramid,
    .metatiles = gMetatiles_BattlePyramid,
    .metatileAttributes = gMetatileAttributes_BattlePyramid,
    .callback = InitTilesetAnim_BattlePyramid,
};

const struct Tileset gTileset_MirageTower =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MirageTower,
    .palettes = gTilesetPalettes_MirageTower,
    .metatiles = gMetatiles_MirageTower,
    .metatileAttributes = gMetatileAttributes_MirageTower,
    .callback = NULL,
};

const struct Tileset gTileset_MossdeepGameCorner =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MossdeepGameCorner,
    .palettes = gTilesetPalettes_MossdeepGameCorner,
    .metatiles = gMetatiles_MossdeepGameCorner,
    .metatileAttributes = gMetatileAttributes_MossdeepGameCorner,
    .callback = NULL,
};

const struct Tileset gTileset_IslandHarbor =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_IslandHarbor,
    .palettes = gTilesetPalettes_IslandHarbor,
    .metatiles = gMetatiles_IslandHarbor,
    .metatileAttributes = gMetatileAttributes_IslandHarbor,
    .callback = NULL,
};

const struct Tileset gTileset_TrainerHill =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TrainerHill,
    .palettes = gTilesetPalettes_TrainerHill,
    .metatiles = gMetatiles_TrainerHill,
    .metatileAttributes = gMetatileAttributes_TrainerHill,
    .callback = NULL,
};

const struct Tileset gTileset_NavelRock =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_NavelRock,
    .palettes = gTilesetPalettes_NavelRock,
    .metatiles = gMetatiles_NavelRock,
    .metatileAttributes = gMetatileAttributes_NavelRock,
    .callback = NULL,
};

const struct Tileset gTileset_BattleFrontierRankingHall =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleFrontierRankingHall,
    .palettes = gTilesetPalettes_BattleFrontierRankingHall,
    .metatiles = gMetatiles_BattleFrontierRankingHall,
    .metatileAttributes = gMetatileAttributes_BattleFrontierRankingHall,
    .callback = NULL,
};

const struct Tileset gTileset_BattleTent =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleTent,
    .palettes = gTilesetPalettes_BattleTent,
    .metatiles = gMetatiles_BattleTent,
    .metatileAttributes = gMetatileAttributes_BattleTent,
    .callback = NULL,
};

const struct Tileset gTileset_MysteryEventsHouse =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MysteryEventsHouse,
    .palettes = gTilesetPalettes_MysteryEventsHouse,
    .metatiles = gMetatiles_MysteryEventsHouse,
    .metatileAttributes = gMetatileAttributes_MysteryEventsHouse,
    .callback = NULL,
};

const struct Tileset gTileset_UnionRoom =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_UnionRoom,
    .palettes = gTilesetPalettes_UnionRoom,
    .metatiles = gMetatiles_UnionRoom,
    .metatileAttributes = gMetatileAttributes_UnionRoom,
    .callback = NULL,
};

const struct Tileset gTileset_Jubilife =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Jubilife,
    .palettes = gTilesetPalettes_Jubilife,
    .metatiles = gMetatiles_Jubilife,
    .metatileAttributes = gMetatileAttributes_Jubilife,
    .callback = NULL,
};

const struct Tileset gTileset_Hearthome =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Hearthome,
    .palettes = gTilesetPalettes_Hearthome,
    .metatiles = gMetatiles_Hearthome,
    .metatileAttributes = gMetatileAttributes_Hearthome,
    .callback = NULL,
};

const struct Tileset gTileset_Celestic =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Celestic,
    .palettes = gTilesetPalettes_Celestic,
    .metatiles = gMetatiles_Celestic,
    .metatileAttributes = gMetatileAttributes_Celestic,
    .callback = InitTilesetAnim_Celestic,     // Age of Legends: the Mt. Coronet fog drifts
};

const struct Tileset gTileset_Veilstone =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Veilstone,
    .palettes = gTilesetPalettes_Veilstone,
    .metatiles = gMetatiles_Veilstone,
    .metatileAttributes = gMetatileAttributes_Veilstone,
    .callback = NULL,
};

const struct Tileset gTileset_Canalave =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Canalave,
    .palettes = gTilesetPalettes_Canalave,
    .metatiles = gMetatiles_Canalave,
    .metatileAttributes = gMetatileAttributes_Canalave,
    .callback = NULL,
};

const struct Tileset gTileset_Snowpoint =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Snowpoint,
    .palettes = gTilesetPalettes_Snowpoint,
    .metatiles = gMetatiles_Snowpoint,
    .metatileAttributes = gMetatileAttributes_Snowpoint,
    .callback = NULL,
};

const struct Tileset gTileset_Sunnyshore =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Sunnyshore,
    .palettes = gTilesetPalettes_Sunnyshore,
    .metatiles = gMetatiles_Sunnyshore,
    .metatileAttributes = gMetatileAttributes_Sunnyshore,
    .callback = NULL,
};

const struct Tileset gTileset_Valor =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Valor,
    .palettes = gTilesetPalettes_Valor,
    .metatiles = gMetatiles_Valor,
    .metatileAttributes = gMetatileAttributes_Valor,
    .callback = NULL,
};

const struct Tileset gTileset_Pasos =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Pasos,
    .palettes = gTilesetPalettes_Pasos,
    .metatiles = gMetatiles_Pasos,
    .metatileAttributes = gMetatileAttributes_Pasos,
    .callback = NULL,
};
#endif // !IS_FRLG
#if 1 // Four Regions: Kanto (FireRed) tilesets are part of every build

// FRLG tilesets
const struct Tileset gTileset_BuildingFrlg =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Building_Frlg,
    .palettes = gTilesetPalettes_Building_Frlg,
    .metatiles = gMetatiles_Building_Frlg,
    .metatileAttributes = gMetatileAttributes_Building_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_General_Frlg =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_General_Frlg,
    .palettes = gTilesetPalettes_General_Frlg,
    .metatiles = gMetatiles_General_Frlg,
    .metatileAttributes = gMetatileAttributes_General_Frlg,
    .callback = InitTilesetAnim_General_Frlg,
};

const struct Tileset gTileset_PalletTown =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PalletTown,
    .palettes = gTilesetPalettes_PalletTown,
    .metatiles = gMetatiles_PalletTown,
    .metatileAttributes = gMetatileAttributes_PalletTown,
    .callback = NULL,
};

const struct Tileset gTileset_ViridianCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ViridianCity,
    .palettes = gTilesetPalettes_ViridianCity,
    .metatiles = gMetatiles_ViridianCity,
    .metatileAttributes = gMetatileAttributes_ViridianCity,
    .callback = NULL,
};

const struct Tileset gTileset_PewterCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PewterCity,
    .palettes = gTilesetPalettes_PewterCity,
    .metatiles = gMetatiles_PewterCity,
    .metatileAttributes = gMetatileAttributes_PewterCity,
    .callback = NULL,
};

const struct Tileset gTileset_CeruleanCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CeruleanCity,
    .palettes = gTilesetPalettes_CeruleanCity,
    .metatiles = gMetatiles_CeruleanCity,
    .metatileAttributes = gMetatileAttributes_CeruleanCity,
    .callback = NULL,
};

const struct Tileset gTileset_LavenderTown =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_LavenderTown,
    .palettes = gTilesetPalettes_LavenderTown,
    .metatiles = gMetatiles_LavenderTown,
    .metatileAttributes = gMetatileAttributes_LavenderTown,
    .callback = NULL,
};

const struct Tileset gTileset_VermilionCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_VermilionCity,
    .palettes = gTilesetPalettes_VermilionCity,
    .metatiles = gMetatiles_VermilionCity,
    .metatileAttributes = gMetatileAttributes_VermilionCity,
    .callback = NULL,
};

const struct Tileset gTileset_CeladonCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CeladonCity,
    .palettes = gTilesetPalettes_CeladonCity,
    .metatiles = gMetatiles_CeladonCity,
    .metatileAttributes = gMetatileAttributes_CeladonCity,
    .callback = InitTilesetAnim_CeladonCity,
};

const struct Tileset gTileset_FuchsiaCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_FuchsiaCity,
    .palettes = gTilesetPalettes_FuchsiaCity,
    .metatiles = gMetatiles_FuchsiaCity,
    .metatileAttributes = gMetatileAttributes_FuchsiaCity,
    .callback = NULL,
};

const struct Tileset gTileset_CinnabarIsland =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CinnabarIsland,
    .palettes = gTilesetPalettes_CinnabarIsland,
    .metatiles = gMetatiles_CinnabarIsland,
    .metatileAttributes = gMetatileAttributes_CinnabarIsland,
    .callback = NULL,
};

const struct Tileset gTileset_IndigoPlateau =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_IndigoPlateau,
    .palettes = gTilesetPalettes_IndigoPlateau,
    .metatiles = gMetatiles_IndigoPlateau,
    .metatileAttributes = gMetatileAttributes_IndigoPlateau,
    .callback = NULL,
};

const struct Tileset gTileset_SaffronCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SaffronCity,
    .palettes = gTilesetPalettes_SaffronCity,
    .metatiles = gMetatiles_SaffronCity,
    .metatileAttributes = gMetatileAttributes_SaffronCity,
    .callback = NULL,
};

const struct Tileset gTileset_Mart =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Mart,
    .palettes = gTilesetPalettes_Mart,
    .metatiles = gMetatiles_Mart,
    .metatileAttributes = gMetatileAttributes_Mart,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonCenterFrlg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonCenter_Frlg,
    .palettes = gTilesetPalettes_PokemonCenter_Frlg,
    .metatiles = gMetatiles_PokemonCenter_Frlg,
    .metatileAttributes = gMetatileAttributes_PokemonCenter_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_Cave_Frlg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Cave_Frlg,
    .palettes = gTilesetPalettes_Cave_Frlg,
    .metatiles = gMetatiles_Cave_Frlg,
    .metatileAttributes = gMetatileAttributes_Cave_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_Museum =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Museum,
    .palettes = gTilesetPalettes_Museum,
    .metatiles = gMetatiles_Museum,
    .metatileAttributes = gMetatileAttributes_Museum,
    .callback = NULL,
};

const struct Tileset gTileset_CableClub_Frlg =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CableClub_Frlg,
    .palettes = gTilesetPalettes_CableClub_Frlg,
    .metatiles = gMetatiles_CableClub_Frlg,
    .metatileAttributes = gMetatileAttributes_CableClub_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_BikeShop_Frlg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BikeShop_Frlg,
    .palettes = gTilesetPalettes_BikeShop_Frlg,
    .metatiles = gMetatiles_BikeShop_Frlg,
    .metatileAttributes = gMetatileAttributes_BikeShop_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_GenericBuilding1 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_GenericBuilding1,
    .palettes = gTilesetPalettes_GenericBuilding1,
    .metatiles = gMetatiles_GenericBuilding1,
    .metatileAttributes = gMetatileAttributes_GenericBuilding1,
    .callback = NULL,
};

const struct Tileset gTileset_Lab_Frlg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Lab_Frlg,
    .palettes = gTilesetPalettes_Lab_Frlg,
    .metatiles = gMetatiles_Lab_Frlg,
    .metatileAttributes = gMetatileAttributes_Lab_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_FuchsiaGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_FuchsiaGym,
    .palettes = gTilesetPalettes_FuchsiaGym,
    .metatiles = gMetatiles_FuchsiaGym,
    .metatileAttributes = gMetatileAttributes_FuchsiaGym,
    .callback = NULL,
};

const struct Tileset gTileset_ViridianGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ViridianGym,
    .palettes = gTilesetPalettes_ViridianGym,
    .metatiles = gMetatiles_ViridianGym,
    .metatileAttributes = gMetatileAttributes_ViridianGym,
    .callback = NULL,
};

const struct Tileset gTileset_HoennBuilding =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HoennBuilding,
    .palettes = gTilesetPalettes_HoennBuilding,
    .metatiles = gMetatiles_HoennBuilding,
    .metatileAttributes = gMetatileAttributes_HoennBuilding,
    .callback = NULL,
};

const struct Tileset gTileset_GameCorner =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_GameCorner,
    .palettes = gTilesetPalettes_GameCorner,
    .metatiles = gMetatiles_GameCorner,
    .metatileAttributes = gMetatileAttributes_GameCorner,
    .callback = NULL,
};

const struct Tileset gTileset_PewterGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PewterGym,
    .palettes = gTilesetPalettes_PewterGym,
    .metatiles = gMetatiles_PewterGym,
    .metatileAttributes = gMetatileAttributes_PewterGym,
    .callback = NULL,
};

const struct Tileset gTileset_CeruleanGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CeruleanGym,
    .palettes = gTilesetPalettes_CeruleanGym,
    .metatiles = gMetatiles_CeruleanGym,
    .metatileAttributes = gMetatileAttributes_CeruleanGym,
    .callback = NULL,
};

const struct Tileset gTileset_VermilionGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_VermilionGym,
    .palettes = gTilesetPalettes_VermilionGym,
    .metatiles = gMetatiles_VermilionGym,
    .metatileAttributes = gMetatileAttributes_VermilionGym,
    .callback = InitTilesetAnim_VermilionGym,
};

const struct Tileset gTileset_CeladonGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CeladonGym,
    .palettes = gTilesetPalettes_CeladonGym,
    .metatiles = gMetatiles_CeladonGym,
    .metatileAttributes = gMetatileAttributes_CeladonGym,
    .callback = InitTilesetAnim_CeladonGym,
};

const struct Tileset gTileset_SaffronGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SaffronGym,
    .palettes = gTilesetPalettes_SaffronGym,
    .metatiles = gMetatiles_SaffronGym,
    .metatileAttributes = gMetatileAttributes_SaffronGym,
    .callback = NULL,
};

const struct Tileset gTileset_CinnabarGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CinnabarGym,
    .palettes = gTilesetPalettes_CinnabarGym,
    .metatiles = gMetatiles_CinnabarGym,
    .metatileAttributes = gMetatileAttributes_CinnabarGym,
    .callback = NULL,
};

const struct Tileset gTileset_SSAnne =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SSAnne,
    .palettes = gTilesetPalettes_SSAnne,
    .metatiles = gMetatiles_SSAnne,
    .metatileAttributes = gMetatileAttributes_SSAnne,
    .callback = NULL,
};

const struct Tileset gTileset_ViridianForest =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ViridianForest,
    .palettes = gTilesetPalettes_ViridianForest,
    .metatiles = gMetatiles_ViridianForest,
    .metatileAttributes = gMetatileAttributes_ViridianForest,
    .callback = NULL,
};

const struct Tileset gTileset_UnusedGatehouse1 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_UnusedGatehouse1,
    .palettes = gTilesetPalettes_UnusedGatehouse1,
    .metatiles = gMetatiles_UnusedGatehouse1,
    .metatileAttributes = gMetatileAttributes_UnusedGatehouse1,
    .callback = NULL,
};

const struct Tileset gTileset_RockTunnel =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RockTunnel,
    .palettes = gTilesetPalettes_RockTunnel,
    .metatiles = gMetatiles_RockTunnel,
    .metatileAttributes = gMetatileAttributes_RockTunnel,
    .callback = NULL,
};

const struct Tileset gTileset_DiglettsCave =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_DiglettsCave,
    .palettes = gTilesetPalettes_DiglettsCave,
    .metatiles = gMetatiles_DiglettsCave,
    .metatileAttributes = gMetatileAttributes_DiglettsCave,
    .callback = NULL,
};

const struct Tileset gTileset_SeafoamIslands =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeafoamIslands,
    .palettes = gTilesetPalettes_SeafoamIslands,
    .metatiles = gMetatiles_SeafoamIslands,
    .metatileAttributes = gMetatileAttributes_SeafoamIslands,
    .callback = NULL,
};

const struct Tileset gTileset_UnusedGatehouse2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_UnusedGatehouse2,
    .palettes = gTilesetPalettes_UnusedGatehouse2,
    .metatiles = gMetatiles_UnusedGatehouse2,
    .metatileAttributes = gMetatileAttributes_UnusedGatehouse2,
    .callback = NULL,
};

const struct Tileset gTileset_CeruleanCave =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CeruleanCave,
    .palettes = gTilesetPalettes_CeruleanCave,
    .metatiles = gMetatiles_CeruleanCave,
    .metatileAttributes = gMetatileAttributes_CeruleanCave,
    .callback = NULL,
};

const struct Tileset gTileset_DepartmentStore =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_DepartmentStore,
    .palettes = gTilesetPalettes_DepartmentStore,
    .metatiles = gMetatiles_DepartmentStore,
    .metatileAttributes = gMetatileAttributes_DepartmentStore,
    .callback = NULL,
};

const struct Tileset gTileset_GenericBuilding2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_GenericBuilding2,
    .palettes = gTilesetPalettes_GenericBuilding2,
    .metatiles = gMetatiles_GenericBuilding2,
    .metatileAttributes = gMetatileAttributes_GenericBuilding2,
    .callback = NULL,
};

const struct Tileset gTileset_PowerPlant =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PowerPlant,
    .palettes = gTilesetPalettes_PowerPlant,
    .metatiles = gMetatiles_PowerPlant,
    .metatileAttributes = gMetatileAttributes_PowerPlant,
    .callback = NULL,
};

const struct Tileset gTileset_SeaCottage =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeaCottage,
    .palettes = gTilesetPalettes_SeaCottage,
    .metatiles = gMetatiles_SeaCottage,
    .metatileAttributes = gMetatileAttributes_SeaCottage,
    .callback = NULL,
};

const struct Tileset gTileset_SilphCo =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Condominiums,
    .palettes = gTilesetPalettes_Condominiums,
    .metatiles = gMetatiles_SilphCo,
    .metatileAttributes = gMetatileAttributes_SilphCo,
    .callback = InitTilesetAnim_SilphCo,
};

const struct Tileset gTileset_UndergroundPath =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_UndergroundPath,
    .palettes = gTilesetPalettes_UndergroundPath,
    .metatiles = gMetatiles_UndergroundPath,
    .metatileAttributes = gMetatileAttributes_UndergroundPath,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonTower =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonTower,
    .palettes = gTilesetPalettes_PokemonTower,
    .metatiles = gMetatiles_PokemonTower,
    .metatileAttributes = gMetatileAttributes_PokemonTower,
    .callback = NULL,
};

const struct Tileset gTileset_SafariZoneBuilding =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SafariZoneBuilding,
    .palettes = gTilesetPalettes_SafariZoneBuilding,
    .metatiles = gMetatiles_SafariZoneBuilding,
    .metatileAttributes = gMetatileAttributes_SafariZoneBuilding,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonMansion =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonMansion,
    .palettes = gTilesetPalettes_PokemonMansion,
    .metatiles = gMetatiles_PokemonMansion,
    .metatileAttributes = gMetatileAttributes_PokemonMansion,
    .callback = NULL,
};

const struct Tileset gTileset_RestaurantHotel =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RestaurantHotel,
    .palettes = gTilesetPalettes_RestaurantHotel,
    .metatiles = gMetatiles_RestaurantHotel,
    .metatileAttributes = gMetatileAttributes_RestaurantHotel,
    .callback = NULL,
};

const struct Tileset gTileset_School =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_School,
    .palettes = gTilesetPalettes_School,
    .metatiles = gMetatiles_School,
    .metatileAttributes = gMetatileAttributes_School,
    .callback = NULL,
};

const struct Tileset gTileset_FanClubDaycare =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_FanClubDaycare,
    .palettes = gTilesetPalettes_FanClubDaycare,
    .metatiles = gMetatiles_FanClubDaycare,
    .metatileAttributes = gMetatileAttributes_FanClubDaycare,
    .callback = NULL,
};

const struct Tileset gTileset_Condominiums =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Condominiums,
    .palettes = gTilesetPalettes_Condominiums,
    .metatiles = gMetatiles_Condominiums,
    .metatileAttributes = gMetatileAttributes_Condominiums,
    .callback = NULL,
};

const struct Tileset gTileset_BurgledHouse =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BurgledHouse,
    .palettes = gTilesetPalettes_BurgledHouse,
    .metatiles = gMetatiles_BurgledHouse,
    .metatileAttributes = gMetatileAttributes_BurgledHouse,
    .callback = NULL,
};

const struct Tileset gTileset_MtEmber =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MtEmber,
    .palettes = gTilesetPalettes_MtEmber,
    .metatiles = gMetatiles_MtEmber,
    .metatileAttributes = gMetatileAttributes_MtEmber,
    .callback = InitTilesetAnim_MtEmber,
};

const struct Tileset gTileset_BerryForest =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BerryForest,
    .palettes = gTilesetPalettes_BerryForest,
    .metatiles = gMetatiles_BerryForest,
    .metatileAttributes = gMetatileAttributes_BerryForest,
    .callback = NULL,
};

const struct Tileset gTileset_NavelRock_Frlg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_NavelRock_Frlg,
    .palettes = gTilesetPalettes_NavelRock_Frlg,
    .metatiles = gMetatiles_NavelRock_Frlg,
    .metatileAttributes = gMetatileAttributes_NavelRock_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_TanobyRuins =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TanobyRuins,
    .palettes = gTilesetPalettes_TanobyRuins,
    .metatiles = gMetatiles_TanobyRuins,
    .metatileAttributes = gMetatileAttributes_TanobyRuins,
    .callback = NULL,
};

const struct Tileset gTileset_SeviiIslands123 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeviiIslands123,
    .palettes = gTilesetPalettes_SeviiIslands123,
    .metatiles = gMetatiles_SeviiIslands123,
    .metatileAttributes = gMetatileAttributes_SeviiIslands123,
    .callback = NULL,
};

const struct Tileset gTileset_SeviiIslands45 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeviiIslands45,
    .palettes = gTilesetPalettes_SeviiIslands45,
    .metatiles = gMetatiles_SeviiIslands45,
    .metatileAttributes = gMetatileAttributes_SeviiIslands45,
    .callback = NULL,
};

const struct Tileset gTileset_SeviiIslands67 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeviiIslands67,
    .palettes = gTilesetPalettes_SeviiIslands67,
    .metatiles = gMetatiles_SeviiIslands67,
    .metatileAttributes = gMetatileAttributes_SeviiIslands67,
    .callback = NULL,
};

const struct Tileset gTileset_TrainerTower =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TrainerTower,
    .palettes = gTilesetPalettes_TrainerTower,
    .metatiles = gMetatiles_TrainerTower,
    .metatileAttributes = gMetatileAttributes_TrainerTower,
    .callback = NULL,
};

const struct Tileset gTileset_IslandHarbor_Frlg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_IslandHarbor_Frlg,
    .palettes = gTilesetPalettes_IslandHarbor_Frlg,
    .metatiles = gMetatiles_IslandHarbor_Frlg,
    .metatileAttributes = gMetatileAttributes_IslandHarbor_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonLeague =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonLeague,
    .palettes = gTilesetPalettes_PokemonLeague,
    .metatiles = gMetatiles_PokemonLeague,
    .metatileAttributes = gMetatileAttributes_PokemonLeague,
    .callback = NULL,
};

const struct Tileset gTileset_HallOfFame =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HallOfFame,
    .palettes = gTilesetPalettes_HallOfFame,
    .metatiles = gMetatiles_HallOfFame,
    .metatileAttributes = gMetatileAttributes_HallOfFame,
    .callback = NULL,
};

#endif // IS_FRLG

// Proyecto Sinnoh: gimnasios de Pirita y Vetusta
const struct Tileset gTileset_OreburghGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_OreburghGym,
    .palettes = gTilesetPalettes_OreburghGym,
    .metatiles = gMetatiles_OreburghGym,
    .metatileAttributes = gMetatileAttributes_OreburghGym,
    .callback = NULL,
};

const struct Tileset gTileset_EternaGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EternaGym,
    .palettes = gTilesetPalettes_EternaGym,
    .metatiles = gMetatiles_EternaGym,
    .metatileAttributes = gMetatileAttributes_EternaGym,
    .callback = InitTilesetAnim_EternaGym,
};

const struct Tileset gTileset_HearthomeCityGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HearthomeCityGym,
    .palettes = gTilesetPalettes_HearthomeCityGym,
    .metatiles = gMetatiles_HearthomeCityGym,
    .metatileAttributes = gMetatileAttributes_HearthomeCityGym,
    .callback = NULL,
};

const struct Tileset gTileset_PastoriaCityGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PastoriaCityGym,
    .palettes = gTilesetPalettes_PastoriaCityGym,
    .metatiles = gMetatiles_PastoriaCityGym,
    .metatileAttributes = gMetatileAttributes_PastoriaCityGym,
    .callback = NULL,
};

const struct Tileset gTileset_CanalaveCityGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CanalaveCityGym,
    .palettes = gTilesetPalettes_CanalaveCityGym,
    .metatiles = gMetatiles_CanalaveCityGym,
    .metatileAttributes = gMetatileAttributes_CanalaveCityGym,
    .callback = NULL,
};

const struct Tileset gTileset_VeilstoneDepartmentStore =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_VeilstoneDepartmentStore,
    .palettes = gTilesetPalettes_VeilstoneDepartmentStore,
    .metatiles = gMetatiles_VeilstoneDepartmentStore,
    .metatileAttributes = gMetatileAttributes_VeilstoneDepartmentStore,
    .callback = NULL,
};

const struct Tileset gTileset_Church =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Church,
    .palettes = gTilesetPalettes_Church,
    .metatiles = gMetatiles_Church,
    .metatileAttributes = gMetatileAttributes_Church,
    .callback = NULL,
};

// Proyecto Sinnoh: Museo Minero de Pirita
const struct Tileset gTileset_OreburghMuseum =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_OreburghMuseum,
    .palettes = gTilesetPalettes_OreburghMuseum,
    .metatiles = gMetatiles_OreburghMuseum,
    .metatileAttributes = gMetatileAttributes_OreburghMuseum,
    .callback = NULL,
};

// Four Regions: Emerald's original Hoenn tilesets, used by Hoenn maps.
// Generated by restore_hoenn.py.

const struct Tileset gTileset_EmeraldBattleFrontier =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EmeraldBattleFrontier,
    .palettes = gTilesetPalettes_EmeraldBattleFrontier,
    .metatiles = gMetatiles_EmeraldBattleFrontier,
    .metatileAttributes = gMetatileAttributes_EmeraldBattleFrontier,
    .callback = NULL,
};

const struct Tileset gTileset_EmeraldBattleFrontierOutsideEast =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EmeraldBattleFrontierOutsideEast,
    .palettes = gTilesetPalettes_EmeraldBattleFrontierOutsideEast,
    .metatiles = gMetatiles_EmeraldBattleFrontierOutsideEast,
    .metatileAttributes = gMetatileAttributes_EmeraldBattleFrontierOutsideEast,
    .callback = InitTilesetAnim_BattleFrontierOutsideEast,
};

const struct Tileset gTileset_EmeraldBattleFrontierOutsideWest =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EmeraldBattleFrontierOutsideWest,
    .palettes = gTilesetPalettes_EmeraldBattleFrontierOutsideWest,
    .metatiles = gMetatiles_EmeraldBattleFrontierOutsideWest,
    .metatileAttributes = gMetatileAttributes_EmeraldBattleFrontierOutsideWest,
    .callback = InitTilesetAnim_BattleFrontierOutsideWest,
};

const struct Tileset gTileset_EmeraldBikeShop =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EmeraldBikeShop,
    .palettes = gTilesetPalettes_EmeraldBikeShop,
    .metatiles = gMetatiles_EmeraldBikeShop,
    .metatileAttributes = gMetatileAttributes_EmeraldBikeShop,
    .callback = InitTilesetAnim_BikeShop,
};

const struct Tileset gTileset_EmeraldBuilding =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_EmeraldBuilding,
    .palettes = gTilesetPalettes_EmeraldBuilding,
    .metatiles = gMetatiles_EmeraldBuilding,
    .metatileAttributes = gMetatileAttributes_EmeraldBuilding,
    .callback = InitTilesetAnim_Building,
};

const struct Tileset gTileset_EmeraldCave =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EmeraldCave,
    .palettes = gTilesetPalettes_EmeraldCave,
    .metatiles = gMetatiles_EmeraldCave,
    .metatileAttributes = gMetatileAttributes_EmeraldCave,
    .callback = InitTilesetAnim_Cave,
};

const struct Tileset gTileset_EmeraldEverGrande =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EmeraldEverGrande,
    .palettes = gTilesetPalettes_EmeraldEverGrande,
    .metatiles = gMetatiles_EmeraldEverGrande,
    .metatileAttributes = gMetatileAttributes_EmeraldEverGrande,
    .callback = InitTilesetAnim_EverGrande,
};

const struct Tileset gTileset_EmeraldFacility =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EmeraldFacility,
    .palettes = gTilesetPalettes_EmeraldFacility,
    .metatiles = gMetatiles_EmeraldFacility,
    .metatileAttributes = gMetatileAttributes_EmeraldFacility,
    .callback = NULL,
};

const struct Tileset gTileset_EmeraldFortree =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EmeraldFortree,
    .palettes = gTilesetPalettes_EmeraldFortree,
    .metatiles = gMetatiles_EmeraldFortree,
    .metatileAttributes = gMetatileAttributes_EmeraldFortree,
    .callback = InitTilesetAnim_Fortree,
};

const struct Tileset gTileset_EmeraldGeneral =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_EmeraldGeneral,
    .palettes = gTilesetPalettes_EmeraldGeneral,
    .metatiles = gMetatiles_EmeraldGeneral,
    .metatileAttributes = gMetatileAttributes_EmeraldGeneral,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_EmeraldGenericBuilding =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EmeraldGenericBuilding,
    .palettes = gTilesetPalettes_EmeraldGenericBuilding,
    .metatiles = gMetatiles_EmeraldGenericBuilding,
    .metatileAttributes = gMetatileAttributes_EmeraldGenericBuilding,
    .callback = NULL,
};

const struct Tileset gTileset_EmeraldLavaridge =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EmeraldLavaridge,
    .palettes = gTilesetPalettes_EmeraldLavaridge,
    .metatiles = gMetatiles_EmeraldLavaridge,
    .metatileAttributes = gMetatileAttributes_EmeraldLavaridge,
    .callback = InitTilesetAnim_Lavaridge,
};

const struct Tileset gTileset_EmeraldLilycove =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EmeraldLilycove,
    .palettes = gTilesetPalettes_EmeraldLilycove,
    .metatiles = gMetatiles_EmeraldLilycove,
    .metatileAttributes = gMetatileAttributes_EmeraldLilycove,
    .callback = InitTilesetAnim_Lilycove,
};

const struct Tileset gTileset_EmeraldLilycoveMuseum =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EmeraldLilycoveMuseum,
    .palettes = gTilesetPalettes_EmeraldLilycoveMuseum,
    .metatiles = gMetatiles_EmeraldLilycoveMuseum,
    .metatileAttributes = gMetatileAttributes_EmeraldLilycoveMuseum,
    .callback = NULL,
};

const struct Tileset gTileset_EmeraldMauville =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EmeraldMauville,
    .palettes = gTilesetPalettes_EmeraldMauville,
    .metatiles = gMetatiles_EmeraldMauville,
    .metatileAttributes = gMetatileAttributes_EmeraldMauville,
    .callback = InitTilesetAnim_Mauville,
};

const struct Tileset gTileset_EmeraldPetalburg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EmeraldPetalburg,
    .palettes = gTilesetPalettes_EmeraldPetalburg,
    .metatiles = gMetatiles_EmeraldPetalburg,
    .metatileAttributes = gMetatileAttributes_EmeraldPetalburg,
    .callback = InitTilesetAnim_Petalburg,
};

const struct Tileset gTileset_EmeraldRustboro =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EmeraldRustboro,
    .palettes = gTilesetPalettes_EmeraldRustboro,
    .metatiles = gMetatiles_EmeraldRustboro,
    .metatileAttributes = gMetatileAttributes_EmeraldRustboro,
    .callback = InitTilesetAnim_Rustboro,
};

const struct Tileset gTileset_EmeraldShop =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EmeraldShop,
    .palettes = gTilesetPalettes_EmeraldShop,
    .metatiles = gMetatiles_EmeraldShop,
    .metatileAttributes = gMetatileAttributes_EmeraldShop,
    .callback = NULL,
};

const struct Tileset gTileset_EmeraldSlateport =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EmeraldSlateport,
    .palettes = gTilesetPalettes_EmeraldSlateport,
    .metatiles = gMetatiles_EmeraldSlateport,
    .metatileAttributes = gMetatileAttributes_EmeraldSlateport,
    .callback = InitTilesetAnim_Slateport,
};

const struct Tileset gTileset_EmeraldSootopolis =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EmeraldSootopolis,
    .palettes = gTilesetPalettes_EmeraldSootopolis,
    .metatiles = gMetatiles_EmeraldSootopolis,
    .metatileAttributes = gMetatileAttributes_EmeraldSootopolis,
    .callback = NULL,
};


// Four Regions: Johto's tilesets from Pokemon Heart & Soul (convert_tilesets.py).

const struct Tileset gTileset_HnS_AzaleaTown =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_AzaleaTown,
    .palettes = gTilesetPalettes_HnS_AzaleaTown,
    .metatiles = gMetatiles_HnS_AzaleaTown,
    .metatileAttributes = gMetatileAttributes_HnS_AzaleaTown,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_AzaleaTown_Gym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_AzaleaTown_Gym,
    .palettes = gTilesetPalettes_HnS_AzaleaTown_Gym,
    .metatiles = gMetatiles_HnS_AzaleaTown_Gym,
    .metatileAttributes = gMetatileAttributes_HnS_AzaleaTown_Gym,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_Barn =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_Barn,
    .palettes = gTilesetPalettes_HnS_Barn,
    .metatiles = gMetatiles_HnS_Barn,
    .metatileAttributes = gMetatileAttributes_HnS_Barn,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_BellchimeTrail =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_BellchimeTrail,
    .palettes = gTilesetPalettes_HnS_BellchimeTrail,
    .metatiles = gMetatiles_HnS_BellchimeTrail,
    .metatileAttributes = gMetatileAttributes_HnS_BellchimeTrail,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_BikeShop =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_BikeShop,
    .palettes = gTilesetPalettes_HnS_BikeShop,
    .metatiles = gMetatiles_HnS_BikeShop,
    .metatileAttributes = gMetatileAttributes_HnS_BikeShop,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_Blackthorn =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_Blackthorn,
    .palettes = gTilesetPalettes_HnS_Blackthorn,
    .metatiles = gMetatiles_HnS_Blackthorn,
    .metatileAttributes = gMetatileAttributes_HnS_Blackthorn,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_BlackthornGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_BlackthornGym,
    .palettes = gTilesetPalettes_HnS_BlackthornGym,
    .metatiles = gMetatiles_HnS_BlackthornGym,
    .metatileAttributes = gMetatileAttributes_HnS_BlackthornGym,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_BurnedTower =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_BurnedTower,
    .palettes = gTilesetPalettes_HnS_BurnedTower,
    .metatiles = gMetatiles_HnS_BurnedTower,
    .metatileAttributes = gMetatileAttributes_HnS_BurnedTower,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_Cafe =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_Cafe,
    .palettes = gTilesetPalettes_HnS_Cafe,
    .metatiles = gMetatiles_HnS_Cafe,
    .metatileAttributes = gMetatileAttributes_HnS_Cafe,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_Cave_Default =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_Cave_Default,
    .palettes = gTilesetPalettes_HnS_Cave_Default,
    .metatiles = gMetatiles_HnS_Cave_Default,
    .metatileAttributes = gMetatileAttributes_HnS_Cave_Default,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_Cave_DragonsDen =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_Cave_DragonsDen,
    .palettes = gTilesetPalettes_HnS_Cave_DragonsDen,
    .metatiles = gMetatiles_HnS_Cave_DragonsDen,
    .metatileAttributes = gMetatileAttributes_HnS_Cave_DragonsDen,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_Cave_Gray =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_Cave_Gray,
    .palettes = gTilesetPalettes_HnS_Cave_Gray,
    .metatiles = gMetatiles_HnS_Cave_Gray,
    .metatileAttributes = gMetatileAttributes_HnS_Cave_Gray,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_Cave_Ice =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_Cave_Ice,
    .palettes = gTilesetPalettes_HnS_Cave_Ice,
    .metatiles = gMetatiles_HnS_Cave_Ice,
    .metatileAttributes = gMetatileAttributes_HnS_Cave_Ice,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_CherrygroveCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_CherrygroveCity,
    .palettes = gTilesetPalettes_HnS_CherrygroveCity,
    .metatiles = gMetatiles_HnS_CherrygroveCity,
    .metatileAttributes = gMetatileAttributes_HnS_CherrygroveCity,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_CianwoodCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_CianwoodCity,
    .palettes = gTilesetPalettes_HnS_CianwoodCity,
    .metatiles = gMetatiles_HnS_CianwoodCity,
    .metatileAttributes = gMetatileAttributes_HnS_CianwoodCity,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_CianwoodCity_Gym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_CianwoodCity_Gym,
    .palettes = gTilesetPalettes_HnS_CianwoodCity_Gym,
    .metatiles = gMetatiles_HnS_CianwoodCity_Gym,
    .metatileAttributes = gMetatileAttributes_HnS_CianwoodCity_Gym,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_DepartmentStore =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_DepartmentStore,
    .palettes = gTilesetPalettes_HnS_DepartmentStore,
    .metatiles = gMetatiles_HnS_DepartmentStore,
    .metatileAttributes = gMetatileAttributes_HnS_DepartmentStore,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_DragonsDen_Shrine =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_DragonsDen_Shrine,
    .palettes = gTilesetPalettes_HnS_DragonsDen_Shrine,
    .metatiles = gMetatiles_HnS_DragonsDen_Shrine,
    .metatileAttributes = gMetatileAttributes_HnS_DragonsDen_Shrine,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_EcruteakCity_Gym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_EcruteakCity_Gym,
    .palettes = gTilesetPalettes_HnS_EcruteakCity_Gym,
    .metatiles = gMetatiles_HnS_EcruteakCity_Gym,
    .metatileAttributes = gMetatileAttributes_HnS_EcruteakCity_Gym,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_EcruteakTheater =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_EcruteakTheater,
    .palettes = gTilesetPalettes_HnS_EcruteakTheater,
    .metatiles = gMetatiles_HnS_EcruteakTheater,
    .metatileAttributes = gMetatileAttributes_HnS_EcruteakTheater,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_Ecruteak_City =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_Ecruteak_City,
    .palettes = gTilesetPalettes_HnS_Ecruteak_City,
    .metatiles = gMetatiles_HnS_Ecruteak_City,
    .metatileAttributes = gMetatileAttributes_HnS_Ecruteak_City,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_GameCorner =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_GameCorner,
    .palettes = gTilesetPalettes_HnS_GameCorner,
    .metatiles = gMetatiles_HnS_GameCorner,
    .metatileAttributes = gMetatileAttributes_HnS_GameCorner,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_Gate_Standard =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_Gate_Standard,
    .palettes = gTilesetPalettes_HnS_Gate_Standard,
    .metatiles = gMetatiles_HnS_Gate_Standard,
    .metatileAttributes = gMetatileAttributes_HnS_Gate_Standard,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_Goldenrod =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_Goldenrod,
    .palettes = gTilesetPalettes_HnS_Goldenrod,
    .metatiles = gMetatiles_HnS_Goldenrod,
    .metatileAttributes = gMetatileAttributes_HnS_Goldenrod,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_GoldenrodCity_TrainStation =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_GoldenrodCity_TrainStation,
    .palettes = gTilesetPalettes_HnS_GoldenrodCity_TrainStation,
    .metatiles = gMetatiles_HnS_GoldenrodCity_TrainStation,
    .metatileAttributes = gMetatileAttributes_HnS_GoldenrodCity_TrainStation,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_GoldenrodUndergroundRocket =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_GoldenrodUndergroundRocket,
    .palettes = gTilesetPalettes_HnS_GoldenrodUndergroundRocket,
    .metatiles = gMetatiles_HnS_GoldenrodUndergroundRocket,
    .metatileAttributes = gMetatileAttributes_HnS_GoldenrodUndergroundRocket,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_GoldenrodUndergroundTunnel =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_GoldenrodUndergroundTunnel,
    .palettes = gTilesetPalettes_HnS_GoldenrodUndergroundTunnel,
    .metatiles = gMetatiles_HnS_GoldenrodUndergroundTunnel,
    .metatileAttributes = gMetatileAttributes_HnS_GoldenrodUndergroundTunnel,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_Goldenrod_Underground_Storage =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_Goldenrod_Underground_Storage,
    .palettes = gTilesetPalettes_HnS_Goldenrod_Underground_Storage,
    .metatiles = gMetatiles_HnS_Goldenrod_Underground_Storage,
    .metatileAttributes = gMetatileAttributes_HnS_Goldenrod_Underground_Storage,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_HallOfFame =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_HallOfFame,
    .palettes = gTilesetPalettes_HnS_HallOfFame,
    .metatiles = gMetatiles_HnS_HallOfFame,
    .metatileAttributes = gMetatileAttributes_HnS_HallOfFame,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_House_2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_House_2,
    .palettes = gTilesetPalettes_HnS_House_2,
    .metatiles = gMetatiles_HnS_House_2,
    .metatileAttributes = gMetatileAttributes_HnS_House_2,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_House_Lab =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_House_Lab,
    .palettes = gTilesetPalettes_HnS_House_Lab,
    .metatiles = gMetatiles_HnS_House_Lab,
    .metatileAttributes = gMetatileAttributes_HnS_House_Lab,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_IlexForest =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_IlexForest,
    .palettes = gTilesetPalettes_HnS_IlexForest,
    .metatiles = gMetatiles_HnS_IlexForest,
    .metatileAttributes = gMetatileAttributes_HnS_IlexForest,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_IndigoPlateau =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_IndigoPlateau,
    .palettes = gTilesetPalettes_HnS_IndigoPlateau,
    .metatiles = gMetatiles_HnS_IndigoPlateau,
    .metatileAttributes = gMetatileAttributes_HnS_IndigoPlateau,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_JohtoBikeShop =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_JohtoBikeShop,
    .palettes = gTilesetPalettes_HnS_JohtoBikeShop,
    .metatiles = gMetatiles_HnS_JohtoBikeShop,
    .metatileAttributes = gMetatileAttributes_HnS_JohtoBikeShop,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_JohtoMart =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_JohtoMart,
    .palettes = gTilesetPalettes_HnS_JohtoMart,
    .metatiles = gMetatiles_HnS_JohtoMart,
    .metatileAttributes = gMetatileAttributes_HnS_JohtoMart,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_Johto_Building =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_HnS_Johto_Building,
    .palettes = gTilesetPalettes_HnS_Johto_Building,
    .metatiles = gMetatiles_HnS_Johto_Building,
    .metatileAttributes = gMetatileAttributes_HnS_Johto_Building,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_Johto_General =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_HnS_Johto_General,
    .palettes = gTilesetPalettes_HnS_Johto_General,
    .metatiles = gMetatiles_HnS_Johto_General,
    .metatileAttributes = gMetatileAttributes_HnS_Johto_General,
    .callback = InitTilesetAnim_HnSJohtoGeneral,
};

const struct Tileset gTileset_HnS_Johto_NorthEast =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_HnS_Johto_NorthEast,
    .palettes = gTilesetPalettes_HnS_Johto_NorthEast,
    .metatiles = gMetatiles_HnS_Johto_NorthEast,
    .metatileAttributes = gMetatileAttributes_HnS_Johto_NorthEast,
    .callback = InitTilesetAnim_HnSJohtoGeneral,
};

const struct Tileset gTileset_HnS_Johto_NorthWest =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_HnS_Johto_NorthWest,
    .palettes = gTilesetPalettes_HnS_Johto_NorthWest,
    .metatiles = gMetatiles_HnS_Johto_NorthWest,
    .metatileAttributes = gMetatileAttributes_HnS_Johto_NorthWest,
    .callback = InitTilesetAnim_HnSJohtoGeneral,
};

const struct Tileset gTileset_HnS_Johto_South =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_HnS_Johto_South,
    .palettes = gTilesetPalettes_HnS_Johto_South,
    .metatiles = gMetatiles_HnS_Johto_South,
    .metatileAttributes = gMetatileAttributes_HnS_Johto_South,
    .callback = InitTilesetAnim_HnSJohtoGeneral,
};

const struct Tileset gTileset_HnS_Kanto_General =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_HnS_Kanto_General,
    .palettes = gTilesetPalettes_HnS_Kanto_General,
    .metatiles = gMetatiles_HnS_Kanto_General,
    .metatileAttributes = gMetatileAttributes_HnS_Kanto_General,
    .callback = InitTilesetAnim_HnSJohtoGeneral,
};

const struct Tileset gTileset_HnS_Kanto_PokemonCenter =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_Kanto_PokemonCenter,
    .palettes = gTilesetPalettes_HnS_Kanto_PokemonCenter,
    .metatiles = gMetatiles_HnS_Kanto_PokemonCenter,
    .metatileAttributes = gMetatileAttributes_HnS_Kanto_PokemonCenter,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_KurtsHouse =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_KurtsHouse,
    .palettes = gTilesetPalettes_HnS_KurtsHouse,
    .metatiles = gMetatiles_HnS_KurtsHouse,
    .metatileAttributes = gMetatileAttributes_HnS_KurtsHouse,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_Lighthouse =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_Lighthouse,
    .palettes = gTilesetPalettes_HnS_Lighthouse,
    .metatiles = gMetatiles_HnS_Lighthouse,
    .metatileAttributes = gMetatileAttributes_HnS_Lighthouse,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_MahoganyTown =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_MahoganyTown,
    .palettes = gTilesetPalettes_HnS_MahoganyTown,
    .metatiles = gMetatiles_HnS_MahoganyTown,
    .metatileAttributes = gMetatileAttributes_HnS_MahoganyTown,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_NationalPark =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_NationalPark,
    .palettes = gTilesetPalettes_HnS_NationalPark,
    .metatiles = gMetatiles_HnS_NationalPark,
    .metatileAttributes = gMetatileAttributes_HnS_NationalPark,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_NewBarkTown =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_NewBarkTown,
    .palettes = gTilesetPalettes_HnS_NewBarkTown,
    .metatiles = gMetatiles_HnS_NewBarkTown,
    .metatileAttributes = gMetatileAttributes_HnS_NewBarkTown,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_OlivineCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_OlivineCity,
    .palettes = gTilesetPalettes_HnS_OlivineCity,
    .metatiles = gMetatiles_HnS_OlivineCity,
    .metatileAttributes = gMetatileAttributes_HnS_OlivineCity,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_PlayersHouse =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_PlayersHouse,
    .palettes = gTilesetPalettes_HnS_PlayersHouse,
    .metatiles = gMetatiles_HnS_PlayersHouse,
    .metatileAttributes = gMetatileAttributes_HnS_PlayersHouse,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_PokemonCenter_White =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_PokemonCenter_White,
    .palettes = gTilesetPalettes_HnS_PokemonCenter_White,
    .metatiles = gMetatiles_HnS_PokemonCenter_White,
    .metatileAttributes = gMetatileAttributes_HnS_PokemonCenter_White,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_PokemonDayCare =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_PokemonDayCare,
    .palettes = gTilesetPalettes_HnS_PokemonDayCare,
    .metatiles = gMetatiles_HnS_PokemonDayCare,
    .metatileAttributes = gMetatileAttributes_HnS_PokemonDayCare,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_PokemonLeague =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_PokemonLeague,
    .palettes = gTilesetPalettes_HnS_PokemonLeague,
    .metatiles = gMetatiles_HnS_PokemonLeague,
    .metatileAttributes = gMetatileAttributes_HnS_PokemonLeague,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_PortIndoor =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_PortIndoor,
    .palettes = gTilesetPalettes_HnS_PortIndoor,
    .metatiles = gMetatiles_HnS_PortIndoor,
    .metatileAttributes = gMetatileAttributes_HnS_PortIndoor,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_PowerPlant_GeneratorRoom =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_PowerPlant_GeneratorRoom,
    .palettes = gTilesetPalettes_HnS_PowerPlant_GeneratorRoom,
    .metatiles = gMetatiles_HnS_PowerPlant_GeneratorRoom,
    .metatileAttributes = gMetatileAttributes_HnS_PowerPlant_GeneratorRoom,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_Route32 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_Route32,
    .palettes = gTilesetPalettes_HnS_Route32,
    .metatiles = gMetatiles_HnS_Route32,
    .metatileAttributes = gMetatileAttributes_HnS_Route32,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_Route38_Farmland =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_Route38_Farmland,
    .palettes = gTilesetPalettes_HnS_Route38_Farmland,
    .metatiles = gMetatiles_HnS_Route38_Farmland,
    .metatileAttributes = gMetatileAttributes_HnS_Route38_Farmland,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_RuinsOfAlphWriting =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_RuinsOfAlphWriting,
    .palettes = gTilesetPalettes_HnS_RuinsOfAlphWriting,
    .metatiles = gMetatiles_HnS_RuinsOfAlphWriting,
    .metatileAttributes = gMetatileAttributes_HnS_RuinsOfAlphWriting,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_RuinsOfAlph_B1F =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_RuinsOfAlph_B1F,
    .palettes = gTilesetPalettes_HnS_RuinsOfAlph_B1F,
    .metatiles = gMetatiles_HnS_RuinsOfAlph_B1F,
    .metatileAttributes = gMetatileAttributes_HnS_RuinsOfAlph_B1F,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_RuinsOfAlph_Outside =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_RuinsOfAlph_Outside,
    .palettes = gTilesetPalettes_HnS_RuinsOfAlph_Outside,
    .metatiles = gMetatiles_HnS_RuinsOfAlph_Outside,
    .metatileAttributes = gMetatileAttributes_HnS_RuinsOfAlph_Outside,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_SafariZoneJohto =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_SafariZoneJohto,
    .palettes = gTilesetPalettes_HnS_SafariZoneJohto,
    .metatiles = gMetatiles_HnS_SafariZoneJohto,
    .metatileAttributes = gMetatileAttributes_HnS_SafariZoneJohto,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_SafariZone_Entrance =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_SafariZone_Entrance,
    .palettes = gTilesetPalettes_HnS_SafariZone_Entrance,
    .metatiles = gMetatiles_HnS_SafariZone_Entrance,
    .metatileAttributes = gMetatileAttributes_HnS_SafariZone_Entrance,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_ShopRooftop =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_ShopRooftop,
    .palettes = gTilesetPalettes_HnS_ShopRooftop,
    .metatiles = gMetatiles_HnS_ShopRooftop,
    .metatileAttributes = gMetatileAttributes_HnS_ShopRooftop,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_SootopolisGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_SootopolisGym,
    .palettes = gTilesetPalettes_HnS_SootopolisGym,
    .metatiles = gMetatiles_HnS_SootopolisGym,
    .metatileAttributes = gMetatileAttributes_HnS_SootopolisGym,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_TrainerSchool =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_TrainerSchool,
    .palettes = gTilesetPalettes_HnS_TrainerSchool,
    .metatiles = gMetatiles_HnS_TrainerSchool,
    .metatileAttributes = gMetatileAttributes_HnS_TrainerSchool,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_VioletCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_VioletCity,
    .palettes = gTilesetPalettes_HnS_VioletCity,
    .metatiles = gMetatiles_HnS_VioletCity,
    .metatileAttributes = gMetatileAttributes_HnS_VioletCity,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_ViridianCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_ViridianCity,
    .palettes = gTilesetPalettes_HnS_ViridianCity,
    .metatiles = gMetatiles_HnS_ViridianCity,
    .metatileAttributes = gMetatileAttributes_HnS_ViridianCity,
    .callback = NULL,
};

const struct Tileset gTileset_HnS_WhirlIslands =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_WhirlIslands,
    .palettes = gTilesetPalettes_HnS_WhirlIslands,
    .metatiles = gMetatiles_HnS_WhirlIslands,
    .metatileAttributes = gMetatileAttributes_HnS_WhirlIslands,
    .callback = NULL,
};


// Age of Legends: Mt. Silver summit, the same tiles under snow
const struct Tileset gTileset_MtSilverPrimary =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_General_Frlg,
    .palettes = gTilesetPalettes_General_FrlgSnow,
    .metatiles = gMetatiles_General_Frlg,
    .metatileAttributes = gMetatileAttributes_General_Frlg,
    .callback = InitTilesetAnim_General_Frlg,
};

const struct Tileset gTileset_MtSilverSecondary =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeviiIslands123,
    .palettes = gTilesetPalettes_SeviiIslands123Snow,
    .metatiles = gMetatiles_SeviiIslands123,
    .metatileAttributes = gMetatileAttributes_SeviiIslands123,
    .callback = NULL,
};

const struct Tileset gTileset_SpearPillar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SpearPillar,
    .palettes = gTilesetPalettes_SpearPillar,
    .metatiles = gMetatiles_SpearPillar,
    .metatileAttributes = gMetatileAttributes_SpearPillar,
    .callback = NULL,
};

// Age of Legends: the two giant Wailords and Groudon's islet on the open sea off Route 128
// (tools/four_regions/open_sea/build_open_sea.py)
const struct Tileset gTileset_AoLOpenSea =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AoLOpenSea,
    .palettes = gTilesetPalettes_AoLOpenSea,
    .metatiles = gMetatiles_AoLOpenSea,
    .metatileAttributes = gMetatileAttributes_AoLOpenSea,
    .callback = NULL,
};

// Age of Legends test 110: Team Galactic's base in the Battle Zone. A copy of the Battle Frontier
// interior tileset with Galactic palettes, the G mats and the drill (tools/galactic/build_base.py).
const struct Tileset gTileset_AoLGalacticBase =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AoLGalacticBase,
    .palettes = gTilesetPalettes_AoLGalacticBase,
    .metatiles = gMetatiles_AoLGalacticBase,
    .metatileAttributes = gMetatileAttributes_AoLGalacticBase,
    .callback = NULL,
};

// Age of Legends test 135: Mt. Silver's snow tileset from Pokemon Heart & Soul (silver/import_silver.py).

const struct Tileset gTileset_HnS_MtSilverSnow =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_MtSilverSnow,
    .palettes = gTilesetPalettes_HnS_MtSilverSnow,
    .metatiles = gMetatiles_HnS_MtSilverSnow,
    .metatileAttributes = gMetatileAttributes_HnS_MtSilverSnow,
    .callback = NULL,
};

const struct Tileset gTileset_AoL_MtSilverCamp =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AoL_MtSilverCamp,
    .palettes = gTilesetPalettes_AoL_MtSilverCamp,
    .metatiles = gMetatiles_AoL_MtSilverCamp,
    .metatileAttributes = gMetatileAttributes_AoL_MtSilverCamp,
    .callback = NULL,
};

// Age of Legends, Chapter 4 replay: the lake caverns with Platinum's water
const struct Tileset gTileset_AoLLakeCavern =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AoLLakeCavern,
    .palettes = gTilesetPalettes_AoLLakeCavern,
    .metatiles = gMetatiles_AoLLakeCavern,
    .metatileAttributes = gMetatileAttributes_AoLLakeCavern,
    .callback = NULL,
};

const struct Tileset gTileset_AoL_FightAreaTower =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AoL_FightAreaTower,
    .palettes = gTilesetPalettes_AoL_FightAreaTower,
    .metatiles = gMetatiles_AoL_FightAreaTower,
    .metatileAttributes = gMetatileAttributes_AoL_FightAreaTower,
    .callback = NULL,
};

const struct Tileset gTileset_AoL_LilycoveTower =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AoL_LilycoveTower,
    .palettes = gTilesetPalettes_AoL_LilycoveTower,
    .metatiles = gMetatiles_AoL_LilycoveTower,
    .metatileAttributes = gMetatileAttributes_AoL_LilycoveTower,
    .callback = InitTilesetAnim_Lilycove,
};

const struct Tileset gTileset_AoL_GoldenrodWreck =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AoL_GoldenrodWreck,
    .palettes = gTilesetPalettes_AoL_GoldenrodWreck,
    .metatiles = gMetatiles_AoL_GoldenrodWreck,
    .metatileAttributes = gMetatileAttributes_AoL_GoldenrodWreck,
    .callback = NULL,
};

// Age of Legends test 164: the Palkia rift at the end of Seabreak Path (tools/aol164/palkia_rift.py)
const struct Tileset gTileset_AoL_PalkiaRift =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AoL_PalkiaRift,
    .palettes = gTilesetPalettes_AoL_PalkiaRift,
    .metatiles = gMetatiles_AoL_PalkiaRift,
    .metatileAttributes = gMetatileAttributes_AoL_PalkiaRift,
    .callback = NULL,
};

// Age of Legends test 165: inside Palkia's rift
const struct Tileset gTileset_AoL_SpaceRift =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AoL_SpaceRift,
    .palettes = gTilesetPalettes_AoL_SpaceRift,
    .metatiles = gMetatiles_AoL_SpaceRift,
    .metatileAttributes = gMetatileAttributes_AoL_SpaceRift,
    .callback = NULL,
};

// Age of Legends test 165: inside Dialga's rift
const struct Tileset gTileset_AoL_TimeRift =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AoL_TimeRift,
    .palettes = gTilesetPalettes_AoL_TimeRift,
    .metatiles = gMetatiles_AoL_TimeRift,
    .metatileAttributes = gMetatileAttributes_AoL_TimeRift,
    .callback = NULL,
};

// Age of Legends test 165: the Distortion World
const struct Tileset gTileset_AoL_Distortion =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AoL_Distortion,
    .palettes = gTilesetPalettes_AoL_Distortion,
    .metatiles = gMetatiles_AoL_Distortion,
    .metatileAttributes = gMetatileAttributes_AoL_Distortion,
    .callback = NULL,
};

// Age of Legends test 165: Celestic Town's ruins, a stone shrine
const struct Tileset gTileset_AoL_CelesticRuins =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AoL_CelesticRuins,
    .palettes = gTilesetPalettes_AoL_CelesticRuins,
    .metatiles = gMetatiles_AoL_CelesticRuins,
    .metatileAttributes = gMetatileAttributes_AoL_CelesticRuins,
    .callback = NULL,
};

// Age of Legends test 165: Turnback Cave as a temple
const struct Tileset gTileset_AoL_Turnback =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AoL_Turnback,
    .palettes = gTilesetPalettes_AoL_Turnback,
    .metatiles = gMetatiles_AoL_Turnback,
    .metatileAttributes = gMetatileAttributes_AoL_Turnback,
    .callback = NULL,
};

// Age of Legends test 165: Celestic ruins while Dialga's rift is open
const struct Tileset gTileset_AoL_CelesticRuinsRift =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AoL_CelesticRuinsRift,
    .palettes = gTilesetPalettes_AoL_CelesticRuinsRift,
    .metatiles = gMetatiles_AoL_CelesticRuinsRift,
    .metatileAttributes = gMetatileAttributes_AoL_CelesticRuinsRift,
    .callback = NULL,
};

// Age of Legends test 165: Spear Pillar long ago (inside Dialga's rift)
const struct Tileset gTileset_AoL_AncientSpearPillar =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AoL_AncientSpearPillar,
    .palettes = gTilesetPalettes_AoL_AncientSpearPillar,
    .metatiles = gMetatiles_AoL_AncientSpearPillar,
    .metatileAttributes = gMetatileAttributes_AoL_AncientSpearPillar,
    .callback = NULL,
};

// Age of Legends test 223: Sprout Tower's roof
const struct Tileset gTileset_AoL_SproutRoof =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HnS_PowerPlant_GeneratorRoom,
    .palettes = gTilesetPalettes_AoL_SproutRoof,
    .metatiles = gMetatiles_AoL_SproutRoof,
    .metatileAttributes = gMetatileAttributes_AoL_SproutRoof,
    .callback = NULL,
};

// Age of Legends test 165: Turnback Cave coming apart (Giratina's rift)
const struct Tileset gTileset_AoL_TurnbackRift =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AoL_TurnbackRift,
    .palettes = gTilesetPalettes_AoL_TurnbackRift,
    .metatiles = gMetatiles_AoL_TurnbackRift,
    .metatileAttributes = gMetatileAttributes_AoL_TurnbackRift,
    .callback = NULL,
};
