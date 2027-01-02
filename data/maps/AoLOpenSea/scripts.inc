@ Age of Legends: the open sea off Route 128. You only come here straight up from the
@ Seafloor Cavern: you surface alone, surfing, at (AOL_SEA_PLAYER_X, AOL_SEA_PLAYER_Y), and the whole visit is
@ the scene in data/scripts/age_of_legends_open_sea.inc. The map is built by
@ tools/four_regions/open_sea/build_open_sea.py. Its one warp event, on the tile you surface on, is only
@ there so the debug menu can drop you in (open water is not a warp tile, so it never fires in play).
AoLOpenSea_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AoLOpenSea_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, AoLOpenSea_OnResume
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, AoLOpenSea_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, AoLOpenSea_OnFrame
	.byte 0

AoLOpenSea_OnTransition:
	special AoL_SeaReset
	call AoL_EventScript_OpenSeaSetup
	end

@ the swell, the wave crests and the two Wailords are sprites (src/aol_sea.c): started here, and put back here
@ after every battle
AoLOpenSea_OnResume:
	special AoL_SeaResume
	end

AoLOpenSea_OnWarp:
	map_script_2 VAR_TEMP_1, 1, AoL_EventScript_OpenSeaFacePlayer
	.2byte 0

AoLOpenSea_OnFrame:
	map_script_2 VAR_TEMP_1, 1, AoL_EventScript_OpenSea
	.2byte 0
