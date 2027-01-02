#ifndef GUARD_BADGE_BOX_H
#define GUARD_BADGE_BOX_H

#include "main.h"

// Whose team photo it is (gPokemonStoragePtr->aolTeamPhotos). The World Tournament has one for each of its three stages.
enum
{
    TEAM_PHOTO_KANTO,
    TEAM_PHOTO_JOHTO,
    TEAM_PHOTO_HOENN,
    TEAM_PHOTO_SINNOH,
    TEAM_PHOTO_ARENA,
    TEAM_PHOTO_PALACE,
    TEAM_PHOTO_DOME,
};

void ShowBadgeBox(MainCallback callback);
void AoL_SaveTeamPhoto(u32 photo);
bool32 AoL_HasTeamPhoto(u32 photo);
void AoL_SaveStagePhoto(void);
void AoL_FindOldTeamPhotos(void);

#endif // GUARD_BADGE_BOX_H
