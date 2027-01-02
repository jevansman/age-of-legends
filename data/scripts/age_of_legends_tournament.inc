@ Age of Legends: the World Tournament.
@ Held on Hoenn's old Battle Frontier island after the final war. It was Steven's
@ dream; Brendan announces it at Steven's funeral on Mt. Pyre. The game ends when
@ you win it. Mt. Silver is only an optional Red rematch afterwards.
@
@ One knockout that pretends to have 1,024 entrants. Only your ten opponents are
@ real trainers; the rest are numbers and headlines.
@   Rounds 1-4   Battle Arena   Barry, Silver, Paul, Tobias
@   Rounds 5-8   Battle Palace  Blue, Gold, Brendan, Lucas
@   Semi-final   Battle Dome    Ash
@   Final        Battle Dome    Red
@ Cynthia, Lance and Wallace are in the field and are knocked out by others.
@ VAR_AOL_WT = rounds won (0-10). VAR_AOL_WT_ROOM = 1 while a block of matches
@ runs in an arena's battle room (the room's ON_FRAME table checks it first).
@ You are healed between rounds. Lose and you restart that arena's block.
@ All dialogue and all ten teams (Lv 100, default moves) are drafts for the author.
@ Since test 128 Paul, Tobias and Silver all have their own sprites.

@ ---- Steven's funeral, Mt. Pyre summit (needs FLAG_AOL_WAR_OVER) ----
@ The game can show 16 characters at once, so the crowd is laid out in two
@ parts: Hoenn's Gym Leaders, Elite Four and Ash line the path as you climb
@ (14), and those closest to Steven stand at the altar (11 plus the old couple).
@ Never put more than 15 in any 14-row stretch of this map.
AoL_EventScript_FuneralSetup::
	special AoL_CrowdStop
	setflag FLAG_AOL_HIDE_FUNERAL
	@ Chapter 4 notes s9: "remove the old couple standing up at the back of the funeral". The summit's old
	@ man and old lady stay home for it; they're back on any other visit.
	clearflag FLAG_AOL_HIDE_PYRE_ELDERS
	goto_if_set FLAG_AOL_FUNERAL_DONE, Common_EventScript_NopReturn
	goto_if_unset FLAG_AOL_WAR_OVER, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_FUNERAL
	setflag FLAG_AOL_HIDE_PYRE_ELDERS
	setweather WEATHER_SUNNY @ the summit's fog is made of sprites, and the crowd needs them
	setvar VAR_0x8004, 1
	special AoL_CrowdStart
	setvar VAR_TEMP_6, 1
	return

@ Steven's grave stands at the head of the summit from the end of the war onwards.
AoL_EventScript_PlaceStevenGrave::
	setmetatile 23, 6, 0x325, TRUE
	return

AoL_EventScript_StevenGrave::
	goto_if_unset FLAG_AOL_WAR_OVER, AoL_EventScript_StevenGraveNothing
	msgbox AoL_Text_StevenGrave, MSGBOX_SIGN
	end

AoL_EventScript_StevenGraveNothing::
	end

@ (design note)
@ Chapter 4 notes s10: "Steven and Brendan are both the former world champion so his stone should say that too."
@ Test 137: "That's a mistake it should say former hoenn champion" (no World Champion line).
AoL_Text_StevenGrave::
	.string "Steven Stone\n"
	.string "Former Champion of Hoenn\p"
	.string "He gave everything so the world\n"
	.string "could stand on one field.$"

@ The player takes a place at the back of the crowd and stays there. The camera travels up the
@ aisle past everyone who came, to BRENDAN at the grave with STEVEN's METAGROSS beside it.
AoL_EventScript_Funeral::
	lockall
	setvar VAR_TEMP_6, 2
	getplayerxy VAR_0x8004, VAR_0x8005
	applymovement LOCALID_PLAYER, AoL_Movement_FuneralUp
	waitmovement 0
	call_if_eq VAR_0x8004, 22, AoL_EventScript_FuneralStepRight
	call_if_eq VAR_0x8004, 24, AoL_EventScript_FuneralStepLeft
	applymovement LOCALID_PLAYER, AoL_Movement_FuneralUp
	waitmovement 0
	delay 60
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, AoL_Movement_FuneralPan
	waitmovement 0
	delay 60
	msgbox AoL_Text_FuneralWallace, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox AoL_Text_FuneralBrendan1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_FUNERAL_BRENDAN, Common_Movement_FaceUp
	waitmovement 0
	delay 50
	playmoncry SPECIES_METAGROSS, CRY_MODE_NORMAL
	waitmoncry
	delay 50
	applymovement LOCALID_AOL_FUNERAL_BRENDAN, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_FuneralBrendan2, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_CAMERA, AoL_Movement_FuneralPanBack
	waitmovement 0
	special RemoveCameraObject
	delay 40
	@ The player is walked out, so the scenery crowd is never within reach. It is gone on the next visit.
	setflag FLAG_AOL_HIDE_FUNERAL
	setflag FLAG_AOL_FUNERAL_DONE
	setvar VAR_TEMP_6, 0
	applymovement LOCALID_PLAYER, AoL_Movement_FuneralLeave
	waitmovement 0
	warp MAP_MT_PYRE_EXTERIOR, 19, 10
	waitstate
	releaseall
	end

AoL_EventScript_FuneralStepRight::
	applymovement LOCALID_PLAYER, AoL_Movement_FuneralRight
	waitmovement 0
	return

AoL_EventScript_FuneralStepLeft::
	applymovement LOCALID_PLAYER, AoL_Movement_FuneralLeft
	waitmovement 0
	return

AoL_Movement_FuneralRight:
	walk_right
	walk_in_place_faster_up
	step_end

AoL_Movement_FuneralLeft:
	walk_left
	walk_in_place_faster_up
	step_end

AoL_Movement_FuneralUp:
	walk_up
	step_end

AoL_Movement_FuneralLeave:
	walk_down
	walk_down
	step_end

AoL_Movement_FuneralPan:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

AoL_Movement_FuneralPanBack:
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
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

AoL_Text_FuneralWallace::
	.string "Wallace: Steven was my rival, and\n"
	.string "my dearest friend.\p"
	.string "Rest well, old friend.$"

AoL_Text_FuneralBrendan1::
	.string "Brendan: Steven Stone was the\n"
	.string "finest Champion Hoenn has known.\p"
	.string "He gave everything so that the\n"
	.string "rest of us could stand here today.\p"
	.string "He told me something once, out by\n"
	.string "the Battle Frontier.\p"
	.string "He wanted to see Trainers from every\n"
	.string "region stand on one field. Not as\l"
	.string "enemies. As friends.\p"
	.string "He called it the World Tournament.\p"
	.string "He never got to hold it.$"

AoL_Text_FuneralBrendan2::
	.string "Brendan: So we will.\p"
	.string "The old Battle Frontier grounds are\n"
	.string "being opened for it. Kanto, Johto,\l"
	.string "Hoenn and Sinnoh. Everyone.\p"
	.string "The ferries will take you.\n"
	.string "We'll see you all on the field.\p"
	.string "Rest well, Steven.$"

@ ---- shared ----
AoL_EventScript_WT_Closed::
	msgbox AoL_Text_WT_Closed, MSGBOX_NPC
	end

AoL_Text_WT_Closed::
	.string "This building is closed for the\n"
	.string "World Tournament.\p"
	.string "Matches are being held in the\n"
	.string "Battle Arena, the Battle Palace\l"
	.string "and the Battle Dome.$"

AoL_EventScript_WT_ClearTrainers::
	cleartrainerflag TRAINER_JOHTO_AOL_WT_BARRY
	cleartrainerflag TRAINER_JOHTO_AOL_WT_SILVER
	cleartrainerflag TRAINER_JOHTO_AOL_WT_PAUL
	cleartrainerflag TRAINER_JOHTO_AOL_WT_TOBIAS
	cleartrainerflag TRAINER_JOHTO_AOL_WT_BLUE
	cleartrainerflag TRAINER_JOHTO_AOL_WT_GOLD
	cleartrainerflag TRAINER_JOHTO_AOL_WT_BRENDAN
	cleartrainerflag TRAINER_JOHTO_AOL_WT_LUCAS
	cleartrainerflag TRAINER_JOHTO_AOL_WT_ASH
	cleartrainerflag TRAINER_JOHTO_AOL_WT_RED
	return

AoL_EventScript_WT_SetOpponentGfx::
	call_if_eq VAR_AOL_WT, 0, AoL_EventScript_WT_Gfx0
	call_if_eq VAR_AOL_WT, 1, AoL_EventScript_WT_Gfx1
	call_if_eq VAR_AOL_WT, 2, AoL_EventScript_WT_Gfx2
	call_if_eq VAR_AOL_WT, 3, AoL_EventScript_WT_Gfx3
	call_if_eq VAR_AOL_WT, 4, AoL_EventScript_WT_Gfx4
	call_if_eq VAR_AOL_WT, 5, AoL_EventScript_WT_Gfx5
	call_if_eq VAR_AOL_WT, 6, AoL_EventScript_WT_Gfx6
	call_if_eq VAR_AOL_WT, 7, AoL_EventScript_WT_Gfx7
	call_if_eq VAR_AOL_WT, 8, AoL_EventScript_WT_Gfx8
	call_if_eq VAR_AOL_WT, 9, AoL_EventScript_WT_Gfx9
	return

AoL_EventScript_WT_Gfx0::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SINNOH_BARRY
	return

AoL_EventScript_WT_Gfx1::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_HG_SILVER
	return

AoL_EventScript_WT_Gfx2::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_AOL_PAUL  @ test 128: his own sprite (Zender1752)
	return

AoL_EventScript_WT_Gfx3::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_AOL_TOBIAS  @ test 128: his own sprite (vitorluiscolnago)
	return

AoL_EventScript_WT_Gfx4::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_BLUE
	return

AoL_EventScript_WT_Gfx5::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SINNOH_LUCAS  @ the author: Palace runs easiest to hardest, Blue/Lucas/Gold/Brendan
	return

