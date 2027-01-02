IronIsland_B2F_Left_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, IronIsland_B2F_Left_OnTransitionSN
	.byte 0

IronIsland_B2F_Left_EventScript_Damon::
	trainerbattle_single TRAINER_ROSE_5, IronIsland_B2F_Left_Text_DamonIntro, IronIsland_B2F_Left_Text_DamonDefeat, AoL_EventScript_TrainerGift_ROSE_5
	msgbox IronIsland_B2F_Left_Text_DamonPost, MSGBOX_AUTOCLOSE
	end

IronIsland_B2F_Left_Text_DamonIntro:
	.string "Every good Hiker gets a boost of\n"
	.string "energy when surrounded by boulders!\p"
	.string "Wrooooar! Coming at you! Let me blow\n"
	.string "off some steam!$"

IronIsland_B2F_Left_Text_DamonDefeat:
	.string "Whew... Crazy, delicious sugar! I think\n"
	.string "I’ve calmed down now...$"

IronIsland_B2F_Left_Text_DamonPost:
	.string "If it’s called a mountain, you can be\n"
	.string "sure I’ll be climbing it.\p"
	.string "Even if it’s a mountain of food, I’ll\n"
	.string "still be stickin’ my flag on top!$"

IronIsland_B2F_Left_EventScript_Maurice::
	trainerbattle_single TRAINER_DUSTY_1, IronIsland_B2F_Left_Text_MauriceIntro, IronIsland_B2F_Left_Text_MauriceDefeat
	msgbox IronIsland_B2F_Left_Text_MauricePost, MSGBOX_AUTOCLOSE
	end

IronIsland_B2F_Left_Text_MauriceIntro:
	.string "When you’re up in the mountains, a\n"
	.string "battle’d do for a proper greeting!$"

IronIsland_B2F_Left_Text_MauriceDefeat:
	.string "Yahoo!$"

IronIsland_B2F_Left_Text_MauricePost:
	.string "Actually, when you’re up in the\n"
	.string "mountains, a simple hi’d do if\p"
	.string "you walk past someone.\p"
	.string "Oh, and this isn’t the mountains.$"

IronIsland_B2F_Left_EventScript_Kendal::
	trainerbattle_single TRAINER_DUSTY_2, IronIsland_B2F_Left_Text_KendalIntro, IronIsland_B2F_Left_Text_KendalDefeat
	msgbox IronIsland_B2F_Left_Text_KendalPost, MSGBOX_AUTOCLOSE
	end

IronIsland_B2F_Left_Text_KendalIntro:
	.string "I’ll pound the fear of my fists into you\n"
	.string "all karate style, punk!$"

IronIsland_B2F_Left_Text_KendalDefeat:
	.string "I’m so sorry... I got a bit mouthy there,\n"
	.string "didn’t I?$"

IronIsland_B2F_Left_Text_KendalPost:
	.string "So, I’m gonna try and shatter steel!\p"
	.string "I wonder how many more years it would\n"
	.string "take for me to do that?$"

IronIsland_B2F_Left_EventScript_Tyler::
	trainerbattle_single TRAINER_DUSTY_3, IronIsland_B2F_Left_Text_TylerIntro, IronIsland_B2F_Left_Text_TylerDefeat
	msgbox IronIsland_B2F_Left_Text_TylerPost, MSGBOX_AUTOCLOSE
	end

IronIsland_B2F_Left_Text_TylerIntro:
	.string "Beating you would be my 100th straight\n"
	.string "win! Here’s to a fun battle!$"

IronIsland_B2F_Left_Text_TylerDefeat:
	.string "How could I lose now?! This is beyond\n"
	.string "aggravating!$"

IronIsland_B2F_Left_Text_TylerPost:
	.string "I wish I could beat Maylene in\n"
	.string "Veilstone City one day...$"

IronIsland_B2F_Left_EventScript_Brendon::
	trainerbattle_single TRAINER_DUSTY_4, IronIsland_B2F_Left_Text_BrendonIntro, IronIsland_B2F_Left_Text_BrendonDefeat
	msgbox IronIsland_B2F_Left_Text_BrendonPost, MSGBOX_AUTOCLOSE
	end

