AquaHideout_B2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AquaHideout_B2F_OnTransition
	.byte 0

AquaHideout_B2F_OnTransition:
	call_if_set FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, AquaHideout_B2F_EventScript_PreventMattNoticing
	@ Age of Legends test 126: ARCHIE waits at the sub dock until he's gone in it
	call_if_set FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, AquaHideout_B2F_EventScript_AoLHideArchie
	call_if_unset FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, AquaHideout_B2F_EventScript_AoLShowArchie
	end

AquaHideout_B2F_EventScript_AoLHideArchie:
	setflag FLAG_AOL_HIDE_AQUA_HIDEOUT_ARCHIE
	return

AquaHideout_B2F_EventScript_AoLShowArchie:
	clearflag FLAG_AOL_HIDE_AQUA_HIDEOUT_ARCHIE
	return

AquaHideout_B2F_EventScript_PreventMattNoticing::
	setvar VAR_TEMP_1, 1
	return

AquaHideout_B2F_EventScript_MattNoticePlayer::
	lockall
	setvar VAR_0x8008, LOCALID_AQUA_HIDEOUT_ARCHIE
	playse SE_PIN
	applymovement VAR_0x8008, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement VAR_0x8008, Common_Movement_FacePlayer
	waitmovement 0
	setvar VAR_TEMP_1, 1
	releaseall
	end

@ Age of Legends test 126. ARCHIE stands
@ where MATT did. Like MAXIE in the MAGMA HIDEOUT, you battle him, then he jumps into the sub and it leaves for the
@ SEAFLOOR CAVERN. (His other two battles: the open sea with MAXIE, and the war.)
AquaHideout_B2F_EventScript_AoLArchie::
	lockall
	applymovement LOCALID_AQUA_HIDEOUT_ARCHIE, Common_Movement_FacePlayer
	waitmovement 0
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	msgbox AquaHideout_B2F_Text_AoLArchieIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_HOENN_ARCHIE, AquaHideout_B2F_Text_AoLArchieDefeat
	msgbox AquaHideout_B2F_Text_AoLArchieAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AQUA_HIDEOUT_ARCHIE, AquaHideout_B2F_Movement_AoLArchieBoards
	waitmovement 0
	playse SE_M_DIVE
	removeobject LOCALID_AQUA_HIDEOUT_ARCHIE
	setflag FLAG_AOL_HIDE_AQUA_HIDEOUT_ARCHIE
	delay 30
	applymovement LOCALID_AQUA_HIDEOUT_SUBMARINE, AquaHideout_B2F_Movement_SumbarineDepartLeft
	waitmovement 0
	removeobject LOCALID_AQUA_HIDEOUT_SUBMARINE
	setflag FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE
	setflag FLAG_HIDE_LILYCOVE_CITY_AQUA_GRUNTS
	setvar VAR_TEMP_1, 1
	fadedefaultbgm
	releaseall
	end

AquaHideout_B2F_Movement_AoLArchieBoards:
	face_left
	jump_2_left
	set_invisible
	step_end

AquaHideout_B2F_Text_AoLArchieIntro:
	.string "Archie: Fufufu… You again.\n"
	.string "So you did follow us here.\p"
	.string "Maxie's got his Groudon.\n"
	.string "Now it's my turn.\p"
	.string "Hear that hum? That's the tower on\n"
	.string "our roof. Giovanni's signal comes in\l"
	.string "from Goldenrod, and we send it out\l"
	.string "across all of Hoenn.\p"
	.string "Any legend we catch does as it's\n"
	.string "told. Even Kyogre will.\p"
	.string "The sub's fuelled. Kyogre is waiting\n"
	.string "for me somewhere very, very deep.\p"
	.string "But I've got time to sink you first!$"

AquaHideout_B2F_Text_AoLArchieDefeat:
	.string "Bah! You're tougher than you look!$"

AquaHideout_B2F_Text_AoLArchieAfter:
	.string "Archie: Doesn't matter. Where I'm\n"
	.string "going, you can't follow.\p"
	.string "Cast off, boys! Kyogre won't catch\n"
	.string "itself!$"

AquaHideout_B2F_Movement_SumbarineDepartLeft:
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

@ Unused
AquaHideout_B2F_EventScript_Grunt4::
	trainerbattle_single TRAINER_HOENN_GRUNT_AQUA_HIDEOUT_4, AquaHideout_B2F_Text_Grunt4Intro, AquaHideout_B2F_Text_Grunt4Defeat, AquaHideout_B2F_EventScript_Grunt4Defeated
	msgbox AquaHideout_B2F_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_EventScript_Grunt4Defeated::
	msgbox AquaHideout_B2F_Text_Grunt4PostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_B2F_EventScript_Grunt6::
	trainerbattle_single TRAINER_HOENN_GRUNT_AQUA_HIDEOUT_6, AquaHideout_B2F_Text_Grunt6Intro, AquaHideout_B2F_Text_Grunt6Defeat
	msgbox AquaHideout_B2F_Text_Grunt6PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_EventScript_Grunt8::
	trainerbattle_single TRAINER_HOENN_GRUNT_AQUA_HIDEOUT_8, AquaHideout_B2F_Text_Grunt8Intro, AquaHideout_B2F_Text_Grunt8Defeat
	msgbox AquaHideout_B2F_Text_Grunt8PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_Text_Grunt4Intro:
	.string "Wahahah, I grew weary of waiting!\n"
	.string "You owe me a battle, too!$"

AquaHideout_B2F_Text_Grunt4Defeat:
	.string "Tired of waiting…\n"
	.string "Lost and dazed…$"

AquaHideout_B2F_Text_Grunt4PostBattle:
	.string "Boss…\n"
	.string "Is this good enough?$"

AquaHideout_B2F_Text_Grunt6Intro:
	.string "Warp panels, the Hideout's pride\n"
	.string "and joy!\p"
	.string "You're clueless about where you are,\n"
	.string "aren't you?\p"
	.string "Fluster and tire out the enemy, then\n"
	.string "lower the boom! That's our plan!$"

AquaHideout_B2F_Text_Grunt6Defeat:
	.string "What's wrong with you?\n"
	.string "You're not tired at all!$"

AquaHideout_B2F_Text_Grunt6PostBattle:
	.string "That reminds me… I can't remember\n"
	.string "where I put the Boss's Nugget.\p"
	.string "If I fail to guard it, our Boss will\n"
	.string "chew me out…$"

AquaHideout_B2F_Text_Grunt8Intro:
	.string "When I joined Team Aqua, the first\n"
	.string "thing I had to learn was how these\l"
	.string "warp panels connected.$"

AquaHideout_B2F_Text_Grunt8Defeat:
	.string "I was too occupied thinking about\n"
	.string "the warp panels…$"

AquaHideout_B2F_Text_Grunt8PostBattle:
	.string "I'll have to learn about how I can\n"
	.string "battle more effectively…$"

AquaHideout_B2F_EventScript_AoLPlatesNotebook::
	msgbox AquaHideout_B2F_Text_AoLPlatesNotebook, MSGBOX_SIGN
	end

AquaHideout_B2F_Text_AoLPlatesNotebook:
	.string "A notebook lies open by the PC.\p"
	.string "Spooky Plate, Mt. Pyre. Got it!\p"
	.string "Draco Plate, Meteor Falls. Got it!\p"
	.string "Magma only found one. Ha!\n"
	.string "Let's see who the alliance thanks first.\p"
	.string "P.S. Tower dish is up and running.\n"
	.string "The Boss says all of Hoenn can hear it\l"
	.string "now.$"
