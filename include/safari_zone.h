#ifndef GUARD_SAFARI_ZONE_H
#define GUARD_SAFARI_ZONE_H

extern u8 gNumSafariBalls;
extern u16 gSafariZoneStepCounter;

bool32 GetSafariZoneFlag(void);
void SetSafariZoneFlag(void);
void ResetSafariZoneFlag(void);

void EnterSafariMode(void);
void ExitSafariMode(void);

bool8 SafariZoneTakeStep(void);
void SafariZoneRetirePrompt(void);

void CB2_EndSafariBattle(void);

struct Pokeblock *SafariZoneGetActivePokeblock(void);

// Age of Legends test 207: every Safari Zone uses Kanto's Bait and Rock ( (design note)
// Safari Zone"). Hoenn's Pokeblock and Go Near options needed the Pokeblock Case, which isn't in this game.
void AoL_FillFeeder(void);

#endif // GUARD_SAFARI_ZONE_H
