@ Age of Legends: the Lugia scene moves to the end of Kanto, so Lugia roams Johto
@ from the very start (with Articuno, Zapdos and Moltres in your party). On ROUTE 27's beach, walking into
@ JOHTO, RED flies down on his CHARIZARD and GOLD on his red GYARADOS. They bump into you by chance (your
@ first meeting with GOLD) and ask if you want to come out to an island and see something amazing. RED's
@ LAPRAS carries the three of you to SHAMOUTI ISLAND in the ORANGE ISLANDS, RED's birds call LUGIA from the
@ sea, GOLD catches it, and ASH turns up and battles you with his ORANGE ISLANDS team. Then LAPRAS takes
@ you home to ROUTE 27 and RED and GOLD fly off. Say no and they wait on the beach for you.
@
@ Sprites: RED on
@ CHARIZARD; GOLD on his red GYARADOS (head as drawn, body stretched longer) and the same GYARADOS alone;
@ RED's LAPRAS (head as drawn, body twice the size), alone and with the three of you (boy or girl version,
@ OBJ_EVENT_GFX_VAR_0). GYARADOS and LAPRAS always move with their facing locked: they only have side frames.
@ Uses the effect macros from age_of_legends_war.inc and aol_lc_bird / aol_lc_return from
@ age_of_legends_legends.inc (both included before this file). Dialogue is a draft.

@ ---------------------------------------------------------------- shared

@ the author 2026 1:00-1:15pm: GOLD's red GYARADOS flies stretched out like a serpent, RED and GOLD both
@ ride it in, and you ride it with them to SHAMOUTI and back (no LAPRAS). On land it is its normal sprite.
@ The flying GYARADOS is two sprites, a head half and a tail half four tiles behind it, that always move
@ together. Their pictures are OBJ_EVENT_GFX_VAR_1 / _2, so one pair of objects shows every version:
@   head: _AOL_GYARADOS_LONG (nobody) / _GYARADOS_GOLD / _GYARADOS_RED / _AOL_GOLD_GYARADOS (GOLD and RED)
@   tail: _AOL_GYARADOS_TAIL (nobody) / VAR_OBJ_GFX_ID_0 (you, boy or girl)
@ Both halves are taken off and put back on the same frame, so their wave stays in step.
AoL_EventScript_SetTrioGfx::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_AOL_GYARADOS_TAIL_M
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, Common_EventScript_NopReturn
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_AOL_GYARADOS_TAIL_F
	return

	@ head object, tail object, head picture, head x, tail x, y, movement type; you = 1 puts you on the tail
	.macro aol_serpent hid:req, tid:req, head:req, hx:req, tx:req, y:req, mt:req, you=0
	setvar VAR_OBJ_GFX_ID_1, \head
	.if \you
	copyvar VAR_OBJ_GFX_ID_2, VAR_OBJ_GFX_ID_0
	.else
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_AOL_GYARADOS_TAIL
	.endif
	removeobject \hid
	removeobject \tid
	setobjectxyperm \hid, \hx, \y
	setobjectmovementtype \hid, \mt
	setobjectxyperm \tid, \tx, \y
	setobjectmovementtype \tid, \mt
	addobject \hid
	addobject \tid
	special AoL_SerpentApply      @ straight to the height it is flying at (src/aol_sky.c)
	.endm

	@ how high GYARADOS flies, in pixels above its shadow: from, to, over this many frames
	.macro aol_alt hid:req, tid:req, from:req, to:req, frames:req
	setvar VAR_0x8004, \hid
	setvar VAR_0x8005, \tid
	setvar VAR_0x8006, \from
	setvar VAR_0x8007, \to
	setvar VAR_0x8008, \frames
	special AoL_SerpentAltitude
	.endm

	.macro aol_serpent_off hid:req, tid:req
	removeobject \hid
	removeobject \tid
	.endm

	@ ASH's LAPRAS: picture, x (it swims along row 16, clear of the text box), movement type
	.macro aol_lapras gfx:req, x:req, mt:req
	setvar VAR_OBJ_GFX_ID_3, \gfx
	removeobject LOCALID_AOL_SH_LAPRAS
	setobjectxyperm LOCALID_AOL_SH_LAPRAS, \x, 16
	setobjectmovementtype LOCALID_AOL_SH_LAPRAS, \mt
	addobject LOCALID_AOL_SH_LAPRAS
	.endm

AoL_Movement_SH_LaprasIn:
	face_right
	lock_facing_direction
	walk_slow_right
	walk_slow_right
	walk_slow_right
	walk_slow_right
	walk_slow_right
	walk_slow_right
	unlock_facing_direction
	step_end

AoL_Movement_SH_LaprasOut:
	face_left
	lock_facing_direction
	walk_slow_left
	walk_slow_left
	walk_slow_left
	walk_slow_left
	walk_slow_left
	walk_slow_left
	walk_slow_left
	unlock_facing_direction
	step_end

AoL_Movement_SH_AshOff:
	jump_2_right
	walk_right
	walk_down
	walk_down
	face_left
	step_end

AoL_Movement_SH_PikachuOff:
	jump_2_right
	walk_right
	walk_down
	face_left
	step_end

AoL_Movement_SH_AshOn:
	walk_up
	walk_up
	walk_left
	jump_2_left
	step_end

AoL_Movement_SH_PikachuOn:
	walk_up
	walk_left
	jump_2_left
	step_end

AoL_Movement_FlyRight5:
	face_right
	lock_facing_direction
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

AoL_Movement_FlyLeft5:
	lock_facing_direction
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

AoL_Movement_HiddenToSeat:
	walk_faster_down
	step_end

@ off GYARADOS's back onto the sand, then along the beach out of its way
AoL_Movement_R27OffAndOver:
	jump_2_up
	walk_left
	walk_left
	walk_left
	step_end

@ along the beach to your place on its back, and on
AoL_Movement_R27Board1:
	walk_right
	jump_2_down
	step_end

AoL_Movement_R27Board3:
	walk_right
	walk_right
	walk_right
	jump_2_down
	step_end

