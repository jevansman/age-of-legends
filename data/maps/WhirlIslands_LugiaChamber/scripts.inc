WhirlIslands_LugiaChamber_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, WhirlIslands_LugiaChamber_OnTransition
	.byte 0

@ Age of Legends: only the inscription now; Gold catches Lugia at Shamouti Island
@ (age_of_legends_shamouti.inc).
WhirlIslands_LugiaChamber_OnTransition:
	call AoL_EventScript_LugiaChamberSetup
	call AoL_EventScript_WI_Setup
	end
