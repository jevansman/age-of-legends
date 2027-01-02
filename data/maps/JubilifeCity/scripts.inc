JubilifeCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, JubilifeCity_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, JubilifeCity_OnFrame
	.byte 0

JubilifeCity_OnTransition:
	aol_assistantisdawn
	goto_if_eq VAR_RESULT, MALE, JubilifeCity_EventScript_SetDawnGfx
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SINNOH_LUCAS
	end

JubilifeCity_EventScript_SetDawnGfx::
	aol_assistantisdawn
	goto_if_eq VAR_RESULT, FEMALE, JubilifeCity_EventScript_SetLucasGfx
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SINNOH_DAWN
	end
JubilifeCity_EventScript_SetLucasGfx:
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SINNOH_LUCAS
	end

JubilifeCity_EventScript_Sign10::
	msgbox JubilifeCity_Text_Sign10, MSGBOX_SIGN
	end

JubilifeCity_Text_Sign10:
	.string "Jubilife City\p"
	.string "The most modern city in Sinnoh.$"

JubilifeCity_EventScript_Sign8::
	msgbox JubilifeCity_Text_Sign8, MSGBOX_SIGN
	end

JubilifeCity_Text_Sign8:
	.string "Trainers' School\p"
	.string "Learn the basics of Pokémon\n"
	.string "battling!$"

JubilifeCity_EventScript_Sign2::
	msgbox JubilifeCity_Text_Sign2, MSGBOX_SIGN
	end

JubilifeCity_Text_Sign2:
	.string "PokéNav Company\p"
	.string "Making life easier for Trainers\n"
	.string "everywhere.$"

JubilifeCity_EventScript_Sign3::
	msgbox JubilifeCity_Text_Sign3, MSGBOX_SIGN
	end

JubilifeCity_Text_Sign3:
	.string "Jubilife TV\p"
	.string "Broadcasting across all of Sinnoh.$"

JubilifeCity_EventScript_PtNpc1::
	msgbox JubilifeCity_Text_PtNpc1, MSGBOX_NPC
	end

JubilifeCity_Text_PtNpc1:
	.string "When you walk with your Pokémon, they\n"
	.string "gradually grow friendlier.$"

JubilifeCity_EventScript_PtNpc2::
	msgbox JubilifeCity_Text_PtNpc2, MSGBOX_NPC
	end

JubilifeCity_Text_PtNpc2:
	.string "Hiya, where'd you come from?\p"
	.string "...\p"
	.string "Pallet Town, huh... In Kanto? You\n"
	.string "came all that way by ship?\p"
	.string "Jubilife City is a big place, so it\n"
	.string "might be a bit of a shock to you.$"

JubilifeCity_EventScript_PtNpc3::
	msgbox JubilifeCity_Text_PtNpc3, MSGBOX_NPC
	end

JubilifeCity_Text_PtNpc3:
	.string "The Trainers' School is where I\n"
	.string "learned everything I know!$"

JubilifeCity_EventScript_PtNpc4::
	msgbox JubilifeCity_Text_PtNpc4, MSGBOX_NPC
	end

JubilifeCity_Text_PtNpc4:
	.string "Did you see me on TV? I was in an\n"
	.string "interview!$"

JubilifeCity_EventScript_PtNpc5::
	lock
	faceplayer
	msgbox JubilifeCity_Text_PtNpc5, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JubilifeCity_EventScript_PtNpc5_No
	msgbox JubilifeCity_Text_PtNpc5_Yes, MSGBOX_DEFAULT
	release
	end

JubilifeCity_EventScript_PtNpc5_No:
	msgbox JubilifeCity_Text_PtNpc5_No, MSGBOX_DEFAULT
	release
	end

JubilifeCity_Text_PtNpc5:
	.string "Hello, Trainer! Do you know much about\n"
	.string "Pokémon?$"

JubilifeCity_EventScript_PtNpc6::
	msgbox JubilifeCity_Text_PtNpc6, MSGBOX_NPC
	end

JubilifeCity_Text_PtNpc6:
	.string "OK, set six Poké Balls in my belt...\p"
	.string "Yeah, that'll do it. At most, you can\n"
	.string "have six Pokémon with you.$"

JubilifeCity_EventScript_PtNpc7::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, JubilifeCity_EventScript_PtNpc7_SNVar0
	msgbox JubilifeCity_Text_PtNpc7, MSGBOX_DEFAULT
	release
	end
JubilifeCity_EventScript_PtNpc7_SNVar0:
	msgbox JubilifeCity_Text_PtNpc7_SNVar0, MSGBOX_DEFAULT
	release
	end

JubilifeCity_Text_PtNpc7:
	.string "Jubilife City's built on land they\n"
	.string "carved out of a mountain.\p"
	.string "The people and Pokémon of Oreburgh\n"
	.string "City helped out with that\l"
	.string "undertaking.$"

JubilifeCity_EventScript_PtNpc8::
	msgbox JubilifeCity_Text_PtNpc8, MSGBOX_NPC
	end

JubilifeCity_Text_PtNpc8:
	.string "Want to battle? Just kidding! I'm\n"
	.string "waiting for a friend.$"

JubilifeCity_EventScript_PtNpc9::
	msgbox JubilifeCity_Text_PtNpc9, MSGBOX_NPC
	end

JubilifeCity_Text_PtNpc9:
	.string "Trading Pokémon means connecting\n"
	.string "with friends, both old and new.\p"
	.string "That's awesome!$"

JubilifeCity_EventScript_PtNpc10::
	msgbox JubilifeCity_Text_PtNpc10, MSGBOX_NPC
	end

JubilifeCity_Text_PtNpc10:
	.string "I'm trading Pokémon with my buddy!$"

JubilifeCity_EventScript_PtNpc11::
	msgbox JubilifeCity_Text_PtNpc11, MSGBOX_NPC
	end

JubilifeCity_Text_PtNpc11:
	.string "I made my Pokémon hold an item before\n"
	.string "trading it.\p"
	.string "That will make the other Trainer\n"
	.string "double happy!$"

JubilifeCity_EventScript_Dawn::
	msgbox JubilifeCity_Text_SNJFollowD, MSGBOX_NPC
	end

JubilifeCity_EventScript_DawnScene::
	lockall
	applymovement LOCALID_JUBILIFE_DAWN, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walktoplayer LOCALID_JUBILIFE_DAWN, SN_SPEED_NORMAL, 0, 0
	waitmovement LOCALID_JUBILIFE_DAWN
	sn_playerface LOCALID_JUBILIFE_DAWN, 1
	waitmovement OBJ_EVENT_ID_PLAYER
	aol_assistantisdawn
	call_if_eq VAR_RESULT, MALE, JubilifeCity_Text_SNJAskD_Call
	call_if_eq VAR_RESULT, FEMALE, JubilifeCity_Text_SNJAskL_Call
	getpartysize
	buffernumberstring STR_VAR_1, VAR_RESULT
	goto_if_ge VAR_RESULT, 4, JubilifeCity_EventScript_SNJMany
	aol_assistantisdawn
	call_if_eq VAR_RESULT, MALE, JubilifeCity_Text_SNJFewD_Call
	call_if_eq VAR_RESULT, FEMALE, JubilifeCity_Text_SNJFewL_Call
	goto JubilifeCity_EventScript_SNJFollow