IronIsland_B2F_Left_Text_BrendonIntro:
	.string "Hey! This is no playground! If you’re\n"
	.string "gonna play, battle me!$"

IronIsland_B2F_Left_Text_BrendonDefeat:
	.string "You played me like an amateur!$"

IronIsland_B2F_Left_Text_BrendonPost:
	.string "They were going to close this place up\n"
	.string "so no one could get in.\p"
	.string "But, they left it open so people and\n"
	.string "Pokémon can get together here.$"

IronIsland_B2F_Left_EventScript_Quentin::
	trainerbattle_single TRAINER_DUSTY_5, IronIsland_B2F_Left_Text_QuentinIntro, IronIsland_B2F_Left_Text_QuentinDefeat
	msgbox IronIsland_B2F_Left_Text_QuentinPost, MSGBOX_AUTOCLOSE
	end

IronIsland_B2F_Left_Text_QuentinIntro:
	.string "The Canalave Gym folks use this place\n"
	.string "as their training grounds.$"

IronIsland_B2F_Left_Text_QuentinDefeat:
	.string "Maybe I should head to the Gym and\n"
	.string "work out there...$"

IronIsland_B2F_Left_Text_QuentinPost:
	.string "Roark spent his childhood playing here,\n"
	.string "I think...$"

IronIsland_B2F_Left_EventScript_Jonah::
	trainerbattle_single TRAINER_LOLA_1, IronIsland_B2F_Left_Text_JonahIntro, IronIsland_B2F_Left_Text_JonahDefeat
	msgbox IronIsland_B2F_Left_Text_JonahPost, MSGBOX_AUTOCLOSE
	end

IronIsland_B2F_Left_Text_JonahIntro:
	.string "If we were to battle, your Pokémon\n"
	.string "would become tougher.\p"
	.string "Likewise, my Pokémon would also become\n"
	.string "tougher.\p"
	.string "It’s all good. This calls for a battle!$"

IronIsland_B2F_Left_Text_JonahDefeat:
	.string "You know, I would have really enjoyed a\n"
	.string "win there. Would’ve been real nice.$"

IronIsland_B2F_Left_Text_JonahPost:
	.string "This mine’s been abandoned, but now\n"
	.string "it’s home to many Pokémon.\p"
	.string "I guess everything finds a place to\n"
	.string "call home someday...$"

IronIsland_B2F_Left_EventScript_Brenda::
	trainerbattle_single TRAINER_LOLA_2, IronIsland_B2F_Left_Text_BrendaIntro, IronIsland_B2F_Left_Text_BrendaDefeat
	msgbox IronIsland_B2F_Left_Text_BrendaPost, MSGBOX_AUTOCLOSE
	end

IronIsland_B2F_Left_Text_BrendaIntro:
	.string "Tough Pokémon... Tough Trainers...\p"
	.string "You tell me, where else can I find a\n"
	.string "place as good as this to train?$"

IronIsland_B2F_Left_Text_BrendaDefeat:
	.string "That was good. You’ve bonded well with\n"
	.string "your Pokémon.$"

IronIsland_B2F_Left_Text_BrendaPost:
	.string "Tough Pokémon... Tough Trainers...\p"
	.string "Their strength comes from their bond.\n"
	.string "And that’s something that can be\p"
	.string "made stronger anywhere.$"

IronIsland_B2F_Left_OnTransitionSN:
	call IronIsland_B2F_Left_EventScript_SNVis_IRON_GRUNT1
	call IronIsland_B2F_Left_EventScript_SNVis_IRON_GRUNT2
	call IronIsland_B2F_Left_EventScript_SNVis_IRON_STEVEN_B2F
	end

IronIsland_B2F_Left_EventScript_SNVis_IRON_GRUNT1:
	setflag FLAG_SN_HIDE_IRON_GRUNT1
	goto_if_defeated TRAINER_ELLIOT_3, IronIsland_B2F_Left_EventScript_SNVis_IRON_GRUNT1_End
	clearflag FLAG_SN_HIDE_IRON_GRUNT1
IronIsland_B2F_Left_EventScript_SNVis_IRON_GRUNT1_End:
	return

