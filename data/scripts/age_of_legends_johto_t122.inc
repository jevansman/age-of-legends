@ Test 122: the author's Chapter 2 (Johto) notes, 7 Dec 2026.
@ (Here, after age_of_legends_scouts.inc, because it uses the scouts motto and the fx macros.)

@ ================================================================== SHAMOUTI ISLAND (note 5)
@ The island is one big map now: the west beach you land on (LUGIA), a north beach on the way into town (ASH
@ comes ashore on LAPRAS with MISTY and TRACEY), SHAMOUTI town (POKéMON CENTER, FESTIVAL HALL, two houses) and
@ the shrine of the three birds in the woods south of town, where JESSIE, JAMES and MEOWTH take the SKY PLATE
@. GOLD and RED wait on the west beach; tell GOLD you're ready and he flies you home.

	@ LAPRAS with ASH's party on it: picture, x, y, movement type
	.macro aol_lapras_at gfx:req, x:req, y:req, mt:req
	setvar VAR_OBJ_GFX_ID_3, \gfx
	removeobject LOCALID_AOL_SH_LAPRAS
	setobjectxyperm LOCALID_AOL_SH_LAPRAS, \x, \y
	setobjectmovementtype LOCALID_AOL_SH_LAPRAS, \mt
	addobject LOCALID_AOL_SH_LAPRAS
	.endm