JubilifeCity_EventScript_SNJMany:
	aol_assistantisdawn
	call_if_eq VAR_RESULT, MALE, JubilifeCity_Text_SNJManyD_Call
	call_if_eq VAR_RESULT, FEMALE, JubilifeCity_Text_SNJManyL_Call
JubilifeCity_EventScript_SNJFollow:
	aol_assistantisdawn
	call_if_eq VAR_RESULT, MALE, JubilifeCity_Text_SNJFollowD_Call
	call_if_eq VAR_RESULT, FEMALE, JubilifeCity_Text_SNJFollowL_Call
	closemessage
	sn_walkto LOCALID_JUBILIFE_DAWN, 46, 40, SN_SPEED_NORMAL, DIR_NORTH, 0, 0
	sn_walkto OBJ_EVENT_ID_PLAYER, 47, 40, SN_SPEED_NORMAL, DIR_NORTH, 0, 1
	waitmovement LOCALID_JUBILIFE_DAWN
	waitmovement OBJ_EVENT_ID_PLAYER
	@ Age of Legends test 118: LOOKER is cut from the game; no VS RECORDER scene here.
	delay 30
	sn_walkto LOCALID_JUBILIFE_DAWN, 43, 37, SN_SPEED_NORMAL, DIR_EAST, 0, 0
	sn_walkto OBJ_EVENT_ID_PLAYER, 44, 37, SN_SPEED_NORMAL, DIR_WEST, 0, 1
	waitmovement LOCALID_JUBILIFE_DAWN
	waitmovement OBJ_EVENT_ID_PLAYER
	aol_assistantisdawn
	call_if_eq VAR_RESULT, MALE, JubilifeCity_Text_SNJSchoolD_Call
	call_if_eq VAR_RESULT, FEMALE, JubilifeCity_Text_SNJSchoolL_Call
	closemessage
	applymovement LOCALID_JUBILIFE_DAWN, Common_Movement_FaceRight
	waitmovement 0
	aol_assistantisdawn
	call_if_eq VAR_RESULT, MALE, JubilifeCity_Text_SNJRivalD_Call
	call_if_eq VAR_RESULT, FEMALE, JubilifeCity_Text_SNJRivalL_Call
	closemessage
	sn_walkto LOCALID_JUBILIFE_DAWN, 48, 55, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_JUBILIFE_DAWN
	removeobject LOCALID_JUBILIFE_DAWN
	setflag FLAG_HIDE_JUBILIFE_DAWN
	clearflag FLAG_HIDE_SCHOOL_BARRY
	setvar VAR_SINNOH_STORY, 13
	releaseall
	end

JubilifeCity_Text_SNJAskD_Call:
	msgbox JubilifeCity_Text_SNJAskD, MSGBOX_DEFAULT
	return

JubilifeCity_Text_SNJAskL_Call:
	msgbox JubilifeCity_Text_SNJAskL, MSGBOX_DEFAULT
	return

JubilifeCity_Text_SNJManyD_Call:
	msgbox JubilifeCity_Text_SNJManyD, MSGBOX_DEFAULT
	return

JubilifeCity_Text_SNJManyL_Call:
	msgbox JubilifeCity_Text_SNJManyL, MSGBOX_DEFAULT
	return

JubilifeCity_Text_SNJFewD_Call:
	msgbox JubilifeCity_Text_SNJFewD, MSGBOX_DEFAULT
	return

JubilifeCity_Text_SNJFewL_Call:
	msgbox JubilifeCity_Text_SNJFewL, MSGBOX_DEFAULT
	return

JubilifeCity_Text_SNJFollowD_Call:
	msgbox JubilifeCity_Text_SNJFollowD, MSGBOX_DEFAULT
	return

JubilifeCity_Text_SNJFollowL_Call:
	msgbox JubilifeCity_Text_SNJFollowL, MSGBOX_DEFAULT
	return

JubilifeCity_Text_SNJSchoolD_Call:
	msgbox JubilifeCity_Text_SNJSchoolD, MSGBOX_DEFAULT
	return

JubilifeCity_Text_SNJSchoolL_Call:
	msgbox JubilifeCity_Text_SNJSchoolL, MSGBOX_DEFAULT
	return

JubilifeCity_Text_SNJRivalD_Call:
	msgbox JubilifeCity_Text_SNJRivalD, MSGBOX_DEFAULT
	return

JubilifeCity_Text_SNJRivalL_Call:
	msgbox JubilifeCity_Text_SNJRivalL, MSGBOX_DEFAULT
	return

JubilifeCity_Text_SNJAskD:
	.string "Dawn: Hi, {PLAYER}! Are you catching\n"
	.string "Pokémon?$"
JubilifeCity_Text_SNJManyD:
	.string "Wow! You’ve already got {STR_VAR_1}\n"
	.string "Pokémon with you!\p"
	.string "At that pace, your Pokédex should be\n"
	.string "full in no time at all!$"
JubilifeCity_Text_SNJFewD:
	.string "...Um...\p"
	.string "I think you’d feel a lot safer if you\n"
	.string "were to catch some more.\p"
	.string "You know, like when you need to travel\n"
	.string "to faraway places.$"
JubilifeCity_Text_SNJFollowD:
	.string "Oh, I know! Don’t you think it’s better\n"
	.string "to know more about Pokémon?\p"
	.string "Sure it is! I know just the place.\p"
	.string "Come on! Don’t be shy. Follow me!$"
JubilifeCity_Text_SNJSchoolD:
	.string "{PLAYER}, here it is. It’s the Trainers’\n"
	.string "School.\p"
	.string "The name says it all!$"
JubilifeCity_Text_SNJRivalD:
	.string "I saw your friend {RIVAL} go in\n"
	.string "earlier.\p"
	.string "He could still be in there studying. OK,\n"
	.string "bye now!$"
JubilifeCity_Text_SNJAskL:
	.string "Lucas: Hey, {PLAYER}! How many Pokémon\n"
	.string "have you caught?$"
JubilifeCity_Text_SNJManyL:
	.string "Whoa! You already have {STR_VAR_1}\n"
	.string "Pokémon with you!$"
JubilifeCity_Text_SNJFewL:
	.string "Huh? I think you should catch some\n"
	.string "more.\p"
	.string "It might be more of a challenge raising\n"
	.string "a lot of Pokémon...\p"
	.string "But it’s worth it. The more Pokémon you\n"
	.string "have, the happier you’ll be.$"
JubilifeCity_Text_SNJFollowL:
	.string "Hey, that’s right! Don’t you think it’s\n"
	.string "better to know more about Pokémon?\p"
	.string "Sure it is! There’s this great place for\n"
	.string "that.\p"
	.string "Come on! It’s all right. Follow me.$"
JubilifeCity_Text_SNJSchoolL:
	.string "{PLAYER}, here we are. This is the\n"
	.string "Trainers’ School.\p"
	.string "The name says it all!$"
JubilifeCity_Text_SNJRivalL:
	.string "Your pal {RIVAL} went in earlier. He\n"
	.string "might still be studying in there.\p"
	.string "OK, see you around!$"
