MtCoronet_5F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AoL_EventScript_CoronetWarGruntsSetup
	.byte 0

MtCoronet_5F_EventScript_Grunt::
	@ Chapter 4 notes s8: mixed-team war grunt on the climb, new lines
	trainerbattle_single TRAINER_JOHTO_AOL_CORONET_GALACTIC_3, MtCoronet_5F_Text_AoLGruntIntro, MtCoronet_5F_Text_AoLGruntDefeat
	msgbox MtCoronet_5F_Text_AoLGruntPost, MSGBOX_AUTOCLOSE
	end

MtCoronet_5F_EventScript_Grunt2::
	@ Chapter 4 notes s8: mixed-team war grunt on the climb, new lines
	trainerbattle_single TRAINER_JOHTO_AOL_CORONET_AQUA_2, MtCoronet_5F_Text_AoLGrunt2Intro, MtCoronet_5F_Text_AoLGrunt2Defeat
	msgbox MtCoronet_5F_Text_AoLGrunt2Post, MSGBOX_AUTOCLOSE
	end

MtCoronet_5F_Text_AoLGruntIntro:
	.string "You're too late! The boss is already\n"
	.string "at Spear Pillar!$"

MtCoronet_5F_Text_AoLGruntDefeat:
	.string "Still too late! …Probably.$"

MtCoronet_5F_Text_AoLGruntPost:
	.string "Go on, then. See what's waiting for\n"
	.string "you up there.\p"
	.string "You'll wish you'd stayed home.$"

MtCoronet_5F_Text_AoLGrunt2Intro:
	.string "Last stop before Spear Pillar!\n"
	.string "Team Aqua's holding this floor!$"

MtCoronet_5F_Text_AoLGrunt2Defeat:
	.string "Held it… for a bit…$"

MtCoronet_5F_Text_AoLGrunt2Post:
	.string "Every grunt from every team is up\n"
	.string "there, in lines.\p"
	.string "You really think you can get through?$"