AoL_Movement_R27Board5:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	jump_2_down
	step_end

@ GYARADOS between the water and the sand (it keeps facing the way it flies)
AoL_Movement_SwimLeft12:
	lock_facing_direction
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

AoL_Movement_SwimRight11:
	face_right
	lock_facing_direction
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

AoL_Movement_HiddenLeft2:
	walk_faster_left
	walk_faster_left
	step_end

AoL_Movement_Jump2Left:
	jump_2_left
	step_end

AoL_Movement_Jump2Right:
	jump_2_right
	step_end

@ ---------------------------------------------------------------- ROUTE 27

@ Route27 ON_TRANSITION. RED and GOLD stand on the beach while they're waiting for your answer; coming
@ home from SHAMOUTI sets VAR_TEMP_1 so the homecoming plays (ON_WARP hides you, ON_FRAME runs it).
AoL_EventScript_R27Setup::
	setflag FLAG_AOL_HIDE_R27_REDGOLD
	call AoL_EventScript_SetTrioGfx
	goto_if_set FLAG_AOL_SHAMOUTI_RETURN, AoL_EventScript_R27SetupReturn
	goto_if_set FLAG_AOL_SHAMOUTI_DONE, Common_EventScript_NopReturn
	goto_if_unset FLAG_AOL_SHAMOUTI_MET, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_R27_REDGOLD
	return

AoL_EventScript_R27SetupReturn::
	setvar VAR_TEMP_1, 1
	return

AoL_EventScript_R27HidePlayer::
	hideobjectat OBJ_EVENT_ID_PLAYER, MAP_ROUTE27
	end

@ The first time you're on the beach (FourRegions_GetPendingStoryScript).
AoL_EventScript_R27Meet::
	lockall
	hidefollower
	setflag FLAG_AOL_SHAMOUTI_MET
	sn_walkto LOCALID_PLAYER, 136, 25, SN_SPEED_NORMAL, DIR_SOUTH
	waitmovement 0
	delay 20
	@ a roar, and GOLD's red GYARADOS comes down out of the sky with GOLD and RED on its back
	playmoncry SPECIES_GYARADOS, CRY_MODE_ENCOUNTER
	aol_serpent LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GOLD_GYARADOS, 130, 126, 29, MOVEMENT_TYPE_FACE_RIGHT
	aol_alt LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, 76, 12, 165
	playse SE_M_FLY
	applymovement LOCALID_AOL_R27_SERPENT_HEAD, AoL_Movement_SwimRight11
	applymovement LOCALID_AOL_R27_SERPENT_TAIL, AoL_Movement_SwimRight11
	delay 40
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement LOCALID_AOL_R27_SERPENT_HEAD
	waitmovement LOCALID_AOL_R27_SERPENT_TAIL
	waitmoncry
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	delay 10
	@ GOLD jumps down onto the sand first, then RED
	aol_serpent LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GYARADOS_RED, 141, 137, 29, MOVEMENT_TYPE_FACE_RIGHT
	setobjectxyperm LOCALID_AOL_R27_GOLD, 141, 27
	addobject LOCALID_AOL_R27_GOLD
	playse SE_LEDGE
	applymovement LOCALID_AOL_R27_GOLD, AoL_Movement_R27OffAndOver
	waitmovement 0
	aol_serpent LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GYARADOS_LONG, 141, 137, 29, MOVEMENT_TYPE_FACE_RIGHT
	setobjectxyperm LOCALID_AOL_R27_RED, 140, 27
	addobject LOCALID_AOL_R27_RED
	playse SE_LEDGE
	applymovement LOCALID_AOL_R27_RED, AoL_Movement_R27OffAndOver
	waitmovement 0
	@ the author: GYARADOS comes down onto the sea beside the beach and sits in the water there
	aol_alt LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, 12, 0, 48
	delay 50
	playse SE_PUDDLE
	aol_serpent_off LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL
	special AoL_SerpentAltitudeOff
	addobject LOCALID_AOL_R27_GYARADOS
	playmoncry SPECIES_GYARADOS, CRY_MODE_NORMAL
	waitmoncry
	aol_campan 0, 2               @ so GYARADOS in the water shows above the text box
	applymovement LOCALID_AOL_R27_GOLD, Common_Movement_FaceLeft
	applymovement LOCALID_AOL_R27_RED, Common_Movement_FaceLeft
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	textcolor NPC_TEXT_COLOR_MALE
	msgbox AoL_Text_R27Gold1, MSGBOX_DEFAULT
	closemessage
	msgbox AoL_Text_R27Red1, MSGBOX_DEFAULT
	closemessage
	msgbox AoL_Text_R27Invite, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, AoL_EventScript_R27SetOff
	msgbox AoL_Text_R27Declined, MSGBOX_DEFAULT
	closemessage
	aol_camreturn
	clearflag FLAG_AOL_HIDE_R27_REDGOLD
	releaseall
	end

@ Talking to RED or GOLD while they wait on the beach.
AoL_EventScript_R27Waiting::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	msgbox AoL_Text_R27Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, AoL_EventScript_R27WaitingYes
	msgbox AoL_Text_R27StillHere, MSGBOX_DEFAULT
	releaseall
	end

AoL_EventScript_R27WaitingYes::
	closemessage
	hidefollower
	fadescreenswapbuffers FADE_TO_BLACK
	setobjectxy LOCALID_AOL_R27_RED, 137, 25
	setobjectxy LOCALID_AOL_R27_GOLD, 138, 25
	fadescreenswapbuffers FADE_FROM_BLACK
	sn_walkto LOCALID_PLAYER, 136, 25, SN_SPEED_NORMAL, DIR_EAST
	waitmovement 0
	goto AoL_EventScript_R27Board

@ They're off: GYARADOS takes to the air again and the three of you climb onto its back.
AoL_EventScript_R27SetOff::
	msgbox AoL_Text_R27Yes, MSGBOX_DEFAULT
	closemessage
	aol_camreturn