JubilifeCity_EventScript_PresidentScene::
	lockall
	applymovement LOCALID_JUBILIFE_PRESIDENT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_JUBILIFE_PRESIDENT, JubilifeCity_Movement_PresidentWalks
	waitmovement 0
	applymovement LOCALID_JUBILIFE_PRESIDENT, Common_Movement_FaceRight
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	@ Age of Legends test 109: you've had a POKéNAV since the start (MOM), so no coupon campaign: the
	@ president just admires it and JUBILIFE opens up (story 17, as getting the POKéNAV here used to do).
	msgbox JubilifeCity_Text_PresidentCampaign, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SINNOH_STORY, 17
	releaseall
	end

JubilifeCity_EventScript_President::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKENAV_GET, JubilifeCity_EventScript_PresidentAfter
	checkitem ITEM_COUPON_1
	goto_if_eq VAR_RESULT, FALSE, JubilifeCity_EventScript_PresidentNoCoupons
	checkitem ITEM_COUPON_2
	goto_if_eq VAR_RESULT, FALSE, JubilifeCity_EventScript_PresidentNoCoupons
	checkitem ITEM_COUPON_3
	goto_if_eq VAR_RESULT, FALSE, JubilifeCity_EventScript_PresidentNoCoupons
	msgbox JubilifeCity_Text_PresidentCoupons, MSGBOX_DEFAULT
	removeitem ITEM_COUPON_1
	removeitem ITEM_COUPON_2
	removeitem ITEM_COUPON_3
	playfanfare MUS_OBTAIN_ITEM
	message JubilifeCity_Text_ReceivedPokenav
	waitfanfare
	waitmessage
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_SN_RECEIVED_POKETCH
	call_if_eq VAR_SINNOH_STORY, 15, JubilifeCity_EventScript_SetStoryAfterPoketch
	msgbox JubilifeCity_Text_PresidentPokenav, MSGBOX_DEFAULT
	release
	end

@ Age of Legends: straight to 17. Story 16 was Barry's battle on Route 203.
JubilifeCity_EventScript_SetStoryAfterPoketch::
	setvar VAR_SINNOH_STORY, 17
	return

JubilifeCity_EventScript_PresidentNoCoupons::
	msgbox JubilifeCity_Text_PresidentNoCoupons, MSGBOX_DEFAULT
	release
	end

JubilifeCity_EventScript_PresidentAfter::
	call_if_eq VAR_SINNOH_STORY, 15, JubilifeCity_EventScript_SetStoryAfterPoketch
	msgbox JubilifeCity_Text_PresidentAfter, MSGBOX_DEFAULT
	release
	end

JubilifeCity_EventScript_BlockEast::
	lockall
	@ Age of Legends test 109: saves stopped at the old coupon campaign (story 15) already hold a POKéNAV
	goto_if_eq VAR_SINNOH_STORY, 15, JubilifeCity_EventScript_BlockEastPassWithPokenav
	goto_if_eq VAR_SINNOH_STORY, 15, JubilifeCity_EventScript_BlockEastPoketch
	msgbox JubilifeCity_Text_BlockEastSchool, MSGBOX_DEFAULT
	goto JubilifeCity_EventScript_BlockEastEnd
JubilifeCity_EventScript_BlockEastPassWithPokenav::
	goto_if_unset FLAG_SYS_POKENAV_GET, JubilifeCity_EventScript_BlockEastPoketch
	setvar VAR_SINNOH_STORY, 17
	releaseall
	end

JubilifeCity_EventScript_BlockEastPoketch::
	msgbox JubilifeCity_Text_BlockEastNorth, MSGBOX_DEFAULT
JubilifeCity_EventScript_BlockEastEnd::
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkLeft
	waitmovement 0
	releaseall
	end

JubilifeCity_EventScript_Clown1::
	lock
	faceplayer
	checkitem ITEM_COUPON_1
	goto_if_eq VAR_RESULT, TRUE, JubilifeCity_EventScript_ClownDone
	goto_if_set FLAG_SYS_POKENAV_GET, JubilifeCity_EventScript_AoLClown1
	msgbox JubilifeCity_Text_ClownQuiz1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JubilifeCity_EventScript_ClownWrong
	msgbox JubilifeCity_Text_ClownRight, MSGBOX_DEFAULT
	giveitem ITEM_COUPON_1
	goto JubilifeCity_EventScript_ClownRight

JubilifeCity_EventScript_Clown2::
	lock
	faceplayer
	checkitem ITEM_COUPON_2
	goto_if_eq VAR_RESULT, TRUE, JubilifeCity_EventScript_ClownDone
	goto_if_set FLAG_SYS_POKENAV_GET, JubilifeCity_EventScript_AoLClown2
	msgbox JubilifeCity_Text_ClownQuiz2, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JubilifeCity_EventScript_ClownWrong
	msgbox JubilifeCity_Text_ClownRight, MSGBOX_DEFAULT
	giveitem ITEM_COUPON_2
	goto JubilifeCity_EventScript_ClownRight

JubilifeCity_EventScript_Clown3::
	lock
	faceplayer
	checkitem ITEM_COUPON_3
	goto_if_eq VAR_RESULT, TRUE, JubilifeCity_EventScript_ClownDone
	goto_if_set FLAG_SYS_POKENAV_GET, JubilifeCity_EventScript_AoLClown3
	msgbox JubilifeCity_Text_ClownQuiz3, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JubilifeCity_EventScript_ClownWrong
	msgbox JubilifeCity_Text_ClownRight, MSGBOX_DEFAULT
	giveitem ITEM_COUPON_3
	goto JubilifeCity_EventScript_ClownRight

JubilifeCity_EventScript_ClownRight::
	msgbox JubilifeCity_Text_ClownRight2, MSGBOX_DEFAULT
	release
	end

JubilifeCity_EventScript_ClownWrong::
	msgbox JubilifeCity_Text_ClownWrong, MSGBOX_DEFAULT
	release
	end

@ everyone has had a PokeNav since home, so the coupon campaign never runs; the clowns used to
@ say "You already have my Coupon!" to people who had never seen one. (Draft lines.)
JubilifeCity_EventScript_AoLClown1::
	msgbox JubilifeCity_Text_AoLClown1, MSGBOX_DEFAULT
	release
	end

JubilifeCity_EventScript_AoLClown2::
	msgbox JubilifeCity_Text_AoLClown2, MSGBOX_DEFAULT
	release
	end

JubilifeCity_EventScript_AoLClown3::
	msgbox JubilifeCity_Text_AoLClown3, MSGBOX_DEFAULT
	release
	end

JubilifeCity_EventScript_ClownDone::
	msgbox JubilifeCity_Text_ClownDone, MSGBOX_DEFAULT
	release
	end

