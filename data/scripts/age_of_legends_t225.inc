@ Age of Legends, test 225
@ The storm off Johto (Olivine, Route 40, Route 41, Cianwood) used to rain for ever. It stops for good once
@ PETREL's relay is gone and LUGIA has settled (FLAG_AOL_WHIRL_DONE). Called from those maps' OnTransition.
AoL_EventScript_SeaStorm::
	goto_if_unset FLAG_AOL_WHIRL_DONE, Common_EventScript_NopReturn
	setweather WEATHER_NONE
	return

@ The LAKE OF RAGE too: its storm goes with Rocket's transmitter (FLAG_AOL_MAHOGANY_DONE)
AoL_EventScript_LakeStorm::
	goto_if_unset FLAG_AOL_MAHOGANY_DONE, Common_EventScript_NopReturn
	setweather WEATHER_NONE
	return

AoL_OnTransition_SeaStorm::
	call AoL_EventScript_SeaStorm
	end

@ ---------------------------------------------------------------- MAHOGANY: the shop's back stairs
@ You could walk down to the hideout before the LAKE OF RAGE, and then GOLD at the lake still sent you to the shop. The old
@ lady turns you back until he has (FLAG_AOL_MAHOGANY_TIP).
AoL_EventScript_ShopStairsShut::
	playse SE_PIN
	applymovement 1, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_ShopStairsShut, MSGBOX_DEFAULT
	closemessage
	specialvar VAR_RESULT, GetPlayerFacingDirection
	switch VAR_RESULT
	case DIR_NORTH, AoL_EventScript_ShopStairsDown
	case DIR_SOUTH, AoL_EventScript_ShopStairsUp
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_ShopStairsLeft
	goto AoL_EventScript_ShopStairsBack
AoL_EventScript_ShopStairsDown:
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_ShopStairsDown
	goto AoL_EventScript_ShopStairsBack
AoL_EventScript_ShopStairsUp:
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_ShopStairsUp
AoL_EventScript_ShopStairsBack:
	waitmovement 0
	releaseall
	end

AoL_Movement_ShopStairsLeft:
	walk_left
	step_end
AoL_Movement_ShopStairsDown:
	walk_down
	step_end
AoL_Movement_ShopStairsUp:
	walk_up
	step_end

AoL_Text_ShopStairsShut:
	.string "Oi! Where do you think you're going?\n"
	.string "That's staff only!\p"
	.string "There's nothing down there but boxes\n"
	.string "of Rage Candy Bars.\p"
	.string "You're as bad as that lad in the cap.\n"
	.string "He went poking around up at the Lake\l"
	.string "of Rage. Go and bother him!$"

@ ---------------------------------------------------------------- people whose one line never moved on
AoL_EventScript_AzaleaSlowpokeBack::
	msgbox AoL_Text_AzaleaSlowpokeBack, MSGBOX_NPC
	end

AoL_EventScript_LakeQuietAgain::
	msgbox AoL_Text_LakeQuietAgain, MSGBOX_NPC
	end

AoL_EventScript_MahoganyRocketsRan::
	msgbox AoL_Text_MahoganyRocketsRan, MSGBOX_NPC
	end

AoL_EventScript_MahoganyLakeCalm::
	msgbox AoL_Text_MahoganyLakeCalm, MSGBOX_NPC
	end

AoL_EventScript_VeilstoneWarehouse::
	msgbox AoL_Text_VeilstoneWarehouse, MSGBOX_NPC
	end

AoL_Text_AzaleaSlowpokeBack:
	.string "The Slowpoke are back where they\n"
	.string "belong, napping all over town.\p"
	.string "Team Rocket won't be going down that\n"
	.string "Well again in a hurry!$"

AoL_Text_LakeQuietAgain:
	.string "The Lake's settling down at last.\p"
	.string "Those men wearing black haven't been\n"
	.string "back since.$"

AoL_Text_MahoganyRocketsRan:
	.string "I saw some men in black come running\n"
	.string "out of the souvenir shop!\p"
	.string "One of them dropped a whole box of\n"
	.string "Rage Candy Bars.$"

AoL_Text_MahoganyLakeCalm:
	.string "The Gyarados up at the Lake have\n"
	.string "calmed down. Even the rain's stopped!$"

AoL_Text_VeilstoneWarehouse:
	.string "Somebody got into Team Galactic's\n"
	.string "warehouse!\p"
	.string "I've never seen that lot run so fast.$"