AoL_EventScript_R27Board::
	setflag FLAG_AOL_HIDE_R27_REDGOLD
	call AoL_EventScript_SetTrioGfx
	@ GYARADOS rises out of the water, stretched out again, and hovers just off the beach facing out to sea
	removeobject LOCALID_AOL_R27_GYARADOS
	aol_serpent LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GYARADOS_LONG, 138, 142, 29, MOVEMENT_TYPE_FACE_LEFT
	aol_alt LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, 0, 12, 48
	playmoncry SPECIES_GYARADOS, CRY_MODE_NORMAL
	delay 50
	waitmoncry
	@ GOLD on first, then RED
	applymovement LOCALID_AOL_R27_GOLD, AoL_Movement_R27Board1
	waitmovement 0
	playse SE_LEDGE
	removeobject LOCALID_AOL_R27_GOLD
	aol_serpent LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GYARADOS_GOLD, 138, 142, 29, MOVEMENT_TYPE_FACE_LEFT
	applymovement LOCALID_AOL_R27_RED, AoL_Movement_R27Board3
	waitmovement 0
	playse SE_LEDGE
	removeobject LOCALID_AOL_R27_RED
	aol_serpent LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GOLD_GYARADOS, 138, 142, 29, MOVEMENT_TYPE_FACE_LEFT
	@ then you
	applymovement LOCALID_PLAYER, AoL_Movement_R27Board5
	waitmovement 0
	playse SE_LEDGE
	hideobjectat OBJ_EVENT_ID_PLAYER, MAP_ROUTE27
	aol_serpent LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GOLD_GYARADOS, 138, 142, 29, MOVEMENT_TYPE_FACE_LEFT, 1
	delay 30
	@ up into the sky and away over the sea
	playmoncry SPECIES_GYARADOS, CRY_MODE_ENCOUNTER
	playse SE_M_FLY
	aol_alt LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, 12, 90, 180
	applymovement LOCALID_AOL_R27_SERPENT_HEAD, AoL_Movement_SwimLeft12
	applymovement LOCALID_AOL_R27_SERPENT_TAIL, AoL_Movement_SwimLeft12
	waitmovement LOCALID_AOL_R27_SERPENT_HEAD
	waitmovement LOCALID_AOL_R27_SERPENT_TAIL
	fadescreen FADE_TO_BLACK
	aol_serpent_off LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL
	@ through the clouds
	setvar VAR_0x8004, 0
	special AoL_SkyFlight
	waitstate
	setflag FLAG_AOL_SH_ARRIVING
	clearflag FLAG_AOL_SH_FROM_JOHTO        @ GOLD's trip counts as KANTO (test 122)
	warpsilent MAP_SHAMOUTI_ISLAND, 14, 18   @ on the sand: arriving on water would start you surfing
	waitstate
	releaseall
	end

@ Coming home (ON_FRAME, VAR_TEMP_1 = 1): GYARADOS brings the three of you down out of the sky, you all jump
@ onto the beach (GOLD first), it lands on the sand, and then GOLD and RED fly off on it.
AoL_EventScript_R27Return::
	lockall
	hidefollower 0
	setvar VAR_TEMP_1, 2
	clearflag FLAG_AOL_SHAMOUTI_RETURN
	setflag FLAG_AOL_SHAMOUTI_DONE
	call AoL_EventScript_SetTrioGfx
	applymovement LOCALID_PLAYER, AoL_Movement_HiddenToSeat   @ to under your seat (the camera follows)
	waitmovement 0
	delay 10
	aol_serpent LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GOLD_GYARADOS, 130, 126, 29, MOVEMENT_TYPE_FACE_RIGHT, 1
	aol_alt LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, 76, 12, 165
	playse SE_M_FLY
	applymovement LOCALID_AOL_R27_SERPENT_HEAD, AoL_Movement_SwimRight11
	applymovement LOCALID_AOL_R27_SERPENT_TAIL, AoL_Movement_SwimRight11
	waitmovement LOCALID_AOL_R27_SERPENT_HEAD
	waitmovement LOCALID_AOL_R27_SERPENT_TAIL
	delay 10
	@ GOLD off first, then RED, then you
	aol_serpent LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GYARADOS_RED, 141, 137, 29, MOVEMENT_TYPE_FACE_RIGHT, 1
	setobjectxyperm LOCALID_AOL_R27_GOLD, 141, 27
	addobject LOCALID_AOL_R27_GOLD
	playse SE_LEDGE
	applymovement LOCALID_AOL_R27_GOLD, AoL_Movement_R27OffAndOver
	waitmovement 0
	aol_serpent LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GYARADOS_LONG, 141, 137, 29, MOVEMENT_TYPE_FACE_RIGHT, 1
	setobjectxyperm LOCALID_AOL_R27_RED, 140, 27
	addobject LOCALID_AOL_R27_RED
	playse SE_LEDGE
	applymovement LOCALID_AOL_R27_RED, AoL_Movement_R27OffAndOver
	waitmovement 0
	aol_serpent LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GYARADOS_LONG, 141, 137, 29, MOVEMENT_TYPE_FACE_RIGHT
	showobjectat OBJ_EVENT_ID_PLAYER, MAP_ROUTE27
	playse SE_LEDGE
	applymovement LOCALID_PLAYER, AoL_Movement_R27OffAndOver
	waitmovement 0
	@ the author: GYARADOS comes down onto the sea beside the beach and sits in the water there
	aol_alt LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, 12, 0, 48
	delay 50
	playse SE_PUDDLE
	aol_serpent_off LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL
	special AoL_SerpentAltitudeOff
	addobject LOCALID_AOL_R27_GYARADOS
	playmoncry SPECIES_GYARADOS, CRY_MODE_NORMAL
	waitmoncry
	aol_campan 0, 2               @ so GYARADOS in the water shows above the text box
	applymovement LOCALID_AOL_R27_GOLD, Common_Movement_FaceLeft
	applymovement LOCALID_AOL_R27_RED, Common_Movement_FaceLeft
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	textcolor NPC_TEXT_COLOR_MALE
	msgbox AoL_Text_R27Bye1, MSGBOX_DEFAULT
	closemessage
	msgbox AoL_Text_R27Bye2, MSGBOX_DEFAULT
	closemessage
	aol_camreturn
	@ GOLD and RED: back onto GYARADOS and off into the sky
	@ GYARADOS rises out of the water, stretched out again, and hovers just off the beach facing out to sea
	removeobject LOCALID_AOL_R27_GYARADOS
	aol_serpent LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GYARADOS_LONG, 138, 142, 29, MOVEMENT_TYPE_FACE_LEFT
	aol_alt LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, 0, 12, 48
	playmoncry SPECIES_GYARADOS, CRY_MODE_NORMAL
	delay 50
	waitmoncry
	@ GOLD on first, then RED
	applymovement LOCALID_AOL_R27_GOLD, AoL_Movement_R27Board1
	waitmovement 0
	playse SE_LEDGE
	removeobject LOCALID_AOL_R27_GOLD
	aol_serpent LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GYARADOS_GOLD, 138, 142, 29, MOVEMENT_TYPE_FACE_LEFT
	applymovement LOCALID_AOL_R27_RED, AoL_Movement_R27Board3
	waitmovement 0
	playse SE_LEDGE
	removeobject LOCALID_AOL_R27_RED
	aol_serpent LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GOLD_GYARADOS, 138, 142, 29, MOVEMENT_TYPE_FACE_LEFT
	delay 20
	playmoncry SPECIES_GYARADOS, CRY_MODE_ENCOUNTER
	playse SE_M_FLY
	aol_alt LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL, 12, 90, 180
	applymovement LOCALID_AOL_R27_SERPENT_HEAD, AoL_Movement_SwimLeft12
	applymovement LOCALID_AOL_R27_SERPENT_TAIL, AoL_Movement_SwimLeft12
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement LOCALID_AOL_R27_SERPENT_HEAD
	waitmovement LOCALID_AOL_R27_SERPENT_TAIL
	aol_serpent_off LOCALID_AOL_R27_SERPENT_HEAD, LOCALID_AOL_R27_SERPENT_TAIL
	special AoL_SerpentAltitudeOff
	waitmoncry
	setflag FLAG_AOL_HIDE_R27_REDGOLD
	setflag FLAG_AOL_LUGIA_ROAMING
	setseenmon SPECIES_LUGIA
	bufferstring STR_VAR_1, AoL_Text_LugiaName
	bufferstring STR_VAR_2, AoL_Text_Johto
	call AoL_EventScript_SightingsBeep
	releaseall
	end