AoL_EventScript_WT_Gfx6::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_HG_GOLD
	return

AoL_EventScript_WT_Gfx7::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_LINK_RS_BRENDAN
	return

AoL_EventScript_WT_Gfx8::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_ASH_SINNOH
	return

AoL_EventScript_WT_Gfx9::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RED
	return

AoL_EventScript_WT_Announce::
	playse SE_APPLAUSE
	call_if_eq VAR_AOL_WT, 0, AoL_EventScript_WT_Announce0
	call_if_eq VAR_AOL_WT, 1, AoL_EventScript_WT_Announce1
	call_if_eq VAR_AOL_WT, 2, AoL_EventScript_WT_Announce2
	call_if_eq VAR_AOL_WT, 3, AoL_EventScript_WT_Announce3
	call_if_eq VAR_AOL_WT, 4, AoL_EventScript_WT_Announce4
	call_if_eq VAR_AOL_WT, 5, AoL_EventScript_WT_Announce5
	call_if_eq VAR_AOL_WT, 6, AoL_EventScript_WT_Announce6
	call_if_eq VAR_AOL_WT, 7, AoL_EventScript_WT_Announce7
	call_if_eq VAR_AOL_WT, 8, AoL_EventScript_WT_Announce8
	call_if_eq VAR_AOL_WT, 9, AoL_EventScript_WT_Announce9
	return

AoL_EventScript_WT_Announce0::
	msgbox AoL_Text_WT_Announce0, MSGBOX_DEFAULT
	msgbox AoL_Text_WT_Pre0, MSGBOX_DEFAULT
	return

AoL_EventScript_WT_Announce1::
	msgbox AoL_Text_WT_Announce1, MSGBOX_DEFAULT
	msgbox AoL_Text_WT_Pre1, MSGBOX_DEFAULT
	return

AoL_EventScript_WT_Announce2::
	msgbox AoL_Text_WT_Announce2, MSGBOX_DEFAULT
	msgbox AoL_Text_WT_Pre2, MSGBOX_DEFAULT
	return

AoL_EventScript_WT_Announce3::
	msgbox AoL_Text_WT_Announce3, MSGBOX_DEFAULT
	msgbox AoL_Text_WT_Pre3, MSGBOX_DEFAULT
	return

AoL_EventScript_WT_Announce4::
	msgbox AoL_Text_WT_Announce4, MSGBOX_DEFAULT
	msgbox AoL_Text_WT_Pre4, MSGBOX_DEFAULT
	return

AoL_EventScript_WT_Announce5::
	msgbox AoL_Text_WT_Announce5, MSGBOX_DEFAULT
	msgbox AoL_Text_WT_Pre5, MSGBOX_DEFAULT
	return

AoL_EventScript_WT_Announce6::
	msgbox AoL_Text_WT_Announce6, MSGBOX_DEFAULT
	msgbox AoL_Text_WT_Pre6, MSGBOX_DEFAULT
	return

AoL_EventScript_WT_Announce7::
	msgbox AoL_Text_WT_Announce7, MSGBOX_DEFAULT
	msgbox AoL_Text_WT_Pre7, MSGBOX_DEFAULT
	return

AoL_EventScript_WT_Announce8::
	msgbox AoL_Text_WT_Announce8, MSGBOX_DEFAULT
	msgbox AoL_Text_WT_Pre8, MSGBOX_DEFAULT
	return

AoL_EventScript_WT_Announce9::
	msgbox AoL_Text_WT_Announce9, MSGBOX_DEFAULT
	msgbox AoL_Text_WT_Pre9, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_DOME_OPPONENT, AoL_Movement_WT_RedNod
	waitmovement 0
	msgbox AoL_Text_WT_Pre9b, MSGBOX_DEFAULT
	return

AoL_EventScript_WT_Battle::
	goto_if_eq VAR_AOL_WT, 0, AoL_EventScript_WT_Battle0
	goto_if_eq VAR_AOL_WT, 1, AoL_EventScript_WT_Battle1
	goto_if_eq VAR_AOL_WT, 2, AoL_EventScript_WT_Battle2
	goto_if_eq VAR_AOL_WT, 3, AoL_EventScript_WT_Battle3
	goto_if_eq VAR_AOL_WT, 4, AoL_EventScript_WT_Battle4
	goto_if_eq VAR_AOL_WT, 5, AoL_EventScript_WT_Battle5
	goto_if_eq VAR_AOL_WT, 6, AoL_EventScript_WT_Battle6
	goto_if_eq VAR_AOL_WT, 7, AoL_EventScript_WT_Battle7
	goto_if_eq VAR_AOL_WT, 8, AoL_EventScript_WT_Battle8
	goto_if_eq VAR_AOL_WT, 9, AoL_EventScript_WT_Battle9
	return

AoL_EventScript_WT_Battle0::
	trainerbattle_no_intro TRAINER_JOHTO_AOL_WT_BARRY, AoL_Text_WT_Defeat0
	return

AoL_EventScript_WT_Battle1::
	trainerbattle_no_intro TRAINER_JOHTO_AOL_WT_SILVER, AoL_Text_WT_Defeat1
	return

AoL_EventScript_WT_Battle2::
	trainerbattle_no_intro TRAINER_JOHTO_AOL_WT_PAUL, AoL_Text_WT_Defeat2
	return

AoL_EventScript_WT_Battle3::
	trainerbattle_no_intro TRAINER_JOHTO_AOL_WT_TOBIAS, AoL_Text_WT_Defeat3
	return

AoL_EventScript_WT_Battle4::
	trainerbattle_no_intro TRAINER_JOHTO_AOL_WT_BLUE, AoL_Text_WT_Defeat4
	return

AoL_EventScript_WT_Battle5::
	trainerbattle_no_intro TRAINER_JOHTO_AOL_WT_LUCAS, AoL_Text_WT_Defeat5
	return

AoL_EventScript_WT_Battle6::
	trainerbattle_no_intro TRAINER_JOHTO_AOL_WT_GOLD, AoL_Text_WT_Defeat6
	return

AoL_EventScript_WT_Battle7::
	trainerbattle_no_intro TRAINER_JOHTO_AOL_WT_BRENDAN, AoL_Text_WT_Defeat7
	return

AoL_EventScript_WT_Battle8::
	trainerbattle_no_intro TRAINER_JOHTO_AOL_WT_ASH, AoL_Text_WT_Defeat8
	return

AoL_EventScript_WT_Battle9::
	trainerbattle_no_intro TRAINER_JOHTO_AOL_WT_RED, AoL_Text_WT_Defeat9
	return

@ VAR_AOL_WT has already been raised when this runs.
AoL_EventScript_WT_ShowBracket::
	closemessage
	fadescreen FADE_TO_BLACK
	special AoL_ShowTournamentBracket
	waitstate
	return

