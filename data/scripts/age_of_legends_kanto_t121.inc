@ ===================================================================== Age of Legends test 121: the author's Kanto notes
@ (7 Dec). New Kanto scenes that don't belong to an existing file.

@ ------------------------------------------------------------------ CERULEAN: MISTY's away (note 13)
@ (design note)
@ back to her gym for you to battle her at her gym. Her sister should stop you at the gym door saying misty is out
@ and about for some reason (make up something)." His pick: sulking after losing a battle. My call: the kid who
@ beat her is ASH ("some kid with a PIKACHU"). VIOLET stands at the GYM door until MISTY is back.
AoL_EventScript_CeruleanVioletStop::
	goto_if_set FLAG_AOL_MISTY_BACK, AoL_EventScript_CeruleanVioletEnd
	lockall
	textcolor NPC_TEXT_COLOR_FEMALE
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox AoL_Text_CeruleanVioletStop, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
AoL_EventScript_CeruleanVioletEnd:
	end

AoL_EventScript_CeruleanVioletTalk::
	lock
	faceplayer
	msgbox AoL_Text_CeruleanVioletStop, MSGBOX_DEFAULT
	release
	end

AoL_Text_CeruleanVioletStop:
	.string "Violet: Oh! A challenger?\n"
	.string "Sorry, the Gym's closed today.\p"
	.string "I'm Violet, one of Misty's sisters.\n"
	.string "Misty's not here.\p"
	.string "She lost a battle to some kid with\n"
	.string "a Pikachu and stormed off in a huff.\p"
	.string "She's probably sulking up at\n"
	.string "Cerulean Cape, at the end of\l"
	.string "Route 25, past Nugget Bridge.\p"
	.string "If you want your Badge, you'll have\n"
	.string "to drag her back yourself!$"

AoL_EventScript_MistyCape::
	lock
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox AoL_Text_MistyCape1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_MISTY_CAPE, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_AOL_MISTY_CAPE, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_MistyCape2, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_AOL_MISTY_CAPE
	setflag FLAG_AOL_MISTY_BACK
	fadescreen FADE_FROM_BLACK
	release
	end

AoL_Text_MistyCape1:
	.string "???: …Hmph.\p"
	.string "Stupid kid. Stupid Pikachu.\n"
	.string "One lucky Thunder Shock and he\l"
	.string "thinks he's a Pokémon Master…$"

AoL_Text_MistyCape2:
	.string "Huh?! Can't a girl get some peace\n"
	.string "and quiet around here?\p"
	.string "…You came all the way out here for\n"
	.string "a Gym battle?\p"
	.string "… … …\p"
	.string "Ugh, fine! Sulking isn't going to\n"
	.string "make me any stronger anyway.\p"
	.string "I'm Misty, the Cerulean City Gym\n"
	.string "Leader! Meet me at the Gym, and\l"
	.string "don't keep me waiting!$"

@ ------------------------------------------------------------------ POKéMON MANSION: JESSIE and JAMES (note 36)
@ (here because it uses the scouts motto and the fx macros, which are defined after age_of_legends_kanto_crisis.inc)
@ B1F: walking up to the corridor to the lab (triggers on row 17). JESSIE, MEOWTH and JAMES (row 15) step forward.
AoL_EventScript_MansionJJ::
	goto_if_set FLAG_AOL_MANSION_JJ_DONE, AoL_EventScript_MansionJJEnd
	lockall
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	applymovement LOCALID_AOL_MANSION_JESSIE, Common_Movement_WalkDown
	applymovement LOCALID_AOL_MANSION_MEOWTH, Common_Movement_WalkDown
	applymovement LOCALID_AOL_MANSION_JAMES, Common_Movement_WalkDown
	waitmovement 0
	msgbox AoL_Text_MansionJJ1, MSGBOX_DEFAULT
	aol_scouts_motto
	msgbox AoL_Text_MansionJJ2, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, PARTY_SIZE
	specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	goto_if_lt VAR_RESULT, 2, AoL_EventScript_MansionJJSingles
	trainerbattle_two_trainers_sn TRAINER_JOHTO_AOL_JESSIE_MANSION, AoL_Text_MansionJessieDefeat, TRAINER_JOHTO_AOL_JAMES_MANSION, AoL_Text_MansionJamesDefeat
	goto AoL_EventScript_MansionJJAfter