@ ---------------------------------------------------------------- SHAMOUTI ISLAND

@ Test 122: after LUGIA you're free to look around the island (town, POKéMON
@ CENTER, ASH on the north beach, JESSIE and JAMES at the shrine) while GOLD and RED wait on the west beach.
@ The landing scene only plays when you fly in (FLAG_AOL_SH_ARRIVING, set on ROUTE 27).
AoL_EventScript_ShamoutiSetup::
	call AoL_EventScript_SetTrioGfx
	goto_if_unset FLAG_AOL_SH_ARRIVING, AoL_EventScript_ShamoutiSetupRoam
	setflag FLAG_AOL_HIDE_SH_GOLDRED
	setvar VAR_TEMP_1, 1
	return

AoL_EventScript_ShamoutiSetupRoam::
	@ ASH turns up at the landing beach once JESSIE and JAMES have been and gone
	goto_if_unset FLAG_AOL_SH_JJ_DONE, AoL_EventScript_ShamoutiSetupRoam2
	goto_if_set FLAG_AOL_SH_ASH_DONE, AoL_EventScript_ShamoutiSetupRoam2
	setvar VAR_TEMP_4, 1
AoL_EventScript_ShamoutiSetupRoam2:
	setobjectxyperm LOCALID_AOL_SH_GOLD, 14, 19
	setobjectmovementtype LOCALID_AOL_SH_GOLD, MOVEMENT_TYPE_FACE_LEFT
	setobjectxyperm LOCALID_AOL_SH_RED, 14, 17
	setobjectmovementtype LOCALID_AOL_SH_RED, MOVEMENT_TYPE_FACE_LEFT
	return

AoL_EventScript_ShamoutiHidePlayer::
	hideobjectat OBJ_EVENT_ID_PLAYER, MAP_SHAMOUTI_ISLAND
	end

