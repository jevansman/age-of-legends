MtCoronet_1F_TunnelRoom_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AoL_EventScript_CoronetWarGruntsSetup
	.byte 0

MtCoronet_1F_TunnelRoom_EventScript_Grunt::
	@ Chapter 4 notes s8: mixed-team war grunt on the climb, new lines
	trainerbattle_single TRAINER_JOHTO_AOL_CORONET_GALACTIC_1, MtCoronet_1F_TunnelRoom_Text_AoLGruntIntro, MtCoronet_1F_TunnelRoom_Text_AoLGruntDefeat
	msgbox MtCoronet_1F_TunnelRoom_Text_AoLGruntPost, MSGBOX_AUTOCLOSE
	end

MtCoronet_1F_TunnelRoom_EventScript_Grunt2::
	@ Chapter 4 notes s8: mixed-team war grunt on the climb, new lines
	trainerbattle_single TRAINER_JOHTO_AOL_CORONET_ROCKET_1, MtCoronet_1F_TunnelRoom_Text_AoLGrunt2Intro, MtCoronet_1F_TunnelRoom_Text_AoLGrunt2Defeat
	msgbox MtCoronet_1F_TunnelRoom_Text_AoLGrunt2Post, MSGBOX_AUTOCLOSE
	end

MtCoronet_1F_TunnelRoom_EventScript_Grunt3::
	@ Chapter 4 notes s8: mixed-team war grunt on the climb, new lines
	trainerbattle_single TRAINER_JOHTO_AOL_CORONET_AQUA_1, MtCoronet_1F_TunnelRoom_Text_AoLGrunt3Intro, MtCoronet_1F_TunnelRoom_Text_AoLGrunt3Defeat
	msgbox MtCoronet_1F_TunnelRoom_Text_AoLGrunt3Post, MSGBOX_AUTOCLOSE
	end

MtCoronet_1F_TunnelRoom_Text_PtNpc1:
	.string "I've been walking round this cave for\n"
	.string "hours. Spear Pillar's up, right?\p"
	.string "…Don't tell anyone I asked.$"

MtCoronet_1F_TunnelRoom_EventScript_PtNpc1::
	msgbox MtCoronet_1F_TunnelRoom_Text_PtNpc1, MSGBOX_NPC
	end

MtCoronet_1F_TunnelRoom_Text_AoLGruntIntro:
	.string "Nobody gets up this mountain. Not\n"
	.string "while Master Cyrus is at the summit!$"

MtCoronet_1F_TunnelRoom_Text_AoLGruntDefeat:
	.string "So much for orders…$"

MtCoronet_1F_TunnelRoom_Text_AoLGruntPost:
	.string "Master Cyrus only joined Giovanni to\n"
	.string "finish what he started.\p"
	.string "…At least, that's what they told us.$"

MtCoronet_1F_TunnelRoom_Text_AoLGrunt2Intro:
	.string "Team Rocket's running the show now!\p"
	.string "Galactic, Magma, Aqua… they all\n"
	.string "answer to Giovanni!$"

MtCoronet_1F_TunnelRoom_Text_AoLGrunt2Defeat:
	.string "Ugh! Giovanni's going to have my head!$"

MtCoronet_1F_TunnelRoom_Text_AoLGrunt2Post:
	.string "You think you can stop the boss?\p"
	.string "He's got the strongest Pokémon in\n"
	.string "the world on a leash!$"

MtCoronet_1F_TunnelRoom_Text_AoLGrunt3Intro:
	.string "Team Aqua came all the way from Hoenn\n"
	.string "for this. No kid's ruining it!$"

MtCoronet_1F_TunnelRoom_Text_AoLGrunt3Defeat:
	.string "Seriously?! Archie's going to kill me…$"

MtCoronet_1F_TunnelRoom_Text_AoLGrunt3Post:
	.string "Archie says once this is over, the sea\n"
	.string "gets bigger.\p"
	.string "That's the deal Giovanni made him.$"