IronIsland_B2F_Left_EventScript_SNVis_IRON_GRUNT2:
	setflag FLAG_SN_HIDE_IRON_GRUNT2
	goto_if_defeated TRAINER_ELLIOT_4, IronIsland_B2F_Left_EventScript_SNVis_IRON_GRUNT2_End
	clearflag FLAG_SN_HIDE_IRON_GRUNT2
IronIsland_B2F_Left_EventScript_SNVis_IRON_GRUNT2_End:
	return

IronIsland_B2F_Left_EventScript_SNVis_IRON_STEVEN_B2F:
	setflag FLAG_SN_HIDE_IRON_STEVEN_B2F
	checkfollowernpc
	goto_if_eq VAR_RESULT, TRUE, IronIsland_B2F_Left_EventScript_SNVis_IRON_STEVEN_B2F_End
	goto_if_unset FLAG_SN_RECEIVED_HM_STRENGTH, IronIsland_B2F_Left_EventScript_SNVis_IRON_STEVEN_B2F_End
	goto_if_set FLAG_SN_RECEIVED_RIOLU_EGG, IronIsland_B2F_Left_EventScript_SNVis_IRON_STEVEN_B2F_End
	clearflag FLAG_SN_HIDE_IRON_STEVEN_B2F
IronIsland_B2F_Left_EventScript_SNVis_IRON_STEVEN_B2F_End:
	return

IronIsland_B2F_Left_EventScript_SNIronGrunts::
	goto_if_set FLAG_SN_HIDE_IRON_GRUNT1, IronIsland_B2F_Left_EventScript_SNIronGrunts_End
	lockall
	setvar VAR_TEMP_E, 1
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_SN_IRON_GRUNT1, Common_Movement_ExclamationMark
	applymovement LOCALID_SN_IRON_GRUNT2, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_SN_IRON_GRUNT1, Common_Movement_FaceRight
	applymovement LOCALID_SN_IRON_GRUNT2, Common_Movement_FaceRight
	waitmovement 0
	msgbox IronIsland_B2F_Left_Text_SNG1, MSGBOX_DEFAULT
	msgbox IronIsland_B2F_Left_Text_SNG2, MSGBOX_DEFAULT
	checkfollowernpc
	goto_if_eq VAR_RESULT, FALSE, IronIsland_B2F_Left_EventScript_SNIronGrunts_Battle
	msgbox IronIsland_B2F_Left_EventScript_SNSteven_Ethics, MSGBOX_DEFAULT
IronIsland_B2F_Left_EventScript_SNIronGrunts_Battle:
	closemessage
	trainerbattle_two_trainers_sn TRAINER_ELLIOT_3, IronIsland_B2F_Left_EventScript_SNIronGrunts_DA, TRAINER_ELLIOT_4, IronIsland_B2F_Left_EventScript_SNIronGrunts_DB
	msgbox IronIsland_B2F_Left_EventScript_SNIronGrunts_Post1, MSGBOX_DEFAULT
	msgbox IronIsland_B2F_Left_EventScript_SNIronGrunts_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SN_IRON_GRUNT1
	removeobject LOCALID_SN_IRON_GRUNT2
	setflag FLAG_SN_HIDE_IRON_GRUNT1
	setflag FLAG_SN_HIDE_IRON_GRUNT2
	checkfollowernpc
	goto_if_eq VAR_RESULT, FALSE, IronIsland_B2F_Left_EventScript_SNIronGrunts_Alone
	@ Age of Legends test 112: STEVEN stops following and steps out beside you (below), then walks over to
	@ the hole the grunts were guarding at (20,40).
	getplayerxy VAR_0x8004, VAR_0x8005
	destroyfollowernpc
	addvar VAR_0x8005, 1
	setobjectxyperm LOCALID_SN_IRON_STEVEN_B2F, VAR_0x8004, VAR_0x8005
	setobjectmovementtype LOCALID_SN_IRON_STEVEN_B2F, MOVEMENT_TYPE_FACE_UP
	clearflag FLAG_SN_HIDE_IRON_STEVEN_B2F
	addobject LOCALID_SN_IRON_STEVEN_B2F
	fadescreen FADE_FROM_BLACK
	call IronIsland_B2F_Left_EventScript_AoLGlobeScene
	call IronIsland_B2F_Left_EventScript_SNSteven_GiveEgg
	goto IronIsland_B2F_Left_EventScript_SNIronGrunts_Done