AoL_EventScript_Shamouti::
	lockall
	hidefollower 0
	setvar VAR_TEMP_1, 2
	clearflag FLAG_AOL_SH_ARRIVING
	setrespawn HEAL_LOCATION_SHAMOUTI_ISLAND
	applymovement LOCALID_PLAYER, AoL_Movement_HiddenLeft2   @ out to GYARADOS's spot (the camera follows)
	waitmovement 0
	delay 10
	@ GYARADOS flies in from the open sea and the three of you jump off onto the sand (GOLD first)
	aol_serpent LOCALID_AOL_SH_SERPENT_HEAD, LOCALID_AOL_SH_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GOLD_GYARADOS, 6, 2, 18, MOVEMENT_TYPE_FACE_RIGHT, 1
	aol_alt LOCALID_AOL_SH_SERPENT_HEAD, LOCALID_AOL_SH_SERPENT_TAIL, 64, 12, 76
	playse SE_M_FLY
	applymovement LOCALID_AOL_SH_SERPENT_HEAD, AoL_Movement_FlyRight5
	applymovement LOCALID_AOL_SH_SERPENT_TAIL, AoL_Movement_FlyRight5
	waitmovement LOCALID_AOL_SH_SERPENT_HEAD
	waitmovement LOCALID_AOL_SH_SERPENT_TAIL
	aol_serpent LOCALID_AOL_SH_SERPENT_HEAD, LOCALID_AOL_SH_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GYARADOS_RED, 11, 7, 18, MOVEMENT_TYPE_FACE_RIGHT, 1
	addobject LOCALID_AOL_SH_GOLD
	playse SE_LEDGE
	applymovement LOCALID_AOL_SH_GOLD, AoL_Movement_Jump2Right
	waitmovement 0
	aol_serpent LOCALID_AOL_SH_SERPENT_HEAD, LOCALID_AOL_SH_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GYARADOS_LONG, 11, 7, 18, MOVEMENT_TYPE_FACE_RIGHT, 1
	addobject LOCALID_AOL_SH_RED
	playse SE_LEDGE
	applymovement LOCALID_AOL_SH_RED, AoL_Movement_Jump2Right
	waitmovement 0
	aol_serpent LOCALID_AOL_SH_SERPENT_HEAD, LOCALID_AOL_SH_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GYARADOS_LONG, 11, 7, 18, MOVEMENT_TYPE_FACE_RIGHT
	showobjectat OBJ_EVENT_ID_PLAYER, MAP_SHAMOUTI_ISLAND
	playse SE_LEDGE
	applymovement LOCALID_PLAYER, AoL_Movement_Jump2Right
	waitmovement 0
	applymovement LOCALID_AOL_SH_RED, Common_Movement_FaceLeft
	waitmovement 0
	@ there is no room for it on this little beach: GOLD calls it back
	removeobject LOCALID_AOL_SH_SERPENT_TAIL
	aol_lc_return LOCALID_AOL_SH_SERPENT_HEAD, 11, 18
	special AoL_SerpentAltitudeOff
	aol_fx_wait
	goto_if_set FLAG_AOL_SHAMOUTI_LUGIA, AoL_EventScript_SH_LookAround
	textcolor NPC_TEXT_COLOR_MALE
	applymovement LOCALID_AOL_SH_GOLD, Common_Movement_FaceUp
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_SH_Gold1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SH_GOLD, Common_Movement_FaceLeft
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	@ out over the water: the three islands
	aol_campan -6, 0
	msgbox AoL_Text_SH_Gold2, MSGBOX_DEFAULT
	closemessage
	msgbox AoL_Text_SH_Red1, MSGBOX_DEFAULT
	closemessage
	@ RED's three, one at a time: each loops round the sea and takes its place over the water
	@
	aol_lc_bird_fly LOCALID_AOL_SH_ARTICUNO, SPECIES_ARTICUNO, 96, 0, 32, 32, 88, 50, -320, 128
	aol_fx_sparkles 6, 16, 8, -20, 1, 3, 18, 20, 3
	playmoncry SPECIES_ARTICUNO, CRY_MODE_ENCOUNTER
	waitmoncry
	aol_lc_bird_fly LOCALID_AOL_SH_ZAPDOS, SPECIES_ZAPDOS, 160, -32, 96, 0, 96, 46, 288, 128
	aol_fx_sparkles 2, 18, 8, -20, 4, 3, 18, 20, 3
	playmoncry SPECIES_ZAPDOS, CRY_MODE_ENCOUNTER
	waitmoncry
	aol_lc_bird_fly LOCALID_AOL_SH_MOLTRES, SPECIES_MOLTRES, 96, -80, 32, -48, 84, 50, -352, 136
	aol_fx_burst 6, 21, 8, -20, 6
	playmoncry SPECIES_MOLTRES, CRY_MODE_ENCOUNTER
	waitmoncry
	aol_fx_wait
	delay 20
	@ they rise and call together, and the sea answers
	aol_float_line LOCALID_AOL_SH_ARTICUNO, 0, -26, 12, 1, 0
	aol_float_line LOCALID_AOL_SH_ZAPDOS, 0, -26, 12, 1, 0
	aol_float_line LOCALID_AOL_SH_MOLTRES, 0, -26, 12, 1, 0
	playmoncry SPECIES_ARTICUNO, CRY_MODE_ENCOUNTER
	delay 10
	playmoncry SPECIES_ZAPDOS, CRY_MODE_ENCOUNTER
	delay 10
	playmoncry SPECIES_MOLTRES, CRY_MODE_ENCOUNTER
	aol_fx_converge 10, 18, 0, 0, 1, 6, 48, 24
	aol_fx_converge 10, 18, 0, 0, 4, 6, 48, 24, 4
	aol_fx_converge 10, 18, 0, 0, 2, 6, 48, 24, 8
	waitmoncry
	aol_fx_wait
	aol_float_line LOCALID_AOL_SH_ARTICUNO, 0, -12, 16, 3, 0
	aol_float_line LOCALID_AOL_SH_ZAPDOS, 0, -12, 16, 3, 0
	aol_float_line LOCALID_AOL_SH_MOLTRES, 0, -12, 16, 3, 0
	playse SE_M_MORNING_SUN
	aol_fx_rings 10, 18, 8, 0, 2, 0, 3, 10
	aol_fx_sparkles 10, 18, 8, 0, 2, 2, 20, 50, 3
	aol_fx_wait
	@ the sky darkens and the sea starts to turn
	aol_fx_tint 6, 6, 40, 360, 30
	playse SE_M_WHIRLPOOL
	aol_fx_rings 10, 19, 8, 0, 1, 1, 4, 12
	aol_fx_shake 1, 30, 3
	delay 30
	@ a great dark shape circles under the water
	addobject LOCALID_AOL_SH_LUGIA
	aol_float_start LOCALID_AOL_SH_LUGIA, 0, 6, FLOAT_DARK
	turnobject LOCALID_AOL_SH_LUGIA, DIR_SOUTH
	aol_float_loop LOCALID_AOL_SH_LUGIA, -8, 2, 20, 10, -384, 150, 0
	playse SE_M_DIVE
	aol_fx_shake 1, 70, 2
	delay 24
	aol_fx_burst 7, 18, 8, 8, 5
	delay 30
	aol_fx_burst 13, 19, 0, 8, 5
	delay 30
	aol_fx_rings 10, 19, 8, 0, 1, 1, 3, 16
	delay 30
	aol_fx_burst 9, 21, 8, 0, 5
	aol_float_wait LOCALID_AOL_SH_LUGIA
	aol_fx_wait
	@ the water heaves up in a great column... (the camera lifts to keep LUGIA in view)
	aol_campan 0, -2, 2
	aol_float_line LOCALID_AOL_SH_LUGIA, 0, 4, 20, 3, 0
	playse SE_M_HYDRO_PUMP
	aol_fx_rings 10, 19, 8, 0, 1, 0, 3, 6, 1, 22
	aol_fx_stream 10, 19, 8, 8, 10, 19, 8, -104, 1, 44
	aol_fx_shake 3, 36, 2
	delay 30
	@ ...and LUGIA bursts up out of it
	playse SE_M_SURF
	fadescreenswapbuffers FADE_TO_WHITE
	aol_float_tint LOCALID_AOL_SH_LUGIA, 0
	aol_float_flags LOCALID_AOL_SH_LUGIA, FLOAT_FLAP
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_float_line LOCALID_AOL_SH_LUGIA, 0, -66, 26, 1, 0
	aol_fx_burst 10, 19, 8, 4, 5
	delay 6
	aol_fx_sparkles 10, 17, 8, -24, 1, 1, 40, 70, 2
	aol_float_wait LOCALID_AOL_SH_LUGIA
	aol_fx_wait
	@ it spreads its wings and roars
	playmoncry SPECIES_LUGIA, CRY_MODE_ENCOUNTER
	aol_fx_rings 10, 19, 8, -80, 0, 0, 1, 8, 1, 24
	aol_fx_rings 10, 19, 8, -80, 1, 0, 2, 10
	aol_fx_shake 3, 40, 2
	waitmoncry
	aol_fx_wait
	@ and comes down to hover over the sea
	aol_campan 0, 2, 1
	aol_float_line LOCALID_AOL_SH_LUGIA, 0, -12, 70, 3
	aol_float_flags LOCALID_AOL_SH_LUGIA, FLOAT_FLAP | FLOAT_BOB
	aol_fx_sparkles 10, 19, 8, -24, 1, 1, 24, 30, 4
	delay 30
	@ RED calls his three back: this one is GOLD's to win
	aol_lc_return LOCALID_AOL_SH_ARTICUNO, 6, 16
	aol_lc_return LOCALID_AOL_SH_ZAPDOS, 2, 18
	aol_lc_return LOCALID_AOL_SH_MOLTRES, 6, 21
	aol_fx_wait
	aol_campan 2, 0, 2
	msgbox AoL_Text_SH_GoldGo, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SH_GOLD, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	aol_fx_ball 14, 19, 0, 0, 14, 20, 8, -8, 1
	aol_fx_wait
	addobject LOCALID_AOL_SH_TYPHLOSION
	aol_fx_burst 14, 20, 8, -12, 6
	playmoncry SPECIES_TYPHLOSION, CRY_MODE_ENCOUNTER
	waitmoncry
	aol_fx_wait
	applymovement LOCALID_AOL_SH_GOLD, Common_Movement_FaceLeft
	waitmovement 0
	@ FLAMETHROWER across the water
	msgbox AoL_Text_SH_GoldFlamethrower, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SH_TYPHLOSION, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	playse SE_M_FLAMETHROWER
	aol_fx_stream 14, 20, 0, -10, 10, 19, 8, -16, 0, 64
	aol_fx_wait
	aol_fx_burst 10, 19, 8, -16, 6
	aol_fx_burst 10, 19, 4, -22, 0, 6
	playmoncry SPECIES_LUGIA, CRY_MODE_NORMAL
	aol_fx_shake 1, 8, 2
	waitmoncry
	aol_fx_wait
	delay 20
	@ LUGIA answers with HYDRO PUMP
	playmoncry SPECIES_LUGIA, CRY_MODE_ENCOUNTER
	aol_fx_sparkles 10, 19, 8, -16, 1, 4, 24, 24, 3
	waitmoncry
	aol_fx_wait
	playse SE_M_HYDRO_PUMP
	aol_fx_stream 10, 19, 0, -14, 14, 20, 8, -10, 1, 60
	aol_fx_wait
	aol_fx_burst 14, 20, 8, -10, 5
	applymovement LOCALID_AOL_SH_TYPHLOSION, AoL_Movement_SH_TyphKnockedBack
	playmoncry SPECIES_TYPHLOSION, CRY_MODE_WEAK
	waitmovement 0
	waitmoncry
	aol_fx_wait
	msgbox AoL_Text_SH_GoldHangOn, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SH_TYPHLOSION, AoL_Movement_SH_TyphBack
	waitmovement 0
	@ ERUPTION: TYPHLOSION's back blazes up and the blast lands on LUGIA
	playse SE_M_SACRED_FIRE
	aol_fx_burst 14, 20, 8, -14, 6
	aol_fx_sparkles 14, 20, 8, -12, 4, 2, 14, 30, 3
	aol_fx_rings 14, 20, 8, -10, 0, 1, 2, 8
	aol_fx_wait
	playse SE_M_EXPLOSION
	aol_fx_stream 14, 20, 0, -12, 10, 19, 8, -16, 0, 30
	aol_fx_wait
	aol_fx_burst 10, 19, 8, -16, 3
	aol_fx_burst 10, 19, 0, -10, 6, 6
	aol_fx_burst 10, 19, 14, -20, 6, 12
	aol_fx_shake 2, 20, 2
	playmoncry SPECIES_LUGIA, CRY_MODE_WEAK
	waitmoncry
	aol_fx_wait
	delay 20
	@ GOLD steps down to the water's edge and throws an ULTRA BALL
	applymovement LOCALID_AOL_SH_GOLD, AoL_Movement_SH_GoldStepLeft
	waitmovement 0
	msgbox AoL_Text_SH_GoldUltraBall, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SH_GOLD, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	aol_fx_ball 13, 19, 0, 0, 10, 19, 8, -16, 0, AOL_BALL_ULTRA
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_SH_LUGIA
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_ballcatch 26
	aol_fx_wait
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	setflag FLAG_AOL_SHAMOUTI_LUGIA
	applymovement LOCALID_AOL_SH_GOLD, AoL_Movement_LegendHop
	applymovement LOCALID_AOL_SH_TYPHLOSION, AoL_Movement_LegendHop
	waitmovement 0
	msgbox AoL_Text_SH_GoldCaught, MSGBOX_DEFAULT
	closemessage
	aol_lc_return LOCALID_AOL_SH_TYPHLOSION, 14, 20
	aol_fx_wait
	aol_camreturn
	applymovement LOCALID_AOL_SH_GOLD, AoL_Movement_SH_GoldStepBack
	waitmovement 0
	applymovement LOCALID_AOL_SH_GOLD, Common_Movement_FaceUp
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_SH_Gold3, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SH_RED, Common_Movement_FaceDown
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox AoL_Text_LugiaRed2, MSGBOX_DEFAULT
	closemessage