AoL_EventScript_MansionJJSingles:
	msgbox AoL_Text_SR4_OneAtATimeMansion, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_AOL_JESSIE_MANSION, AoL_Text_MansionJessieDefeat
	trainerbattle_no_intro TRAINER_JOHTO_AOL_JAMES_MANSION, AoL_Text_MansionJamesDefeat
AoL_EventScript_MansionJJAfter:
	msgbox AoL_Text_MansionJJAfter, MSGBOX_DEFAULT
	closemessage
	@ MEOWTH's smoke ball
	playse SE_M_HAZE
	aol_fx_burst 6, 16, 8, 0, 4
	aol_fx_burst 5, 16, 8, 0, 4, 4
	aol_fx_burst 7, 16, 8, 0, 4, 8
	delay 12
	removeobject LOCALID_AOL_MANSION_JESSIE
	removeobject LOCALID_AOL_MANSION_MEOWTH
	removeobject LOCALID_AOL_MANSION_JAMES
	aol_fx_wait
	setflag FLAG_AOL_HIDE_MANSION_JJ
	setflag FLAG_AOL_MANSION_JJ_DONE
	msgbox AoL_Text_MansionJJGone, MSGBOX_DEFAULT
	closemessage
	fadedefaultbgm
	releaseall
AoL_EventScript_MansionJJEnd:
	end

@ test 136 (play-test): with the statue switch pressed, the lab's east wall opens at (12,10)/(12,11), and coming in that
@ way skipped JESSIE and JAMES (the rescue in the lab set the story past their scene). Now they come running up from
@ the corridor to stop you, then the rescue plays as usual. The player is walked to (7,13), where the corridor scene
@ would have left them.
AoL_EventScript_MansionJJEastGate::
	goto_if_set FLAG_AOL_MANSION_JJ_DONE, AoL_EventScript_MansionJJEnd
	lockall
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8005, 10, AoL_EventScript_MansionEastWalk10
	call_if_eq VAR_0x8005, 11, AoL_EventScript_MansionEastWalk11
	call_if_eq VAR_0x8005, 12, AoL_EventScript_MansionEastWalk12
	applymovement LOCALID_AOL_MANSION_JESSIE, AoL_Movement_MansionJJUp2
	applymovement LOCALID_AOL_MANSION_MEOWTH, AoL_Movement_MansionJJUp2
	applymovement LOCALID_AOL_MANSION_JAMES, AoL_Movement_MansionJJUp2
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	applymovement LOCALID_AOL_MANSION_JAMES, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_MansionJJEast1, MSGBOX_DEFAULT
	aol_scouts_motto
	msgbox AoL_Text_MansionJJ2, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, PARTY_SIZE
	specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	goto_if_lt VAR_RESULT, 2, AoL_EventScript_MansionJJEastSingles
	trainerbattle_two_trainers_sn TRAINER_JOHTO_AOL_JESSIE_MANSION, AoL_Text_MansionJessieDefeat, TRAINER_JOHTO_AOL_JAMES_MANSION, AoL_Text_MansionJamesDefeat
	goto AoL_EventScript_MansionJJEastAfter
AoL_EventScript_MansionJJEastSingles:
	msgbox AoL_Text_SR4_OneAtATimeMansion, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_AOL_JESSIE_MANSION, AoL_Text_MansionJessieDefeat
	trainerbattle_no_intro TRAINER_JOHTO_AOL_JAMES_MANSION, AoL_Text_MansionJamesDefeat
