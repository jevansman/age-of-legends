Route206_North_MapScripts::
	.byte 0

Route206_North_EventScript_SNDawnFather::
	lock
	faceplayer
	goto_if_set FLAG_SN_RECEIVED_EXP_SHARE, Route206_North_EventScript_SNDawnFather_After
	setvar VAR_0x8004, 0
	special ScriptGetPokedexInfo
	buffernumberstring STR_VAR_1, VAR_0x8005
	@ test 137: he introduces himself to every player (the "Long time, no see!" line is gone)
	msgbox Route206_North_EventScript_SNDawnFather_T1, MSGBOX_DEFAULT
	goto Route206_North_EventScript_SNDawnFather_G_N
Route206_North_EventScript_SNDawnFather_G_L:
	msgbox Route206_North_EventScript_SNDawnFather_T1L, MSGBOX_DEFAULT
Route206_North_EventScript_SNDawnFather_G_N:
	goto_if_lt VAR_0x8005, 35, Route206_North_EventScript_SNDawnFather_NotYet
	msgbox Route206_North_EventScript_SNDawnFather_T2, MSGBOX_DEFAULT
	giveitem ITEM_EXP_SHARE
	goto_if_eq VAR_RESULT, FALSE, Route206_North_EventScript_SNDawnFather_End
	setflag FLAG_SN_RECEIVED_EXP_SHARE
	msgbox Route206_North_EventScript_SNDawnFather_T3, MSGBOX_DEFAULT
Route206_North_EventScript_SNDawnFather_End:
	release
	end
Route206_North_EventScript_SNDawnFather_NotYet:
	msgbox Route206_North_EventScript_SNDawnFather_NotYetT, MSGBOX_DEFAULT
	release
	end
Route206_North_EventScript_SNDawnFather_After:
	msgbox Route206_North_EventScript_SNDawnFather_T3, MSGBOX_DEFAULT
	release
	end

@ Chapter 4 notes: Dawn isn't tied to Rowan, and you've never met this man before
Route206_North_EventScript_SNDawnFather_T1:
	.string "Ah, you must be {PLAYER}!\p"
	.string "Oh? You look puzzled.\n"
	.string "You’re wondering who I am.\p"
	.string "I’m Professor Rowan’s assistant, and\n"
	.string "Lucas’ father.\p"
	.string "I’ve come a long way to help you on your\n"
	.string "adventure at the professor’s behest.\p"
	.string "{PLAYER}, let me ask you, how many\n"
	.string "Pokémon have you met?$"

Route206_North_EventScript_SNDawnFather_NotYetT:
	.string "You’ve met only {STR_VAR_1} Pokémon?\p"
	.string "Hmm... You’ve got to find at least 35.\p"
	.string "If you can’t, it will be tough to\n"
	.string "complete the Sinnoh Pokédex.$"

Route206_North_EventScript_SNDawnFather_T2:
	.string "Oh, my! You’ve met {STR_VAR_1} Pokémon!\p"
	.string "Wonderful! Yes, bravo! Professor Rowan\n"
	.string "should be delighted!\p"
	.string "Here is something for you!$"

Route206_North_EventScript_SNDawnFather_T3:
	.string "A Pokémon holding an Exp. Share will\n"
	.string "get some of the Exp. Points from\l"
	.string "battle.\p"
	.string "It will get Exp. Points even if it didn’t\n"
	.string "actually battle.\p"
	.string "Therefore, it should be held by a\n"
	.string "Pokémon you want to raise quickly.$"

Route206_North_EventScript_SNDawnFather_T1L:
	.string "{PLAYER}, long time, no see!\p"
	.string "Oh? You look puzzled. You’re wondering\n"
	.string "who I am.\p"
	.string "I’m Professor Rowan’s assistant and\n"
	.string "Lucas’s father.\p"
	.string "I’ve come a long way to help you on\n"
	.string "your adventure at the professor’s\p"
	.string "behest.\p"
	.string "{PLAYER}, let me ask you, how many\n"
	.string "Pokémon have you met?$"

Route206_North_EventScript_SNBikeOnly::
	@ Age of Legends playtest fix: lock first and release at the end on every path. Without it, riding
	@ the Bicycle over this row left the player's held movement unfinished and froze them in the gate.
	lockall
	specialvar VAR_RESULT, GetPlayerFacingDirection
	goto_if_ne VAR_RESULT, DIR_SOUTH, Route206_North_EventScript_SNBikeOnly_End
	specialvar VAR_RESULT, GetPlayerAvatarBike
	goto_if_ne VAR_RESULT, 0, Route206_North_EventScript_SNBikeOnly_End
	playse SE_PIN
	applymovement LOCALID_SN_GATE_W_NORTH, Common_Movement_ExclamationMark
	applymovement LOCALID_SN_GATE_E_NORTH, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox Route206_North_EventScript_SNBikeOnly_Text, MSGBOX_DEFAULT
	call AoL_EventScript_NoBikeHint
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
Route206_North_EventScript_SNBikeOnly_End:
	releaseall
	end

Route206_North_EventScript_SNBikeOnly_Text:
	.string "Cycling Road is only for Bicycles!\p"
	.string "Please get on your Bicycle!$"

Route206_North_EventScript_SNGateGuard::
	msgbox Route206_North_Text_SNGateGuard, MSGBOX_NPC
	end

Route206_North_Text_SNGateGuard:
	.string "Cycling Road is one long slope.\p"
	.string "Riding down it on your Bike is a real\n"
	.string "thrill, but going up takes some effort!\p"
	.string "Hold tight to your handlebars and\n"
	.string "enjoy the ride!$"
