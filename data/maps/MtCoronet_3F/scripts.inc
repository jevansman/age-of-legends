MtCoronet_3F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AoL_EventScript_CoronetWarGruntsSetup
	.byte 0

MtCoronet_3F_EventScript_Grunt::
	@ Chapter 4 notes s8: mixed-team war grunt on the climb, new lines
	trainerbattle_single TRAINER_JOHTO_AOL_CORONET_MAGMA_1, MtCoronet_3F_Text_AoLGruntIntro, MtCoronet_3F_Text_AoLGruntDefeat
	msgbox MtCoronet_3F_Text_AoLGruntPost, MSGBOX_AUTOCLOSE
	end

MtCoronet_3F_EventScript_Grunt2::
	@ Chapter 4 notes s8: mixed-team war grunt on the climb, new lines
	trainerbattle_single TRAINER_JOHTO_AOL_CORONET_GALACTIC_2, MtCoronet_3F_Text_AoLGrunt2Intro, MtCoronet_3F_Text_AoLGrunt2Defeat
	msgbox MtCoronet_3F_Text_AoLGrunt2Post, MSGBOX_AUTOCLOSE
	end

MtCoronet_3F_Text_AoLGruntIntro:
	.string "Team Magma's on guard duty! Maxie's\n"
	.string "trusting us to hold the line!$"

MtCoronet_3F_Text_AoLGruntDefeat:
	.string "I held the line for… two minutes…$"

MtCoronet_3F_Text_AoLGruntPost:
	.string "More land for people. That's all Maxie\n"
	.string "wants.\p"
	.string "And Aqua's up there too? This deal\n"
	.string "makes no sense…$"

MtCoronet_3F_Text_AoLGrunt2Intro:
	.string "Master Cyrus said you'd come.\n"
	.string "We've been waiting for you!$"

MtCoronet_3F_Text_AoLGrunt2Defeat:
	.string "He also said you'd be trouble…$"

MtCoronet_3F_Text_AoLGrunt2Post:
	.string "Master Cyrus doesn't trust Giovanni.\n"
	.string "He told us himself.\p"
	.string "But he still says we climb.$"
