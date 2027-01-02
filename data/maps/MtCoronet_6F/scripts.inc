MtCoronet_6F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtCoronet_6F_OnTransitionAoL
	.byte 0

MtCoronet_6F_OnTransitionAoL:
	call AoL_EventScript_RedMewCoronetSetup
	end

@ Chapter 4 notes: the base game's GALACTIC grunt on this floor is gone.