IronIsland_B2F_Left_EventScript_SNIronGrunts_Alone:
	fadescreen FADE_FROM_BLACK
IronIsland_B2F_Left_EventScript_SNIronGrunts_Done:
	releaseall
IronIsland_B2F_Left_EventScript_SNIronGrunts_End:
	end

@ Steven waiting (before he joins, or waiting to give the Egg)
IronIsland_B2F_Left_EventScript_SNSteven::
	lock
	faceplayer
IronIsland_B2F_Left_EventScript_SNSteven_Main:
	goto_if_set FLAG_SN_HIDE_IRON_GRUNT1, IronIsland_B2F_Left_EventScript_SNSteven_EggTalk
	msgbox IronIsland_B2F_Left_EventScript_SNSteven_Team, MSGBOX_DEFAULT
	msgbox IronIsland_B2F_Left_EventScript_SNSteven_Decided, MSGBOX_DEFAULT
	closemessage
	special HealPlayerParty
	setfollowernpc LOCALID_SN_IRON_STEVEN_B2F, FNPC_ALL_LAND, IronIsland_B2F_Left_EventScript_SNSteven_Heal, PARTNER_STEVEN
	msgbox IronIsland_B2F_Left_EventScript_SNSteven_HealInfo, MSGBOX_DEFAULT
	release
	end
IronIsland_B2F_Left_EventScript_SNSteven_EggTalk:
	goto_if_set FLAG_AOL_IRON_GLOBE_SEEN, IronIsland_B2F_Left_EventScript_AoLEggOnly
	setflag FLAG_AOL_IRON_GLOBE_SEEN
	msgbox IronIsland_B2F_Left_Text_AoLHeardGrunts, MSGBOX_DEFAULT
	msgbox IronIsland_B2F_Left_Text_AoLGlobe3, MSGBOX_DEFAULT
	msgbox IronIsland_B2F_Left_Text_AoLGlobe4, MSGBOX_DEFAULT
IronIsland_B2F_Left_EventScript_AoLEggOnly:
	call IronIsland_B2F_Left_EventScript_SNSteven_GiveEgg
	release
	end

@ Steven as your partner
IronIsland_B2F_Left_EventScript_SNSteven_Heal::
	lock
	random 5
	switch VAR_RESULT
	case 0, IronIsland_B2F_Left_EventScript_SNStevenChat0
	case 1, IronIsland_B2F_Left_EventScript_SNStevenChat1
	case 2, IronIsland_B2F_Left_EventScript_SNStevenChat2
	case 3, IronIsland_B2F_Left_EventScript_SNStevenChat3
	msgbox IronIsland_B2F_Left_EventScript_SNSteven_Restless, MSGBOX_DEFAULT
IronIsland_B2F_Left_EventScript_SNStevenHealNow:
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	msgbox IronIsland_B2F_Left_EventScript_SNSteven_HealInfo, MSGBOX_DEFAULT
	release
	end

@ Chapter 4 notes: no Riolu Egg (Riolu is wild in Sinnoh). Steven says where he's going
@ next (Snowpoint Temple) and that Byron's gone back to his Gym. FLAG_SN_RECEIVED_RIOLU_EGG still marks the
@ scene as done.
IronIsland_B2F_Left_EventScript_SNSteven_GiveEgg:
	setflag FLAG_SN_RECEIVED_RIOLU_EGG
	msgbox IronIsland_B2F_Left_EventScript_SNSteven_Bye, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	destroyfollowernpc
	removeobject LOCALID_SN_IRON_STEVEN_B2F
	setflag FLAG_SN_HIDE_IRON_STEVEN_B2F
	fadescreen FADE_FROM_BLACK
	return
IronIsland_B2F_Left_EventScript_SNSteven_Team:
	.string "Steven: There you are, {PLAYER}.\p"
	.string "The Pokémon down here are restless.\n"
	.string "Something's been digging where it\l"
	.string "shouldn't.\p"
	.string "Let's go on together. I'll keep your\n"
	.string "Pokémon healthy along the way.$"

IronIsland_B2F_Left_EventScript_SNSteven_Decided:
	.string "{PLAYER} decided to go with Steven!$"