JubilifeCity_EventScript_Rowan::
JubilifeCity_EventScript_GalacticScene::
	lockall
	call Sinnoh_EventScript_BufferCounterpartName
	applymovement LOCALID_JUBILIFE_GRUNT_1, Common_Movement_ExclamationMark
	waitmovement 0
	aol_assistantisdawn
	call_if_eq VAR_RESULT, MALE, JubilifeCity_Text_GruntsThreaten_ScrD
	call_if_eq VAR_RESULT, FEMALE, JubilifeCity_Text_GruntsThreaten_ScrL
	closemessage
	getplayerxy VAR_0x8008, VAR_0x8009
	subvar VAR_0x8008, 1
	setobjectxyperm LOCALID_JUBILIFE_DAWN, VAR_0x8008, VAR_0x8009
	clearflag FLAG_HIDE_JUBILIFE_DAWN
	addobject LOCALID_JUBILIFE_DAWN
	applymovement LOCALID_JUBILIFE_DAWN, Common_Movement_FaceUp
	waitmovement 0
	aol_assistantisdawn
	goto_if_eq VAR_RESULT, FEMALE, JubilifeCity_EventScript_SNMulti_PL
	switch VAR_STARTER_MON
	case 0, JubilifeCity_EventScript_SNMulti_PD0
	case 1, JubilifeCity_EventScript_SNMulti_PD1
	case 2, JubilifeCity_EventScript_SNMulti_PD2
JubilifeCity_EventScript_SNMulti_PD0:
	setfollowernpc LOCALID_JUBILIFE_DAWN, FNPC_ALL_LAND, 0, PARTNER_DAWN_J_TURTWIG
	goto JubilifeCity_EventScript_SNMulti_Battle
JubilifeCity_EventScript_SNMulti_PD1:
	setfollowernpc LOCALID_JUBILIFE_DAWN, FNPC_ALL_LAND, 0, PARTNER_DAWN_J_CHIMCHAR
	goto JubilifeCity_EventScript_SNMulti_Battle
JubilifeCity_EventScript_SNMulti_PD2:
	setfollowernpc LOCALID_JUBILIFE_DAWN, FNPC_ALL_LAND, 0, PARTNER_DAWN_J_PIPLUP
	goto JubilifeCity_EventScript_SNMulti_Battle
JubilifeCity_EventScript_SNMulti_PL:
	switch VAR_STARTER_MON
	case 0, JubilifeCity_EventScript_SNMulti_PL0
	case 1, JubilifeCity_EventScript_SNMulti_PL1
	case 2, JubilifeCity_EventScript_SNMulti_PL2
JubilifeCity_EventScript_SNMulti_PL0:
	setfollowernpc LOCALID_JUBILIFE_DAWN, FNPC_ALL_LAND, 0, PARTNER_LUCAS_J_TURTWIG
	goto JubilifeCity_EventScript_SNMulti_Battle
JubilifeCity_EventScript_SNMulti_PL1:
	setfollowernpc LOCALID_JUBILIFE_DAWN, FNPC_ALL_LAND, 0, PARTNER_LUCAS_J_CHIMCHAR
	goto JubilifeCity_EventScript_SNMulti_Battle
JubilifeCity_EventScript_SNMulti_PL2:
	setfollowernpc LOCALID_JUBILIFE_DAWN, FNPC_ALL_LAND, 0, PARTNER_LUCAS_J_PIPLUP
	goto JubilifeCity_EventScript_SNMulti_Battle
JubilifeCity_EventScript_SNMulti_Battle:
	trainerbattle_two_trainers_sn TRAINER_GALACTIC_JUBILIFE_1, JubilifeCity_Text_Grunt1Defeat, TRAINER_GALACTIC_JUBILIFE_2, JubilifeCity_Text_Grunt2Defeat
	destroyfollowernpc
	setobjectxyperm LOCALID_JUBILIFE_DAWN, VAR_0x8008, VAR_0x8009
	clearflag FLAG_HIDE_JUBILIFE_DAWN
	addobject LOCALID_JUBILIFE_DAWN
	msgbox JubilifeCity_Text_GruntsFlee, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_JUBILIFE_GRUNT_1
	removeobject LOCALID_JUBILIFE_GRUNT_2
	fadescreenswapbuffers FADE_FROM_BLACK
	aol_assistantisdawn
	call_if_eq VAR_RESULT, MALE, JubilifeCity_Text_RowanThanks_ScrD
	call_if_eq VAR_RESULT, FEMALE, JubilifeCity_Text_RowanThanks_ScrL
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_JUBILIFE_ROWAN
	removeobject LOCALID_JUBILIFE_DAWN
	setflag FLAG_HIDE_JUBILIFE_DAWN
	setflag FLAG_HIDE_JUBILIFE_GRUNTS
	fadescreenswapbuffers FADE_FROM_BLACK
	setvar VAR_SINNOH_STORY, 20
	releaseall
	end

JubilifeCity_EventScript_Looker::
	lock
	faceplayer
	msgbox JubilifeCity_Text_Looker, MSGBOX_DEFAULT
	release
	end

JubilifeCity_Text_BlockEastSchool:
	.string "I have to deliver {RIVAL}'s Parcel\n"
	.string "first. He's somewhere in Jubilife.$"

JubilifeCity_Text_BlockEastNorth:
	.string "There's a PokéNav campaign on in\n"
	.string "Jubilife. Maybe I should collect\l"
	.string "those Coupons first.$"

JubilifeCity_Text_ClownQuiz1:
	.string "PokéNav campaign quiz! Answer\n"
	.string "correctly to win a Coupon!\p"
	.string "Does a Pokémon grow by defeating\n"
	.string "others and gaining EXP. Points?$"

JubilifeCity_Text_ClownQuiz2:
	.string "PokéNav campaign quiz time!\p"
	.string "Just like Pokémon have types, do\n"
	.string "moves have types too?$"

JubilifeCity_Text_ClownQuiz3:
	.string "Last PokéNav campaign quiz! Ready?\p"
	.string "Can a Pokémon hold an item?$"

JubilifeCity_Text_ClownRight:
	.string "Correct! Here's your Coupon!$"

JubilifeCity_Text_ClownRight2:
	.string "Collect all three Coupons and\n"
	.string "bring them to the PokéNav\l"
	.string "Company's president!$"

JubilifeCity_Text_ClownWrong:
	.string "Ooh, so close! Think it over and\n"
	.string "try again!$"

JubilifeCity_Text_AoLClown1:
	.string "Honk honk! The PokéNav Company hired\n"
	.string "us to make people smile!\p"
	.string "You've got a PokéNav already? Then\n"
	.string "my work here is done!$"

JubilifeCity_Text_AoLClown2:
	.string "Did you know? A Pokémon can hold a\n"
	.string "Berry and eat it in the middle of\l"
	.string "a battle!\p"
	.string "I held a pie once. That didn't end\n"
	.string "well.$"

JubilifeCity_Text_AoLClown3:
	.string "There are three of us clowns in\n"
	.string "Jubilife. Have you met us all?\p"
	.string "The prize is a big smile!\n"
	.string "Here you go!$"

JubilifeCity_Text_ClownDone:
	.string "You already have my Coupon! Go\n"
	.string "find the others!$"

