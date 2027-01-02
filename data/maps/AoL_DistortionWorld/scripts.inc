AoL_DistortionWorld_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, AoL_EventScript_DistortionPortalWorldResume   @ test 170: the portal, there as you arrive
	map_script MAP_SCRIPT_ON_TRANSITION, AoL_EventScript_DistortionWorldOnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, AoL_DistortionWorld_OnFrame
	.byte 0

AoL_DistortionWorld_OnFrame:
	map_script_2 VAR_TEMP_4, 0, AoL_EventScript_DistortionWorldOpenHome
	.2byte 0
