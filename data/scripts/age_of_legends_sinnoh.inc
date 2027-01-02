@ Age of Legends, Sinnoh (handoff 02, item 8). After Candice, Steven, Brendan,
@ Lucas and the player investigate Snowpoint Temple. Steven reads the
@ inscriptions, Brendan's Regirock, Regice and Registeel wake Regigigas, and
@ Lucas earns its trust; it travels with him until the war is over. Steven
@ and Brendan's talk about exploring sets up the Spear Pillar promise.
@ Dialogue is placeholder.

AoL_EventScript_TempleMeet::
	lockall
	goto_if_unset FLAG_BADGE07_GET, AoL_EventScript_TempleNotYet
	goto_if_set FLAG_SN_GAME_CLEAR, AoL_EventScript_TempleTooLate	@ Steven has rung from Spear Pillar by then, and dies there
	@ test 127: STEVEN, LUCAS and BRENDAN are already waiting in the temple as you walk in
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox AoL_Text_TempleSteven1, MSGBOX_DEFAULT
	msgbox AoL_Text_TempleLucas1, MSGBOX_DEFAULT
	msgbox AoL_Text_TempleBrendan1, MSGBOX_DEFAULT
	msgbox AoL_Text_TempleSteven2, MSGBOX_DEFAULT
	closemessage
	setvar VAR_AOL_REGIGIGAS, 1
	warp MAP_SNOWPOINT_TEMPLE_B5F, 12, 18
	waitstate
	releaseall
	end

AoL_EventScript_TempleNotYet::
	releaseall
	end

AoL_EventScript_TempleTooLate:
	setvar VAR_AOL_REGIGIGAS, 2
	releaseall
	end

@ test 127: the people in the temple scenes are there from the moment the map loads (FLAG_TEMP_1 is cleared on
@ every map load), instead of being added in front of you
AoL_EventScript_Temple1FOnTransition::
	call AoL_EventScript_Temple1FCrew
	end
AoL_EventScript_Temple1FCrew:
	goto_if_unset FLAG_BADGE07_GET, AoL_EventScript_TempleHideCrew
	goto_if_set FLAG_SN_GAME_CLEAR, AoL_EventScript_TempleHideCrew
	goto_if_ne VAR_AOL_REGIGIGAS, 0, AoL_EventScript_TempleHideCrew
	return
AoL_EventScript_TempleB5FOnTransition::
	goto_if_ne VAR_AOL_REGIGIGAS, 1, AoL_EventScript_TempleHideCrew
	return
AoL_EventScript_TempleHideCrew:
	setflag FLAG_TEMP_1
	return

