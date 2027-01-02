BurnedTower_B1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, BurnedTower_B1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BurnedTower_B1F_OnFrame
	.byte 0

@ Age of Legends test 137: Morty waits down here for a legend, as in Heart Gold and Soul Silver.
@ The first time you come down, Entei rises out of the ash and leaves to roam Johto (AoL_EventScript_BurnedTowerEntei,
@ age_of_legends_t137.inc). Morty's Gym opens after that. You come down the ladder (stairs at (22,11), coord event at
@ (22,12)) or drop through the floor at (16,12) (VAR_TEMP_1 on arrival).
BurnedTower_B1F_OnTransition:
	setflag FLAG_TEMP_2
	setvar VAR_TEMP_3, 1
	goto_if_set FLAG_AOL_BURNED_TOWER_DONE, BurnedTower_B1F_OnTransitionDone
	setvar VAR_TEMP_3, 0
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 16, BurnedTower_B1F_OnTransitionEnd
	goto_if_ne VAR_0x8005, 12, BurnedTower_B1F_OnTransitionEnd
	setvar VAR_TEMP_1, 1
	end
BurnedTower_B1F_OnTransitionDone:
	setflag FLAG_TEMP_1
BurnedTower_B1F_OnTransitionEnd:
	end

BurnedTower_B1F_OnFrame:
	map_script_2 VAR_TEMP_1, 1, AoL_EventScript_BurnedTowerEntei
	.2byte 0