AoL_EventScript_SH_LookAround::
	@ the author (Chapter 2 note 5): GOLD tells you to look around and come back when you're ready
	textcolor NPC_TEXT_COLOR_MALE
	applymovement LOCALID_AOL_SH_GOLD, Common_Movement_FaceUp
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_SH_GoldLookAround, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SH_RED, Common_Movement_FaceLeft
	applymovement LOCALID_AOL_SH_GOLD, Common_Movement_FaceLeft
	waitmovement 0
	setobjectxyperm LOCALID_AOL_SH_GOLD, 14, 19
	setobjectmovementtype LOCALID_AOL_SH_GOLD, MOVEMENT_TYPE_FACE_LEFT
	setobjectxyperm LOCALID_AOL_SH_RED, 14, 17
	setobjectmovementtype LOCALID_AOL_SH_RED, MOVEMENT_TYPE_FACE_LEFT
	clearflag FLAG_AOL_HIDE_SH_GOLDRED
	fadedefaultbgm
	releaseall
	end

@ Talking to GOLD once you're done (age_of_legends_johto_t122.inc) lines the three of you up on the sand at
@ (14,17-19) facing the sea and comes here: GYARADOS takes you home.
AoL_EventScript_SH_FlyHome::
	applymovement LOCALID_AOL_SH_RED, Common_Movement_FaceLeft
	applymovement LOCALID_AOL_SH_GOLD, Common_Movement_FaceLeft
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	aol_fx_ball 14, 19, 8, 0, 9, 18, 8, -16, 1
	aol_fx_wait
	aol_serpent LOCALID_AOL_SH_SERPENT_HEAD, LOCALID_AOL_SH_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GYARADOS_LONG, 9, 13, 18, MOVEMENT_TYPE_FACE_LEFT
	aol_alt LOCALID_AOL_SH_SERPENT_HEAD, LOCALID_AOL_SH_SERPENT_TAIL, 12, 12, 1
	aol_fx_burst 9, 18, 8, -16, 0
	playmoncry SPECIES_GYARADOS, CRY_MODE_NORMAL
	waitmoncry
	@ GOLD on first, then RED, then you
	playse SE_LEDGE
	applymovement LOCALID_AOL_SH_GOLD, AoL_Movement_Jump2Left
	waitmovement 0
	removeobject LOCALID_AOL_SH_GOLD
	aol_serpent LOCALID_AOL_SH_SERPENT_HEAD, LOCALID_AOL_SH_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GYARADOS_GOLD, 9, 13, 18, MOVEMENT_TYPE_FACE_LEFT
	playse SE_LEDGE
	applymovement LOCALID_AOL_SH_RED, AoL_Movement_Jump2Left
	waitmovement 0
	removeobject LOCALID_AOL_SH_RED
	aol_serpent LOCALID_AOL_SH_SERPENT_HEAD, LOCALID_AOL_SH_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GOLD_GYARADOS, 9, 13, 18, MOVEMENT_TYPE_FACE_LEFT
	playse SE_LEDGE
	applymovement LOCALID_PLAYER, AoL_Movement_Jump2Left
	waitmovement 0
	hideobjectat OBJ_EVENT_ID_PLAYER, MAP_SHAMOUTI_ISLAND
	aol_serpent LOCALID_AOL_SH_SERPENT_HEAD, LOCALID_AOL_SH_SERPENT_TAIL, OBJ_EVENT_GFX_AOL_GOLD_GYARADOS, 9, 13, 18, MOVEMENT_TYPE_FACE_LEFT, 1
	delay 20
	playse SE_M_FLY
	aol_alt LOCALID_AOL_SH_SERPENT_HEAD, LOCALID_AOL_SH_SERPENT_TAIL, 12, 70, 76
	applymovement LOCALID_AOL_SH_SERPENT_HEAD, AoL_Movement_FlyLeft5
	applymovement LOCALID_AOL_SH_SERPENT_TAIL, AoL_Movement_FlyLeft5
	waitmovement LOCALID_AOL_SH_SERPENT_HEAD
	waitmovement LOCALID_AOL_SH_SERPENT_TAIL
	fadescreen FADE_TO_BLACK
	aol_serpent_off LOCALID_AOL_SH_SERPENT_HEAD, LOCALID_AOL_SH_SERPENT_TAIL
	@ through the clouds, heading home
	setvar VAR_0x8004, 1
	special AoL_SkyFlight
	waitstate
	setflag FLAG_AOL_SHAMOUTI_RETURN
	setflag FLAG_AOL_HIDE_SH_GOLDRED
	setrespawn HEAL_LOCATION_PALLET_TOWN
	warpsilent MAP_ROUTE27, 3          @ the beach (139, 26): x is past 127, so it's a warp of its own (and on land,
	                                   @ or the game would start you surfing)
	waitstate
	releaseall
	end