IronIsland_B2F_Left_EventScript_SNSteven_HealInfo:
	.string "Steven: If your Pokémon get hurt,\n"
	.string "just talk to me.$"

IronIsland_B2F_Left_EventScript_SNSteven_Restless:
	.string "Steven: These tunnels were dug\n"
	.string "recently, and not by Pokémon.\p"
	.string "Let's keep moving.$"

IronIsland_B2F_Left_EventScript_SNSteven_Ethics:
	.string "Steven: So you're the ones tearing\n"
	.string "up this mine.\p"
	.string "{PLAYER}, let's show them what\n"
	.string "happens when you dig where you\l"
	.string "don't belong!$"

IronIsland_B2F_Left_EventScript_SNIronGrunts_Post1:
	.string "Grunt 1: Stop! I said stop!\n"
	.string "That's way too tough!\p"
	.string "Doesn't matter anyway!\n"
	.string "Commander Jupiter already got the\l"
	.string "globe out!\p"
	.string "And that iron tablet that was buried\n"
	.string "right next to it!\p"
	.string "Let's beat it, partner!$"

IronIsland_B2F_Left_EventScript_SNSteven_Bye:
	.string "Steven: Byron's gone back to Canalave.\n"
	.string "He'll be waiting at his Gym for you.\p"
	.string "As for me, I'm heading north to\n"
	.string "Snowpoint Temple after this.\p"
	.string "Brendan's up there. He says something\n"
	.string "very old is sleeping under it.\p"
	.string "Take care on the way out, {PLAYER}.\n"
	.string "I'm sure we'll meet again.$"
IronIsland_B2F_Left_Text_SNG1:
	.string "Grunt 1: Hey! This part of the mine\n"
	.string "is closed! Team Galactic business!\p"
	.string "Isn't that right, partner?$"

IronIsland_B2F_Left_Text_SNG2:
	.string "Grunt 2: You said it, brother!\n"
	.string "Nobody gets near the dig.\l"
	.string "Boss's orders!$"

IronIsland_B2F_Left_EventScript_SNIronGrunts_DA:
	.string "Grunt 1: Stop! I said stop!$"

IronIsland_B2F_Left_EventScript_SNIronGrunts_DB:
	.string "Grunt 2: You said it, brother!$"

IronIsland_B2F_Left_EventScript_SNIronGrunts_After:
	.string "Grunt 2: You said it, brother!\p"
	.string "...Wait. Were we supposed to tell\n"
	.string "them that?!$"

IronIsland_B2F_Left_EventScript_SNStevenMeetLow::
	call IronIsland_B2F_Left_EventScript_SNStevenMeet_Check
	lockall
	applymovement LOCALID_SN_IRON_STEVEN_B2F, IronIsland_B2F_Left_EventScript_SNStevenMeet_ML
	waitmovement 0
	goto IronIsland_B2F_Left_EventScript_SNStevenMeet_Go
IronIsland_B2F_Left_EventScript_SNStevenMeetHigh::
	call IronIsland_B2F_Left_EventScript_SNStevenMeet_Check
	lockall
	applymovement LOCALID_SN_IRON_STEVEN_B2F, IronIsland_B2F_Left_EventScript_SNStevenMeet_MH
	waitmovement 0
IronIsland_B2F_Left_EventScript_SNStevenMeet_Go:
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	setvar VAR_TEMP_F, 1
	goto IronIsland_B2F_Left_EventScript_SNSteven_Main
IronIsland_B2F_Left_EventScript_SNStevenMeet_Check:
	goto_if_set FLAG_SN_HIDE_IRON_STEVEN_B2F, IronIsland_B2F_Left_EventScript_SNStevenMeet_Stop
	goto_if_set FLAG_SN_HIDE_IRON_GRUNT1, IronIsland_B2F_Left_EventScript_SNStevenMeet_Stop
	checkfollowernpc
	goto_if_eq VAR_RESULT, TRUE, IronIsland_B2F_Left_EventScript_SNStevenGoingBack
	return