JubilifeCity_Text_GruntsThreaten:
	.string "Mystery man: Now, now, now, now, now!\n"
	.string "Professor Rowan, you must comply.\p"
	.string "Hand over all your research findings.\n"
	.string "For free, naturally.\p"
	.string "Failure to comply will result in a\n"
	.string "painful time for your assistant.\p"
	.string "Rowan: Quiet, you lot! Why must you be\n"
	.string "such a nuisance?\p"
	.string "Let me list some lessons you still need\n"
	.string "to learn.\p"
	.string "?1: Don’t loiter about for no good\n"
	.string "reason.\p"
	.string "?2: Don’t interrupt others while they\n"
	.string "are attempting to converse.\p"
	.string "?3: If you don’t get your way, don’t\n"
	.string "raise your voice to be intimidating.\p"
	.string "?4: Don’t think you’ve grown strong\n"
	.string "just because you’re in a group.\p"
	.string "?5: What is with those outlandish\n"
	.string "outfits you have on?\p"
	.string "Mystery man: Oh, professor of Pokémon,\n"
	.string "must you be so difficult?\p"
	.string "We are speaking to you on business.\n"
	.string "Because this is work for us.\p"
	.string "What we’re saying is--we demand you\n"
	.string "comply with our demands.\p"
	.string "Rowan: My goodness... You call\n"
	.string "yourselves adults?\p"
	.string "You kids, don’t grow up to be like these\n"
	.string "sorry specimens.\p"
	.string "Mystery man: Eeeeeh! You had to make\n"
	.string "this personal!\p"
	.string "You have forced our hand into making a\n"
	.string "show of force!\p"
	.string "We will make you regret insulting Team\n"
	.string "Galactic!\p"
	.string "Rowan: You kids, give these thugs a\n"
	.string "lesson in civility, please.\p"
	.string "{STR_VAR_1}: {PLAYER}! Let’s battle\n"
	.string "together!$"

JubilifeCity_Text_Grunt1Defeat:
	.string "How did a kid beat me?!$"

JubilifeCity_Text_Grunt2Defeat:
	.string "No way... This isn't over!$"

JubilifeCity_Text_GruntsFlee:
	.string "Grunt 1: You leave us no option. We will\n"
	.string "retreat for now.\p"
	.string "We shall do so because Team Galactic is\n"
	.string "benevolent to all.$"

JubilifeCity_Text_RowanThanks:
	.string "Rowan: That lot... They called\n"
	.string "themselves Team Galactic.\p"
	.string "When Pokémon evolve, they seem to\n"
	.string "release some type of energy...\p"
	.string "However, I believe that it’s a mystic\n"
	.string "power far beyond our control.\p"
	.string "But Team Galactic seems to be studying\n"
	.string "that power’s potential.\p"
	.string "They want to know if it can be used as\n"
	.string "energy for something...\p"
	.string "{STR_VAR_1}: {PLAYER}, did you know?\p"
	.string "The professor studies the evolution\n"
	.string "of Pokémon, too.\p"
	.string "According to his research, 90% of all\n"
	.string "Pokémon are somehow tied to evolution!\p"
	.string "Well, maybe that’s the reason those\n"
	.string "people tried to take the professor’s\p"
	.string "research data by force.\p"
	.string "That’s really unforgivable!\p"
	.string "Rowan: It’s all over, so you can relax\n"
	.string "now.\p"
	.string "Still, thanks to you two, nothing came\n"
	.string "of that situation. I appreciate that.\p"
	.string "Incidentally, {PLAYER}. Kudos to you\n"
	.string "for your battling skill.\p"
	.string "It got me thinking. Why don’t you\n"
	.string "collect all the Gym Badges of Sinnoh?\p"
	.string "Doing so, you will be sure to encounter\n"
	.string "lots of Pokémon.\p"
	.string "That, of course, means your Pokédex\n"
	.string "pages will continuously fill up.\p"
	.string "In other words, it will be of great help\n"
	.string "to my research.\p"
	.string "That said, the Pokémon I gave you is\n"
	.string "yours to keep.\p"
	.string "Dawn, stay close to that Ash boy on\n"
	.string "the road. This lot may be back.\p"
	.string "Take care now, both of you.$"

JubilifeCity_Text_Looker:
	.string "Looker: Hello, my friend. Have you\n"
	.string "visited the Trainers’ School?\p"
	.string "Did your friend not guide you there\n"
	.string "earlier?$"

JubilifeCity_Text_PresidentCampaign:
	.string "Hello there! I'm the president of\n"
	.string "the PokéNav Company.\p"
	.string "Oh! You already carry one of our\n"
	.string "PokéNavs! A fine choice.\p"
	.string "It has a map of every region you\n"
	.string "visit, and a phone for the people\l"
	.string "who matter. Use it well!$"

JubilifeCity_Text_PresidentNoCoupons:
	.string "Find all three clowns and bring me\n"
	.string "their Coupons. They're somewhere\l"
	.string "in Jubilife!$"

JubilifeCity_Text_PresidentCoupons:
	.string "Wonderful! You found all three\n"
	.string "Coupons! Here's your prize!$"

JubilifeCity_Text_ReceivedPokenav:
	.string "{PLAYER} received the PokéNav!$"

JubilifeCity_Text_PresidentPokenav:
	.string "The PokéNav has a map and much\n"
	.string "more. It will help you on your\l"
	.string "journey!$"

JubilifeCity_Text_PresidentAfter:
	.string "How do you like your PokéNav? Use\n"
	.string "it well!$"

JubilifeCity_OnFrame:
	map_script_2 VAR_SINNOH_STORY, 14, JubilifeCity_EventScript_PresidentScene
	.2byte 0

JubilifeCity_EventScript_LookerScene::
	lockall
	goto_if_lt VAR_SINNOH_STORY, 12, JubilifeCity_EventScript_LookerEnd
@ Age of Legends: Dawn is off with Ash, so Looker comes down the north
@ street and picks on you himself. 0x8008 = your x; 0x8004 = his x, kept
@ inside the street (48-51) so he never walks through a wall.
	getplayerxy VAR_0x8008, VAR_0x8009
	copyvar VAR_0x8004, VAR_0x8008
	call_if_lt VAR_0x8004, 48, JubilifeCity_EventScript_LookerClampLo
	call_if_gt VAR_0x8004, 51, JubilifeCity_EventScript_LookerClampHi
	setobjectxyperm LOCALID_JUBILIFE_LOOKER, VAR_0x8004, 33
	clearflag FLAG_HIDE_JUBILIFE_LOOKER
	addobject LOCALID_JUBILIFE_LOOKER
	applymovement LOCALID_JUBILIFE_LOOKER, JubilifeCity_Movement_LookerIntoView
	waitmovement 0
	applymovement LOCALID_JUBILIFE_LOOKER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	delay 40
	call JubilifeCity_EventScript_LookerApproach
	msgbox JubilifeCity_Text_LookerIntro_AoL, MSGBOX_DEFAULT
	giveitem ITEM_VS_RECORDER
	msgbox JubilifeCity_Text_LookerBye_AoL, MSGBOX_DEFAULT
	closemessage
	call JubilifeCity_EventScript_LookerLeave
	removeobject LOCALID_JUBILIFE_LOOKER
	setflag FLAG_HIDE_JUBILIFE_LOOKER
	setvar VAR_SINNOH_LOOKER, 1
JubilifeCity_EventScript_LookerEnd::
	releaseall
	end

JubilifeCity_EventScript_LookerClampLo::
	setvar VAR_0x8004, 48
	return

JubilifeCity_EventScript_LookerClampHi::
	setvar VAR_0x8004, 51
	return

