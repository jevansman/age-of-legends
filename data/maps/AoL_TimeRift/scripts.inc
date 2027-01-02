AoL_TimeRift_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, AoL_EventScript_TimePortalWorldResume   @ test 170: the portal, there as you arrive
	map_script MAP_SCRIPT_ON_TRANSITION, AoL_EventScript_TimeRiftOnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, AoL_TimeRift_OnFrame
	.byte 0

AoL_TimeRift_OnFrame:
	map_script_2 VAR_TEMP_4, 0, AoL_EventScript_TimeRiftOpenHome
	.2byte 0