IronIsland_B2F_Left_EventScript_SNStevenGoingBack:
	lockall
	setvar VAR_TEMP_F, 1
	msgbox IronIsland_B2F_Left_Text_SNStevenGoingBack, MSGBOX_DEFAULT
	closemessage
	@ test 127: he stops following and stays where he's standing (he used to jump to (36,4))
	getobjectxy OBJ_EVENT_ID_NPC_FOLLOWER, CURRENT_POSITION, VAR_0x8004, VAR_0x8005
	destroyfollowernpc
	setobjectxyperm LOCALID_SN_IRON_STEVEN_B2F, VAR_0x8004, VAR_0x8005
	clearflag FLAG_SN_HIDE_IRON_STEVEN_B2F
	addobject LOCALID_SN_IRON_STEVEN_B2F
	releaseall
	end
IronIsland_B2F_Left_EventScript_SNStevenMeet_Stop:
	setvar VAR_TEMP_F, 1
	end
IronIsland_B2F_Left_EventScript_SNStevenMeet_ML:
	emote_exclamation_mark
	walk_right
	step_end
IronIsland_B2F_Left_EventScript_SNStevenMeet_MH:
	emote_exclamation_mark
	walk_up
	walk_right
	step_end

IronIsland_B2F_Left_EventScript_SNStevenChat0:
	msgbox IronIsland_B2F_Left_Text_SNStevenChat0, MSGBOX_DEFAULT
	goto IronIsland_B2F_Left_EventScript_SNStevenHealNow

IronIsland_B2F_Left_EventScript_SNStevenChat1:
	msgbox IronIsland_B2F_Left_Text_SNStevenChat1, MSGBOX_DEFAULT
	goto IronIsland_B2F_Left_EventScript_SNStevenHealNow

IronIsland_B2F_Left_EventScript_SNStevenChat2:
	msgbox IronIsland_B2F_Left_Text_SNStevenChat2, MSGBOX_DEFAULT
	goto IronIsland_B2F_Left_EventScript_SNStevenHealNow

IronIsland_B2F_Left_EventScript_SNStevenChat3:
	msgbox IronIsland_B2F_Left_Text_SNStevenChat3, MSGBOX_DEFAULT
	goto IronIsland_B2F_Left_EventScript_SNStevenHealNow

IronIsland_B2F_Left_Text_SNStevenChat0:
	.string "Steven: I came to Sinnoh chasing\n"
	.string "rumours of Galactic digging in old\l"
	.string "mines. It seems they were true.$"

IronIsland_B2F_Left_Text_SNStevenChat1:
	.string "Steven: This was a thriving ore mine\n"
	.string "once. The steel's mostly gone now...\p"
	.string "I'd still love an hour alone with\n"
	.string "these rock walls.$"

IronIsland_B2F_Left_Text_SNStevenChat2:
	.string "Steven: Have you met Byron, the\n"
	.string "Canalave Gym Leader?\p"
	.string "He knows more about stone than\n"
	.string "anyone I've met. Well, almost.$"

IronIsland_B2F_Left_Text_SNStevenChat3:
	.string "Steven: Losing to you at Meteor\n"
	.string "Falls taught me a lot.\p"
	.string "I've been rethinking my whole team\n"
	.string "since then.$"

IronIsland_B2F_Left_Text_SNStevenGoingBack:
	.string "Steven: Heading back? I'll wait here.\n"
	.string "Come and find me when you're ready.$"

@ ---------------------------------------------------------------------------------------------------------
@ Age of Legends test 112: "make the story us discovering at the end that galactic were mining
@ for the lusterous globe to summon a legendary pokemon". STEVEN is beside you (one tile below), the grunts
@ have run off, and the hole they were guarding is at (20,40). He walks to (20,41) and looks into it; you
@ follow to (21,41).
IronIsland_B2F_Left_EventScript_AoLGlobeScene::
	setflag FLAG_AOL_IRON_GLOBE_SEEN
	msgbox IronIsland_B2F_Left_Text_AoLLookHere, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 24, IronIsland_B2F_Left_EventScript_AoLWalk24
	call_if_eq VAR_0x8004, 25, IronIsland_B2F_Left_EventScript_AoLWalk25
	call_if_eq VAR_0x8004, 26, IronIsland_B2F_Left_EventScript_AoLWalk26
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_SN_IRON_STEVEN_B2F, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox IronIsland_B2F_Left_Text_AoLGlobe1, MSGBOX_DEFAULT
	msgbox IronIsland_B2F_Left_Text_AoLGlobe2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SN_IRON_STEVEN_B2F, Common_Movement_FaceRight
	waitmovement 0
	msgbox IronIsland_B2F_Left_Text_AoLGlobe3, MSGBOX_DEFAULT
	msgbox IronIsland_B2F_Left_Text_AoLGlobe4, MSGBOX_DEFAULT
	return

