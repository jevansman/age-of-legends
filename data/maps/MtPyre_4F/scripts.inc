MtPyre_4F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtPyre_4F_OnTransitionAoL
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MtPyre_4F_OnFrameAoL
	.byte 0

@ test 137: Team Aqua robbing the old grave for the Spooky Plate, the first time you come up here
MtPyre_4F_OnTransitionAoL:
	setvar VAR_TEMP_3, 1
	goto_if_set FLAG_AOL_PLATE_SPOOKY_SEEN, Common_EventScript_NopReturn
	goto_if_set FLAG_HOENN_GAME_CLEAR, AoL_EventScript_PlateSceneTooLate_Spooky
	setvar VAR_TEMP_3, 0
	end

MtPyre_4F_OnFrameAoL:
	map_script_2 VAR_TEMP_3, 0, AoL_EventScript_PyreSpooky
	.2byte 0

@ Seems like the scripts for the 4F and 5F were swapped

MtPyre_5F_EventScript_Atsushi::
	trainerbattle_single TRAINER_HOENN_ATSUSHI, MtPyre_5F_Text_AtsushiIntro, MtPyre_5F_Text_AtsushiDefeat
	msgbox MtPyre_5F_Text_AtsushiPostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_5F_Text_AtsushiIntro:
	.string "Teacher…\n"
	.string "Please watch over my progress!$"

MtPyre_5F_Text_AtsushiDefeat:
	.string "Teacher…\n"
	.string "Please forgive me!$"

MtPyre_5F_Text_AtsushiPostBattle:
	.string "Until I improve, my teacher, who rests\n"
	.string "here, will never find true peace…$"

