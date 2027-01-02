AoL_SpaceRift_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, AoL_EventScript_SpacePortalWorldResume   @ test 170: the portal, there as you arrive
	map_script MAP_SCRIPT_ON_TRANSITION, AoL_EventScript_SpaceRiftOnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, AoL_SpaceRift_OnFrame
	.byte 0

AoL_SpaceRift_OnFrame:
	map_script_2 VAR_TEMP_4, 0, AoL_EventScript_SpaceRiftOpenHome
	.2byte 0
