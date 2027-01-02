VeilstoneCity_GalacticWarehouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VeilstoneCity_GalacticWarehouse_OnTransitionSN
	map_script MAP_SCRIPT_ON_FRAME_TABLE, VeilstoneCity_GalacticWarehouse_OnFrame
	.byte 0

VeilstoneCity_GalacticWarehouse_OnFrame:
	map_script_2 VAR_TEMP_1, 0, AoL_EventScript_WHRaid
	.2byte 0

VeilstoneCity_GalacticWarehouse_OnTransitionSN:
	call VeilstoneCity_GalacticWarehouse_EventScript_SNVis_WH_IN_LOOKER
	@ Age of Legends test 118: ASH and the grunts while the raid is waiting (age_of_legends_scouts.inc)
	setflag FLAG_AOL_HIDE_WH_ASH
	setflag FLAG_AOL_HIDE_WH_GRUNTS
	setvar VAR_TEMP_1, 1
	goto_if_unset FLAG_AOL_VEIL_ROCKETS_DONE, VeilstoneCity_GalacticWarehouse_OnTransitionEnd
	goto_if_set FLAG_AOL_WH_RAID_DONE, VeilstoneCity_GalacticWarehouse_OnTransitionEnd
	clearflag FLAG_AOL_HIDE_WH_ASH
	clearflag FLAG_AOL_HIDE_WH_GRUNTS
	setvar VAR_TEMP_1, 0
VeilstoneCity_GalacticWarehouse_OnTransitionEnd:
	end

VeilstoneCity_GalacticWarehouse_EventScript_SNVis_WH_IN_LOOKER:
	setflag FLAG_SN_HIDE_WH_IN_LOOKER
	goto_if_unset FLAG_SN_VEIL_WAREHOUSE_DONE, VeilstoneCity_GalacticWarehouse_EventScript_SNVis_WH_IN_LOOKER_End
	goto_if_ge VAR_SINNOH_STORY, 32, VeilstoneCity_GalacticWarehouse_EventScript_SNVis_WH_IN_LOOKER_End
	clearflag FLAG_SN_HIDE_WH_IN_LOOKER
VeilstoneCity_GalacticWarehouse_EventScript_SNVis_WH_IN_LOOKER_End:
	return

VeilstoneCity_GalacticWarehouse_EventScript_SNBackDoor::
	goto_if_set FLAG_SN_VEIL_STORAGE_OPEN, VeilstoneCity_GalacticWarehouse_EventScript_SNBackDoor_End
	lockall
	msgbox VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_Locked, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
VeilstoneCity_GalacticWarehouse_EventScript_SNBackDoor_End:
	end

VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_Locked:
	.string "The door is locked tight. It seems to\n"
	.string "need some sort of key.$"

VeilstoneCity_GalacticWarehouse_EventScript_AoLPlatesBoard::
	msgbox VeilstoneCity_GalacticWarehouse_Text_AoLPlatesBoard, MSGBOX_SIGN
	end

VeilstoneCity_GalacticWarehouse_Text_AoLPlatesBoard:
	.string "A delivery list is taped to the wall.\p"
	.string "Incoming: Team Rocket, Kanto (6)\n"
	.string "Incoming: Team Rocket, Johto (4)\l"
	.string "Incoming: Magma (1), Aqua (2)\p"
	.string "Local: Stone - Oreburgh Mine\n"
	.string "Insect - Eterna Forest\l"
	.string "Earth - Oreburgh Gate\p"
	.string "Dread - Lost Tower\n"
	.string "Iron - Iron Island\p"
	.string "Destination: HQ, Top Floor.$"