AoL_EventScript_MansionJJEastAfter:
	msgbox AoL_Text_MansionJJEastAfter, MSGBOX_DEFAULT
	closemessage
	playse SE_M_HAZE
	aol_fx_burst 6, 13, 8, 0, 4
	aol_fx_burst 5, 13, 8, 0, 4, 4
	aol_fx_burst 7, 13, 8, 0, 4, 8
	delay 12
	removeobject LOCALID_AOL_MANSION_JESSIE
	removeobject LOCALID_AOL_MANSION_MEOWTH
	removeobject LOCALID_AOL_MANSION_JAMES
	aol_fx_wait
	setflag FLAG_AOL_HIDE_MANSION_JJ
	setflag FLAG_AOL_MANSION_JJ_DONE
	msgbox AoL_Text_MansionJJGone, MSGBOX_DEFAULT
	closemessage
	fadedefaultbgm
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_MansionEastToDoor
	waitmovement 0
	releaseall
	goto AoL_EventScript_MansionRescue

@ from the opened east wall to (9,13), two tiles right of the corridor's mouth
AoL_EventScript_MansionEastWalk10:
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_MansionEastWalk10
	waitmovement 0
	return
AoL_EventScript_MansionEastWalk11:
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_MansionEastWalk11
	waitmovement 0
	return
@ Delta playtest: the opening is three tiles tall; walking in along y 12 still skipped JESSIE and JAMES
AoL_EventScript_MansionEastWalk12:
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_MansionEastWalk12
	waitmovement 0
	return
AoL_Movement_MansionEastWalk12:
	walk_left
	walk_down
	walk_left
	walk_left
	step_end
AoL_Movement_MansionEastWalk10:
	walk_left
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	step_end
AoL_Movement_MansionEastWalk11:
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	step_end
AoL_Movement_MansionJJUp2:
	walk_fast_up
	walk_fast_up
	step_end
AoL_Movement_MansionEastToDoor:
	walk_left
	walk_left
	step_end

AoL_Text_MansionJJEast1:
	.string "Jessie: Hold it right there, twerp!\p"
	.string "James: How did you get in? We were\n"
	.string "guarding the front door!\p"
	.string "Meowth: Never mind dat! Da Boss said\n"
	.string "nobody gets near dat cage. Nobody!$"

AoL_Text_MansionJJEastAfter:
	.string "Jessie: Fine! Have it your way!\p"
	.string "James: See how far it gets you.\p"
	.string "Meowth: Smoke ball… GO!$"

AoL_Text_MansionJJ1:
	.string "Jessie: Well, well. If it isn't the twerp\n"
	.string "from the Pokémon Tower.\p"
	.string "James: No Pikachu twerp to save you\n"
	.string "this time!\p"
	.string "Meowth: Da Boss said nobody gets past\n"
	.string "dis door. Nobody!$"

AoL_Text_MansionJJ2:
	.string "Jessie: You're too late anyway. The\n"
	.string "Boss is in there right now.\p"
	.string "James: And that Red fellow barged\n"
	.string "in ahead of you. He won't be\l"
	.string "coming back out, I'm afraid.\p"
	.string "Meowth: Now scram, or we'll make ya!$"

AoL_Text_SR4_OneAtATimeMansion:
	.string "James: Only one Pokémon? Then we'll\n"
	.string "take turns!$"

AoL_Text_MansionJessieDefeat:
	.string "Jessie: Not AGAIN!$"

AoL_Text_MansionJamesDefeat:
	.string "James: This is becoming a habit…$"

AoL_Text_MansionJJAfter:
	.string "Jessie: Fine! Go on in, then!\p"
	.string "James: See how far it gets you.\p"
	.string "Meowth: Smoke ball… GO!$"

AoL_Text_MansionJJGone:
	.string "Jessie, James and Meowth vanished\n"
	.string "in a cloud of smoke!$"

