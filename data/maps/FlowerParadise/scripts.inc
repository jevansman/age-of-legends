FlowerParadise_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, AoL_EventScript_SpacePortalOurResume   @ test 170: the portal, there as you arrive
	map_script MAP_SCRIPT_ON_TRANSITION, FlowerParadise_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FlowerParadise_OnFrame
	.byte 0

@ Age of Legends test 164: the Palkia rift, where Shaymin used to wait at the end of the long
@ land bridge. The tear stays open, turning, while you're here (AoL_FxPortal with hold 0xFFFF).
FlowerParadise_OnFrame:
	map_script_2 VAR_TEMP_1, 0, AoL_EventScript_PalkiaRiftOpen
	map_script_2 VAR_TEMP_6, 0, AoL_EventScript_ParadiseLucasCheck   @ 31 Dec: LUCAS meets you here now
	.2byte 0

FlowerParadise_OnTransition:
	setflag FLAG_AOL_HIDE_RIFT_LUCAS
	end