@ ------------------------------------------------------------------ the landing beach: ASH
@ ( (design note)
@ stuff.") Coord events ring the beach 7 steps from GOLD and RED (VAR_TEMP_4 = 1 once JESSIE and JAMES are done);
@ talking to GOLD first does it too. You stand between them (14,18); LAPRAS comes in from the west along row 16.
AoL_EventScript_SH_AshLanding::
	lockall
	setvar VAR_TEMP_4, 2
	goto_if_set FLAG_AOL_SH_ASH_DONE, AoL_EventScript_SH_Release
	hidefollower 0
	sn_walkto LOCALID_PLAYER, 14, 18, SN_SPEED_NORMAL, DIR_WEST
	waitmovement 0
	applymovement LOCALID_AOL_SH_GOLD, Common_Movement_FaceLeft
	applymovement LOCALID_AOL_SH_RED, Common_Movement_FaceLeft
	waitmovement 0
	delay 20
	playbgm MUS_RG_ENCOUNTER_RIVAL, FALSE
	textcolor NPC_TEXT_COLOR_MALE
	msgbox AoL_Text_SH_AshCall, MSGBOX_DEFAULT
	closemessage
	aol_lapras OBJ_EVENT_GFX_AOL_LAPRAS_TRIO_M, 4, MOVEMENT_TYPE_FACE_RIGHT
	applymovement LOCALID_AOL_SH_LAPRAS, AoL_Movement_SH_LaprasIn
	waitmovement 0
	playmoncry SPECIES_LAPRAS, CRY_MODE_NORMAL
	waitmoncry
	@ ASH and PIKACHU hop off; MISTY and TRACEY stay on LAPRAS
	aol_lapras OBJ_EVENT_GFX_AOL_LAPRAS_TRIO_F, 10, MOVEMENT_TYPE_FACE_RIGHT
	setobjectxyperm LOCALID_AOL_SH_ASH, 12, 16
	setobjectxyperm LOCALID_AOL_SH_PIKACHU, 12, 16
	addobject LOCALID_AOL_SH_ASH
	playse SE_LEDGE
	applymovement LOCALID_AOL_SH_ASH, AoL_Movement_SH_AshOff
	waitmovement 0
	addobject LOCALID_AOL_SH_PIKACHU
	playse SE_LEDGE
	applymovement LOCALID_AOL_SH_PIKACHU, AoL_Movement_SH_PikachuOff
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_SH_Ash1, MSGBOX_DEFAULT
	closemessage
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox AoL_Text_SH_Misty1, MSGBOX_DEFAULT
	closemessage
	textcolor NPC_TEXT_COLOR_MALE
	msgbox AoL_Text_SH_Tracey1, MSGBOX_DEFAULT
	msgbox AoL_Text_SH_Ash1b, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_JOHTO_AOL_ASH_ORANGE, AoL_Text_SH_AshDefeat
	hidefollower 0
	msgbox AoL_Text_SH_Ash2, MSGBOX_DEFAULT
	closemessage
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox AoL_Text_SH_Misty2, MSGBOX_DEFAULT
	closemessage
	textcolor NPC_TEXT_COLOR_MALE
	msgbox AoL_Text_SH_Tracey2, MSGBOX_DEFAULT
	closemessage
	@ back aboard, PIKACHU first, and away to the west
	applymovement LOCALID_AOL_SH_PIKACHU, AoL_Movement_SH_PikachuOn
	waitmovement 0
	removeobject LOCALID_AOL_SH_PIKACHU
	applymovement LOCALID_AOL_SH_ASH, AoL_Movement_SH_AshOn
	waitmovement 0
	removeobject LOCALID_AOL_SH_ASH
	aol_lapras OBJ_EVENT_GFX_AOL_LAPRAS_TRIO_M, 10, MOVEMENT_TYPE_FACE_RIGHT
	delay 20
	aol_lapras OBJ_EVENT_GFX_AOL_LAPRAS_TRIO_M, 10, MOVEMENT_TYPE_FACE_LEFT
	msgbox AoL_Text_SH_Ash3, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SH_LAPRAS, AoL_Movement_SH_LaprasOut
	waitmovement 0
	removeobject LOCALID_AOL_SH_LAPRAS
	setflag FLAG_AOL_SH_ASH_DONE
	fadedefaultbgm
	@ and GOLD's ready to go
	applymovement LOCALID_AOL_SH_GOLD, Common_Movement_FaceUp
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_SH_GoldAfterAsh, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, AoL_EventScript_SH_GoldGoHere
	msgbox AoL_Text_SH_GoldLater, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SH_GOLD, Common_Movement_FaceLeft
	waitmovement 0
	releaseall
	end

AoL_EventScript_SH_Release::
	releaseall
	end

@ ------------------------------------------------------------------ the shrine: JESSIE, JAMES and MEOWTH
@ Coord events on the path into the grove (53-54,45). MEOWTH is in the gap in the pond (53,50) lifting the
@ SKY PLATE off the mossy stone (53,51); JESSIE (52,48) and JAMES (54,48) wait on the bank. SLOWKING, the
@ shrine's keeper (49,48), watches. You stop at (53,46).
AoL_EventScript_SH_Shrine::
	lockall
	setvar VAR_TEMP_5, 1
	goto_if_set FLAG_AOL_SH_JJ_DONE, AoL_EventScript_SH_Release
	hidefollower 0
	sn_walkto LOCALID_PLAYER, 53, 46, SN_SPEED_NORMAL, DIR_SOUTH
	waitmovement 0
	@ the camera drops two tiles so the pond and the altar stay above the text box
	@
	aol_plate_show AOL_PLATE_ID_SKY, 53, 51, AOL_PLATE_GLOW
	aol_plate_move 53, 51, 1, 8
	aol_campan 0, 2, 2
	delay 16
	msgbox AoL_Text_SH_JJ_Meowth1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SH_MEOWTH, AoL_Movement_SH_MeowthLift
	waitmovement 0
	aol_plate_pocket
	aol_fx_sparkles 53, 51, 8, -10, 1, 2, 16, 30, 3
	aol_fx_wait
	msgbox AoL_Text_SH_JJ_1, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_AOL_SH_JAMES, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_AOL_SH_JAMES, Common_Movement_FaceUp
	waitmovement 0
	msgbox AoL_Text_SH_JJ_2, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	applymovement LOCALID_AOL_SH_JESSIE, Common_Movement_FaceUp
	applymovement LOCALID_AOL_SH_MEOWTH, AoL_Movement_SH_MeowthUp
	waitmovement 0
	msgbox AoL_Text_SH_JJ_3, MSGBOX_DEFAULT
	aol_scouts_motto
	msgbox AoL_Text_SH_JJ_4, MSGBOX_DEFAULT
	closemessage
	aol_camreturn 2
	setvar VAR_0x8004, PARTY_SIZE
	specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	goto_if_lt VAR_RESULT, 2, AoL_EventScript_SH_JJSingles
	trainerbattle_two_trainers_sn TRAINER_JOHTO_AOL_JESSIE_SHAMOUTI, AoL_Text_SH_JessieDefeat, TRAINER_JOHTO_AOL_JAMES_SHAMOUTI, AoL_Text_SH_JamesDefeat
	goto AoL_EventScript_SH_JJAfter
AoL_EventScript_SH_JJSingles:
	msgbox AoL_Text_SR4_OneAtATimeMansion, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_AOL_JESSIE_SHAMOUTI, AoL_Text_SH_JessieDefeat
	trainerbattle_no_intro TRAINER_JOHTO_AOL_JAMES_SHAMOUTI, AoL_Text_SH_JamesDefeat
AoL_EventScript_SH_JJAfter:
	hidefollower 0
	msgbox AoL_Text_SH_JJ_After, MSGBOX_DEFAULT
	closemessage
	@ off into the trees, plate and all
	applymovement LOCALID_AOL_SH_JAMES, AoL_Movement_SH_JJRun
	delay 4
	applymovement LOCALID_AOL_SH_MEOWTH, AoL_Movement_SH_JJRun
	delay 4
	applymovement LOCALID_AOL_SH_JESSIE, AoL_Movement_SH_JJRun
	waitmovement LOCALID_AOL_SH_JESSIE
	removeobject LOCALID_AOL_SH_MEOWTH
	removeobject LOCALID_AOL_SH_JAMES
	removeobject LOCALID_AOL_SH_JESSIE
	setflag FLAG_AOL_HIDE_SH_JJ
	setflag FLAG_AOL_SH_JJ_DONE
	setvar VAR_TEMP_4, 1
	msgbox AoL_Text_SH_JJ_Gone, MSGBOX_DEFAULT
	closemessage
	fadedefaultbgm
	@ the shrine's keeper speaks
	delay 20
	applymovement LOCALID_AOL_SH_SLOWKING, AoL_Movement_SH_SlowkingToYou
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	playmoncry SPECIES_SLOWKING, CRY_MODE_NORMAL
	waitmoncry
	msgbox AoL_Text_SH_Slowking1, MSGBOX_DEFAULT
	closemessage
	setobjectxyperm LOCALID_AOL_SH_SLOWKING, 52, 46
	setobjectmovementtype LOCALID_AOL_SH_SLOWKING, MOVEMENT_TYPE_FACE_DOWN
	releaseall
	end

AoL_Movement_SH_MeowthLift:
	face_down
	jump_in_place_down
	face_up
	step_end

AoL_Movement_SH_MeowthUp:
	walk_up
	walk_up
	face_up
	step_end

AoL_Movement_SH_JJRun:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

AoL_Movement_SH_SlowkingToYou:
	walk_slow_right
	walk_slow_right
	walk_slow_up
	walk_slow_up
	walk_slow_right
	face_right
	step_end

AoL_EventScript_SH_Slowking::
	lock
	faceplayer
	playmoncry SPECIES_SLOWKING, CRY_MODE_NORMAL
	waitmoncry
	goto_if_unset FLAG_AOL_SH_JJ_DONE, AoL_EventScript_SH_SlowkingBefore
	msgbox AoL_Text_SH_Slowking2, MSGBOX_DEFAULT
	release
	end
AoL_EventScript_SH_SlowkingBefore:
	msgbox AoL_Text_SH_SlowkingBefore, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_SH_Stone::
	msgbox AoL_Text_SH_Stone, MSGBOX_SIGN
	end

@ ------------------------------------------------------------------ GOLD and RED on the west beach
AoL_EventScript_SH_GoldTalk::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_MALE
	goto_if_unset FLAG_AOL_SH_JJ_DONE, AoL_EventScript_SH_GoldShrine
	goto_if_unset FLAG_AOL_SH_ASH_DONE, AoL_EventScript_SH_AshLanding
	goto AoL_EventScript_SH_GoldReady
AoL_EventScript_SH_GoldShrine:
	msgbox AoL_Text_SH_GoldShrine, MSGBOX_DEFAULT
	release
	end
AoL_EventScript_SH_GoldReady:
	msgbox AoL_Text_SH_GoldReady, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, AoL_EventScript_SH_GoldGo
	msgbox AoL_Text_SH_GoldLater, MSGBOX_DEFAULT
	release
	end
AoL_EventScript_SH_GoldGo:
	closemessage
	lockall
	hidefollower 0
	@ line up on the sand where you landed, facing the sea
	fadescreenswapbuffers FADE_TO_BLACK
	setobjectxy LOCALID_AOL_SH_GOLD, 14, 19
	setobjectxy LOCALID_AOL_SH_RED, 14, 17
	turnobject LOCALID_AOL_SH_GOLD, DIR_NORTH
	turnobject LOCALID_AOL_SH_RED, DIR_SOUTH
	fadescreenswapbuffers FADE_FROM_BLACK
	sn_walkto LOCALID_PLAYER, 14, 18, SN_SPEED_NORMAL, DIR_SOUTH
	waitmovement 0
AoL_EventScript_SH_GoldGoHere:
	closemessage
	msgbox AoL_Text_SH_TellGold, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SH_RED, Common_Movement_FaceDown
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox AoL_Text_SH_TellRed, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_SH_Home, MSGBOX_DEFAULT
	closemessage
	goto AoL_EventScript_SH_FlyHome

AoL_EventScript_SH_RedTalk::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_MALE
	msgbox AoL_Text_SH_RedWaiting, MSGBOX_DEFAULT
	release
	end

@ ------------------------------------------------------------------ the people (and POKéMON) of SHAMOUTI
AoL_EventScript_SH_Fisher::
	msgbox AoL_Text_SH_Fisher, MSGBOX_NPC
	end

AoL_EventScript_SH_FestivalGirl::
	msgbox AoL_Text_SH_FestivalGirl, MSGBOX_NPC
	end

AoL_EventScript_SH_Kid::
	msgbox AoL_Text_SH_Kid, MSGBOX_NPC
	end

AoL_EventScript_SH_Marill::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MARILL, CRY_MODE_NORMAL
	msgbox AoL_Text_SH_Marill, MSGBOX_DEFAULT
	waitmoncry
	release
	end

AoL_EventScript_SH_Psyduck::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PSYDUCK, CRY_MODE_NORMAL
	msgbox AoL_Text_SH_Psyduck, MSGBOX_DEFAULT
	waitmoncry
	release
	end

AoL_EventScript_SH_Slowpoke::
	lock
	waitse
	playmoncry SPECIES_SLOWPOKE, CRY_MODE_NORMAL
	msgbox AoL_Text_SH_Slowpoke, MSGBOX_DEFAULT
	waitmoncry
	release
	end

AoL_EventScript_SH_OldMan::
	lock
	faceplayer
	goto_if_set FLAG_AOL_SH_JJ_DONE, AoL_EventScript_SH_OldManAfter
	msgbox AoL_Text_SH_OldMan, MSGBOX_DEFAULT
	release
	end
AoL_EventScript_SH_OldManAfter:
	msgbox AoL_Text_SH_OldManAfter, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_SH_Tourist::
	msgbox AoL_Text_SH_Tourist, MSGBOX_NPC
	end

AoL_EventScript_SH_SignTown::
	msgbox AoL_Text_SH_SignTown, MSGBOX_SIGN
	end

AoL_EventScript_SH_SignHall::
	msgbox AoL_Text_SH_SignHall, MSGBOX_SIGN
	end

AoL_EventScript_SH_SignBeach::
	msgbox AoL_Text_SH_SignBeach, MSGBOX_SIGN
	end

AoL_EventScript_SH_SignCliffs::
	msgbox AoL_Text_SH_SignCliffs, MSGBOX_SIGN
	end

AoL_EventScript_SH_SignWestBeach::
	msgbox AoL_Text_SH_SignWestBeach, MSGBOX_SIGN
	end

@ POKéMON CENTER
AoL_EventScript_SHPC_Nurse::
	setvar VAR_0x800B, LOCALID_SHAMOUTI_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

AoL_EventScript_SHPC_Trainer::
	msgbox AoL_Text_SHPC_Trainer, MSGBOX_NPC
	end

AoL_EventScript_SHPC_Woman::
	msgbox AoL_Text_SHPC_Woman, MSGBOX_NPC
	end

@ FESTIVAL HALL
AoL_EventScript_SHHall_Elder::
	msgbox AoL_Text_SHHall_Elder, MSGBOX_NPC
	end

AoL_EventScript_SHHall_Girl::
	msgbox AoL_Text_SHHall_Girl, MSGBOX_NPC
	end

AoL_EventScript_SHHall_Man::
	msgbox AoL_Text_SHHall_Man, MSGBOX_NPC
	end

AoL_EventScript_SHHall_Twin::
	msgbox AoL_Text_SHHall_Twin, MSGBOX_NPC
	end

@ houses
AoL_EventScript_SHH1_Grandma::
	lock
	faceplayer
	goto_if_set FLAG_AOL_SH_JJ_DONE, AoL_EventScript_SHH1_GrandmaAfter
	msgbox AoL_Text_SHH1_Grandma, MSGBOX_DEFAULT
	release
	end
AoL_EventScript_SHH1_GrandmaAfter:
	msgbox AoL_Text_SHH1_GrandmaAfter, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_SHH1_Grandpa::
	msgbox AoL_Text_SHH1_Grandpa, MSGBOX_NPC
	end

AoL_EventScript_SHH1_Slowpoke::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SLOWPOKE, CRY_MODE_NORMAL
	msgbox AoL_Text_SHH1_Slowpoke, MSGBOX_DEFAULT
	waitmoncry
	release
	end

AoL_EventScript_SHH2_Mum::
	msgbox AoL_Text_SHH2_Mum, MSGBOX_NPC
	end

AoL_EventScript_SHH2_Boy::
	lock
	faceplayer
	goto_if_set FLAG_AOL_SH_GIFT, AoL_EventScript_SHH2_BoyAfter
	msgbox AoL_Text_SHH2_Boy, MSGBOX_DEFAULT
	giveitem ITEM_MYSTIC_WATER
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_SHH2_BoyFull
	setflag FLAG_AOL_SH_GIFT
AoL_EventScript_SHH2_BoyAfter:
	msgbox AoL_Text_SHH2_BoyAfter, MSGBOX_DEFAULT
	release
	end
AoL_EventScript_SHH2_BoyFull:
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

@ ------------------------------------------------------------------ SHAMOUTI text
AoL_Text_SH_JJ_Meowth1:
	.string "Meowth: Hup… hnngh…\n"
	.string "…Got it!$"

AoL_Text_SH_JJ_1:
	.string "Meowth: One Sky Plate, fresh off\n"
	.string "da altar!\p"
	.string "Jessie: The Boss wants every last\n"
	.string "plate, and this one's ours.\p"
	.string "James: An island holiday AND a\n"
	.string "promotion. What a day!$"

AoL_Text_SH_JJ_2:
	.string "James: Er… Jessie?\n"
	.string "We have an audience.$"

AoL_Text_SH_JJ_3:
	.string "Jessie: You?! The twerp from\n"
	.string "Mt. Moon!\p"
	.string "Meowth: Don't dis twerp ever take\n"
	.string "a holiday?\p"
	.string "James: This IS our holiday!$"

AoL_Text_SH_JJ_4:
	.string "Jessie: Finders keepers, twerp.\n"
	.string "The plate's coming with us!$"

AoL_Text_SH_JessieDefeat:
	.string "Jessie: Not on my vacation!$"

AoL_Text_SH_JamesDefeat:
	.string "James: My sunburn hurts AND\n"
	.string "I lost…$"

AoL_Text_SH_JJ_After:
	.string "Jessie: Grr… Fine! You win the\n"
	.string "battle!\p"
	.string "Meowth: But we still got da plate!\p"
	.string "James: And the Boss gets a lovely\n"
	.string "postcard about you!\p"
	.string "Jessie: RUN!$"

AoL_Text_SH_JJ_Gone:
	.string "Jessie, James and Meowth ran off\n"
	.string "into the trees with the Sky Plate!$"

AoL_Text_SH_Slowking1:
	.string "A calm, slow voice speaks inside\n"
	.string "your head…\p"
	.string "…Do not be alarmed, young one.\n"
	.string "I keep this shrine.\p"
	.string "The plate of the sky has rested on\n"
	.string "that stone since the three birds\l"
	.string "made their peace.\p"
	.string "Those thieves serve a man who\n"
	.string "wants the power of every plate.\p"
	.string "Tell those you trust what you saw\n"
	.string "here today.$"

AoL_Text_SH_Slowking2:
	.string "Slowking is gazing at the empty\n"
	.string "stone, deep in thought.$"

AoL_Text_SH_SlowkingBefore:
	.string "Slowking is watching the shrine.$"

AoL_Text_SH_Stone:
	.string "An old stone, green with moss.\p"
	.string "Three birds are carved around a\n"
	.string "flat hollow on top.\p"
	.string "The hollow is empty.$"

AoL_Text_SH_GoldShrine:
	.string "Gold: Take your time! The town's\n"
	.string "east of here, past the tall grass.\p"
	.string "Did you see the shrine yet? It's in\n"
	.string "the woods south of the town.$"

AoL_Text_SH_GoldAfterAsh:
	.string "Gold: Ha! That kid's everywhere.\p"
	.string "So, {PLAYER}. Ready to fly back to\n"
	.string "Johto?$"

AoL_Text_SH_GoldReady:
	.string "Gold: Hey, {PLAYER}. Ready to fly\n"
	.string "back to Johto?$"

AoL_Text_SH_GoldLater:
	.string "Gold: No rush. We'll be right here.$"

AoL_Text_SH_TellGold:
	.string "You told Gold and Red about Jessie,\n"
	.string "James and Meowth stealing the Sky\l"
	.string "Plate from the shrine.\p"
	.string "Gold: Team Rocket? All the way out\n"
	.string "here?\p"
	.string "A plate from a shrine… They're up\n"
	.string "to something bigger than one\l"
	.string "island.\p"
	.string "Thanks for telling me. I'll keep an\n"
	.string "eye out for them back in Johto.$"

AoL_Text_SH_TellRed:
	.string "Red: …Giovanni's still collecting.\p"
	.string "…I'll tell Oak.$"

AoL_Text_SH_RedWaiting:
	.string "Red is looking out to sea.\p"
	.string "Red: …Take your time.$"

AoL_Text_SH_Fisher:
	.string "Lapras swim past Shamouti every\n"
	.string "spring.\p"
	.string "Folks say they follow the sea\n"
	.string "guardian's song.\p"
	.string "After this morning, I believe it!$"

AoL_Text_SH_FestivalGirl:
	.string "The festival's coming up soon!\p"
	.string "Every year somebody plays the hero\n"
	.string "from the legend and carries the three\l"
	.string "birds' treasures to the shrine.\p"
	.string "I hope they pick that boy from Pallet\n"
	.string "Town with the Pikachu!$"

AoL_Text_SH_Kid:
	.string "Marill and me race along the beach\n"
	.string "every morning.\p"
	.string "It wins every time!$"

AoL_Text_SH_Marill:
	.string "Marill: Rill! Rilll!$"

AoL_Text_SH_Psyduck:
	.string "Psyduck is holding its head.\n"
	.string "It looks like it has a headache.$"

AoL_Text_SH_Slowpoke:
	.string "Slowpoke is fishing with its tail.\p"
	.string "…Nothing's biting.$"

AoL_Text_SH_OldMan:
	.string "The path south goes to the shrine\n"
	.string "of the three birds.\p"
	.string "We islanders keep it tidy, but\n"
	.string "nobody touches what's on the stone.$"

AoL_Text_SH_OldManAfter:
	.string "Thieves? At our shrine?!\p"
	.string "In all my years on this island…\n"
	.string "The festival will never be the\l"
	.string "same.$"

AoL_Text_SH_Tourist:
	.string "I came all the way from Vermilion\n"
	.string "on the ferry.\p"
	.string "Is it true a Lugia came up out of\n"
	.string "the sea on the west beach?!\l"
	.string "I missed it!$"

AoL_Text_SH_SignTown:
	.string "Shamouti Island\n"
	.string "Where fire, ice and lightning meet\l"
	.string "the sea.$"

AoL_Text_SH_SignHall:
	.string "Shamouti Festival Hall$"

AoL_Text_SH_SignBeach:
	.string "North Beach\n"
	.string "Lapras are often seen offshore.$"

AoL_Text_SH_SignCliffs:
	.string "West Cliffs\n"
	.string "The three birds' islands lie past\l"
	.string "the horizon.$"

AoL_Text_SH_SignWestBeach:
	.string "West Beach\n"
	.string "Shamouti Town is east, past the\l"
	.string "tall grass.$"

AoL_Text_SHPC_Trainer:
	.string "I'm training for the Orange League.\p"
	.string "You need a badge from four islands to\n"
	.string "take on the champion there.\p"
	.string "There's a boy from Pallet Town with a\n"
	.string "Pikachu taking on the Orange League\l"
	.string "right now!$"

AoL_Text_SHPC_Woman:
	.string "This is the only Pokémon Center\n"
	.string "for miles.\p"
	.string "Rest up before you go into the\n"
	.string "woods!$"

AoL_Text_SHHall_Elder:
	.string "Long ago, the birds of fire, ice and\n"
	.string "lightning each ruled an island out\l"
	.string "past the west cliffs.\p"
	.string "When they fought, the seas rose\n"
	.string "and the sky went dark.\p"
	.string "Then the guardian of the sea came up\n"
	.string "from the deep and calmed them.\p"
	.string "Our festival keeps the three at\n"
	.string "peace. That's the story, anyway.$"

AoL_Text_SHHall_Girl:
	.string "I'm practising the festival song on\n"
	.string "my flute.\p"
	.string "They say the sea guardian answers\n"
	.string "it. I've never seen it, though.$"

AoL_Text_SHHall_Man:
	.string "The festival needs a hero to carry\n"
	.string "the three treasures.\p"
	.string "You look like you could handle it!\n"
	.string "…Maybe next year.$"

AoL_Text_SHHall_Twin:
	.string "Did you see the big white bird?!\n"
	.string "It came out of the Sea!$"

AoL_Text_SHH1_Grandma:
	.string "The stone at the shrine holds an\n"
	.string "old plate, the color of the sky.\p"
	.string "My grandmother said it fell from\n"
	.string "the heavens the day the three birds\l"
	.string "made peace.$"

AoL_Text_SHH1_GrandmaAfter:
	.string "The Sky Plate… stolen?\p"
	.string "Who would rob a shrine?\n"
	.string "What is the world coming to?$"

AoL_Text_SHH1_Grandpa:
	.string "Fifty years I've fished these\n"
	.string "waters.\p"
	.string "Never saw Lugia up close till\n"
	.string "today. My hands are still shaking!$"

AoL_Text_SHH1_Slowpoke:
	.string "Slowpoke yawned.$"

AoL_Text_SHH2_Mum:
	.string "My son's always down on the beach.\p"
	.string "He found something shiny in a tide\n"
	.string "pool and won't stop showing it off.$"

AoL_Text_SHH2_Boy:
	.string "Look what I found in a tide pool!\p"
	.string "It's Mystic Water! You're a real\n"
	.string "Trainer, so you can have it!$"

AoL_Text_SHH2_BoyAfter:
	.string "Mystic Water makes Water-type\n"
	.string "moves stronger. Cool, huh?$"

@ ================================================================== JOHTO STORY

@ Two grunts at once, or one after the other if you've only one POKéMON standing.
AoL_Text_GruntsTakeTurns:
	.string "Only one Pokémon? Then we'll take\n"
	.string "turns!$"

@ ------------------------------------------------------------------ OLIVINE LIGHTHOUSE
@ the author's pick: TEAM ROCKET wired AMPHY (JASMINE's AMPHAROS) to a machine in the lamp room to power their
@ signal transmitter (in AMPHY's room at the top), so the light has been fading for days. You beat the two grunts and pull the cables;
@ JASMINE, back from CIANWOOD with medicine, sees the light blaze up and runs up the stairs (her first meeting
@ with you). From the lamp room she spots a ROCKET boat heading for the WHIRL ISLANDS and asks you to go.
@ She stays with AMPHY, and the GYM stays shut, until you're back from the WHIRL ISLANDS.
@ Lamp room: AMPHY (156,10), the machine (157,10), grunts (154,11) and (157,11); stairs up at (156,14).
AoL_EventScript_LighthouseSetup::
	setflag FLAG_AOL_HIDE_LH_RAIKOU
	setflag FLAG_AOL_HIDE_LH_ROCKETS
	setflag FLAG_AOL_HIDE_LH_JASMINE
	goto_if_set FLAG_JOHTO_BADGE06_GET, AoL_EventScript_LighthouseSetupQuiet
	goto_if_set FLAG_AOL_LH_DONE, AoL_EventScript_LighthouseSetupJasmine
	clearflag FLAG_AOL_HIDE_LH_ROCKETS
	return
AoL_EventScript_LighthouseSetupJasmine:
	goto_if_set FLAG_AOL_WHIRL_DONE, AoL_EventScript_LighthouseSetupQuiet
	clearflag FLAG_AOL_HIDE_LH_JASMINE
AoL_EventScript_LighthouseSetupQuiet:
	setvar VAR_TEMP_2, 1
	return

AoL_EventScript_LH_Rockets::
	lockall
	setvar VAR_TEMP_2, 1
	hidefollower 0
	sn_walkto LOCALID_PLAYER, 156, 12, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	delay 16
	msgbox AoL_Text_LH_Dark, MSGBOX_DEFAULT
	closemessage
	@ AMPHY's power drains into the machine
	playmoncry SPECIES_AMPHAROS, CRY_MODE_WEAK
	playse SE_M_CHARGE
	aol_fx_sparkles 156, 10, 8, -10, 4, 2, 10, 40, 4
	aol_fx_stream 156, 10, 8, -10, 157, 10, 8, -10, 2, 30
	waitmoncry
	aol_fx_wait
	playse SE_PIN
	applymovement LOCALID_AOL_LH_GRUNT1, Common_Movement_ExclamationMark
	applymovement LOCALID_AOL_LH_GRUNT2, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_AOL_LH_GRUNT1, Common_Movement_FaceRight
	applymovement LOCALID_AOL_LH_GRUNT2, Common_Movement_FaceLeft
	waitmovement 0
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	msgbox AoL_Text_LH_Grunts1, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, PARTY_SIZE
	specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	goto_if_lt VAR_RESULT, 2, AoL_EventScript_LH_Singles
	trainerbattle_two_trainers_sn TRAINER_JOHTO_AOL_GRUNT_LIGHTHOUSE_1, AoL_Text_LH_Grunt1Defeat, TRAINER_JOHTO_AOL_GRUNT_LIGHTHOUSE_2, AoL_Text_LH_Grunt2Defeat
	goto AoL_EventScript_LH_AfterBattle
AoL_EventScript_LH_Singles:
	msgbox AoL_Text_GruntsTakeTurns, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_AOL_GRUNT_LIGHTHOUSE_1, AoL_Text_LH_Grunt1Defeat
	trainerbattle_no_intro TRAINER_JOHTO_AOL_GRUNT_LIGHTHOUSE_2, AoL_Text_LH_Grunt2Defeat
AoL_EventScript_LH_AfterBattle:
	hidefollower 0
	msgbox AoL_Text_LH_Grunts2, MSGBOX_DEFAULT
	closemessage
	@ down the stairs and away
	applymovement LOCALID_AOL_LH_GRUNT2, AoL_Movement_LH_Grunt2Out
	delay 10
	applymovement LOCALID_AOL_LH_GRUNT1, AoL_Movement_LH_Grunt1Out
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement LOCALID_AOL_LH_GRUNT2
	playse SE_EXIT
	removeobject LOCALID_AOL_LH_GRUNT2
	waitmovement LOCALID_AOL_LH_GRUNT1
	playse SE_EXIT
	removeobject LOCALID_AOL_LH_GRUNT1
	fadedefaultbgm
	delay 16
	@ Test 137: all that stolen electricity pulls Raikou in on its
	@ own. It crashes in through the lamp room's windows, blows the machine apart and bolts off to roam Johto.
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	call AoL_EventScript_LH_Raikou
	delay 30
	@ AMPHY's tail blazes up and the light comes back on
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	playmoncry SPECIES_AMPHAROS, CRY_MODE_ENCOUNTER
	applymovement LOCALID_AOL_LH_AMPHY, AoL_Movement_LH_AmphyHop
	playse SE_M_MORNING_SUN
	aol_fx_sparkles 156, 10, 8, -12, 2, 2, 24, 50, 3
	aol_fx_rings 156, 10, 8, -12, 2, 0, 3, 10
	waitmovement 0
	waitmoncry
	fadescreenswapbuffers FADE_TO_WHITE
	delay 8
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_wait
	msgbox AoL_Text_LH_Light, MSGBOX_DEFAULT
	closemessage
	@ JASMINE runs up the stairs
	delay 40
	setobjectxyperm LOCALID_AOL_LH_JASMINE, 156, 14
	addobject LOCALID_AOL_LH_JASMINE
	playse SE_EXIT
	applymovement LOCALID_AOL_LH_JASMINE, AoL_Movement_LH_JasmineUp
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement LOCALID_AOL_LH_JASMINE
	msgbox AoL_Text_LH_Jasmine1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_LH_JASMINE, Common_Movement_FaceRight
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_LH_Jasmine2, MSGBOX_DEFAULT
	closemessage
	@ she spots the ROCKET boat from the lamp room
	applymovement LOCALID_AOL_LH_JASMINE, Common_Movement_FaceLeft
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_AOL_LH_JASMINE, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_LH_Jasmine3, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_LH_JASMINE, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_LH_Jasmine4, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_LH_JasmineNo
	msgbox AoL_Text_LH_JasmineYes, MSGBOX_DEFAULT
	goto AoL_EventScript_LH_Done
AoL_EventScript_LH_JasmineNo:
	msgbox AoL_Text_LH_JasmineNo, MSGBOX_DEFAULT
AoL_EventScript_LH_Done:
	closemessage
	applymovement LOCALID_AOL_LH_JASMINE, Common_Movement_FaceUp
	waitmovement 0
	setobjectxyperm LOCALID_AOL_LH_JASMINE, 156, 11
	setflag FLAG_AOL_LH_DONE
	setflag FLAG_AOL_HIDE_LH_ROCKETS
	releaseall
	end

AoL_EventScript_LH_Amphy::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_BADGE06_GET, AoL_EventScript_LH_AmphyBright
	goto_if_set FLAG_AOL_LH_DONE, AoL_EventScript_LH_AmphyBright
	playmoncry SPECIES_AMPHAROS, CRY_MODE_WEAK
	msgbox AoL_Text_LH_AmphyWeak, MSGBOX_DEFAULT
	waitmoncry
	release
	end
AoL_EventScript_LH_AmphyBright:
	playmoncry SPECIES_AMPHAROS, CRY_MODE_NORMAL
	msgbox AoL_Text_LH_AmphyBright, MSGBOX_DEFAULT
	waitmoncry
	goto_if_set FLAG_JOHTO_BADGE06_GET, AoL_EventScript_LH_AmphyEnd
	goto_if_unset FLAG_AOL_WHIRL_DONE, AoL_EventScript_LH_AmphyEnd
	msgbox AoL_Text_LH_AmphyJasmineGym, MSGBOX_DEFAULT
AoL_EventScript_LH_AmphyEnd:
	release
	end

AoL_EventScript_LH_Jasmine::
	lock
	faceplayer
	msgbox AoL_Text_LH_JasmineWaiting, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceUp
	waitmovement 0
	release
	end

AoL_Movement_LH_Grunt2Out:
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_down
	step_end

AoL_Movement_LH_Grunt1Out:
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_down
	step_end

AoL_Movement_LH_AmphyHop:
	face_down
	jump_in_place_down
	step_end

AoL_Movement_LH_JasmineUp:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	face_up
	step_end

@ OLIVINE GYM: JASMINE is up at the LIGHTHOUSE with AMPHY until you're back from the WHIRL ISLANDS.
AoL_EventScript_OlivineGymSetup::
	setflag FLAG_AOL_HIDE_GYM_JASMINE
	goto_if_set FLAG_JOHTO_BADGE06_GET, AoL_EventScript_OlivineGymSetupJasmine
	goto_if_set FLAG_AOL_WHIRL_DONE, AoL_EventScript_OlivineGymSetupJasmine
	return
AoL_EventScript_OlivineGymSetupJasmine:
	clearflag FLAG_AOL_HIDE_GYM_JASMINE
	return

AoL_EventScript_OlivineGymGuide::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_BADGE06_GET, AoL_EventScript_OlivineGymGuideNormal
	goto_if_set FLAG_AOL_WHIRL_DONE, AoL_EventScript_OlivineGymGuideNormal
	goto_if_set FLAG_AOL_LH_DONE, AoL_EventScript_OlivineGymGuideWaiting
	msgbox AoL_Text_GymGuideNoJasmine, MSGBOX_DEFAULT
	release
	end
AoL_EventScript_OlivineGymGuideWaiting:
	msgbox AoL_Text_GymGuideJasmineLighthouse, MSGBOX_DEFAULT
	release
	end
AoL_EventScript_OlivineGymGuideNormal:
	msgbox Johto_OlivineCity_Gym_Text_GymGuideText, MSGBOX_DEFAULT
	release
	end

AoL_Text_LH_Dark:
	.string "An Ampharos is slumped by the bed,\n"
	.string "its tail barely glowing.\p"
	.string "A machine stamped with a red R hums\n"
	.string "beside it…\p"
	.string "…and its cables are clamped onto the\n"
	.string "Ampharos!$"

AoL_Text_LH_Grunts1:
	.string "Grunt: Hey! Nobody's allowed up\n"
	.string "here! The light's out for, uh…\l"
	.string "maintenance.\p"
	.string "Team Rocket maintenance.\p"
	.string "Grunt: Our transmitter needs a LOT\n"
	.string "of juice, and this Ampharos is a\l"
	.string "walking battery.\p"
	.string "And there's no wobbly pillar to shake\n"
	.string "this one off, like at Sprout Tower!\p"
	.string "It's nearly charged. Nobody's\n"
	.string "unplugging anything!$"

AoL_Text_LH_Grunt1Defeat:
	.string "My battery's flat…$"

AoL_Text_LH_Grunt2Defeat:
	.string "Short-circuited!$"

AoL_Text_LH_Grunts2:
	.string "Grunt: Fine! Keep your glowing\n"
	.string "sheep! We've drained plenty.\p"
	.string "Grunt: And the boat won't wait for\n"
	.string "us! Move it!$"

AoL_Text_LH_Light:
	.string "Ampharos's tail blazed with light!\p"
	.string "The Lighthouse is shining out over\n"
	.string "the sea again!$"

AoL_Text_LH_Jasmine1:
	.string "???: Amphy!\p"
	.string "Oh, Amphy… your light's back.\n"
	.string "Thank goodness…$"

AoL_Text_LH_Jasmine2:
	.string "???: …Um. Was it you?\n"
	.string "Did you stop those people?\p"
	.string "Thank you. Truly.\p"
	.string "I'm sorry, I haven't even introduced\n"
	.string "myself. I'm Jasmine.\l"
	.string "I'm the Gym Leader here in Olivine.\p"
	.string "Amphy keeps this light burning for\n"
	.string "every ship out at sea.\l"
	.string "She's my dearest friend.\p"
	.string "Her light has been fading for days, so I\n"
	.string "went all the way to Cianwood for\l"
	.string "medicine…\p"
	.string "When my boat came in, lightning struck\n"
	.string "the Lighthouse, and then it blazed back\l"
	.string "to life. I ran all the way up.\p"
	.string "I never imagined someone was doing this\n"
	.string "to her on purpose.$"

AoL_Text_LH_Jasmine3:
	.string "Jasmine: …!\p"
	.string "Look, out of the window. That boat…\n"
	.string "there's a red R on its side.\p"
	.string "It's heading for the Whirl Islands.\p"
	.string "The old sailors say a great Pokémon\n"
	.string "lives beneath those islands. The\l"
	.string "guardian of the sea.\p"
	.string "If they would hurt Amphy just to\n"
	.string "power a machine… I don't want to\l"
	.string "think what they'd do down there.$"

AoL_Text_LH_Jasmine4:
	.string "Jasmine: …Um. I need to stay with\n"
	.string "Amphy until she's stronger.\p"
	.string "I know it's a lot to ask of someone\n"
	.string "I've only just met…\p"
	.string "But would you go after them?$"

AoL_Text_LH_JasmineYes:
	.string "Jasmine: Thank you…!\p"
	.string "The Whirl Islands are out on Route\n"
	.string "41, between Olivine and Cianwood.\l"
	.string "The currents there are strong, so\l"
	.string "please be careful.\p"
	.string "The Gym will stay closed until\n"
	.string "you're back. I'll be right here with\l"
	.string "Amphy.$"

AoL_Text_LH_JasmineNo:
	.string "Jasmine: …No. Of course. I\n"
	.string "shouldn't have asked.\p"
	.string "But if you change your mind, the\n"
	.string "Whirl Islands are out on Route 41,\l"
	.string "between Olivine and Cianwood.\p"
	.string "I'll be right here with Amphy. I'm\n"
	.string "sorry, but the Gym will stay closed\l"
	.string "until then.$"

AoL_Text_LH_JasmineWaiting:
	.string "Jasmine: Amphy's getting stronger\n"
	.string "every hour.\p"
	.string "The Whirl Islands are out on Route\n"
	.string "41, between Olivine and Cianwood.\p"
	.string "Please be careful down there. I'll\n"
	.string "open the Gym as soon as you're back.$"

AoL_Text_LH_AmphyWeak:
	.string "Ampharos: Pa… ra…\p"
	.string "Its tail is barely glowing.$"

AoL_Text_LH_AmphyBright:
	.string "Ampharos: Pa-ra-ri!\p"
	.string "Its tail is shining brightly.$"

AoL_Text_LH_AmphyJasmineGym:
	.string "Jasmine must have gone back to the\n"
	.string "Gym.$"

AoL_Text_GymGuideNoJasmine:
	.string "Hey, Champ in the making!\p"
	.string "Bad timing, I'm afraid. Jasmine's\n"
	.string "not here.\p"
	.string "Amphy, the Ampharos that lights the\n"
	.string "Lighthouse, has been getting weaker\l"
	.string "for days.\p"
	.string "Jasmine went to Cianwood to find\n"
	.string "medicine. The Gym's closed until\l"
	.string "she's back.$"

AoL_Text_GymGuideJasmineLighthouse:
	.string "Jasmine's back in town, but she's\n"
	.string "up at the Lighthouse looking after\l"
	.string "Amphy.\p"
	.string "She says she's waiting for someone\n"
	.string "to come back from the Whirl Islands.\p"
	.string "The Gym's closed until then.$"

@ ------------------------------------------------------------------ WHIRL ISLANDS
@ JASMINE's tip. PETREL has already taken the SPLASH PLATE off the altar in LUGIA's chamber and set up a
@ machine to call up whatever sleeps under the islands. Test 137 ( (design note)
@ god legendaries", Lugia is a guardian): the machine is a SIGNAL RELAY for Rocket's broadcast; its noise drives
@ LUGIA up, nobody is trying to catch it. A grunt guards the chamber door (WHIRL ISLANDS
@ DESCENT, (33,86)). In the chamber you beat two grunts, then PETREL; the machine calls LUGIA up out of
@ the water, it blasts the machine to scrap with AEROBLAST and ROCKET runs (PETREL keeps the plate). LUGIA
@ looks at you a long moment and dives back down. Not catchable here; it's the LUGIA that roams
@ JOHTO's waters. Chamber: PETREL (29,18), grunts (27,19) and (31,19), the machine (29,16), LUGIA (29,14)
@ in the water; you stop at the top of the steps (29,21).
AoL_EventScript_WI_Setup::
	setflag FLAG_AOL_HIDE_WHIRL_ROCKETS
	setvar VAR_TEMP_2, 1
	goto_if_set FLAG_JOHTO_BADGE06_GET, AoL_EventScript_WI_SetupEnd
	goto_if_unset FLAG_AOL_LH_DONE, AoL_EventScript_WI_SetupEnd
	goto_if_set FLAG_AOL_WHIRL_DONE, AoL_EventScript_WI_SetupEnd
	clearflag FLAG_AOL_HIDE_WHIRL_ROCKETS
	setvar VAR_TEMP_2, 0
AoL_EventScript_WI_SetupEnd:
	return

AoL_EventScript_WI_Guard::
	trainerbattle_single TRAINER_JOHTO_AOL_GRUNT_WHIRL_GUARD, AoL_Text_WI_GuardIntro, AoL_Text_WI_GuardDefeat
	msgbox AoL_Text_WI_GuardAfter, MSGBOX_AUTOCLOSE
	end

AoL_EventScript_WI_Chamber::
	lockall
	setvar VAR_TEMP_2, 1
	hidefollower 0
	sn_walkto LOCALID_PLAYER, 29, 21, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	delay 16
	@ the machine pulses into the water
	playse SE_M_CHARGE
	aol_fx_rings 29, 16, 8, -8, 4, 0, 3, 12
	aol_fx_sparkles 29, 16, 8, -10, 4, 0, 12, 40, 4
	aol_fx_wait
	msgbox AoL_Text_WI_Petrel0, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_AOL_WI_GRUNT1, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_AOL_WI_GRUNT1, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_WI_GruntSpot, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WI_PETREL, Common_Movement_FaceDown
	applymovement LOCALID_AOL_WI_GRUNT2, Common_Movement_FaceDown
	waitmovement 0
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	@ PETREL holds the SPLASH PLATE up for you to see
	aol_plate_inhands AOL_PLATE_ID_SPLASH, LOCALID_AOL_WI_PETREL
	msgbox AoL_Text_WI_Petrel1, MSGBOX_DEFAULT
	call_if_unset FLAG_AOL_SPROUT_DONE, AoL_EventScript_WI_PetrelLighthouse
	call_if_set FLAG_AOL_SPROUT_DONE, AoL_EventScript_WI_PetrelSprout  @ test 223
	msgbox AoL_Text_WI_Petrel1b, MSGBOX_DEFAULT
	closemessage
	aol_plate_pocket
	setvar VAR_0x8004, PARTY_SIZE
	specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	goto_if_lt VAR_RESULT, 2, AoL_EventScript_WI_Singles
	trainerbattle_two_trainers_sn TRAINER_JOHTO_AOL_GRUNT_WHIRL_1, AoL_Text_WI_Grunt1Defeat, TRAINER_JOHTO_AOL_GRUNT_WHIRL_2, AoL_Text_WI_Grunt2Defeat
	goto AoL_EventScript_WI_Petrel
AoL_EventScript_WI_Singles:
	msgbox AoL_Text_GruntsTakeTurns, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_AOL_GRUNT_WHIRL_1, AoL_Text_WI_Grunt1Defeat
	trainerbattle_no_intro TRAINER_JOHTO_AOL_GRUNT_WHIRL_2, AoL_Text_WI_Grunt2Defeat
AoL_EventScript_WI_Petrel:
	hidefollower 0
	msgbox AoL_Text_WI_Petrel2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WI_PETREL, AoL_Movement_WI_PetrelStep
	waitmovement 0
	trainerbattle_no_intro TRAINER_JOHTO_AOL_PETREL_WHIRL, AoL_Text_WI_PetrelDefeat
	hidefollower 0
	msgbox AoL_Text_WI_Petrel3, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	@ the machine howls and the chamber shakes
	playse SE_M_CHARGE
	aol_fx_rings 29, 16, 8, -8, 4, 0, 4, 8
	aol_fx_sparkles 29, 16, 8, -10, 4, 3, 20, 30, 2
	aol_fx_shake 1, 40, 3
	aol_fx_wait
	msgbox AoL_Text_WI_Rumble, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WI_PETREL, Common_Movement_FaceUp
	applymovement LOCALID_AOL_WI_GRUNT1, Common_Movement_FaceUp
	applymovement LOCALID_AOL_WI_GRUNT2, Common_Movement_FaceUp
	waitmovement 0
	@ the camera lifts to the water north of the platform
	aol_campan 0, -7, 2
	@ a great pale shape circles under the water...
	playse SE_M_WHIRLPOOL
	aol_fx_rings 29, 14, 8, 0, 1, 1, 4, 12
	addobject LOCALID_AOL_WI_LUGIA
	aol_float_start LOCALID_AOL_WI_LUGIA, 0, 6, FLOAT_DARK
	turnobject LOCALID_AOL_WI_LUGIA, DIR_SOUTH
	aol_float_loop LOCALID_AOL_WI_LUGIA, -6, 2, 24, 8, -384, 150, 0
	playse SE_M_DIVE
	aol_fx_shake 1, 60, 2
	delay 30
	aol_fx_burst 26, 13, 8, 8, 5
	delay 30
	aol_fx_burst 32, 14, 0, 8, 5
	delay 30
	aol_fx_rings 29, 14, 8, 0, 1, 1, 3, 16
	aol_float_wait LOCALID_AOL_WI_LUGIA
	aol_fx_wait
	@ ...and LUGIA bursts up out of the sea
	aol_float_line LOCALID_AOL_WI_LUGIA, 0, 4, 20, 3, 0
	playse SE_M_HYDRO_PUMP
	aol_fx_stream 29, 14, 8, 8, 29, 14, 8, -80, 1, 40
	aol_fx_shake 3, 30, 2
	delay 30
	playse SE_M_SURF
	fadescreenswapbuffers FADE_TO_WHITE
	aol_float_tint LOCALID_AOL_WI_LUGIA, 0
	aol_float_flags LOCALID_AOL_WI_LUGIA, FLOAT_FLAP
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_float_line LOCALID_AOL_WI_LUGIA, 0, -32, 24, 1, 0
	aol_fx_burst 29, 14, 8, 4, 5
	delay 6
	aol_fx_sparkles 29, 13, 8, -16, 1, 1, 40, 60, 2
	aol_float_wait LOCALID_AOL_WI_LUGIA
	aol_fx_wait
	playmoncry SPECIES_LUGIA, CRY_MODE_ENCOUNTER
	aol_fx_rings 29, 14, 8, -64, 0, 0, 1, 8, 1, 24
	aol_fx_rings 29, 14, 8, -64, 1, 0, 2, 10
	aol_fx_shake 3, 40, 2
	waitmoncry
	aol_fx_wait
	aol_float_line LOCALID_AOL_WI_LUGIA, 0, -16, 40, 3
	aol_float_flags LOCALID_AOL_WI_LUGIA, FLOAT_FLAP | FLOAT_BOB
	msgbox AoL_Text_WI_PetrelSees, MSGBOX_DEFAULT
	closemessage
	@ AEROBLAST: the machine goes up in smoke
	playmoncry SPECIES_LUGIA, CRY_MODE_ENCOUNTER
	aol_fx_sparkles 29, 14, 8, -40, 5, 4, 24, 24, 3
	waitmoncry
	aol_fx_wait
	playse SE_M_HYPER_BEAM
	aol_fx_stream 29, 14, 8, -40, 29, 16, 8, -8, 2, 40
	aol_fx_wait
	playse SE_M_EXPLOSION
	aol_fx_burst 29, 16, 8, -8, 3
	aol_fx_shake 3, 30, 2
	removeobject LOCALID_AOL_WI_PYLON
	applymovement LOCALID_AOL_WI_PETREL, AoL_Movement_WI_Knocked
	applymovement LOCALID_AOL_WI_GRUNT1, AoL_Movement_WI_Knocked
	applymovement LOCALID_AOL_WI_GRUNT2, AoL_Movement_WI_Knocked
	waitmovement 0
	aol_fx_wait
	@ GUST: the wind howls through the chamber
	playse SE_M_GUST
	aol_fx_scatter 29, 16, 8, -8, 5, 10, 0, 30
	aol_fx_shake 2, 20, 2
	aol_fx_wait
	aol_camreturn 2
	msgbox AoL_Text_WI_PetrelRun, MSGBOX_DEFAULT
	closemessage
	playse SE_M_HAZE
	aol_smoke 29, 18
	aol_smoke 27, 19, 4
	aol_smoke 31, 19, 8
	delay 14
	removeobject LOCALID_AOL_WI_PETREL
	removeobject LOCALID_AOL_WI_GRUNT1
	removeobject LOCALID_AOL_WI_GRUNT2
	delay 30
	msgbox AoL_Text_WI_Gone, MSGBOX_DEFAULT
	closemessage
	@ LUGIA looks at you a long moment...
	aol_campan 0, -7, 1
	aol_float_line LOCALID_AOL_WI_LUGIA, 0, -8, 60, 3
	playmoncry SPECIES_LUGIA, CRY_MODE_NORMAL
	aol_fx_sparkles 29, 14, 8, -24, 1, 0, 24, 60, 4
	waitmoncry
	aol_fx_wait
	msgbox AoL_Text_WI_LugiaLooks, MSGBOX_DEFAULT
	closemessage
	@ ...and dives back down
	aol_float_flags LOCALID_AOL_WI_LUGIA, FLOAT_FLAP
	aol_float_line LOCALID_AOL_WI_LUGIA, 0, -28, 20, 2
	aol_float_tint LOCALID_AOL_WI_LUGIA, 12, 16
	aol_float_line LOCALID_AOL_WI_LUGIA, 0, 10, 16, 2, 0
	playse SE_M_DIVE
	aol_fx_burst 29, 14, 8, 4, 5
	aol_fx_rings 29, 14, 8, 0, 1, 0, 3, 10
	aol_float_wait LOCALID_AOL_WI_LUGIA
	removeobject LOCALID_AOL_WI_LUGIA
	aol_fx_wait
	delay 30
	aol_camreturn 1
	msgbox AoL_Text_WI_Quiet, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_AOL_WHIRL_DONE
	setflag FLAG_AOL_HIDE_WHIRL_ROCKETS
	fadedefaultbgm
	releaseall
	end

AoL_Movement_WI_PetrelStep:
	walk_down
	step_end

AoL_Movement_WI_Knocked:
	lock_facing_direction
	jump_in_place_down
	unlock_facing_direction
	step_end

AoL_Text_WI_GuardIntro:
	.string "Hey! Petrel's busy in there.\n"
	.string "Nobody gets past me!$"

AoL_Text_WI_GuardDefeat:
	.string "Petrel's gonna dock my pay…$"

AoL_Text_WI_GuardAfter:
	.string "Go in if you want. Petrel's got the relay\n"
	.string "humming. You'll never shut it off.$"

AoL_Text_WI_Petrel0:
	.string "Petrel: Keep that relay humming!\p"
	.string "The Boss wants this signal reaching\n"
	.string "every corner of Johto.$"

AoL_Text_WI_GruntSpot:
	.string "Grunt: Petrel, sir! Company!$"

AoL_Text_WI_Petrel1:
	.string "Petrel: A kid? All the way down here?\p"
	.string "Wait… You! The brat from the Game\n"
	.string "Corner!$"

AoL_EventScript_WI_PetrelLighthouse:
	msgbox AoL_Text_WI_PetrelLighthouse, MSGBOX_DEFAULT
	return
AoL_EventScript_WI_PetrelSprout:
	msgbox AoL_Text_WI_PetrelSprout, MSGBOX_DEFAULT
	return
AoL_Text_WI_PetrelLighthouse:
	.string "And I heard about the Lighthouse.\n"
	.string "Some wild thing wrecked our power\l"
	.string "supply, and guess who was standing\l"
	.string "right there?$"
AoL_Text_WI_PetrelSprout:
	.string "First Proton's dish falls off Sprout\n"
	.string "Tower. Then some wild thing wrecks our\l"
	.string "power supply at the Lighthouse.\p"
	.string "And guess who was standing right there\n"
	.string "both times?$"

AoL_Text_WI_Petrel1b:
	.string "Well, you're too late this time.\p"
	.string "The Splash Plate was sitting right here\n"
	.string "on the altar. It's ours now.\p"
	.string "Grunts! Keep the kid busy while the\n"
	.string "relay warms up!$"

AoL_Text_WI_Grunt1Defeat:
	.string "Sorry, sir!$"

AoL_Text_WI_Grunt2Defeat:
	.string "I hate the sea.$"

AoL_Text_WI_Petrel2:
	.string "Petrel: Useless! The lot of you!\p"
	.string "Fine. I'll do it myself.$"

AoL_Text_WI_PetrelDefeat:
	.string "Bah! You're as annoying as they\n"
	.string "said you'd be!$"

AoL_Text_WI_Petrel3:
	.string "Petrel: Laugh while you can.\n"
	.string "The relay's been broadcasting the whole\l"
	.string "time we were battling.\p"
	.string "Every Pokémon in Johto can hear it now.\n"
	.string "Listen…$"

AoL_Text_WI_Rumble:
	.string "The whole chamber is shaking!$"

AoL_Text_WI_PetrelSees:
	.string "Petrel: Wh-what is THAT?!\p"
	.string "Something's coming up out of the water!\n"
	.string "Turn it off! Turn the relay off!$"

AoL_Text_WI_PetrelRun:
	.string "Petrel: It blasted the relay to scrap!\n"
	.string "In one hit!\p"
	.string "Forget the relay! We've got the Plate!\n"
	.string "Everybody out!$"

AoL_Text_WI_Gone:
	.string "Team Rocket vanished in a cloud of\n"
	.string "smoke…\p"
	.string "Petrel got away with the Splash\n"
	.string "Plate.$"

AoL_Text_WI_LugiaLooks:
	.string "Lugia looked down at {PLAYER} for a\n"
	.string "long moment…$"

AoL_Text_WI_Quiet:
	.string "Lugia sank back beneath the waves.\p"
	.string "Far above, the thunder rolls away.\n"
	.string "The storm is over.\p"
	.string "The Whirl Islands are quiet again.\n"
	.string "Jasmine will want to hear about this.$"

@ ------------------------------------------------------------------ RADIO TOWER 5F: the fake DIRECTOR
@ the author: the fake DIRECTOR is MEOWTH in disguise. His disguise slips, he lets slip that JESSIE and JAMES have
@ the real DIRECTOR down in the UNDERGROUND warehouse, and he's off in a puff of smoke. No battle here.
AoL_EventScript_RJ_MeowthDirector::
	lock
	faceplayer
	msgbox AoL_Text_RJ_Fake1, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_AOL_RADIO_FAKE, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_RJ_Fake2, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_AOL_RADIO_FAKE
	addobject LOCALID_AOL_RADIO_MEOWTH
	applymovement LOCALID_AOL_RADIO_MEOWTH, Common_Movement_FacePlayer
	waitmovement 0
	fadescreenswapbuffers FADE_FROM_BLACK
	playmoncry SPECIES_MEOWTH, CRY_MODE_NORMAL
	msgbox AoL_Text_RJ_Meowth1, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	applymovement LOCALID_AOL_RADIO_MEOWTH, AoL_Movement_RJ_MeowthHop
	waitmovement 0
	msgbox AoL_Text_RJ_Meowth2, MSGBOX_DEFAULT
	closemessage
	playse SE_M_HAZE
	aol_smoke 9, 7
	delay 14
	removeobject LOCALID_AOL_RADIO_MEOWTH
	delay 20
	setflag FLAG_AOL_RADIO_FAKE_DIRECTOR
	setflag FLAG_AOL_HIDE_RADIO_FAKE
	release
	end

AoL_Movement_RJ_MeowthHop:
	jump_in_place_down
	jump_in_place_down
	step_end

AoL_Text_RJ_Fake1:
	.string "Director: Y-yes? I'm da DIRECT…\n"
	.string "Ahem! I'm the Director.\p"
	.string "Everything here is purr-fectly\n"
	.string "normal.\p"
	.string "Team Rocket? Lovely people. Very\n"
	.string "polite. Now scram! I mean… please\l"
	.string "leave.$"

AoL_Text_RJ_Fake2:
	.string "The Director's moustache fell off!\p"
	.string "…And is that a tail sticking out of\n"
	.string "his trousers?$"

AoL_Text_RJ_Meowth1:
	.string "Meowth: Aw, nuts! Dat disguise took\n"
	.string "me all mornin'!\p"
	.string "Yeah, it's me! Meowth, dat's right!\p"
	.string "And youse'll never find da real\n"
	.string "Director, 'cause Jessie and James\l"
	.string "got him stashed down in da\l"
	.string "Underground Warehouse where…\p"
	.string "…\p"
	.string "…Uh. Forget I said dat.$"

AoL_Text_RJ_Meowth2:
	.string "Meowth: Not dat it matters! Youse\n"
	.string "ain't gettin' his Card Key for da\l"
	.string "3F shutter past dose two!\p"
	.string "Meowth's outta here!$"

@ ------------------------------------------------------------------ GOLDENROD UNDERGROUND: JESSIE and JAMES
@ the author: the two grunts with the real DIRECTOR are JESSIE and JAMES (MEOWTH ran down from the tower). The inner
@ room's only way in is (12,5); you stop at (14,5) over JESSIE (14,6), JAMES (15,6), MEOWTH (14,7) and the
@ DIRECTOR (15,7). After they run, the DIRECTOR gives you his CARD KEY.
AoL_EventScript_UG_JJ::
	lockall
	setvar VAR_TEMP_2, 1
	hidefollower 0
	sn_walkto LOCALID_PLAYER, 14, 5, SN_SPEED_NORMAL, DIR_SOUTH
	waitmovement 0
	msgbox AoL_Text_UG_JJ1, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_AOL_UG_JESSIE, Common_Movement_ExclamationMark
	applymovement LOCALID_AOL_UG_JAMES, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	applymovement LOCALID_AOL_UG_MEOWTH, AoL_Movement_RJ_MeowthHop
	waitmovement 0
	msgbox AoL_Text_UG_JJ2, MSGBOX_DEFAULT
	aol_scouts_motto
	msgbox AoL_Text_UG_JJ3, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, PARTY_SIZE
	specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	goto_if_lt VAR_RESULT, 2, AoL_EventScript_UG_JJSingles
	trainerbattle_two_trainers_sn TRAINER_JOHTO_AOL_JESSIE_RADIO, AoL_Text_UG_JessieDefeat, TRAINER_JOHTO_AOL_JAMES_RADIO, AoL_Text_UG_JamesDefeat
	goto AoL_EventScript_UG_JJAfter
AoL_EventScript_UG_JJSingles:
	msgbox AoL_Text_SR4_OneAtATimeMansion, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_AOL_JESSIE_RADIO, AoL_Text_UG_JessieDefeat
	trainerbattle_no_intro TRAINER_JOHTO_AOL_JAMES_RADIO, AoL_Text_UG_JamesDefeat
AoL_EventScript_UG_JJAfter:
	hidefollower 0
	msgbox AoL_Text_UG_JJAfter, MSGBOX_DEFAULT
	closemessage
	playse SE_M_HAZE
	aol_smoke 14, 6
	aol_smoke 15, 6, 4
	aol_smoke 14, 7, 8
	delay 14
	removeobject LOCALID_AOL_UG_JESSIE
	removeobject LOCALID_AOL_UG_JAMES
	removeobject LOCALID_AOL_UG_MEOWTH
	setflag FLAG_AOL_HIDE_UG_JJ
	setflag FLAG_AOL_UG_JJ_DONE
	delay 20
	msgbox AoL_Text_UG_JJGone, MSGBOX_DEFAULT
	closemessage
	fadedefaultbgm
	@ the real DIRECTOR
	applymovement LOCALID_PLAYER, AoL_Movement_UG_ToDirector
	waitmovement 0
	applymovement LOCALID_AOL_UG_DIRECTOR, Common_Movement_FaceUp
	waitmovement 0
	msgbox AoL_Text_UndergroundDirector1, MSGBOX_DEFAULT
	giveitem ITEM_CARD_KEY
	setflag FLAG_AOL_RADIO_CARD_KEY
	msgbox AoL_Text_UndergroundDirector2, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_AOL_UG_DIRECTOR
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

AoL_Movement_UG_ToDirector:
	walk_right
	walk_down
	face_down
	step_end

AoL_Text_UG_JJ1:
	.string "James: …and once the broadcast goes\n"
	.string "out, the Boss will finally…\p"
	.string "Jessie: Shh! Someone's here!$"

AoL_Text_UG_JJ2:
	.string "Meowth: Dat's da twerp who blew my\n"
	.string "disguise!\p"
	.string "Jessie: You again?!$"

AoL_Text_UG_JJ3:
	.string "James: The Director stays right here\n"
	.string "until the Boss's message has gone\l"
	.string "out to every radio in Johto!\p"
	.string "Jessie: And no twerp is getting his\n"
	.string "Card Key!$"

AoL_Text_UG_JessieDefeat:
	.string "Jessie: How do we keep LOSING?!$"

AoL_Text_UG_JamesDefeat:
	.string "James: My poor Pokémon!$"

AoL_Text_UG_JJAfter:
	.string "Jessie: Fine! Keep your Director!\n"
	.string "James, plan B!\p"
	.string "Meowth: We got a plan B?\p"
	.string "James: We do now! Run away!$"

AoL_Text_UG_JJGone:
	.string "Jessie: You haven't seen the last\n"
	.string "of Team Rocket!$"

@ ------------------------------------------------------------------ EMBEDDED TOWER (ROUTE 47)
@ the author's pick: TEAM ROCKET are copying the carvings of GROUDON, KYOGRE and RAYQUAZA for GIOVANNI. STEVEN heard
@ ROCKET were buying up HOENN's records on its legends and came with BRENDAN; OAK phones you after your 7th
@ JOHTO BADGE to meet them there. You walk in (to (14,11)) on two grunts copying the carvings ((13,8), (15,8)); STEVEN
@ and BRENDAN come in behind you, you and BRENDAN battle the grunts together, the grunts drop their notes
@ and run, and STEVEN reads the carvings.
AoL_EventScript_OakCallTower::
	lockall
	delay 30
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_OakCallTower
	call AoL_EventScript_PhoneHangUp
	setflag FLAG_AOL_OAK_CALLED_TOWER
	releaseall
	end

AoL_EventScript_TowerSetup::
	setflag FLAG_AOL_HIDE_TOWER_ROCKETS
	goto_if_ge VAR_AOL_JOHTO_STORY, 1, AoL_EventScript_TowerSetupEnd
	specialvar VAR_RESULT, FourRegions_GetRegionBadgeCount
	goto_if_lt VAR_RESULT, 7, AoL_EventScript_TowerSetupEnd
	clearflag FLAG_AOL_HIDE_TOWER_ROCKETS
AoL_EventScript_TowerSetupEnd:
	return

AoL_EventScript_ET_Scene::
	lockall
	specialvar VAR_RESULT, FourRegions_GetRegionBadgeCount
	goto_if_lt VAR_RESULT, 7, AoL_EventScript_EmbeddedTowerNotYet
	hidefollower 0
	sn_walkto LOCALID_PLAYER, 14, 11, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	delay 16
	msgbox AoL_Text_ET_Grunts1, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_AOL_TOWER_GRUNT2, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_AOL_TOWER_GRUNT2, Common_Movement_FaceDown
	applymovement LOCALID_AOL_TOWER_GRUNT1, Common_Movement_FaceDown
	waitmovement 0
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	msgbox AoL_Text_ET_Grunts2, MSGBOX_DEFAULT
	closemessage
	@ STEVEN and BRENDAN come in behind you
	setobjectxyperm LOCALID_AOL_TOWER_STEVEN, 13, 22
	setobjectxyperm LOCALID_AOL_TOWER_BRENDAN, 15, 22
	addobject LOCALID_AOL_TOWER_BRENDAN
	addobject LOCALID_AOL_TOWER_STEVEN
	msgbox AoL_Text_ET_BrendanCall, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_TOWER_BRENDAN, AoL_Movement_ET_In
	delay 8
	applymovement LOCALID_AOL_TOWER_STEVEN, AoL_Movement_ET_In
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement LOCALID_AOL_TOWER_BRENDAN
	waitmovement LOCALID_AOL_TOWER_STEVEN
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	applymovement LOCALID_AOL_TOWER_BRENDAN, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_ET_Meet1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	applymovement LOCALID_AOL_TOWER_STEVEN, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_ET_Meet2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	applymovement LOCALID_AOL_TOWER_STEVEN, Common_Movement_FaceUp
	applymovement LOCALID_AOL_TOWER_BRENDAN, Common_Movement_FaceUp
	waitmovement 0
	msgbox AoL_Text_ET_Meet3, MSGBOX_DEFAULT
	closemessage
	@ you and BRENDAN against the two grunts
	setfollowernpc LOCALID_AOL_TOWER_BRENDAN, FNPC_ALL_LAND, 0, PARTNER_AOL_BRENDAN_TOWER
	trainerbattle_two_trainers_sn TRAINER_JOHTO_AOL_GRUNT_TOWER_1, AoL_Text_ET_Grunt1Defeat, TRAINER_JOHTO_AOL_GRUNT_TOWER_2, AoL_Text_ET_Grunt2Defeat
	destroyfollowernpc
	addobject LOCALID_AOL_TOWER_BRENDAN
	setobjectxy LOCALID_AOL_TOWER_BRENDAN, 15, 11
	applymovement LOCALID_AOL_TOWER_BRENDAN, Common_Movement_FaceUp
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	hidefollower 0
	msgbox AoL_Text_ET_After1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_TOWER_STEVEN, AoL_Movement_ET_StepForward
	waitmovement 0
	msgbox AoL_Text_ET_After2, MSGBOX_DEFAULT
	closemessage
	@ they drop their notes; STEVEN and BRENDAN let them by
	applymovement LOCALID_AOL_TOWER_BRENDAN, Common_Movement_WalkRight
	applymovement LOCALID_AOL_TOWER_STEVEN, AoL_Movement_ET_StevenAside
	waitmovement 0
	applymovement LOCALID_AOL_TOWER_BRENDAN, Common_Movement_FaceLeft
	applymovement LOCALID_AOL_TOWER_STEVEN, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_ET_Drop, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_TOWER_GRUNT1, AoL_Movement_ET_GruntOut
	delay 6
	applymovement LOCALID_AOL_TOWER_GRUNT2, AoL_Movement_ET_GruntOut
	waitmovement LOCALID_AOL_TOWER_GRUNT1
	removeobject LOCALID_AOL_TOWER_GRUNT1
	waitmovement LOCALID_AOL_TOWER_GRUNT2
	removeobject LOCALID_AOL_TOWER_GRUNT2
	fadedefaultbgm
	delay 16
	@ STEVEN reads the carvings
	applymovement LOCALID_AOL_TOWER_STEVEN, AoL_Movement_ET_StevenToWall
	applymovement LOCALID_AOL_TOWER_BRENDAN, AoL_Movement_ET_BrendanToWall
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox AoL_Text_TowerSteven1, MSGBOX_DEFAULT
	msgbox AoL_Text_TowerBrendan1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_TOWER_STEVEN, Common_Movement_FaceDown
	applymovement LOCALID_AOL_TOWER_BRENDAN, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_ET_Notes, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_AOL_TOWER_STEVEN
	removeobject LOCALID_AOL_TOWER_BRENDAN
	setflag FLAG_AOL_HIDE_TOWER_ROCKETS
	setvar VAR_AOL_JOHTO_STORY, 1
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

AoL_Movement_ET_In:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	face_up
	step_end

AoL_Movement_ET_StepForward:
	walk_up
	walk_up
	face_up
	step_end

AoL_Movement_ET_StevenAside:
	walk_down
	walk_left
	step_end

AoL_Movement_ET_GruntOut:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

AoL_Movement_ET_StevenToWall:
	walk_right
	walk_up
	walk_up
	face_up
	step_end

AoL_Movement_ET_BrendanToWall:
	walk_left
	walk_up
	walk_up
	walk_up
	face_up
	step_end

AoL_Text_OakCallTower:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "Phone: Prof. Oak\p"
	.string "Oak: {PLAYER}! Seven Johto Badges!\n"
	.string "Splendid!\p"
	.string "Listen, I've just had a call from an\n"
	.string "old friend in Hoenn, Steven Stone.\p"
	.string "He's heard Team Rocket have been\n"
	.string "buying up every record they can\l"
	.string "find on Hoenn's legendary Pokémon.\p"
	.string "Now some of them have been seen at\n"
	.string "the Embedded Tower, on Route 47\l"
	.string "west of Cianwood.\p"
	.string "Steven and a young Trainer called\n"
	.string "Brendan are on their way. Could you\l"
	.string "meet them there?\p"
	.string "Click!$"

AoL_Text_ET_Grunts1:
	.string "Grunt: …a huge one, with lines down\n"
	.string "its back. Got it.\p"
	.string "Grunt: Hurry up! The Boss wants\n"
	.string "every carving in here copied, down\l"
	.string "to the last scratch.$"

AoL_Text_ET_Grunts2:
	.string "Grunt: Hey! Who let a kid in here?!\p"
	.string "Grunt: Doesn't matter. Nobody's\n"
	.string "leaving with what they've seen!$"

AoL_Text_ET_BrendanCall:
	.string "???: Hold it right there!$"

AoL_Text_ET_Meet1:
	.string "Brendan: You must be {PLAYER}!\n"
	.string "Prof. Oak said you'd come.\p"
	.string "I'm Brendan, from Littleroot Town\n"
	.string "in Hoenn.$"

AoL_Text_ET_Meet2:
	.string "Steven: And I'm Steven. Thank you\n"
	.string "for coming.\p"
	.string "Team Rocket have been buying up\n"
	.string "every old record in Hoenn about\l"
	.string "Groudon, Kyogre and Rayquaza.\p"
	.string "We followed the trail all the way\n"
	.string "here.$"

AoL_Text_ET_Meet3:
	.string "Brendan: Two of them, two of us.\n"
	.string "Let's go, {PLAYER}!$"

AoL_Text_ET_Grunt1Defeat:
	.string "The Boss is gonna be so mad…$"

AoL_Text_ET_Grunt2Defeat:
	.string "Two Champions-in-training? Not fair!$"

AoL_Text_ET_After1:
	.string "Grunt: Fine, fine! We give up!$"

AoL_Text_ET_After2:
	.string "Steven: Before you go. Who is buying\n"
	.string "these records?\p"
	.string "Grunt: Th-the Boss! Giovanni\n"
	.string "himself!\p"
	.string "He wants everything on those three.\n"
	.string "Where they sleep, what wakes them…\p"
	.string "That's all we know, honest!\p"
	.string "Steven: Then leave your notes and\n"
	.string "go.$"

AoL_Text_ET_Drop:
	.string "The Grunts dropped their notes and\n"
	.string "ran for it!$"

AoL_Text_ET_Notes:
	.string "Steven: These notes are detailed.\n"
	.string "Too detailed.\p"
	.string "Anyone who wants to know where\n"
	.string "these Pokémon sleep, and what wakes\l"
	.string "them, means to wake them.\p"
	.string "Brendan: Then we'd better get home.\p"
	.string "If Rocket are poking around Hoenn's\n"
	.string "legends, Magma and Aqua won't be\l"
	.string "far behind.\p"
	.string "Steven: {PLAYER}, thank you. When\n"
	.string "your journey in Johto is done, come\l"
	.string "to Hoenn.\p"
	.string "I have a feeling we'll need you.\p"
	.string "Brendan: Yeah! Come and find us!$"
