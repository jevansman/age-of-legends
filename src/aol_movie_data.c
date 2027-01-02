#include "global.h"

// Age of Legends, test 194: the intro and credits "movies" src/aol_movie.c plays.
// Written by tools/aol194/credits_gba.py and intro_gba.py; do not edit by hand.
#if TESTING
// The test ROM (make check) has no room for the 1 MB of movie data and never plays it: a stream that stops at once.
const u8 gAoLMovieCreditsStream[] = {1};    // MV_STOP
const u32 gAoLMovieCreditsGfx[] = {0};
const u8 gAoLMovieIntroStream[] = {1};
const u32 gAoLMovieIntroGfx[] = {0};
#else
const u8 gAoLMovieCreditsStream[] = INCBIN_U8("data/aol_movie/credits.bin");
const u32 gAoLMovieCreditsGfx[] = INCBIN_U32("data/aol_movie/credits_gfx.bin");
const u8 gAoLMovieIntroStream[] = INCBIN_U8("data/aol_movie/intro.bin");
const u32 gAoLMovieIntroGfx[] = INCBIN_U32("data/aol_movie/intro_gfx.bin");
#endif