AoL_Movement_SH_GoldStepLeft:
	walk_left
	face_left
	step_end

AoL_Movement_SH_GoldStepBack:
	walk_right
	step_end

AoL_Movement_SH_TyphKnockedBack:
	lock_facing_direction
	walk_fast_right
	unlock_facing_direction
	step_end

AoL_Movement_SH_TyphBack:
	walk_left
	face_left
	step_end

@ ---------------------------------------------------------------- text

AoL_Text_R27Gold1::
	.string "Gold: Whoa! Sorry, sorry!\n"
	.string "Didn't see you down there.\p"
	.string "…Hang on. You're {PLAYER}, right?\n"
	.string "Red's told me all about you.\p"
	.string "I'm Gold. Good to finally meet you!$"

AoL_Text_R27Red1::
	.string "Red: …Hey.$"

AoL_Text_R27Invite::
	.string "Gold: We're heading out to Shamouti\n"
	.string "Island, in the Orange Islands.\l"
	.string "My Gyarados can carry three!\p"
	.string "Want to come? You'll see something\n"
	.string "amazing. I promise.$"

AoL_Text_R27Declined::
	.string "Gold: No problem! We're in no hurry.\p"
	.string "We'll hang around here for a while.\n"
	.string "Come and find us if you change your\l"
	.string "mind.$"

