#ifndef GUARD_AOL_MOVIE_H
#define GUARD_AOL_MOVIE_H

// Age of Legends, test 194: the intro and the credits as "display list movies".
// tools/aol194/ writes, frame by frame, what the
// GBA should show: sprites and their motion, tiles, palettes, BG scroll, blending, the sky. src/aol_movie.c plays it.

// Test 200: FALSE = the copyright screen goes straight into the intro. TRUE = the engine's pret x RHH splash plays in between, as in tests 194-199.
#define AOL_ENGINE_SPLASH FALSE

void CB2_AoLIntro(void);            // boot: after the copyright screen (and the pret x RHH splash, if AOL_ENGINE_SPLASH), before the press start screen
void CB2_AoLCredits(void);          // after the World Tournament's Hall of Fame (was the FireRed credits)

#endif // GUARD_AOL_MOVIE_H