AoL_EventScript_TempleGigas::
	lockall
	@ test 127: everyone's already down here when the screen comes up (AoL_EventScript_TempleB5FOnTransition)
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox AoL_Text_TempleStevenReads, MSGBOX_DEFAULT
	msgbox AoL_Text_TempleBrendanRegis, MSGBOX_DEFAULT
	closemessage
	playse SE_BALL_OPEN
	addobject LOCALID_AOL_TEMPLE_REGIROCK
	playmoncry SPECIES_REGIROCK, CRY_MODE_NORMAL
	waitmoncry
	playse SE_BALL_OPEN
	addobject LOCALID_AOL_TEMPLE_REGICE
	playmoncry SPECIES_REGICE, CRY_MODE_NORMAL
	waitmoncry
	playse SE_BALL_OPEN
	addobject LOCALID_AOL_TEMPLE_REGISTEEL
	playmoncry SPECIES_REGISTEEL, CRY_MODE_NORMAL
	waitmoncry
	delay 30
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 12
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	playse SE_M_DETECT
	fadescreenswapbuffers FADE_TO_WHITE
	fadescreenswapbuffers FADE_FROM_WHITE
	playmoncry SPECIES_REGIGIGAS, CRY_MODE_ENCOUNTER
	waitmoncry
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, 3
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	msgbox AoL_Text_TempleBrendanReturn, MSGBOX_DEFAULT
	closemessage
	playse SE_BALL
	removeobject LOCALID_AOL_TEMPLE_REGIROCK
	removeobject LOCALID_AOL_TEMPLE_REGICE
	removeobject LOCALID_AOL_TEMPLE_REGISTEEL
	waitse
	applymovement LOCALID_AOL_TEMPLE_LUCAS_B5F, AoL_Movement_TempleLucasToGigas
	waitmovement 0
	msgbox AoL_Text_TempleLucasCalms, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_REGIGIGAS, CRY_MODE_WEAK
	applymovement LOCALID_AOL_TEMPLE_GIGAS, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	waitmoncry
	msgbox AoL_Text_TempleStevenAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_TEMPLE_STEVEN_B5F, Common_Movement_FaceRight
	applymovement LOCALID_AOL_TEMPLE_BRENDAN_B5F, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_TempleExplore, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_AOL_TEMPLE_GIGAS
	removeobject LOCALID_AOL_TEMPLE_LUCAS_B5F
	removeobject LOCALID_AOL_TEMPLE_STEVEN_B5F
	removeobject LOCALID_AOL_TEMPLE_BRENDAN_B5F
	setvar VAR_AOL_REGIGIGAS, 2
	warpsilent MAP_SNOWPOINT_TEMPLE_1F, 9, 13
	waitstate
	releaseall
	end

AoL_Movement_TempleLucasToGigas:
	walk_up
	walk_up
	walk_up
	walk_right
	face_up
	step_end

AoL_Text_TempleSteven1::
	.string "Steven: {PLAYER}! Candice said\n"
	.string "you'd come. Good timing.$"

@ Chapter 4 replay (9 Dec): you've already met LUCAS at LAKE ACUITY, so no introduction here.
AoL_Text_TempleLucas1::
	.string "Lucas: {PLAYER}! Good to see you\n"
	.string "again.\p"
	.string "Steven never stops talking about\n"
	.string "you. Now I can see why.$"

AoL_Text_TempleBrendan1::
	.string "Brendan: We followed the carvings\n"
	.string "from Hoenn all the way here.\p"
	.string "The answer's at the bottom of this\n"
	.string "temple. Come on!$"

AoL_Text_TempleSteven2::
	.string "Steven: We've already cleared a\n"
	.string "path through the ice. Follow me.$"

AoL_Text_TempleStevenReads::
	.string "Steven: “When the ones of rock,\n"
	.string "ice and steel are gathered…\p"
	.string "…the one who towed the continents\n"
	.string "shall wake from its long sleep.”\p"
	.string "It's the same story we found in\n"
	.string "Hoenn's ruins.$"

AoL_Text_TempleBrendanRegis::
	.string "Brendan: Then it's time.\n"
	.string "Regirock! Regice! Registeel!$"

AoL_Text_TempleBrendanReturn::
	.string "Brendan: Whoa! It's angry!\n"
	.string "Everyone, come back!$"

AoL_Text_TempleLucasCalms::
	.string "Lucas: Easy… Easy.\p"
	.string "We're not here to take you\n"
	.string "anywhere you don't want to go.\p"
	.string "Something is coming that could\n"
	.string "tear this world apart.\l"
	.string "We could use your strength.$"

AoL_Text_TempleStevenAfter::
	.string "Steven: Remarkable.\p"
	.string "Lucas: It'll stay with me until\n"
	.string "this is over. Then it comes home.$"

AoL_Text_TempleExplore::
	.string "Brendan: Another mystery solved.\n"
	.string "What's next, Steven?\p"
	.string "Steven: There's always another one,\n"
	.string "Brendan. That's the point.\p"
	.string "Whatever happens, promise me you'll\n"
	.string "never stop exploring.\p"
	.string "Brendan: Only if you're there to\n"
	.string "read the carvings with me.$"
