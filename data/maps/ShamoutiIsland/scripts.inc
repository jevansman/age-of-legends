@ Age of Legends: SHAMOUTI ISLAND in the ORANGE ISLANDS. You only come here on RED's
@ LAPRAS with RED and GOLD; the whole visit is the scene in data/scripts/age_of_legends_shamouti.inc.
@ The island is the south end of Route 104's beach (tools/four_regions/shamouti/build_shamouti.py).
ShamoutiIsland_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ShamoutiIsland_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, ShamoutiIsland_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ShamoutiIsland_OnFrame
	.byte 0

ShamoutiIsland_OnTransition:
	call AoL_EventScript_ShamoutiSetup
	end

ShamoutiIsland_OnWarp:
	map_script_2 VAR_TEMP_1, 1, AoL_EventScript_ShamoutiHidePlayer
	.2byte 0

ShamoutiIsland_OnFrame:
	map_script_2 VAR_TEMP_1, 1, AoL_EventScript_Shamouti
	.2byte 0