@ Straight down to the tile above you, or down onto your row and along
@ to the tile beside you.
JubilifeCity_EventScript_LookerApproach::
	goto_if_eq VAR_0x8004, VAR_0x8008, JubilifeCity_EventScript_LookerApproachAbove
	applymovement LOCALID_JUBILIFE_LOOKER, JubilifeCity_Movement_LookerDown3
	waitmovement 0
	copyvar VAR_0x8005, VAR_0x8008
	call_if_lt VAR_0x8004, VAR_0x8008, JubilifeCity_EventScript_LookerStopLeftOfYou
	call_if_gt VAR_0x8004, VAR_0x8008, JubilifeCity_EventScript_LookerStopRightOfYou
JubilifeCity_EventScript_LookerAlongLoop::
	goto_if_eq VAR_0x8004, VAR_0x8005, JubilifeCity_EventScript_LookerAlongDone
	call_if_lt VAR_0x8004, VAR_0x8005, JubilifeCity_EventScript_LookerStepRight
	call_if_gt VAR_0x8004, VAR_0x8005, JubilifeCity_EventScript_LookerStepLeft
	goto JubilifeCity_EventScript_LookerAlongLoop
JubilifeCity_EventScript_LookerAlongDone::
	call_if_lt VAR_0x8004, VAR_0x8008, JubilifeCity_EventScript_LookerFaceEachOtherR
	call_if_gt VAR_0x8004, VAR_0x8008, JubilifeCity_EventScript_LookerFaceEachOtherL
	return

JubilifeCity_EventScript_LookerApproachAbove::
	applymovement LOCALID_JUBILIFE_LOOKER, JubilifeCity_Movement_LookerDown2
	waitmovement 0
	return

JubilifeCity_EventScript_LookerStopLeftOfYou::
	subvar VAR_0x8005, 1
	return

JubilifeCity_EventScript_LookerStopRightOfYou::
	addvar VAR_0x8005, 1
	return

JubilifeCity_EventScript_LookerStepRight::
	applymovement LOCALID_JUBILIFE_LOOKER, Common_Movement_WalkRight
	waitmovement 0
	addvar VAR_0x8004, 1
	return

JubilifeCity_EventScript_LookerStepLeft::
	applymovement LOCALID_JUBILIFE_LOOKER, Common_Movement_WalkLeft
	waitmovement 0
	subvar VAR_0x8004, 1
	return

@ Looker ends up on your left (he is facing right) or on your right.
JubilifeCity_EventScript_LookerFaceEachOtherR::
	applymovement LOCALID_JUBILIFE_LOOKER, Common_Movement_FaceRight
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	return

JubilifeCity_EventScript_LookerFaceEachOtherL::
	applymovement LOCALID_JUBILIFE_LOOKER, Common_Movement_FaceLeft
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	return

@ He hurries back the way he came and up the north street.
JubilifeCity_EventScript_LookerLeave::
	goto_if_eq VAR_0x8004, VAR_0x8008, JubilifeCity_EventScript_LookerLeaveAbove
	call_if_lt VAR_0x8008, 48, JubilifeCity_EventScript_LookerClampLo8008
	call_if_gt VAR_0x8008, 51, JubilifeCity_EventScript_LookerClampHi8008
JubilifeCity_EventScript_LookerBackLoop::
	goto_if_eq VAR_0x8004, VAR_0x8008, JubilifeCity_EventScript_LookerBackDone
	call_if_lt VAR_0x8004, VAR_0x8008, JubilifeCity_EventScript_LookerFastRight
	call_if_gt VAR_0x8004, VAR_0x8008, JubilifeCity_EventScript_LookerFastLeft
	goto JubilifeCity_EventScript_LookerBackLoop
JubilifeCity_EventScript_LookerBackDone::
	applymovement LOCALID_JUBILIFE_LOOKER, JubilifeCity_Movement_LookerUpAndAway6
	waitmovement 0
	return

JubilifeCity_EventScript_LookerLeaveAbove::
	applymovement LOCALID_JUBILIFE_LOOKER, JubilifeCity_Movement_LookerUpAndAway5
	waitmovement 0
	return

JubilifeCity_EventScript_LookerClampLo8008::
	setvar VAR_0x8008, 48
	return

JubilifeCity_EventScript_LookerClampHi8008::
	setvar VAR_0x8008, 51
	return

JubilifeCity_EventScript_LookerFastRight::
	applymovement LOCALID_JUBILIFE_LOOKER, JubilifeCity_Movement_LookerFastRight
	waitmovement 0
	addvar VAR_0x8004, 1
	return

JubilifeCity_EventScript_LookerFastLeft::
	applymovement LOCALID_JUBILIFE_LOOKER, JubilifeCity_Movement_LookerFastLeft
	waitmovement 0
	subvar VAR_0x8004, 1
	return

JubilifeCity_Movement_LookerIntoView:
	walk_down
	walk_down
	walk_down
	step_end

JubilifeCity_Movement_LookerDown2:
	walk_fast_down
	walk_fast_down
	step_end

JubilifeCity_Movement_LookerDown3:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

JubilifeCity_Movement_LookerFastRight:
	walk_fast_right
	step_end

JubilifeCity_Movement_LookerFastLeft:
	walk_fast_left
	step_end

JubilifeCity_Movement_LookerUpAndAway5:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

JubilifeCity_Movement_LookerUpAndAway6:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

JubilifeCity_Text_LookerIntro_AoL:
	.string "???: ...!\p"
	.string "You there! You have been watching me,\n"
	.string "have you not?\p"
	.string "How did you know? How did you unmask\n"
	.string "me as a member of the International\l"
	.string "Police?!\p"
	.string "...Hm? You were only passing by?\p"
	.string "Heh. I know better than to believe that.\n"
	.string "No, no, no.\p"
	.string "You recognized right away that I was\n"
	.string "someone extraordinary.\p"
	.string "Your power of observation is fearsome!\n"
	.string "Quite admirable, you are!\p"
	.string "Looker: Now that my cover has been\n"
	.string "blown, let me introduce myself.\p"
	.string "I am a globe-trotting elite of the\n"
	.string "International Police.\p"
	.string "My name... Ah, no, I shall inform you only\n"
	.string "of my code name.\p"
	.string "My code name, it is Looker. It is what\n"
	.string "they all call me.\p"
	.string "In Sinnoh, there are criminals stealing\n"
	.string "the Pokémon of others.\p"
	.string "I have, therefore, been on the lookout\n"
	.string "for characters arousing my suspicion.\p"
	.string "You are a Trainer, yes? Perhaps you\n"
	.string "can make use of this?$"

JubilifeCity_Text_LookerBye_AoL:
	.string "Looker: Also, I have a request.\p"
	.string "If you were to see me again, I ask that\n"
	.string "you not talk to me, for I am on duty.\p"
	.string "...Actually, yes, yes, you may speak to\n"
	.string "me. You must.\p"
	.string "Not because I am lonely, no, no! You\n"
	.string "must inform me of bad guys!\p"
	.string "You must inform me of any happenings!$"

JubilifeCity_Movement_PresidentWalks:
	walk_up
	walk_right
	step_end

