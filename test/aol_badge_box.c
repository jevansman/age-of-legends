#include "global.h"
#include "badge_box.h"
#include "event_data.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "test/test.h"

TEST("AoL Badge Box: a team photo keeps the team in order, with its shinies, and leaves out Eggs")
{
    struct AoLPhotoMon *team = gPokemonStoragePtr->aolTeamPhotos[TEAM_PHOTO_JOHTO];
    bool32 egg = TRUE, shiny = TRUE;

    ZeroPlayerPartyMons();
    memset(gPokemonStoragePtr->aolTeamPhotos, 0, sizeof(gPokemonStoragePtr->aolTeamPhotos));
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_DRAGONITE, 64, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gParties[B_TRAINER_PLAYER][1], SPECIES_TOGEPI, 5, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_IS_EGG, &egg);
    CreateMon(&gParties[B_TRAINER_PLAYER][2], SPECIES_GYARADOS, 64, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_IS_SHINY, &shiny);

    EXPECT(!AoL_HasTeamPhoto(TEAM_PHOTO_JOHTO));
    AoL_SaveTeamPhoto(TEAM_PHOTO_JOHTO);
    EXPECT(AoL_HasTeamPhoto(TEAM_PHOTO_JOHTO));
    EXPECT(!AoL_HasTeamPhoto(TEAM_PHOTO_KANTO));
    EXPECT(!AoL_HasTeamPhoto(TEAM_PHOTO_HOENN));
    EXPECT_EQ((u32)team[0].species, SPECIES_DRAGONITE);
    EXPECT_EQ((u32)team[1].species, SPECIES_GYARADOS);
    EXPECT_EQ((u32)team[1].isShiny, TRUE);
    EXPECT_EQ((u32)team[2].species, SPECIES_NONE);
}

TEST("AoL Badge Box: each stage of the World Tournament has its own photo, and a new try replaces it")
{
    u32 rounds = 0, photo = 0;

    PARAMETRIZE { rounds = 0; photo = TEAM_PHOTO_ARENA; }
    PARAMETRIZE { rounds = 4; photo = TEAM_PHOTO_PALACE; }
    PARAMETRIZE { rounds = 8; photo = TEAM_PHOTO_DOME; }

    ZeroPlayerPartyMons();
    memset(gPokemonStoragePtr->aolTeamPhotos, 0, sizeof(gPokemonStoragePtr->aolTeamPhotos));
    VarSet(VAR_AOL_WT, rounds);
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_STARMIE, 100, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gParties[B_TRAINER_PLAYER][1], SPECIES_BLISSEY, 100, 0, OTID_STRUCT_PLAYER_ID);
    AoL_SaveStagePhoto();
    EXPECT_EQ((u32)gPokemonStoragePtr->aolTeamPhotos[photo][1].species, SPECIES_BLISSEY);

    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_TYRANITAR, 100, 0, OTID_STRUCT_PLAYER_ID);
    AoL_SaveStagePhoto();
    EXPECT_EQ((u32)gPokemonStoragePtr->aolTeamPhotos[photo][0].species, SPECIES_TYRANITAR);
    EXPECT_EQ((u32)gPokemonStoragePtr->aolTeamPhotos[photo][1].species, SPECIES_NONE);
    for (u32 i = 0; i < AOL_TEAM_PHOTOS_COUNT; i++)
        EXPECT_EQ(AoL_HasTeamPhoto(i), i == photo);
    VarSet(VAR_AOL_WT, 0);
}