@ a Nuzlocke's fallen go to the Memorial before the officials heal the rest for the next round.
@ (After the final, against Red, the World Champion's rules are lifted, so everyone is healed as before.)
AoL_EventScript_WT_HealRound::
	goto_if_eq VAR_AOL_WT, 9, AoL_EventScript_WT_HealFinal
	special AoL_HealBetweenBattles
	return

AoL_EventScript_WT_HealFinal::
	special HealPlayerParty
	return

AoL_EventScript_WT_Fallen::
	specialvar VAR_RESULT, AoL_NuzlockeTakeFallenCount
	goto_if_eq VAR_RESULT, 0, AoL_EventScript_WT_FallenDone
	goto_if_eq VAR_RESULT, 1, AoL_EventScript_WT_FallenOne
	msgbox AoL_Text_NuzlockeFallenMany, MSGBOX_DEFAULT
	return

AoL_EventScript_WT_FallenOne::
	msgbox AoL_Text_NuzlockeFallenOne, MSGBOX_DEFAULT
AoL_EventScript_WT_FallenDone::
	return

AoL_EventScript_WT_News::
	playse SE_APPLAUSE
	call_if_eq VAR_AOL_WT, 1, AoL_EventScript_WT_News0
	call_if_eq VAR_AOL_WT, 2, AoL_EventScript_WT_News1
	call_if_eq VAR_AOL_WT, 3, AoL_EventScript_WT_News2
	call_if_eq VAR_AOL_WT, 4, AoL_EventScript_WT_News3
	call_if_eq VAR_AOL_WT, 5, AoL_EventScript_WT_News4
	call_if_eq VAR_AOL_WT, 6, AoL_EventScript_WT_News5
	call_if_eq VAR_AOL_WT, 7, AoL_EventScript_WT_News6
	call_if_eq VAR_AOL_WT, 8, AoL_EventScript_WT_News7
	call_if_eq VAR_AOL_WT, 9, AoL_EventScript_WT_News8
	@ 27 Nov: from round 7 on (the last 16) the Dome bracket shows the round
	@ just played resolving on screen
	call_if_ge VAR_AOL_WT, 7, AoL_EventScript_WT_ShowBracket
	return

AoL_EventScript_WT_News0::
	msgbox AoL_Text_WT_Won0, MSGBOX_DEFAULT
	msgbox AoL_Text_WT_News0, MSGBOX_DEFAULT
	return

AoL_EventScript_WT_News1::
	msgbox AoL_Text_WT_Won1, MSGBOX_DEFAULT
	msgbox AoL_Text_WT_News1, MSGBOX_DEFAULT
	return

AoL_EventScript_WT_News2::
	msgbox AoL_Text_WT_Won2, MSGBOX_DEFAULT
	msgbox AoL_Text_WT_News2, MSGBOX_DEFAULT
	return

AoL_EventScript_WT_News3::
	msgbox AoL_Text_WT_Won3, MSGBOX_DEFAULT
	msgbox AoL_Text_WT_News3, MSGBOX_DEFAULT
	return

AoL_EventScript_WT_News4::
	msgbox AoL_Text_WT_Won4, MSGBOX_DEFAULT
	msgbox AoL_Text_WT_News4, MSGBOX_DEFAULT
	return

AoL_EventScript_WT_News5::
	msgbox AoL_Text_WT_Won5, MSGBOX_DEFAULT
	msgbox AoL_Text_WT_News5, MSGBOX_DEFAULT
	return

AoL_EventScript_WT_News6::
	msgbox AoL_Text_WT_Won6, MSGBOX_DEFAULT
	msgbox AoL_Text_WT_News6, MSGBOX_DEFAULT
	return

AoL_EventScript_WT_News7::
	msgbox AoL_Text_WT_Won7, MSGBOX_DEFAULT
	msgbox AoL_Text_WT_News7, MSGBOX_DEFAULT
	return

AoL_EventScript_WT_News8::
	msgbox AoL_Text_WT_Won8, MSGBOX_DEFAULT
	msgbox AoL_Text_WT_News8, MSGBOX_DEFAULT
	return

AoL_Text_WT_Announce0::
	.string "Announcer: This is Round 1 of the\nWorld Tournament!\p"
	.string "1024 Trainers remain.\p"
	.string "{PLAYER} versus\n"
	.string "Barry of Twinleaf Town!$"

@ the author: Barry is a tournament-only throwback to the original games and Lucas's first rival,
@ so he talks about Lucas.
AoL_Text_WT_Pre0::
	.string "Barry: So you're the Trainer Lucas\n"
	.string "keeps going on about?\p"
	.string "He was my rival first, you know!\p"
	.string "I'm fining you if you go easy on me!$"

AoL_Text_WT_Defeat0::
	.string "No way! Lucas is never letting me\n"
	.string "hear the end of this!$"

AoL_Text_WT_Won0::
	.string "Announcer: {PLAYER} wins and\n"
	.string "advances! 512 Trainers remain.$"

AoL_Text_WT_News0::
	.string "Elsewhere, Lance defeated Clair and\nCynthia defeated Flint.$"

AoL_Text_WT_Announce1::
	.string "Announcer: This is Round 2 of the\nWorld Tournament!\p"
	.string "512 Trainers remain.\p"
	.string "{PLAYER} versus\n"
	.string "Silver of Johto!$"

AoL_Text_WT_Pre1::
	.string "Silver: Hmph. Don't waste my time.$"

AoL_Text_WT_Defeat1::
	.string "…Tch. You've gotten strong.$"

AoL_Text_WT_Won1::
	.string "Announcer: {PLAYER} wins and\n"
	.string "advances! 256 Trainers remain.$"

AoL_Text_WT_News1::
	.string "Elsewhere, Wallace defeated Juan and\nAsh defeated Volkner.$"

AoL_Text_WT_Announce2::
	.string "Announcer: This is Round 3 of the\nWorld Tournament!\p"
	.string "256 Trainers remain.\p"
	.string "{PLAYER} versus\n"
	.string "Paul of Veilstone City!$"

AoL_Text_WT_Pre2::
	.string "Paul: I've watched you battle.\nYou rely on luck. Show me otherwise.$"

AoL_Text_WT_Defeat2::
	.string "…So it wasn't luck.$"

AoL_Text_WT_Won2::
	.string "Announcer: {PLAYER} wins and\n"
	.string "advances! 128 Trainers remain.$"

AoL_Text_WT_News2::
	.string "Elsewhere, Red defeated Lt. Surge\nwithout losing a Pokémon.$"

AoL_Text_WT_Announce3::
	.string "Announcer: This is Round 4 of the\nWorld Tournament!\p"
	.string "128 Trainers remain.\p"
	.string "{PLAYER} versus\n"
	.string "Tobias, the Trainer nobody has\lbeaten!$"

AoL_Text_WT_Pre3::
	.string "Tobias: Few Trainers see my second\nPokémon. Let's find out about you.$"

AoL_Text_WT_Defeat3::
	.string "Remarkable. Truly remarkable.$"

AoL_Text_WT_Won3::
	.string "Announcer: {PLAYER} wins and\n"
	.string "advances! 64 Trainers remain.$"

AoL_Text_WT_News3::
	.string "That closes the Battle Arena. The\nlast 64 move to the Battle Palace!$"

AoL_Text_WT_Announce4::
	.string "Announcer: This is Round 5 of the\nWorld Tournament!\p"
	.string "64 Trainers remain.\p"
	.string "{PLAYER} versus\n"
	.string "Blue, Viridian's Gym Leader and\lformer Kanto Champion!$"

AoL_Text_WT_Pre4::
	.string "Blue: I was the Champion once.\nSmell ya later? Not today.$"

AoL_Text_WT_Defeat4::
	.string "Hah… You really are the real deal.$"

AoL_Text_WT_Won4::
	.string "Announcer: {PLAYER} wins and\n"
	.string "advances! 32 Trainers remain.$"

AoL_Text_WT_News4::
	.string "Elsewhere, Ash defeated Misty and\nCynthia defeated Brock.$"

AoL_Text_WT_Announce5::
	.string "Announcer: This is Round 6 of the\nWorld Tournament!\p"
	.string "32 Trainers remain.\p"
	.string "{PLAYER} versus\n"
	.string "Lucas, former Champion of Sinnoh!$"

AoL_Text_WT_Pre5::
	.string "Lucas: Regigigas went home to its\ntemple when the war was over.\p"
	.string "Garchomp's been waiting for this one.\nGive us everything you've got!$"

AoL_Text_WT_Defeat5::
	.string "We lost, Garchomp. What a match!$"

AoL_Text_WT_Won5::
	.string "Announcer: {PLAYER} wins and\n"
	.string "advances! 16 Trainers remain.$"

AoL_Text_WT_News5::
	.string "Upset of the day! Ash has knocked\nout Wallace!$"

AoL_Text_WT_Announce6::
	.string "Announcer: This is Round 7 of the\nWorld Tournament!\p"
	.string "16 Trainers remain.\p"
	.string "{PLAYER} versus\n"
	.string "Gold, former Champion of Johto!$"

AoL_Text_WT_Pre6::
	.string "Gold: I've been looking forward to\nthis since the Radio Tower!$"

AoL_Text_WT_Defeat6::
	.string "Wow! That's a Champion's battle!$"

AoL_Text_WT_Won6::
	.string "Announcer: {PLAYER} wins and\n"
	.string "advances! 8 Trainers remain.$"

AoL_Text_WT_News6::
	.string "Elsewhere, Red has knocked out\nLance.$"

AoL_Text_WT_Announce7::
	.string "Announcer: The quarter-final of the\nWorld Tournament!\p"
	.string "8 Trainers remain.\p"
	.string "{PLAYER} versus\n"
	.string "Brendan, former Champion of Hoenn!$"

AoL_Text_WT_Pre7::
	.string "Brendan: Steven always said you'd go\nfar. Let's show him he was right.\p"
	.string "His Metagross is with me now.\nWe're doing this one for him!$"

AoL_Text_WT_Defeat7::
	.string "Steven would have loved that one.$"

AoL_Text_WT_Won7::
	.string "Announcer: {PLAYER} wins and\n"
	.string "advances! 4 Trainers remain.$"

AoL_Text_WT_News7::
	.string "The last four are decided:\n{PLAYER}, Ash, Red and Cynthia!\pThe semi-finals will be held in the\nBattle Dome!$"

AoL_Text_WT_Announce8::
	.string "Announcer: The semi-final of the\nWorld Tournament!\p"
	.string "{PLAYER} versus\n"
	.string "Ash of Pallet Town!$"

AoL_Text_WT_Pre8::
	.string "Ash: We left Pallet Town the same\nday. I'm so pumped for this!$"

AoL_Text_WT_Defeat8::
	.string "Aw, man! That was the best battle\nI've ever had!$"

AoL_Text_WT_Won8::
	.string "Announcer: {PLAYER} wins and\n"
	.string "advances! 2 Trainers remain.$"

AoL_Text_WT_News8::
	.string "In the other semi-final, Red has\ndefeated Cynthia.\pThe World Tournament final will be\n{PLAYER} versus Red!$"

AoL_Text_WT_Announce9::
	.string "Announcer: This is the final of the\nWorld Tournament!\p"
	.string "{PLAYER} versus\n"
	.string "Red, the first Champion of Kanto!$"

AoL_Text_WT_Pre9::
	.string "Red: …$"

AoL_Text_WT_Pre9b::
	.string "Red: …Ready.$"

AoL_Text_WT_Defeat9::
	.string "…!$"

@ ---- BATTLE ARENA: rounds 1 to 4 ----
AoL_EventScript_WT_ArenaAttendant::
	lock
	faceplayer
	goto_if_unset FLAG_AOL_FUNERAL_DONE, AoL_EventScript_WT_ArenaNotOpen
	goto_if_set FLAG_AOL_WORLD_CHAMPION, AoL_EventScript_WT_ArenaOver
	goto_if_ge VAR_AOL_WT, 4, AoL_EventScript_WT_ArenaDone
	msgbox AoL_Text_WT_ArenaWelcome, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_WT_ArenaLater
	msgbox AoL_Text_WT_ThisWay, MSGBOX_DEFAULT
	closemessage
	setvar VAR_AOL_WT, 0
	call AoL_EventScript_WT_ClearTrainers
	special HealPlayerParty
	special AoL_SaveStagePhoto @ this stage's team, for the Badge Box
	setvar VAR_AOL_WT_ROOM, 1
	setflag B_FLAG_NO_WHITEOUT
	warp MAP_BATTLE_FRONTIER_BATTLE_ARENA_BATTLE_ROOM, 7, 5
	waitstate
	release
	end

AoL_EventScript_WT_ArenaNotOpen::
	msgbox AoL_Text_WT_Closed, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_WT_ArenaOver::
	msgbox AoL_Text_WT_Over, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_WT_ArenaLater::
	msgbox AoL_Text_WT_Later, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_WT_ArenaDone::
	msgbox AoL_Text_WT_ArenaDone, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_WT_ArenaRoom::
	lockall
	setvar VAR_AOL_WT_ROOM, 2
	showobjectat LOCALID_ARENA_BATTLE_PLAYER, MAP_BATTLE_FRONTIER_BATTLE_ARENA_BATTLE_ROOM
	applymovement LOCALID_ARENA_BATTLE_PLAYER, AoL_Movement_WT_ArenaPlayerIn
	waitmovement 0
AoL_EventScript_WT_ArenaNext::
	call AoL_EventScript_WT_SetOpponentGfx
	addobject LOCALID_ARENA_BATTLE_OPPONENT
	applymovement LOCALID_ARENA_BATTLE_OPPONENT, AoL_Movement_WT_ArenaOppIn
	waitmovement 0
	call AoL_EventScript_WT_Announce
	closemessage
	call AoL_EventScript_WT_Battle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_LOST, AoL_EventScript_WT_ArenaLost
	goto_if_eq VAR_RESULT, B_OUTCOME_DREW, AoL_EventScript_WT_ArenaLost
	call AoL_EventScript_WT_HealRound
	addvar VAR_AOL_WT, 1
	call AoL_EventScript_WT_MarkBeaten
	call AoL_EventScript_WT_Fallen
	call AoL_EventScript_WT_News
	closemessage
	applymovement LOCALID_ARENA_BATTLE_OPPONENT, AoL_Movement_WT_ArenaOppOut
	waitmovement 0
	removeobject LOCALID_ARENA_BATTLE_OPPONENT
	goto_if_lt VAR_AOL_WT, 4, AoL_EventScript_WT_ArenaNext
	goto AoL_EventScript_WT_ArenaLeave

AoL_EventScript_WT_ArenaLost::
	special HealPlayerParty
	msgbox AoL_Text_WT_Lost, MSGBOX_DEFAULT
	closemessage
	setvar VAR_AOL_WT, 0
	clearflag FLAG_AOL_WT_BEAT_BARRY
	clearflag FLAG_AOL_WT_BEAT_SILVER
	clearflag FLAG_AOL_WT_BEAT_PAUL
	clearflag FLAG_AOL_WT_BEAT_TOBIAS
AoL_EventScript_WT_ArenaLeave::
	setvar VAR_AOL_WT_ROOM, 0
	clearflag B_FLAG_NO_WHITEOUT
	warp MAP_BATTLE_FRONTIER_BATTLE_ARENA_LOBBY, 7, 8
	waitstate
	releaseall
	end

AoL_Movement_WT_ArenaPlayerIn:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_right
	step_end

AoL_Movement_WT_ArenaOppIn:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_left
	step_end

AoL_Movement_WT_ArenaOppOut:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

@ ---- BATTLE PALACE: rounds 5 to 8 ----
AoL_EventScript_WT_PalaceAttendant::
	lock
	faceplayer
	goto_if_unset FLAG_AOL_FUNERAL_DONE, AoL_EventScript_WT_PalaceNotOpen
	goto_if_set FLAG_AOL_WORLD_CHAMPION, AoL_EventScript_WT_PalaceOver
	goto_if_lt VAR_AOL_WT, 4, AoL_EventScript_WT_PalaceTooEarly
	goto_if_ge VAR_AOL_WT, 8, AoL_EventScript_WT_PalaceDone
	msgbox AoL_Text_WT_PalaceWelcome, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_WT_PalaceLater
	msgbox AoL_Text_WT_ThisWay, MSGBOX_DEFAULT
	closemessage
	setvar VAR_AOL_WT, 4
	call AoL_EventScript_WT_ClearTrainers
	special HealPlayerParty
	special AoL_SaveStagePhoto @ this stage's team, for the Badge Box
	setvar VAR_AOL_WT_ROOM, 1
	setflag B_FLAG_NO_WHITEOUT
	warp MAP_BATTLE_FRONTIER_BATTLE_PALACE_BATTLE_ROOM, 7, 4
	waitstate
	release
	end

AoL_EventScript_WT_PalaceNotOpen::
	msgbox AoL_Text_WT_Closed, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_WT_PalaceOver::
	msgbox AoL_Text_WT_Over, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_WT_PalaceLater::
	msgbox AoL_Text_WT_Later, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_WT_PalaceDone::
	msgbox AoL_Text_WT_PalaceDone, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_WT_PalaceTooEarly::
	msgbox AoL_Text_WT_PalaceTooEarly, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_WT_PalaceRoom::
	lockall
	setvar VAR_AOL_WT_ROOM, 2
	showobjectat LOCALID_PALACE_BATTLE_PLAYER, MAP_BATTLE_FRONTIER_BATTLE_PALACE_BATTLE_ROOM
	applymovement LOCALID_PALACE_BATTLE_PLAYER, AoL_Movement_WT_PalacePlayerIn
	waitmovement 0
AoL_EventScript_WT_PalaceNext::
	call AoL_EventScript_WT_SetOpponentGfx
	addobject LOCALID_PALACE_BATTLE_OPPONENT
	applymovement LOCALID_PALACE_BATTLE_OPPONENT, AoL_Movement_WT_PalaceOppIn
	waitmovement 0
	call AoL_EventScript_WT_Announce
	closemessage
	call AoL_EventScript_WT_Battle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_LOST, AoL_EventScript_WT_PalaceLost
	goto_if_eq VAR_RESULT, B_OUTCOME_DREW, AoL_EventScript_WT_PalaceLost
	call AoL_EventScript_WT_HealRound
	addvar VAR_AOL_WT, 1
	call AoL_EventScript_WT_MarkBeaten
	call AoL_EventScript_WT_Fallen
	call AoL_EventScript_WT_News
	closemessage
	applymovement LOCALID_PALACE_BATTLE_OPPONENT, AoL_Movement_WT_PalaceOppOut
	waitmovement 0
	removeobject LOCALID_PALACE_BATTLE_OPPONENT
	goto_if_lt VAR_AOL_WT, 8, AoL_EventScript_WT_PalaceNext
	goto AoL_EventScript_WT_PalaceLeave

AoL_EventScript_WT_PalaceLost::
	special HealPlayerParty
	msgbox AoL_Text_WT_Lost, MSGBOX_DEFAULT
	closemessage
	setvar VAR_AOL_WT, 4
	clearflag FLAG_AOL_WT_BEAT_BLUE
	clearflag FLAG_AOL_WT_BEAT_GOLD
	clearflag FLAG_AOL_WT_BEAT_BRENDAN
	clearflag FLAG_AOL_WT_BEAT_LUCAS
AoL_EventScript_WT_PalaceLeave::
	setvar VAR_AOL_WT_ROOM, 0
	clearflag B_FLAG_NO_WHITEOUT
	warp MAP_BATTLE_FRONTIER_BATTLE_PALACE_LOBBY, 5, 7
	waitstate
	releaseall
	end

AoL_Movement_WT_PalacePlayerIn:
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_right
	step_end

AoL_Movement_WT_PalaceOppIn:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_left
	step_end

AoL_Movement_WT_PalaceOppOut:
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

@ ---- BATTLE DOME: rounds 9 to 10 ----
AoL_EventScript_WT_DomeAttendant::
	lock
	faceplayer
	goto_if_unset FLAG_AOL_FUNERAL_DONE, AoL_EventScript_WT_DomeNotOpen
	goto_if_set FLAG_AOL_WORLD_CHAMPION, AoL_EventScript_WT_DomeOver
	goto_if_lt VAR_AOL_WT, 8, AoL_EventScript_WT_DomeTooEarly
	goto_if_ge VAR_AOL_WT, 10, AoL_EventScript_WT_DomeDone
	msgbox AoL_Text_WT_DomeWelcome, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_WT_DomeLater
	msgbox AoL_Text_WT_ThisWay, MSGBOX_DEFAULT
	closemessage
	setvar VAR_AOL_WT, 8
	call AoL_EventScript_WT_ClearTrainers
	special HealPlayerParty
	special AoL_SaveStagePhoto @ this stage's team, for the Badge Box
	setvar VAR_AOL_WT_ROOM, 1
	setflag B_FLAG_NO_WHITEOUT
	warp MAP_BATTLE_FRONTIER_BATTLE_DOME_BATTLE_ROOM, 9, 5
	waitstate
	release
	end

AoL_EventScript_WT_DomeNotOpen::
	msgbox AoL_Text_WT_Closed, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_WT_DomeOver::
	msgbox AoL_Text_WT_Over, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_WT_DomeLater::
	msgbox AoL_Text_WT_Later, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_WT_DomeDone::
	msgbox AoL_Text_WT_DomeDone, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_WT_DomeTooEarly::
	msgbox AoL_Text_WT_DomeTooEarly, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_WT_DomeRoom::
	lockall
	setvar VAR_AOL_WT_ROOM, 2
	showobjectat LOCALID_DOME_PLAYER, MAP_BATTLE_FRONTIER_BATTLE_DOME_BATTLE_ROOM
	applymovement LOCALID_DOME_PLAYER, AoL_Movement_WT_DomePlayerIn
	waitmovement 0
AoL_EventScript_WT_DomeNext::
	call AoL_EventScript_WT_SetOpponentGfx
	addobject LOCALID_DOME_OPPONENT
	applymovement LOCALID_DOME_OPPONENT, AoL_Movement_WT_DomeOppIn
	waitmovement 0
	call AoL_EventScript_WT_Announce
	closemessage
	call AoL_EventScript_WT_ShoutsBefore
	call AoL_EventScript_WT_Battle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_LOST, AoL_EventScript_WT_DomeLost
	goto_if_eq VAR_RESULT, B_OUTCOME_DREW, AoL_EventScript_WT_DomeLost
	call AoL_EventScript_WT_HealRound
	addvar VAR_AOL_WT, 1
	call AoL_EventScript_WT_MarkBeaten
	goto_if_eq VAR_AOL_WT, 10, AoL_EventScript_WT_Champion
	call AoL_EventScript_WT_Fallen
	call AoL_EventScript_WT_News
	closemessage
	applymovement LOCALID_DOME_OPPONENT, AoL_Movement_WT_DomeOppOut
	waitmovement 0
	removeobject LOCALID_DOME_OPPONENT
	goto_if_lt VAR_AOL_WT, 10, AoL_EventScript_WT_DomeNext
	goto AoL_EventScript_WT_DomeLeave

AoL_EventScript_WT_DomeLost::
	special HealPlayerParty
	msgbox AoL_Text_WT_Lost, MSGBOX_DEFAULT
	closemessage
	setvar VAR_AOL_WT, 8
	clearflag FLAG_AOL_WT_BEAT_ASH
AoL_EventScript_WT_DomeLeave::
	setvar VAR_AOL_WT_ROOM, 0
	clearflag B_FLAG_NO_WHITEOUT
	warp MAP_BATTLE_FRONTIER_BATTLE_DOME_LOBBY, 5, 11
	waitstate
	releaseall
	end

AoL_Movement_WT_DomePlayerIn:
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_in_place_faster_right
	step_end

AoL_Movement_WT_DomeOppIn:
	walk_left
	walk_left
	walk_in_place_faster_left
	step_end

AoL_Movement_WT_DomeOppOut:
	walk_right
	walk_right
	step_end

@ ---- the ending ----
AoL_EventScript_WT_Champion::
	playse SE_APPLAUSE
	call AoL_EventScript_WT_ShowBracket
	applymovement LOCALID_DOME_OPPONENT, AoL_Movement_WT_RedNod
	waitmovement 0
	msgbox AoL_Text_WT_RedAfter, MSGBOX_DEFAULT
	closemessage
	call AoL_EventScript_WT_ShoutsAfter
	@ SCOTT walks out with the trophy
	clearflag FLAG_AOL_HIDE_WT_CROWD
	addobject LOCALID_AOL_DOME_SCOTT
	setflag FLAG_AOL_HIDE_WT_CROWD
	applymovement LOCALID_AOL_DOME_SCOTT, AoL_Movement_WT_ScottIn
	waitmovement 0
	msgbox AoL_Text_WT_ScottTrophy, MSGBOX_DEFAULT
	giveitem ITEM_WORLD_TROPHY
	closemessage
	applymovement LOCALID_DOME_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	playse SE_APPLAUSE
	playfanfare MUS_OBTAIN_BADGE
	message AoL_Text_WT_ChampionAnnounce
	waitmessage
	waitfanfare
	closemessage
	applymovement LOCALID_DOME_PLAYER, AoL_Movement_WT_ChampionHops
	waitmovement 0
	playse SE_APPLAUSE
	msgbox AoL_Text_WT_ChampionBrendan, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_AOL_WORLD_CHAMPION
	setvar VAR_AOL_WT_ROOM, 3 @ tells GameClear this is the World Tournament ending (wake up at home in PALLET TOWN)
	clearflag B_FLAG_NO_WHITEOUT
	fadescreen FADE_TO_BLACK
	special GameClear
	waitstate
	releaseall
	end

AoL_Movement_WT_RedNod:
	walk_in_place_slow_left
	step_end

AoL_Movement_WT_ScottIn:
	walk_up
	walk_up
	walk_in_place_faster_up
	step_end

AoL_Movement_WT_ChampionHops:
	jump_in_place_down
	jump_in_place_down
	step_end

AoL_Text_WT_RedAfter::
	.string "Red: ………\p"
	.string "Red: …You found another way.$"

AoL_Text_WT_ScottTrophy::
	.string "Scott: What a final!\n"
	.string "I built the Frontier to find Trainers\l"
	.string "like you, and I never did.\p"
	.string "It took Steven's tournament to bring\n"
	.string "you to my island.\p"
	.string "On behalf of every Trainer here, and in\n"
	.string "Steven Stone's name…\p"
	.string "The World Tournament Trophy is yours!$"

AoL_Text_WT_ChampionAnnounce::
	.string "Announcer: From a field of over a\n"
	.string "thousand Trainers… {PLAYER} is\l"
	.string "the first World Champion!$"

AoL_Text_WT_ChampionBrendan::
	.string "Brendan: You hear that, Steven?\n"
	.string "We did it. Your tournament has\l"
	.string "its Champion.$"

@ ---- beaten opponents ----
AoL_EventScript_WT_MarkBeaten::
	call_if_eq VAR_AOL_WT, 1, AoL_EventScript_WT_Beat1
	call_if_eq VAR_AOL_WT, 2, AoL_EventScript_WT_Beat2
	call_if_eq VAR_AOL_WT, 3, AoL_EventScript_WT_Beat3
	call_if_eq VAR_AOL_WT, 4, AoL_EventScript_WT_Beat4
	call_if_eq VAR_AOL_WT, 5, AoL_EventScript_WT_Beat5
	call_if_eq VAR_AOL_WT, 6, AoL_EventScript_WT_Beat6
	call_if_eq VAR_AOL_WT, 7, AoL_EventScript_WT_Beat7
	call_if_eq VAR_AOL_WT, 8, AoL_EventScript_WT_Beat8
	call_if_eq VAR_AOL_WT, 9, AoL_EventScript_WT_Beat9
	return

AoL_EventScript_WT_Beat1::
	setflag FLAG_AOL_WT_BEAT_BARRY
	return

AoL_EventScript_WT_Beat2::
	setflag FLAG_AOL_WT_BEAT_SILVER
	return

AoL_EventScript_WT_Beat3::
	setflag FLAG_AOL_WT_BEAT_PAUL
	return

AoL_EventScript_WT_Beat4::
	setflag FLAG_AOL_WT_BEAT_TOBIAS
	return

AoL_EventScript_WT_Beat5::
	setflag FLAG_AOL_WT_BEAT_BLUE
	return

AoL_EventScript_WT_Beat6::
	setflag FLAG_AOL_WT_BEAT_GOLD
	return

AoL_EventScript_WT_Beat7::
	setflag FLAG_AOL_WT_BEAT_BRENDAN
	return

AoL_EventScript_WT_Beat8::
	setflag FLAG_AOL_WT_BEAT_LUCAS
	return

AoL_EventScript_WT_Beat9::
	setflag FLAG_AOL_WT_BEAT_ASH
	return

@ ---- shouts from the stands (the beaten competitors watch the DOME rounds) ----
AoL_EventScript_WT_ShoutsBefore::
	playse SE_APPLAUSE
	goto_if_eq VAR_AOL_WT, 9, AoL_EventScript_WT_ShoutsBeforeFinal
	msgbox AoL_Text_WT_ShoutsSemi, MSGBOX_DEFAULT
	closemessage
	return

AoL_EventScript_WT_ShoutsBeforeFinal::
	msgbox AoL_Text_WT_ShoutsFinal, MSGBOX_DEFAULT
	closemessage
	return

AoL_EventScript_WT_ShoutsAfter::
	playse SE_APPLAUSE
	msgbox AoL_Text_WT_ShoutsAfter, MSGBOX_DEFAULT
	closemessage
	return

AoL_Text_WT_ShoutsSemi::
	.string "Barry: Hey! Whoever loses this one\n"
	.string "is getting fined!\p"
	.string "Brendan: Go, {PLAYER}! All of Hoenn\n"
	.string "is watching!\p"
	.string "Gold: Come on, Ash! Come on,\n"
	.string "{PLAYER}! …I can't pick!$"

AoL_Text_WT_ShoutsFinal::
	.string "Blue: Red! Don't you dare lose to\n"
	.string "anyone but me!\p"
	.string "Ash: {PLAYER}! You can do it!\n"
	.string "Go, go, go!\p"
	.string "Gold: I climbed a mountain just to\n"
	.string "battle him. Make it count!\p"
	.string "Silver: …Hmph. Don't lose.$"

AoL_Text_WT_ShoutsAfter::
	.string "Ash: YEAH! That's my friend down\n"
	.string "there!\p"
	.string "Blue: …Heh. Smell ya later, Red.\p"
	.string "Paul: …Not bad.\p"
	.string "Barry: I'm fining Red for losing!$"

AoL_Text_WT_ThisWay::
	.string "Then step this way. Good luck!$"

AoL_Text_WT_Later::
	.string "Come back when you're ready.$"

AoL_Text_WT_Over::
	.string "The World Tournament is over.\p"
	.string "Congratulations, World Champion\n"
	.string "{PLAYER}!$"

AoL_Text_WT_Lost::
	.string "Announcer: {PLAYER} is down!\p"
	.string "…But the officials have agreed to\n"
	.string "let {PLAYER} try this stage again\l"
	.string "from its first match.$"

AoL_Text_WT_ArenaWelcome::
	.string "Welcome to the World Tournament,\n"
	.string "held in memory of Steven Stone.\p"
	.string "Over a thousand Trainers from four\n"
	.string "regions have entered. Lose once and\l"
	.string "you're out.\p"
	.string "Rounds 1 to 4 are here in the\n"
	.string "Battle Arena. Your Pokémon are\l"
	.string "healed between rounds.\p"
	.string "Are you ready for your first match?$"

AoL_Text_WT_ArenaDone::
	.string "You're through to the last 64!\p"
	.string "Rounds 5 to 8 are being held in\n"
	.string "the Battle Palace.$"

AoL_Text_WT_PalaceWelcome::
	.string "Welcome to the Battle Palace.\p"
	.string "64 Trainers remain. Rounds 5 to 8,\n"
	.string "ending with the quarter-final, are\l"
	.string "held here.\p"
	.string "Are you ready?$"

AoL_Text_WT_PalaceTooEarly::
	.string "The Battle Palace hosts Rounds 5\n"
	.string "to 8.\p"
	.string "Please win your matches in the\n"
	.string "Battle Arena first.$"

AoL_Text_WT_PalaceDone::
	.string "You're in the last four!\p"
	.string "The semi-final and the final are\n"
	.string "being held in the Battle Dome.$"

AoL_Text_WT_DomeWelcome::
	.string "Welcome to the Battle Dome.\p"
	.string "Four Trainers remain: {PLAYER},\n"
	.string "Ash, Red and Cynthia.\p"
	.string "Your semi-final is against Ash.\n"
	.string "Win, and the final follows at once.\p"
	.string "Are you ready?$"

AoL_Text_WT_DomeTooEarly::
	.string "The Battle Dome hosts the semi-final\n"
	.string "and the final.\p"
	.string "Only the last four may enter.$"

AoL_Text_WT_DomeDone::
	.string "The World Tournament is over.$"

@ ---- results board (Ranking Hall attendant) ----
AoL_EventScript_WT_Board::
	lock
	faceplayer
	goto_if_set FLAG_AOL_WORLD_CHAMPION, AoL_EventScript_WT_BoardOver
	buffernumberstring STR_VAR_1, VAR_AOL_WT
	goto_if_ge VAR_AOL_WT, 8, AoL_EventScript_WT_Board3
	goto_if_ge VAR_AOL_WT, 4, AoL_EventScript_WT_Board2
	msgbox AoL_Text_WT_Board1, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_WT_Board2::
	msgbox AoL_Text_WT_Board2, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_WT_Board3::
	msgbox AoL_Text_WT_Board3, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_WT_BoardOver::
	msgbox AoL_Text_WT_BoardOver, MSGBOX_DEFAULT
	release
	end

AoL_Text_WT_Board1::
	.string "This is the World Tournament\n"
	.string "results board.\p"
	.string "1,024 Trainers entered. Rounds 1\n"
	.string "to 4 are in the Battle Arena.\p"
	.string "Still in: Lance, Cynthia, Wallace,\n"
	.string "Red, Ash… and you.$"

AoL_Text_WT_Board2::
	.string "World Tournament results board.\p"
	.string "64 Trainers reached the Battle\n"
	.string "Palace for Rounds 5 to 8.\p"
	.string "Knocked out so far: Clair, Flint,\n"
	.string "Juan, Volkner, Lt. Surge.$"

AoL_Text_WT_Board3::
	.string "World Tournament results board.\p"
	.string "The last four: {PLAYER}, Ash,\n"
	.string "Red and Cynthia.\p"
	.string "Wallace fell to Ash in Round 6.\n"
	.string "Lance fell to Red in Round 7.$"

AoL_Text_WT_BoardOver::
	.string "World Tournament results board.\p"
	.string "World Champion: {PLAYER}\n"
	.string "Runner-up: Red\p"
	.string "Semi-finalists: Ash, Cynthia$"

@ ---- the three Champions you never fight (Battle Dome lobby) ----
AoL_EventScript_WT_Cynthia::
	goto_if_ge VAR_AOL_WT, 10, AoL_EventScript_WT_CynthiaAfter
	msgbox AoL_Text_WT_Cynthia, MSGBOX_NPC
	end

AoL_EventScript_WT_CynthiaAfter::
	msgbox AoL_Text_WT_CynthiaAfter, MSGBOX_NPC
	end

AoL_EventScript_WT_Lance::
	goto_if_ge VAR_AOL_WT, 7, AoL_EventScript_WT_LanceAfter	@ Red knocked him out in Round 7
	msgbox AoL_Text_WT_Lance, MSGBOX_NPC
	end

AoL_EventScript_WT_LanceAfter::
	msgbox AoL_Text_WT_LanceAfter, MSGBOX_NPC
	end

AoL_EventScript_WT_Wallace::
	goto_if_ge VAR_AOL_WT, 6, AoL_EventScript_WT_WallaceAfter	@ Ash knocked him out in Round 6
	msgbox AoL_Text_WT_Wallace, MSGBOX_NPC
	end

AoL_EventScript_WT_WallaceAfter::
	msgbox AoL_Text_WT_WallaceAfter, MSGBOX_NPC
	end

AoL_Text_WT_Cynthia::
	.string "Cynthia: A tournament with every\n"
	.string "region in it. Steven had vision.\p"
	.string "If the draw is kind, perhaps we'll\n"
	.string "meet out there.$"

AoL_Text_WT_CynthiaAfter::
	.string "Cynthia: World Champion. It suits\n"
	.string "you.\p"
	.string "Steven would have been the first to\n"
	.string "shake your hand.$"

AoL_Text_WT_LanceAfter::
	.string "Lance: I had my battle with Red at\n"
	.string "last. He didn't say a word.\p"
	.string "He didn't have to. Give him\n"
	.string "everything if you meet him.$"

AoL_Text_WT_WallaceAfter::
	.string "Wallace: Ash's Pikachu danced right\n"
	.string "through my whole team.\p"
	.string "I lost beautifully, at least. Steven\n"
	.string "would have laughed.$"

AoL_Text_WT_Lance::
	.string "Lance: Red is in my half of the\n"
	.string "draw. I've waited years for that\l"
	.string "battle.$"

AoL_Text_WT_Wallace::
	.string "Wallace: I shall battle beautifully,\n"
	.string "for Steven.\p"
	.string "He'd have teased me for saying so.$"

@ ---- opening ceremony, tournament grounds plaza ----
@ The first time you walk up from the dock, Scott is addressing everyone in the
@ plaza: all thirteen named competitors plus you. That is 15 characters, one
@ short of the 16 the game can show, so the plaza's usual bystanders are hidden
@ while it plays.
AoL_EventScript_WT_CeremonySetup::
	special AoL_CrowdStop
	setflag FLAG_AOL_HIDE_WT_CROWD
	clearflag FLAG_AOL_HIDE_BF_LOCALS
	goto_if_set FLAG_AOL_WT_OPENED, Common_EventScript_NopReturn
	goto_if_unset FLAG_AOL_FUNERAL_DONE, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_WT_CROWD
	setflag FLAG_AOL_HIDE_BF_LOCALS
	setvar VAR_0x8004, 2
	special AoL_CrowdStart
	setvar VAR_TEMP_6, 1
	return

@ The tournament ferry lets the player off under the plaza arch (26, 49) while the ceremony is pending,
@ so it starts on arrival. Coming in any other way, the arch triggers start it instead.
AoL_EventScript_WT_CeremonyArrive::
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8005, 49, AoL_EventScript_WT_Ceremony
	setvar VAR_TEMP_6, 2
	end

AoL_EventScript_WT_Ceremony::
	lockall
	setvar VAR_TEMP_6, 3
AoL_EventScript_WT_CeremonyAlign::
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_lt VAR_0x8004, 26, AoL_EventScript_WT_CeremonyRight
	goto_if_gt VAR_0x8004, 26, AoL_EventScript_WT_CeremonyLeft
	goto_if_gt VAR_0x8005, 45, AoL_EventScript_WT_CeremonyUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 40
	msgbox AoL_Text_WT_Scott1, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_AOL_WT_ASH, AoL_Movement_WT_Hop
	waitmovement 0
	msgbox AoL_Text_WT_CrowdAsh, MSGBOX_DEFAULT
	msgbox AoL_Text_WT_Scott2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WT_BARRY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox AoL_Text_WT_CrowdBarry, MSGBOX_DEFAULT
	applymovement LOCALID_AOL_WT_BARRY, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AoL_Text_WT_Scott3, MSGBOX_DEFAULT
	closemessage
	playse SE_APPLAUSE
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	@ Walked down the aisle and straight to the first match: the plaza crowd is scenery and must stay out of reach.
	setflag FLAG_AOL_HIDE_WT_CROWD
	setflag FLAG_AOL_WT_OPENED
	setvar VAR_TEMP_6, 0
	applymovement LOCALID_PLAYER, AoL_Movement_WT_CeremonyLeave
	waitmovement 0
	warp MAP_BATTLE_FRONTIER_BATTLE_ARENA_LOBBY, 7, 11
	waitstate
	releaseall
	end

AoL_Movement_WT_CeremonyLeave:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

AoL_EventScript_WT_CeremonyRight::
	applymovement LOCALID_PLAYER, AoL_Movement_WT_Right
	waitmovement 0
	goto AoL_EventScript_WT_CeremonyAlign

AoL_EventScript_WT_CeremonyLeft::
	applymovement LOCALID_PLAYER, AoL_Movement_WT_Left
	waitmovement 0
	goto AoL_EventScript_WT_CeremonyAlign

AoL_EventScript_WT_CeremonyUp::
	applymovement LOCALID_PLAYER, AoL_Movement_FuneralUp
	waitmovement 0
	goto AoL_EventScript_WT_CeremonyAlign

AoL_Movement_WT_Right:
	walk_right
	step_end

AoL_Movement_WT_Left:
	walk_left
	step_end

AoL_Movement_WT_Hop:
	jump_in_place_up
	jump_in_place_up
	step_end

AoL_Text_WT_Scott1::
	.string "Scott: Trainers! Welcome to the first\n"
	.string "World Tournament!\p"
	.string "For those who don't know me, I'm Scott.\n"
	.string "This island was my Battle Frontier, once\l"
	.string "upon a time.\p"
	.string "This was Steven Stone's dream.\n"
	.string "Every region, on one field.\l"
	.string "We hold it in his name.\p"
	.string "One thousand and twenty-four of you\n"
	.string "have entered. Gym Leaders. Elite Four.\l"
	.string "Champions, past and present.$"

AoL_Text_WT_CrowdAsh::
	.string "Ash: A thousand Trainers?! This is\n"
	.string "gonna be awesome!$"

AoL_Text_WT_Scott2::
	.string "Scott: The rules are simple. It's a\n"
	.string "knockout. Lose once and you're out.\p"
	.string "Rounds 1 to 4 are in the Battle\n"
	.string "Arena. The last 64 go on to the\l"
	.string "Battle Palace for Rounds 5 to 8.\p"
	.string "The last four meet in the Battle\n"
	.string "Dome for the semi-finals and the\l"
	.string "final.$"

AoL_Text_WT_CrowdBarry::
	.string "Barry: Ten rounds? Lucas! You'd better\n"
	.string "make the final, because I'll be there!\p"
	.string "I'm fining anyone who knocks me out\n"
	.string "before I get my rematch with him!$"

AoL_Text_WT_Scott3::
	.string "Scott: Your Pokémon are healed\n"
	.string "between rounds. The results board\l"
	.string "is in the Ranking Hall.\p"
	.string "Battle the way he would have wanted.\n"
	.string "With everything you have.\p"
	.string "Let the World Tournament begin!$"

AoL_Text_WT_DomeTree::
	.string "World Tournament\n"
	.string "semi-finals and final\p"
	.string "The last four Trainers battle here.$"

@ The old Lilycove and Slateport ferry menus can no longer reach the island on their own.
AoL_EventScript_WT_OldFrontierFerry::
	goto_if_set FLAG_AOL_WT_OPENED, FourRegions_EventScript_SailToTournament
	goto_if_set FLAG_AOL_RED_CAUGHT_MEWTWO, FourRegions_EventScript_SailToTournament
	msgbox AoL_Text_WT_OldFrontierClosed, MSGBOX_DEFAULT
	release
	end

@ Lilycove is the closest port to Mt. Pyre, but its S.S. TIDAL only runs to Slateport: after the
@ funeral its attendant offers the tournament ferry first (my call, 28 Nov).
AoL_EventScript_WT_LilycoveFerry::
	msgbox AoL_Text_WT_LilycoveFerry, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FourRegions_EventScript_SailToTournament
	goto AoL_EventScript_WT_LilycoveRegions

AoL_Text_WT_LilycoveFerry::
	.string "A ferry to the World Tournament\n"
	.string "grounds is sailing from here today.\p"
	.string "Would you like to board it?$"

AoL_Text_WT_OldFrontierClosed::
	.string "The Battle Frontier is closed.\n"
	.string "No ships are sailing there.$"

@ ---- island NPCs (generated by gen/crowd4.py) ----
AoL_EventScript_WT_Guest1::
	msgbox AoL_Text_WT_Guest1, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest2::
	msgbox AoL_Text_WT_Guest2, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest3::
	msgbox AoL_Text_WT_Guest3, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest4::
	msgbox AoL_Text_WT_Guest4, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest5::
	msgbox AoL_Text_WT_Guest5, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest6::
	msgbox AoL_Text_WT_Guest6, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest7::
	msgbox AoL_Text_WT_Guest7, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan8::
	msgbox AoL_Text_WT_Fan8, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan9::
	msgbox AoL_Text_WT_Fan9, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan10::
	msgbox AoL_Text_WT_Fan10, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan11::
	msgbox AoL_Text_WT_Fan11, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan12::
	msgbox AoL_Text_WT_Fan12, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan13::
	msgbox AoL_Text_WT_Fan13, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan14::
	msgbox AoL_Text_WT_Fan14, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan15::
	msgbox AoL_Text_WT_Fan15, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan16::
	msgbox AoL_Text_WT_Fan16, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan17::
	msgbox AoL_Text_WT_Fan17, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan18::
	msgbox AoL_Text_WT_Fan18, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan19::
	msgbox AoL_Text_WT_Fan19, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan20::
	msgbox AoL_Text_WT_Fan20, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan21::
	msgbox AoL_Text_WT_Fan21, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan22::
	msgbox AoL_Text_WT_Fan22, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan23::
	msgbox AoL_Text_WT_Fan23, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan24::
	msgbox AoL_Text_WT_Fan24, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan25::
	msgbox AoL_Text_WT_Fan25, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan26::
	msgbox AoL_Text_WT_Fan26, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan27::
	msgbox AoL_Text_WT_Fan27, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan28::
	msgbox AoL_Text_WT_Fan28, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan29::
	msgbox AoL_Text_WT_Fan29, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan30::
	msgbox AoL_Text_WT_Fan30, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan31::
	msgbox AoL_Text_WT_Fan31, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan32::
	msgbox AoL_Text_WT_Fan32, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan33::
	msgbox AoL_Text_WT_Fan33, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan34::
	msgbox AoL_Text_WT_Fan34, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan35::
	msgbox AoL_Text_WT_Fan35, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest36::
	msgbox AoL_Text_WT_Guest36, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest37::
	msgbox AoL_Text_WT_Guest37, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest38::
	msgbox AoL_Text_WT_Guest38, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest39::
	msgbox AoL_Text_WT_Guest39, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest40::
	msgbox AoL_Text_WT_Guest40, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest41::
	msgbox AoL_Text_WT_Guest41, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest42::
	msgbox AoL_Text_WT_Guest42, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan43::
	msgbox AoL_Text_WT_Fan43, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan44::
	msgbox AoL_Text_WT_Fan44, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan45::
	msgbox AoL_Text_WT_Fan45, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan46::
	msgbox AoL_Text_WT_Fan46, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan47::
	msgbox AoL_Text_WT_Fan47, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan48::
	msgbox AoL_Text_WT_Fan48, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan49::
	msgbox AoL_Text_WT_Fan49, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan50::
	msgbox AoL_Text_WT_Fan50, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan51::
	msgbox AoL_Text_WT_Fan51, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan52::
	msgbox AoL_Text_WT_Fan52, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan53::
	msgbox AoL_Text_WT_Fan53, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan54::
	msgbox AoL_Text_WT_Fan54, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan55::
	msgbox AoL_Text_WT_Fan55, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan56::
	msgbox AoL_Text_WT_Fan56, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan57::
	msgbox AoL_Text_WT_Fan57, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan58::
	msgbox AoL_Text_WT_Fan58, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan59::
	msgbox AoL_Text_WT_Fan59, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan60::
	msgbox AoL_Text_WT_Fan60, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan61::
	msgbox AoL_Text_WT_Fan61, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan62::
	msgbox AoL_Text_WT_Fan62, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan63::
	msgbox AoL_Text_WT_Fan63, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan64::
	msgbox AoL_Text_WT_Fan64, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan65::
	msgbox AoL_Text_WT_Fan65, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan66::
	msgbox AoL_Text_WT_Fan66, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan67::
	msgbox AoL_Text_WT_Fan67, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan68::
	msgbox AoL_Text_WT_Fan68, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan69::
	msgbox AoL_Text_WT_Fan69, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan70::
	msgbox AoL_Text_WT_Fan70, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan71::
	msgbox AoL_Text_WT_Fan71, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest72::
	msgbox AoL_Text_WT_Guest72, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest73::
	msgbox AoL_Text_WT_Guest73, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest74::
	msgbox AoL_Text_WT_Guest74, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest75::
	msgbox AoL_Text_WT_Guest75, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan76::
	msgbox AoL_Text_WT_Fan76, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan77::
	msgbox AoL_Text_WT_Fan77, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest78::
	msgbox AoL_Text_WT_Guest78, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest79::
	msgbox AoL_Text_WT_Guest79, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest80::
	msgbox AoL_Text_WT_Guest80, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest81::
	msgbox AoL_Text_WT_Guest81, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan82::
	msgbox AoL_Text_WT_Fan82, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan83::
	msgbox AoL_Text_WT_Fan83, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan84::
	msgbox AoL_Text_WT_Fan84, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan85::
	msgbox AoL_Text_WT_Fan85, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest86::
	msgbox AoL_Text_WT_Guest86, MSGBOX_NPC
	end

AoL_EventScript_WT_Guest87::
	msgbox AoL_Text_WT_Guest87, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan88::
	msgbox AoL_Text_WT_Fan88, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan89::
	msgbox AoL_Text_WT_Fan89, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan90::
	msgbox AoL_Text_WT_Fan90, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan91::
	msgbox AoL_Text_WT_Fan91, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan92::
	msgbox AoL_Text_WT_Fan92, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan93::
	msgbox AoL_Text_WT_Fan93, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan94::
	msgbox AoL_Text_WT_Fan94, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan95::
	msgbox AoL_Text_WT_Fan95, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan96::
	msgbox AoL_Text_WT_Fan96, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan97::
	msgbox AoL_Text_WT_Fan97, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan98::
	msgbox AoL_Text_WT_Fan98, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan99::
	msgbox AoL_Text_WT_Fan99, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan100::
	msgbox AoL_Text_WT_Fan100, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan101::
	msgbox AoL_Text_WT_Fan101, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan102::
	msgbox AoL_Text_WT_Fan102, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan103::
	msgbox AoL_Text_WT_Fan103, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan104::
	msgbox AoL_Text_WT_Fan104, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan105::
	msgbox AoL_Text_WT_Fan105, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan106::
	msgbox AoL_Text_WT_Fan106, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan107::
	msgbox AoL_Text_WT_Fan107, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan108::
	msgbox AoL_Text_WT_Fan108, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan109::
	msgbox AoL_Text_WT_Fan109, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan110::
	msgbox AoL_Text_WT_Fan110, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan111::
	msgbox AoL_Text_WT_Fan111, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan112::
	msgbox AoL_Text_WT_Fan112, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan113::
	msgbox AoL_Text_WT_Fan113, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan114::
	msgbox AoL_Text_WT_Fan114, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan115::
	msgbox AoL_Text_WT_Fan115, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan116::
	msgbox AoL_Text_WT_Fan116, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan117::
	msgbox AoL_Text_WT_Fan117, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan118::
	msgbox AoL_Text_WT_Fan118, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan119::
	msgbox AoL_Text_WT_Fan119, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan120::
	msgbox AoL_Text_WT_Fan120, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan121::
	msgbox AoL_Text_WT_Fan121, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan122::
	msgbox AoL_Text_WT_Fan122, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan123::
	msgbox AoL_Text_WT_Fan123, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan124::
	msgbox AoL_Text_WT_Fan124, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan125::
	msgbox AoL_Text_WT_Fan125, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan126::
	msgbox AoL_Text_WT_Fan126, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan127::
	msgbox AoL_Text_WT_Fan127, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan128::
	msgbox AoL_Text_WT_Fan128, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan129::
	msgbox AoL_Text_WT_Fan129, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan130::
	msgbox AoL_Text_WT_Fan130, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan131::
	msgbox AoL_Text_WT_Fan131, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan132::
	msgbox AoL_Text_WT_Fan132, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan133::
	msgbox AoL_Text_WT_Fan133, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan134::
	msgbox AoL_Text_WT_Fan134, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan135::
	msgbox AoL_Text_WT_Fan135, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan136::
	msgbox AoL_Text_WT_Fan136, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan137::
	msgbox AoL_Text_WT_Fan137, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan138::
	msgbox AoL_Text_WT_Fan138, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan139::
	msgbox AoL_Text_WT_Fan139, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan140::
	msgbox AoL_Text_WT_Fan140, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan141::
	msgbox AoL_Text_WT_Fan141, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan142::
	msgbox AoL_Text_WT_Fan142, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan143::
	msgbox AoL_Text_WT_Fan143, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan144::
	msgbox AoL_Text_WT_Fan144, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan145::
	msgbox AoL_Text_WT_Fan145, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan146::
	msgbox AoL_Text_WT_Fan146, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan147::
	msgbox AoL_Text_WT_Fan147, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan148::
	msgbox AoL_Text_WT_Fan148, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan149::
	msgbox AoL_Text_WT_Fan149, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan150::
	msgbox AoL_Text_WT_Fan150, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan151::
	msgbox AoL_Text_WT_Fan151, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan152::
	msgbox AoL_Text_WT_Fan152, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan153::
	msgbox AoL_Text_WT_Fan153, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan154::
	msgbox AoL_Text_WT_Fan154, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan155::
	msgbox AoL_Text_WT_Fan155, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan156::
	msgbox AoL_Text_WT_Fan156, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan157::
	msgbox AoL_Text_WT_Fan157, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan158::
	msgbox AoL_Text_WT_Fan158, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan159::
	msgbox AoL_Text_WT_Fan159, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan160::
	msgbox AoL_Text_WT_Fan160, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan161::
	msgbox AoL_Text_WT_Fan161, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan162::
	msgbox AoL_Text_WT_Fan162, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan163::
	msgbox AoL_Text_WT_Fan163, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan164::
	msgbox AoL_Text_WT_Fan164, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan165::
	msgbox AoL_Text_WT_Fan165, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan166::
	msgbox AoL_Text_WT_Fan166, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan167::
	msgbox AoL_Text_WT_Fan167, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan168::
	msgbox AoL_Text_WT_Fan168, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan169::
	msgbox AoL_Text_WT_Fan169, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan170::
	msgbox AoL_Text_WT_Fan170, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan171::
	msgbox AoL_Text_WT_Fan171, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan172::
	msgbox AoL_Text_WT_Fan172, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan173::
	msgbox AoL_Text_WT_Fan173, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan174::
	msgbox AoL_Text_WT_Fan174, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan175::
	msgbox AoL_Text_WT_Fan175, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan176::
	msgbox AoL_Text_WT_Fan176, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan177::
	msgbox AoL_Text_WT_Fan177, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan178::
	msgbox AoL_Text_WT_Fan178, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan179::
	msgbox AoL_Text_WT_Fan179, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan180::
	msgbox AoL_Text_WT_Fan180, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan181::
	msgbox AoL_Text_WT_Fan181, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan182::
	msgbox AoL_Text_WT_Fan182, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan183::
	msgbox AoL_Text_WT_Fan183, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan184::
	msgbox AoL_Text_WT_Fan184, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan185::
	msgbox AoL_Text_WT_Fan185, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan186::
	msgbox AoL_Text_WT_Fan186, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan187::
	msgbox AoL_Text_WT_Fan187, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan188::
	msgbox AoL_Text_WT_Fan188, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan189::
	msgbox AoL_Text_WT_Fan189, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan190::
	msgbox AoL_Text_WT_Fan190, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan191::
	msgbox AoL_Text_WT_Fan191, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan192::
	msgbox AoL_Text_WT_Fan192, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan193::
	msgbox AoL_Text_WT_Fan193, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan194::
	msgbox AoL_Text_WT_Fan194, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan195::
	msgbox AoL_Text_WT_Fan195, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan196::
	msgbox AoL_Text_WT_Fan196, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan197::
	msgbox AoL_Text_WT_Fan197, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan198::
	msgbox AoL_Text_WT_Fan198, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan199::
	msgbox AoL_Text_WT_Fan199, MSGBOX_NPC
	end

AoL_EventScript_WT_Fan200::
	msgbox AoL_Text_WT_Fan200, MSGBOX_NPC
	end

AoL_Text_WT_Guest1::
	.string "Roxanne: Out in Round 4. I'm\n"
	.string "treating it as a lesson.$"

AoL_Text_WT_Guest2::
	.string "Wattson: Wahahaha! Knocked out and\n"
	.string "I've never had more fun!$"

AoL_Text_WT_Guest3::
	.string "Flannery: I burned too bright too\n"
	.string "early. Next time!$"

AoL_Text_WT_Guest4::
	.string "Norman: Steven would be proud of\n"
	.string "this. Battle well.$"

AoL_Text_WT_Guest5::
	.string "Brock: Rock-solid field this year.\n"
	.string "I went out in Round 5.$"

AoL_Text_WT_Guest6::
	.string "Misty: Don't look at me like that.\n"
	.string "Round 5 is respectable!$"

AoL_Text_WT_Guest7::
	.string "Prof. Birch: So many Pokémon from so\n"
	.string "many regions! I can't stop taking\l"
	.string "notes.$"

AoL_Text_WT_Fan8::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan9::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan10::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan11::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan12::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan13::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan14::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan15::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan16::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan17::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan18::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan19::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan20::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan21::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan22::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan23::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan24::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan25::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan26::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan27::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan28::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan29::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan30::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan31::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan32::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan33::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan34::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan35::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Guest36::
	.string "Brawly: Big wave of Trainers, huh?\n"
	.string "I wiped out in Round 3.$"

AoL_Text_WT_Guest37::
	.string "Winona: The winds weren't with me\n"
	.string "today. Fly high for both of us.$"

AoL_Text_WT_Guest38::
	.string "Juan: A tournament with real\n"
	.string "elegance. Steven had taste.$"

AoL_Text_WT_Guest39::
	.string "Lt. Surge: Whoa! You're still in?\n"
	.string "Give 'em a shock, kid!$"

AoL_Text_WT_Guest40::
	.string "Erika: I dozed off before my match.\n"
	.string "Perhaps that is why I lost.$"

AoL_Text_WT_Guest41::
	.string "Sidney: Elite Four and I still got\n"
	.string "bounced. I like this tournament!$"

AoL_Text_WT_Guest42::
	.string "Prof. Oak: Every region on one\n"
	.string "field. I never thought I'd see it.$"

AoL_Text_WT_Fan43::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan44::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan45::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan46::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan47::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan48::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan49::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan50::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan51::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan52::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan53::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan54::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan55::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan56::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan57::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan58::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan59::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan60::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan61::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan62::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan63::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan64::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan65::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan66::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan67::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan68::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan69::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan70::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan71::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Guest72::
	.string "Barry: I'm in Round 1! Lucas and I\n"
	.string "used to race each other all round\l"
	.string "Twinleaf. This time I'm winning!$"

AoL_Text_WT_Guest73::
	.string "Silver: …I'm not here to make\n"
	.string "friends. I'm here to win.$"

AoL_Text_WT_Guest74::
	.string "Paul: Don't waste my time. If you're\n"
	.string "weak, lose early.$"

AoL_Text_WT_Guest75::
	.string "Tobias: I look forward to seeing how\n"
	.string "far you can go.$"

AoL_Text_WT_Fan76::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan77::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Guest78::
	.string "Blue: The Palace rounds? This is\n"
	.string "where the real Trainers are.$"

AoL_Text_WT_Guest79::
	.string "Gold: If we meet in there, don't\n"
	.string "hold back. I won't!$"

AoL_Text_WT_Guest80::
	.string "Brendan: He'd have loved this.\n"
	.string "Every bit of it.$"

AoL_Text_WT_Guest81::
	.string "Lucas: I've been taking notes on\n"
	.string "everyone. You're hard to predict.$"

AoL_Text_WT_Fan82::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan83::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan84::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan85::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Guest86::
	.string "Ash: The last four! I knew you'd\n"
	.string "make it. Let's give them a battle!$"

AoL_Text_WT_Guest87::
	.string "Red: ………$"

AoL_Text_WT_Fan88::
	.string "My grandson's cheering for the boy\n"
	.string "with the Pikachu.\p"
	.string "I'm cheering for you, dear.$"

AoL_Text_WT_Fan89::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan90::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan91::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan92::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan93::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan94::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan95::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan96::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan97::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan98::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan99::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan100::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan101::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan102::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan103::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan104::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan105::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan106::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan107::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan108::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan109::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan110::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan111::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan112::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan113::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan114::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan115::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan116::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan117::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan118::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan119::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan120::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan121::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan122::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan123::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan124::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan125::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan126::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan127::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan128::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan129::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan130::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan131::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan132::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan133::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan134::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan135::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan136::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan137::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan138::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan139::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan140::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan141::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan142::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan143::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan144::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan145::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan146::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan147::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan148::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan149::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan150::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan151::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan152::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan153::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan154::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan155::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan156::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan157::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan158::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan159::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan160::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan161::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan162::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan163::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan164::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan165::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan166::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan167::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan168::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan169::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan170::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan171::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan172::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan173::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan174::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan175::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan176::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan177::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan178::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan179::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan180::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan181::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan182::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan183::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan184::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan185::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan186::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan187::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan188::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan189::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan190::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan191::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan192::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan193::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan194::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan195::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan196::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

AoL_Text_WT_Fan197::
	.string "I'm here for the Gym Leaders.\n"
	.string "Four regions' worth of Gym Leaders in\l"
	.string "one place!$"

AoL_Text_WT_Fan198::
	.string "That kid with the Pikachu keeps\n"
	.string "winning. The crowd loves him.$"

AoL_Text_WT_Fan199::
	.string "Every match they announce, I hold\n"
	.string "my breath. What a tournament!$"

AoL_Text_WT_Fan200::
	.string "I came all the way from Johto for\n"
	.string "this. Worth every hour on the boat.$"

@ The trophy on display in your bedroom once you are WORLD CHAMPION.
AoL_EventScript_BedroomTrophySetup::
	setflag FLAG_AOL_HIDE_TROPHY
	goto_if_unset FLAG_AOL_WORLD_CHAMPION, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_TROPHY
	return

AoL_EventScript_BedroomTrophy::
	msgbox AoL_Text_BedroomTrophy, MSGBOX_SIGN
	end

AoL_Text_BedroomTrophy::
	.string "World Tournament\n"
	.string "{PLAYER}, the first World Champion\p"
	.string "Held in memory of Steven Stone.$"