AoL_Text_R27Again::
	.string "Gold: Changed your mind?\n"
	.string "Shamouti's waiting. Coming?$"

AoL_Text_R27StillHere::
	.string "Gold: We'll be right here.$"

AoL_Text_R27Yes::
	.string "Gold: Yes! Hop on behind Red!\p"
	.string "Red: …Hold on tight.$"

AoL_Text_R27Bye1::
	.string "Gold: Best day ever. Wait till I tell\n"
	.string "my mom I caught a Lugia!\p"
	.string "You're off into Johto, right?\n"
	.string "I'll see you around, {PLAYER}!$"

AoL_Text_R27Bye2::
	.string "Red: …Good luck.$"

AoL_Text_SH_Gold1::
	.string "Gold: Welcome to Shamouti Island!$"

AoL_Text_SH_Gold2::
	.string "Gold: The old stories say this sea\n"
	.string "belongs to fire, ice and lightning.\p"
	.string "When Articuno, Zapdos and Moltres fly\n"
	.string "out over it and all three call together,\l"
	.string "Lugia, the guardian of the sea, comes up\l"
	.string "to answer them.\p"
	.string "Lugia never sleeps.\n"
	.string "It just watches the sea.\l"
	.string "I've waited years for this.$"

AoL_Text_SH_Red1::
	.string "Red: …Your catch.$"

AoL_Text_SH_GoldGo::
	.string "Gold: Red, I've got this one.\p"
	.string "Typhlosion, you're up!$"

AoL_Text_SH_GoldFlamethrower::
	.string "Gold: Flamethrower!$"

AoL_Text_SH_GoldHangOn::
	.string "Gold: Hang in there, buddy!\n"
	.string "Eruption! Everything you've got!$"

AoL_Text_SH_GoldUltraBall::
	.string "Gold: Now! Go, Ultra Ball!$"

AoL_Text_SH_GoldCaught::
	.string "Gold: Yes! Lugia!\p"
	.string "Red, did you see that?\n"
	.string "{PLAYER}, did you SEE that?$"

AoL_Text_SH_Gold3::
	.string "Gold: There's more than one Lugia\n"
	.string "out over the sea, you know.\p"
	.string "They come down to Johto's waters\n"
	.string "too. If you're carrying Articuno,\l"
	.string "Zapdos and Moltres around, you\l"
	.string "might just catch one's attention.$"

AoL_Text_SH_AshCall::
	.string "???: Heeey! Over here!$"

AoL_Text_SH_Ash1::
	.string "Ash: Red! Gold! And {PLAYER}?!\n"
	.string "What are you all doing out here?\p"
	.string "We saw a huge white Pokémon come\n"
	.string "up out of the sea this morning!\l"
	.string "Was that you guys?!\p"
	.string "Ever since I lost at the Kanto\n"
	.string "League, I've been exploring the\l"
	.string "Orange Islands on Lapras with\l"
	.string "Misty and Tracey.\p"
	.string "Training every single day.\n"
	.string "Getting better.$"

AoL_Text_SH_Misty1::
	.string "Misty: He hasn't stopped talking\n"
	.string "about a rematch since the League.\p"
	.string "Please battle him, {PLAYER}.\n"
	.string "For all our sakes.$"

AoL_Text_SH_Tracey1::
	.string "Tracey: I'm Tracey. I'm a Pokémon\n"
	.string "watcher.\p"
	.string "Red, Gold and a Lugia, all on one\n"
	.string "island… I have to sketch this!$"

AoL_Text_SH_Ash1b::
	.string "Ash: {PLAYER}! I think my new team\n"
	.string "can finally beat you. Battle me!$"

AoL_Text_SH_AshDefeat::
	.string "Ash: Aw, man!\n"
	.string "You're really strong, {PLAYER}!$"

AoL_Text_SH_Ash2::
	.string "Ash: That was awesome!\p"
	.string "I'm heading to Johto next. I'll leave\n"
	.string "my team with Prof. Oak and start\l"
	.string "over with just Pikachu.$"

AoL_Text_SH_Misty2::
	.string "Misty: Come on, Ash! Lapras won't\n"
	.string "wait all day.$"

AoL_Text_SH_Tracey2::
	.string "Tracey: Got it all down. Thanks,\n"
	.string "everyone!$"

AoL_Text_SH_Ash3::
	.string "Ash: See you in Johto, {PLAYER}!$"

AoL_Text_SH_GoldLookAround::
	.string "Gold: …I still can't believe it.\n"
	.string "Lugia! Thanks, Red.\p"
	.string "Hey, {PLAYER}. There's no rush to\n"
	.string "head back. Shamouti's worth a look.\p"
	.string "The town's just east of here, past\n"
	.string "the grass. It's got a Pokémon\l"
	.string "Center.\p"
	.string "And there's an old shrine to the\n"
	.string "three birds in the woods south of\l"
	.string "the town. You should see it.\p"
	.string "Red and I'll wait right here.\n"
	.string "Come and find us when you're ready\l"
	.string "to fly back.$"

AoL_Text_SH_Home::
	.string "Gold: Ready to head back? Gyarados\n"
	.string "can drop you right where we found\l"
	.string "you, on Route 27.$"
