LakeAcuity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LakeAcuity_OnTransitionSN
	.byte 0

LakeAcuity_OnTransitionSN:
	call LakeAcuity_EventScript_SNVis_ACUITY_JUPITER
	call LakeAcuity_EventScript_SNVis_ACUITY_BARRY
	call AoL_EventScript_LakeAcuitySetup
	end

LakeAcuity_EventScript_SNVis_ACUITY_BARRY:
	setflag FLAG_SN_HIDE_ACUITY_BARRY
	goto_if_lt VAR_SINNOH_STORY, 31, LakeAcuity_EventScript_SNVis_ACUITY_BARRY_End
	goto_if_set FLAG_SN_RECEIVED_GALACTIC_KEY, LakeAcuity_EventScript_SNVis_ACUITY_BARRY_End
LakeAcuity_EventScript_SNVis_ACUITY_BARRY_End:
	return


LakeAcuity_EventScript_SNVis_ACUITY_JUPITER:
	setflag FLAG_SN_HIDE_ACUITY_JUPITER
	goto_if_lt VAR_SINNOH_STORY, 31, LakeAcuity_EventScript_SNVis_ACUITY_JUPITER_End
	goto_if_set FLAG_SN_RECEIVED_GALACTIC_KEY, LakeAcuity_EventScript_SNVis_ACUITY_JUPITER_End
	clearflag FLAG_SN_HIDE_ACUITY_JUPITER
LakeAcuity_EventScript_SNVis_ACUITY_JUPITER_End:
	return

LakeAcuity_EventScript_SNScene::
	@ Age of Legends: JUPITER has just beaten ASH, PIKACHU,
	@ BROCK and DAWN and is leaving with UXIE when you arrive (Barry is cut).
	goto_if_set FLAG_SN_HIDE_ACUITY_JUPITER, LakeAcuity_EventScript_SNSceneEnd
	lockall
	setvar VAR_TEMP_F, 1
	delay 15
	msgbox LakeAcuity_Text_AoLAshGetUp, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SN_ACUITY_JUPITER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox LakeAcuity_Text_SNJupiter, MSGBOX_DEFAULT
	closemessage
	sn_walktoplayer LOCALID_SN_ACUITY_JUPITER, SN_SPEED_NORMAL, 0, 0
	waitmovement LOCALID_SN_ACUITY_JUPITER
	sn_playerface LOCALID_SN_ACUITY_JUPITER, 1
	waitmovement OBJ_EVENT_ID_PLAYER
	msgbox LakeAcuity_Text_SNDontWaste, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_SN_ACUITY_JUPITER, 7, 49, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_SN_ACUITY_JUPITER
	playse SE_EXIT
	removeobject LOCALID_SN_ACUITY_JUPITER
	delay 30
	applymovement LOCALID_AOL_ASH_SACUITY, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox LakeAcuity_Text_AoLAshPikachu, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_PIKACHU_SACUITY, LakeAcuity_Movement_AoLPikachuWakes
	waitmovement 0
	msgbox LakeAcuity_Text_AoLPikachu, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_ASH_SACUITY, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_AOL_BROCK_SACUITY, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_AOL_DAWN_SACUITY, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox LakeAcuity_Text_AoLAftermath, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_ASH_SACUITY, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 30
	msgbox LakeAcuity_Text_AoLVeilstone, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_AOL_ASH_SACUITY
	removeobject LOCALID_AOL_PIKACHU_SACUITY
	removeobject LOCALID_AOL_BROCK_SACUITY
	removeobject LOCALID_AOL_DAWN_SACUITY
	setflag FLAG_SN_HIDE_ACUITY_JUPITER
	setflag FLAG_SN_HIDE_ACUITY_BARRY
	setflag FLAG_SN_RECEIVED_GALACTIC_KEY
	delay 30
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end
LakeAcuity_EventScript_SNSceneEnd:
	end

LakeAcuity_Text_SNDontWaste:
	.string "Oh? Don’t I know you? We met in Eterna\n"
	.string "City.\p"
	.string "Listen. Team Galactic is going to do\n"
	.string "something huge for everyone’s sake.\p"
	.string "That’s why you should keep out of Team\n"
	.string "Galactic’s way.\p"
	.string "Don’t come whining about poor Pokémon\n"
	.string "and other trivial junk like that.\p"
	.string "Don’t waste your time coming to our HQ\n"
	.string "in Veilstone.\p"
	.string "Now, if you’ll excuse me.$"

LakeAcuity_Text_SNJupiter:
	.string "Jupiter: Hm? Another little Trainer?\p"
	.string "You're too late. Uxie is already ours.\p"
	.string "Your friend there says he's going to\n"
	.string "be a Pokémon Master.\p"
	.string "Three of them, and not one could lay\n"
	.string "a finger on my Skuntank.\p"
	.string "Dream on, little kid.\p"
	.string "But, eww, it's so cold here. Let's go\n"
	.string "back to the Veilstone HQ.$"

LakeAcuity_Text_AoLAshGetUp:
	.string "Ash: Pikachu… Come on, buddy…\n"
	.string "Get up…$"

LakeAcuity_Text_AoLAshPikachu:
	.string "Ash: Pikachu!\n"
	.string "Pikachu, can you hear me?$"

LakeAcuity_Text_AoLPikachu:
	.string "Pikachu: Pi… Pika…$"

LakeAcuity_Text_AoLAftermath:
	.string "Ash: {PLAYER}…\n"
	.string "She took Uxie. Right in front of us.\p"
	.string "Dawn: I ran all the way here from\n"
	.string "Lake Verity… I was too late too.\p"
	.string "Brock: She beat all three of us,\n"
	.string "one after another.\p"
	.string "Ash: Uxie was crying out the whole\n"
	.string "time… And I couldn't do a thing!$"

LakeAcuity_Text_AoLVeilstone:
	.string "Ash: Veilstone. That's where they're\n"
	.string "taking it.\p"
	.string "Brock: Ash, our Pokémon need a\n"
	.string "Pokémon Center first.\l"
	.string "Snowpoint is closest.\p"
	.string "Ash: …Yeah. You're right.\p"
	.string "{PLAYER}, don't go in there alone.\n"
	.string "We'll be right behind you!$"

LakeAcuity_Movement_AoLPikachuWakes:
	jump_in_place_down
	delay_16
	jump_in_place_down
	step_end
