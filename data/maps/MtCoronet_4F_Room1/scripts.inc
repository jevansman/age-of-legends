MtCoronet_4F_Room1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AoL_EventScript_CoronetWarGruntsSetup
	.byte 0

MtCoronet_4F_Room1_EventScript_Grunt::
	@ Chapter 4 notes s8: mixed-team war grunt on the climb, new lines
	trainerbattle_single TRAINER_JOHTO_AOL_CORONET_ROCKET_2, MtCoronet_4F_Room1_Text_AoLGruntIntro, MtCoronet_4F_Room1_Text_AoLGruntDefeat
	msgbox MtCoronet_4F_Room1_Text_AoLGruntPost, MSGBOX_AUTOCLOSE
	end

MtCoronet_4F_Room1_EventScript_Grunt2::
	@ Chapter 4 notes s8: mixed-team war grunt on the climb, new lines
	trainerbattle_single TRAINER_JOHTO_AOL_CORONET_MAGMA_2, MtCoronet_4F_Room1_Text_AoLGrunt2Intro, MtCoronet_4F_Room1_Text_AoLGrunt2Defeat
	msgbox MtCoronet_4F_Room1_Text_AoLGrunt2Post, MSGBOX_AUTOCLOSE
	end

MtCoronet_4F_Room1_Text_AoLGruntIntro:
	.string "This mountain's crawling with Rockets,\n"
	.string "and you just found one!$"

MtCoronet_4F_Room1_Text_AoLGruntDefeat:
	.string "Ow! Okay, you found the wrong one!$"

MtCoronet_4F_Room1_Text_AoLGruntPost:
	.string "The others are further up. Good luck\n"
	.string "getting past all of them.$"

MtCoronet_4F_Room1_Text_AoLGrunt2Intro:
	.string "Feel the mountain shaking? That's the\n"
	.string "sound of Team Magma winning!$"

MtCoronet_4F_Room1_Text_AoLGrunt2Defeat:
	.string "That shaking… wasn't us, was it?$"

MtCoronet_4F_Room1_Text_AoLGrunt2Post:
	.string "Whatever they're waking up at the\n"
	.string "top… I don't think anyone's really\l"
	.string "in control of it.$"