IronIsland_B2F_Left_EventScript_AoLWalk24:
	applymovement LOCALID_SN_IRON_STEVEN_B2F, IronIsland_B2F_Left_Movement_AoLSteven4
	applymovement OBJ_EVENT_ID_PLAYER, IronIsland_B2F_Left_Movement_AoLPlayer3
	return
IronIsland_B2F_Left_EventScript_AoLWalk25:
	applymovement LOCALID_SN_IRON_STEVEN_B2F, IronIsland_B2F_Left_Movement_AoLSteven5
	applymovement OBJ_EVENT_ID_PLAYER, IronIsland_B2F_Left_Movement_AoLPlayer4
	return
IronIsland_B2F_Left_EventScript_AoLWalk26:
	applymovement LOCALID_SN_IRON_STEVEN_B2F, IronIsland_B2F_Left_Movement_AoLSteven6
	applymovement OBJ_EVENT_ID_PLAYER, IronIsland_B2F_Left_Movement_AoLPlayer5
	return

@ Chapter 4 replay fix (9 Dec): STEVEN starts one tile below you and ends at (20,41), under the hole. These
@ used to share steps with a "goto", which isn't a movement command: its bytes were read as junk movements,
@ STEVEN walked onto your tile and the scene never finished (the softlock). Each one is written out in full now.
IronIsland_B2F_Left_Movement_AoLSteven4:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	face_up
	step_end
IronIsland_B2F_Left_Movement_AoLSteven5:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	face_up
	step_end
IronIsland_B2F_Left_Movement_AoLSteven6:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	face_up
	step_end

IronIsland_B2F_Left_Movement_AoLPlayer3:
	delay_16
	delay_16
	walk_left
	walk_left
	walk_left
	face_left
	step_end
IronIsland_B2F_Left_Movement_AoLPlayer4:
	delay_16
	delay_16
	walk_left
	walk_left
	walk_left
	walk_left
	face_left
	step_end
IronIsland_B2F_Left_Movement_AoLPlayer5:
	delay_16
	delay_16
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_left
	step_end

IronIsland_B2F_Left_Text_AoLLookHere:
	.string "Steven: {PLAYER}, over here.\n"
	.string "Look at the wall behind where they\l"
	.string "were standing.$"

IronIsland_B2F_Left_Text_AoLGlobe1:
	.string "Steven: This hollow was cut into the\n"
	.string "rock only days ago.\p"
	.string "See the shape of it? Something\n"
	.string "perfectly round was set in here...$"

IronIsland_B2F_Left_Text_AoLGlobe2:
	.string "...The Lustrous Globe.\p"
	.string "Sinnoh's oldest legends say it holds\n"
	.string "the power of Palkia, the Pokémon\l"
	.string "that rules over space itself.$"

IronIsland_B2F_Left_Text_AoLGlobe3:
	.string "Steven: Galactic didn't come here for\n"
	.string "the Pokémon at all.\p"
	.string "They came to dig up a relic that can\n"
	.string "summon a legendary Pokémon.$"

IronIsland_B2F_Left_Text_AoLGlobe4:
	.string "Steven: And that iron tablet they\n"
	.string "mentioned… I'd bet anything it was\l"
	.string "another Plate.\p"
	.string "If they're after one relic, there could\n"
	.string "be others out there.\p"
	.string "I don't like this, {PLAYER}. Not one bit.$"

IronIsland_B2F_Left_Text_AoLHeardGrunts:
	.string "Steven: {PLAYER}! I heard the battle.\n"
	.string "Those grunts ran past me shouting\l"
	.string "about a globe and an iron tablet…\p"
	.string "I had a look at the hole they were\n"
	.string "guarding. Something perfectly round\l"
	.string "was dug out of the rock there.\p"
	.string "It must have been the Lustrous Globe.\n"
	.string "The legends say it holds the power of\l"
	.string "Palkia, ruler of space.$"