JubilifeCity_EventScript_BlockNorth::
	@ Age of Legends test 114: a rockslide on ROUTE 204, kept shut by the OREBURGH MINE's site
	@ supervisor until ROARK's crew clears it after your badge.
	lockall
	applymovement LOCALID_AOL_JUB_SUPERVISOR, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox JubilifeCity_Text_AoLRoadShut, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
	end

JubilifeCity_EventScript_AoLSupervisor::
	lock
	faceplayer
	goto_if_ge VAR_SINNOH_STORY, 19, JubilifeCity_EventScript_AoLSupervisorClear
	msgbox JubilifeCity_Text_AoLRoadShut, MSGBOX_DEFAULT
	release
	end
JubilifeCity_EventScript_AoLSupervisorClear:
	msgbox JubilifeCity_Text_AoLRoadOpen, MSGBOX_DEFAULT
	goto JubilifeCity_EventScript_AoLRockslideGone

JubilifeCity_EventScript_AoLRock::
	msgbox JubilifeCity_Text_AoLRock, MSGBOX_SIGN
	end

JubilifeCity_EventScript_AoLRockslideCleared::
	lockall
	applymovement LOCALID_AOL_JUB_SUPERVISOR, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox JubilifeCity_Text_AoLRoadOpen, MSGBOX_DEFAULT
JubilifeCity_EventScript_AoLRockslideGone:
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_AOL_HIDE_JUB_ROCKSLIDE
	removeobject LOCALID_AOL_JUB_SUPERVISOR
	removeobject LOCALID_AOL_JUB_ROCK1
	removeobject LOCALID_AOL_JUB_ROCK2
	removeobject LOCALID_AOL_JUB_ROCK3
	removeobject LOCALID_AOL_JUB_ROCK4
	setvar VAR_SINNOH_STORY, 20
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

JubilifeCity_Text_AoLRoadShut:
	.string "Site Supervisor: Whoa, hold up!\n"
	.string "This road's shut.\p"
	.string "We had a rockslide on Route 204 last\n"
	.string "night. There's rock all over the track.\p"
	.string "Nobody goes through till Roark's crew\n"
	.string "from the Oreburgh Mine clears it.\p"
	.string "Sorry, kid. Safety first!$"

JubilifeCity_Text_AoLRoadOpen:
	.string "Site Supervisor: Oh, it's you! Roark\n"
	.string "told me all about your battle.\p"
	.string "His crew came up first thing this\n"
	.string "morning and shifted the last of it.\p"
	.string "Road's open! Watch your step on\n"
	.string "Route 204. The ground's still loose.$"

JubilifeCity_Text_AoLRock:
	.string "A big chunk of rock from the\n"
	.string "rockslide.$"

JubilifeCity_EventScript_Sign1::
	msgbox JubilifeCity_Text_Sign1, MSGBOX_SIGN
	end

JubilifeCity_Text_Sign1:
	.string "Jubilife City\p"
	.string "The most modern city in Sinnoh.$"

JubilifeCity_EventScript_Sign5::
	msgbox JubilifeCity_Text_Sign5, MSGBOX_SIGN
	end

JubilifeCity_Text_Sign5:
	.string "Jubilife City\p"
	.string "The most modern city in Sinnoh.$"

JubilifeCity_EventScript_Sign6::
	msgbox JubilifeCity_Text_Sign6, MSGBOX_SIGN
	end

JubilifeCity_Text_Sign6:
	.string "Jubilife City\p"
	.string "The most modern city in Sinnoh.$"

JubilifeCity_EventScript_Sign7::
	msgbox JubilifeCity_Text_Sign7, MSGBOX_SIGN
	end

JubilifeCity_Text_Sign7:
	.string "Jubilife City\p"
	.string "The most modern city in Sinnoh.$"

JubilifeCity_EventScript_Sign4::
	msgbox JubilifeCity_Text_Sign4, MSGBOX_SIGN
	end

JubilifeCity_Text_Sign4:
	.string "Condominiums$"

JubilifeCity_EventScript_Sign9::
	msgbox JubilifeCity_Text_Sign9, MSGBOX_SIGN
	end

JubilifeCity_Text_Sign9:
	.string "Jubilife City\p"
	.string "The most modern city in Sinnoh.$"

JubilifeCity_Text_PtNpc5_Yes:
	.string "Ah, I see! You are knowledgeable!\p"
	.string "I imagine you wouldn't see the need to\n"
	.string "visit the Trainers' School, then.\p"
	.string "But do visit if you have the time. You\n"
	.string "may discover something new!$"

JubilifeCity_Text_PtNpc5_No:
	.string "Oh, you're not knowledgeable... But not\n"
	.string "to worry!\p"
	.string "There's the Trainers' School.\p"
	.string "The school will teach you the basics\n"
	.string "of Pokémon.$"

JubilifeCity_Text_GruntsThreaten_ScrD:
	aol_assistantisdawn
	call_if_eq VAR_RESULT, FEMALE, JubilifeCity_Text_GruntsThreaten_SNLucasCall
	call_if_ne VAR_RESULT, FEMALE, JubilifeCity_Text_GruntsThreaten_SNDawnCall
	return
JubilifeCity_Text_GruntsThreaten_ScrL:
	msgbox JubilifeCity_Text_GruntsThreaten_Lu, MSGBOX_DEFAULT
	return

JubilifeCity_Text_GruntsThreaten_Lu:
	.string "Mystery man: Now, now, now, now, now!\n"
	.string "Professor Rowan, you must comply.\p"
	.string "Hand over all your research findings.\n"
	.string "For free, naturally.\p"
	.string "Failure to comply will result in a\n"
	.string "painful time for your assistant.\p"
	.string "Rowan: Quiet, you lot! Why must you be\n"
	.string "such a nuisance?\p"
	.string "Let me list some lessons you still need\n"
	.string "to learn.\p"
	.string "?1: Don’t loiter about for no good\n"
	.string "reason.\p"
	.string "?2: Don’t interrupt others while they\n"
	.string "are attempting to converse.\p"
	.string "?3: If you don’t get your way, don’t\n"
	.string "raise your voice to be intimidating.\p"
	.string "?4: Don’t think you’ve grown strong\n"
	.string "just because you’re in a group.\p"
	.string "?5: What is with those outlandish\n"
	.string "outfits you have on?\p"
	.string "Mystery man: Oh, professor of Pokémon,\n"
	.string "must you be so difficult?\p"
	.string "We are speaking to you on business.\n"
	.string "Because this is work for us.\p"
	.string "What we’re saying is--we demand you\n"
	.string "comply with our demands.\p"
	.string "Rowan: My goodness... You call\n"
	.string "yourselves adults?\p"
	.string "You kids, don’t grow up to be like these\n"
	.string "sorry specimens.\p"
	.string "Mystery man: Eeeeeh! You had to make\n"
	.string "this personal!\p"
	.string "You have forced our hand into making a\n"
	.string "show of force!\p"
	.string "We will make you regret insulting Team\n"
	.string "Galactic!\p"
	.string "Rowan: You kids, give these thugs a\n"
	.string "lesson in civility, please.\p"
	.string "{STR_VAR_1}: {PLAYER}! Join me and\n"
	.string "battle these guys!$"

