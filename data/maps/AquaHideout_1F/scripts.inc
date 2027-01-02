AquaHideout_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AquaHideout_1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, AquaHideout_1F_OnFrame
	.byte 0

@ test 163 (pacing fix 1B): the short Aqua Hideout raid plays as you come in
AquaHideout_1F_OnTransition:
	call AoL_EventScript_AquaRaidSetup
	end

AquaHideout_1F_OnFrame:
	map_script_2 VAR_TEMP_1, 1, AoL_EventScript_AquaRaid
	.2byte 0

@ The below two entrance guards give hints about what to do to progress the story
AquaHideout_1F_EventScript_HideoutEntranceGrunt1::
	lock
	faceplayer
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, AquaHideout_1F_EventScript_SlateportHint1
	goto_if_set FLAG_RECEIVED_RED_OR_BLUE_ORB, AquaHideout_1F_EventScript_MagmaHideoutHint1
	msgbox AquaHideout_1F_Text_OurBossIsSnatchingSomething, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_MagmaHideoutHint1::
	msgbox AquaHideout_1F_Text_WhereMightMagmaHideoutBe, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_SlateportHint1::
	msgbox AquaHideout_1F_Text_BossWentToJackASubmarine, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_HideoutEntranceGrunt2::
	lock
	faceplayer
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, AquaHideout_1F_EventScript_SlateportHint2
	goto_if_set FLAG_RECEIVED_RED_OR_BLUE_ORB, AquaHideout_1F_EventScript_MagmaHideoutHint2
	msgbox AquaHideout_1F_Text_BossIsOnRoute122, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_MagmaHideoutHint2::
	msgbox AquaHideout_1F_Text_TeamMagmaAtMtChimney, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_SlateportHint2::
	msgbox AquaHideout_1F_Text_BossIsInSlateportCity, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_Grunt1::
	trainerbattle_single TRAINER_HOENN_GRUNT_AQUA_HIDEOUT_1, AquaHideout_1F_Text_Grunt1Intro, AquaHideout_1F_Text_Grunt1Defeat, AquaHideout_1F_EventScript_Grunt1Defeated
	msgbox AquaHideout_1F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_1F_EventScript_Grunt1Defeated::
	msgbox AquaHideout_1F_Text_Grunt1PostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_Text_OurBossIsSnatchingSomething:
	.string "What? What? What do you want with \n"
	.string "Team Aqua?\p"
	.string "Our Boss isn't here! He's gone off to\n"
	.string "snatch something important!\p"
	.string "… …\n"
	.string "Where did he go?\p"
	.string "Wahaha! Do you really think I'd tell\n"
	.string "you something that crucial?$"

AquaHideout_1F_Text_WhereMightMagmaHideoutBe:
	@ test 128: after the MT. PYRE truce AQUA and MAGMA are on the same side, and GROUDON is awake
	.string "What? What?\n"
	.string "Are you one of Magma's lot?\p"
	.string "The Boss says we work with Team\n"
	.string "Magma now. Ugh.\p"
	.string "We even built a tower with them,\n"
	.string "right on top of our Hideout!\l"
	.string "All for that Giovanni guy.\p"
	.string "They're at their Hideout, calling up\n"
	.string "some awesome Pokémon.\p"
	.string "And we have to wait our turn!$"

AquaHideout_1F_Text_BossWentToJackASubmarine:
	.string "What? What? What do you want with \n"
	.string "Team Aqua?\p"
	.string "Our Boss isn't here!\n"
	.string "He's gone off to jack a submarine!\p"
	.string "… …\n"
	.string "Where did he go?\p"
	.string "Wahaha! Do you really think I'd tell\n"
	.string "you something that crucial?$"

AquaHideout_1F_Text_BossIsOnRoute122:
	.string "What? What? What do you want with \n"
	.string "Team Aqua?\p"
	.string "Our Boss isn't here! He's on his way to\n"
	.string "Mt. Pyre on Route 122!\p"
	.string "… …\n"
	.string "Why did he go?\p"
	.string "Wahaha! Do you really think I'd tell\n"
	.string "you something that crucial?$"

AquaHideout_1F_Text_TeamMagmaAtMtChimney:
	@ test 128: see above
	.string "What? What?\n"
	.string "Are you one of Magma's lot?\p"
	.string "Their Hideout's somewhere up past\n"
	.string "Mt. Chimney, I hear.\p"
	.string "They get to go first. We just stand\n"
	.string "here guarding the door!$"

AquaHideout_1F_Text_BossIsInSlateportCity:
	.string "What? What? What do you want with\n"
	.string "Team Aqua?\p"
	.string "Our Boss isn't here!\n"
	.string "He's on his way to Slateport City!\p"
	.string "… …\n"
	.string "Why did he go?\p"
	.string "Wahaha! Do you really think I'd tell\n"
	.string "you something that crucial?$"

AquaHideout_1F_Text_Grunt1Intro:
	.string "Ayiyiyi!\n"
	.string "Suspicious character spotted!$"

AquaHideout_1F_Text_Grunt1Defeat:
	.string "Grrrrr…\n"
	.string "I lost it!$"

AquaHideout_1F_Text_Grunt1PostBattle:
	.string "I took the loss for the Team,\n"
	.string "but I did my job…$"

