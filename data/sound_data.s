	.section .rodata

	.include "asm/macros.inc"
	.include "constants/constants.inc"

	.include "asm/macros/m4a.inc"
	.include "asm/macros/music_voice.inc"
	.include "include/config/general.h"
	.include "include/config/pokemon.h"
	.include "sound/voice_groups.inc"
	.include "sound/keysplit_tables.inc"
	.include "sound/programmable_wave_data.inc"
	.include "sound/music_player_table.inc"
	.include "sound/song_table.inc"
	.include "sound/direct_sound_data.inc"

@ Age of Legends, test 194: the theme song (one 2 MB sample) and the press start loop. They sit here and not in
@ direct_sound_data.inc because this file goes through the C preprocessor: the test ROM (make check) has no room for
@ the 2 MB sample, so there both names point at the short loop.
#if TESTING
	.align 2
DirectSoundWaveData_aol_theme::
DirectSoundWaveData_aol_title_loop::
	.incbin "sound/direct_sound_samples/aol_title_loop.bin"
#else
	.align 2
DirectSoundWaveData_aol_theme::
	.incbin "sound/direct_sound_samples/aol_theme.bin"

	.align 2
DirectSoundWaveData_aol_title_loop::
	.incbin "sound/direct_sound_samples/aol_title_loop.bin"
#endif

@ Age of Legends, 2 Jan 2027: the Azure Flute's call from Pokemon Legends: Arceus (the flute phrase only), 2.4 s at
@ 13379 Hz, played over the battle music as the player's own ARCEUS is called in
	.align 2
DirectSoundWaveData_aol_flute_call::
	.incbin "sound/direct_sound_samples/aol_flute_call.bin"

	.align 2