JubilifeCity_Text_RowanThanks_ScrD:
	aol_assistantisdawn
	call_if_eq VAR_RESULT, FEMALE, JubilifeCity_Text_RowanThanks_SNLucasCall
	call_if_ne VAR_RESULT, FEMALE, JubilifeCity_Text_RowanThanks_SNDawnCall
	return
JubilifeCity_Text_RowanThanks_ScrL:
	msgbox JubilifeCity_Text_RowanThanks_Lu, MSGBOX_DEFAULT
	return

JubilifeCity_Text_RowanThanks_Lu:
	.string "Rowan: That lot... They called\n"
	.string "themselves Team Galactic.\p"
	.string "When Pokémon evolve, they seem to\n"
	.string "release some type of energy...\p"
	.string "However, I believe that it’s a mystic\n"
	.string "power far beyond our control.\p"
	.string "But Team Galactic seems to be studying\n"
	.string "that power’s potential.\p"
	.string "They want to know if it can be used as\n"
	.string "energy for something...\p"
	.string "{STR_VAR_1}: {PLAYER}, did you know\n"
	.string "about this?\p"
	.string "The professor studies the evolution\n"
	.string "of Pokémon, too.\p"
	.string "According to his research, 90% of all\n"
	.string "Pokémon are somehow tied to evolution!\p"
	.string "Maybe that’s the reason those goons\n"
	.string "tried to take the professor’s\p"
	.string "research data.\p"
	.string "They’re not allowed to do that!\p"
	.string "Rowan: It’s all over, so you can relax\n"
	.string "now.\p"
	.string "Still, thanks to you two, nothing came\n"
	.string "of that situation. I appreciate that.\p"
	.string "Incidentally, {PLAYER}. Kudos to you\n"
	.string "for your battling skill.\p"
	.string "It got me thinking. Why don’t you\n"
	.string "collect all the Gym Badges of Sinnoh?\p"
	.string "Doing so, you will be sure to encounter\n"
	.string "lots of Pokémon.\p"
	.string "That, of course, means your Pokédex\n"
	.string "pages will continuously fill up.\p"
	.string "In other words, it will be of great help\n"
	.string "to my research.\p"
	.string "That said, I’ve given you your first\n"
	.string "Pokémon and Pokédex as yours to keep.\p"
	.string "You’re free to do with them as you wish.\n"
	.string "Take care now.$"

JubilifeCity_Text_GruntsThreaten_SNDawnCall:
	msgbox JubilifeCity_Text_GruntsThreaten, MSGBOX_DEFAULT
	return

JubilifeCity_Text_GruntsThreaten_SNLucasCall:
	msgbox JubilifeCity_Text_GruntsThreaten_SNLu, MSGBOX_DEFAULT
	return

JubilifeCity_Text_GruntsThreaten_SNLu:
	.string "Mystery man: Now, now, now, now, now!\n"
	.string "Professor Rowan, you must comply.\p"
	.string "Hand over all your research findings.\n"
	.string "For free, naturally.\p"
	.string "Failure to comply will result in a\n"
	.string "painful time for your assistant.\p"
	.string "Rowan: Quiet, you lot! Why must you be\n"
	.string "such a nuisance?\p"
	.string "Let me list some lessons you still need\n"
	.string "to learn.\p"
	.string "?1: Don’t loiter about for no good\n"
	.string "reason.\p"
	.string "?2: Don’t interrupt others while they\n"
	.string "are attempting to converse.\p"
	.string "?3: If you don’t get your way, don’t\n"
	.string "raise your voice to be intimidating.\p"
	.string "?4: Don’t think you’ve grown strong\n"
	.string "just because you’re in a group.\p"
	.string "?5: What is with those outlandish\n"
	.string "outfits you have on?\p"
	.string "Mystery man: Oh, professor of Pokémon,\n"
	.string "must you be so difficult?\p"
	.string "We are speaking to you on business.\n"
	.string "Because this is work for us.\p"
	.string "What we’re saying is--we demand you\n"
	.string "comply with our demands.\p"
	.string "Rowan: My goodness... You call\n"
	.string "yourselves adults?\p"
	.string "You kids, don’t grow up to be like these\n"
	.string "sorry specimens.\p"
	.string "Mystery man: Eeeeeh! You had to make\n"
	.string "this personal!\p"
	.string "You have forced our hand into making a\n"
	.string "show of force!\p"
	.string "We will make you regret insulting Team\n"
	.string "Galactic!\p"
	.string "Rowan: You kids, give these thugs a\n"
	.string "lesson in civility, please.\p"
	.string "{STR_VAR_1}: {PLAYER}! Join me and\n"
	.string "battle these guys!$"

JubilifeCity_Text_RowanThanks_SNDawnCall:
	msgbox JubilifeCity_Text_RowanThanks, MSGBOX_DEFAULT
	return

JubilifeCity_Text_RowanThanks_SNLucasCall:
	msgbox JubilifeCity_Text_RowanThanks_SNLu, MSGBOX_DEFAULT
	return

JubilifeCity_Text_RowanThanks_SNLu:
	.string "Rowan: That lot... They called\n"
	.string "themselves Team Galactic.\p"
	.string "When Pokémon evolve, they seem to\n"
	.string "release some type of energy...\p"
	.string "However, I believe that it’s a mystic\n"
	.string "power far beyond our control.\p"
	.string "But Team Galactic seems to be studying\n"
	.string "that power’s potential.\p"
	.string "They want to know if it can be used as\n"
	.string "energy for something...\p"
	.string "{STR_VAR_1}: {PLAYER}, did you know\n"
	.string "about this?\p"
	.string "The professor studies the evolution\n"
	.string "of Pokémon, too.\p"
	.string "According to his research, 90% of all\n"
	.string "Pokémon are somehow tied to evolution!\p"
	.string "Maybe that’s the reason those goons\n"
	.string "tried to take the professor’s\p"
	.string "research data.\p"
	.string "They’re not allowed to do that!\p"
	.string "Rowan: It’s all over, so you can relax\n"
	.string "now.\p"
	.string "Still, thanks to you two, nothing came\n"
	.string "of that situation. I appreciate that.\p"
	.string "Incidentally, {PLAYER}. Kudos to you\n"
	.string "for your battling skill.\p"
	.string "It got me thinking. Why don’t you\n"
	.string "collect all the Gym Badges of Sinnoh?\p"
	.string "Doing so, you will be sure to encounter\n"
	.string "lots of Pokémon.\p"
	.string "That, of course, means your Pokédex\n"
	.string "pages will continuously fill up.\p"
	.string "In other words, it will be of great help\n"
	.string "to my research.\p"
	.string "That said, I’ve given you your first\n"
	.string "Pokémon and Pokédex as yours to keep.\p"
	.string "You’re free to do with them as you wish.\n"
	.string "Take care now.$"

JubilifeCity_Text_PtNpc7_SNVar0:
	.string "Hello! Let me ask you, have you paid a\n"
	.string "visit to the TV station?\p"
	.string "If you’ve never been, you owe it to\n"
	.string "yourself to make the trip.\p"
	.string "And, if you’ve been there before, it\n"
	.string "never hurts to visit again.\p"
	.string "After all, you can be a star! Or at\n"
	.string "least dream of being one!$"
