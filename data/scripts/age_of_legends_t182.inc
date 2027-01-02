@ ---------------------------------------------------------------- test 182: Mew on the loose, Red one step behind
@ (design note)
@ and at least 1 scene of red looking for it in each region". His picks: both (a "Red just misses it" scene in each
@ region plus an extra fly-by); Johto at the Ilex shrine, where "Mew could be playing with celebi"; Hoenn on the sea
@ route to Mossdeep (Route 124); Sinnoh in Route 210's fog. The old quick sightings count as the extra fly-bys in
@ Johto (Route 29) and Hoenn (Petalburg Woods); Sinnoh gets a new one in Eterna Forest.
@ Everyone in these scenes is put on the map just for the scene (special AoL_CameoSpawn, src/aol_cameo.c).
@ Mew is free from the Pokemon Mansion until Red finally finds it on Cinnabar at the start of the war (test 181).

@ (The aol_cameo and aol_fly macros are at the top of age_of_legends_t181.inc.)
@ Test 183: Red arrives on the new flying Charizard (OBJ_EVENT_GFX_AOL_RED_CHARIZARD_FLY, special AoL_CameoFly):
@ a high pass over you, a turn and a swoop down. On land (Ilex, Route 210) Charizard touches down and Red gets off to
@ talk (test 184); at sea he hovers beside you and talks from its back.

@ ================================================================ JOHTO: Mew and Celebi at the Ilex shrine
@ Called from AoL_EventScript_IlexShrineAuto (age_of_legends_johto.inc) when you walk past the shrine (31-33, 38).
@ The shrine is (32,36); you end up below it at (32,37). Mew is already there, playing, when you come along.
AoL_EventScript_IlexMewAuto::
	lockall
	aol_cameo AOL_GFX_MEW, LOCALID_CAMEO_MEW, 33, 36, DIR_WEST, 5
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	applymovement LOCALID_CAMEO_MEW, AoL_Movement_IlexMewPlays
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	waitmoncry
	@ up to the shrine, the way Celebi's scene always takes you
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 31, AoL_EventScript_IlexAutoFromLeft
	call_if_eq VAR_0x8004, 33, AoL_EventScript_IlexAutoFromRight
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
	goto_if_set FLAG_AOL_CELEBI_ROAMING, AoL_EventScript_IlexMewAlone
	@ Mew bumps the shrine and Celebi comes out to play
	applymovement LOCALID_CAMEO_MEW, AoL_Movement_IlexMewBumps
	waitmovement 0
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 2
	special ShakeCamera
	waitstate
	playse SE_M_HEAL_BELL
	setobjectxyperm LOCALID_AOL_ILEX_CELEBI, 32, 36
	addobject LOCALID_AOL_ILEX_CELEBI
	setobjectxy LOCALID_AOL_ILEX_CELEBI, 32, 36
	waitse
	playmoncry SPECIES_CELEBI, CRY_MODE_NORMAL
	waitmoncry
	@ tag: round and round you, Mew a step behind Celebi
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	applymovement LOCALID_AOL_ILEX_CELEBI, AoL_Movement_IlexCelebiLoop
	applymovement LOCALID_CAMEO_MEW, AoL_Movement_IlexMewChase
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_IlexPlayerWatches
	waitmovement 0
	waitmoncry
	applymovement LOCALID_AOL_ILEX_CELEBI, AoL_Movement_IlexCelebiLoop
	applymovement LOCALID_CAMEO_MEW, AoL_Movement_IlexMewChase
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_IlexPlayerWatches
	waitmovement 0
	msgbox AoL_Text_IlexCelebi, MSGBOX_DEFAULT
	closemessage
	@ Celebi is gone in a flash, and Mew goes after it
	playmoncry SPECIES_CELEBI, CRY_MODE_NORMAL
	applymovement LOCALID_AOL_ILEX_CELEBI, AoL_Movement_IlexCelebiRise
	waitmovement 0
	playse SE_M_TELEPORT
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_ILEX_CELEBI
	fadescreenswapbuffers FADE_FROM_WHITE
	waitmoncry
	setflag FLAG_AOL_CELEBI_ROAMING
	applymovement LOCALID_CAMEO_MEW, AoL_Movement_IlexMewLooks
	waitmovement 0
	goto AoL_EventScript_IlexMewLeaves

@ Celebi's already roaming (it left the shrine some other time): Mew is playing on its own
AoL_EventScript_IlexMewAlone:
	applymovement LOCALID_CAMEO_MEW, AoL_Movement_IlexMewBumps
	waitmovement 0
	delay 16
	applymovement LOCALID_CAMEO_MEW, AoL_Movement_IlexMewSeesYou
	waitmovement 0
AoL_EventScript_IlexMewLeaves:
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	aol_cameo_sparkles LOCALID_CAMEO_MEW, 8, 0, 0, 1, 16, 40, 2
	applymovement LOCALID_CAMEO_MEW, AoL_Movement_IlexMewOff
	waitmovement 0
	aol_cameo_out LOCALID_CAMEO_MEW
	waitmoncry
	delay 40
	@ Red, a moment too late: over the trees, round, and down beside you
	playmoncry SPECIES_CHARIZARD, CRY_MODE_ENCOUNTER
	aol_cameo OBJ_EVENT_GFX_AOL_RED_CHARIZARD_FLY, LOCALID_CAMEO_RED, 29, 37, DIR_WEST, 7
	aol_fly LOCALID_CAMEO_RED, 200, -84, -200, -70, 60
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	delay 20
	aol_fly LOCALID_CAMEO_RED, -200, -76, 0, 16, 76, 1
	@ test 184: Charizard touches down and Red gets off
	playse SE_M_DOUBLE_TEAM
	aol_cameo_burst LOCALID_CAMEO_RED, 8, 12, 7
	aol_cameo_out LOCALID_CAMEO_RED
	aol_cameo AOL_GFX_CHARIZARD, LOCALID_CAMEO_ZARD, 29, 37, DIR_EAST, 4
	aol_cameo OBJ_EVENT_GFX_RED, LOCALID_CAMEO_RED, 29, 37, DIR_EAST, 12
	waitmoncry
	delay 12
	applymovement LOCALID_CAMEO_RED, AoL_Movement_CameoRedOffRight
	waitmovement 0
	applymovement LOCALID_CAMEO_RED, AoL_Movement_CameoRedLooksAround
	waitmovement 0
	msgbox AoL_Text_IlexRed1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMEO_RED, Common_Movement_FaceRight
	waitmovement 0
	delay 20
	msgbox AoL_Text_IlexRed2, MSGBOX_DEFAULT
	closemessage
	@ back on, and away
	applymovement LOCALID_CAMEO_RED, AoL_Movement_CameoRedOnLeft
	waitmovement 0
	playmoncry SPECIES_CHARIZARD, CRY_MODE_NORMAL
	aol_cameo_out LOCALID_CAMEO_RED
	aol_cameo_out LOCALID_CAMEO_ZARD
	aol_cameo OBJ_EVENT_GFX_AOL_RED_CHARIZARD_FLY, LOCALID_CAMEO_RED, 29, 37, DIR_EAST, 5
	aol_fly LOCALID_CAMEO_RED, 0, 16, 0, -14, 30, 3
	aol_fly LOCALID_CAMEO_RED, 0, -14, 240, -104, 64, 2
	aol_cameo_out LOCALID_CAMEO_RED
	waitmoncry
	setflag FLAG_AOL_RED_MISSED_MEW_JOHTO
	setflag FLAG_AOL_MEW_SEEN_ILEX   @ the old quick sighting at the north exit: Mew's just been and gone
	releaseall
	end

@ Red gets down off Charizard and comes over; later, back and up onto it
AoL_Movement_CameoRedOffRight:
	jump_right
	walk_right
	step_end
AoL_Movement_CameoRedOnLeft:
	walk_left
	jump_left
	face_right
	step_end
AoL_Movement_CameoRedOffDown:
	jump_down
	walk_down
	face_up
	step_end
AoL_Movement_CameoRedOnUp:
	walk_up
	jump_up
	face_down
	step_end
AoL_Movement_CameoRedLooksAround:
	face_up
	delay_16
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	step_end

@ round the shrine, then hovering beside it
AoL_Movement_IlexMewPlays:
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_right
	walk_fast_right
	face_left
	step_end
AoL_Movement_IlexMewBumps:
	jump_in_place_left
	face_left
	step_end
@ from (33,36), one step behind Celebi's loop round you
AoL_Movement_IlexMewChase:
	delay_16
	walk_left
	walk_left
	walk_down
	walk_down
	walk_right
	walk_right
	walk_up
	walk_up
	face_left
	step_end
AoL_Movement_IlexMewLooks:
	face_up
	delay_8
	face_down
	delay_16
	step_end
AoL_Movement_IlexMewSeesYou:
	face_down
	emote_exclamation_mark
	step_end
@ after Celebi: up past the shrine and off into the trees
AoL_Movement_IlexMewOff:
	jump_in_place_down
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_up
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

AoL_Text_IlexRed1:
	.string "Red: …\p"
	.string "…It was here. Just now.\p"
	.string "{PLAYER}. …You saw it, didn't you? Mew.\p"
	.string "Playing tag with Celebi. …Of course it\n"
	.string "was.$"
AoL_Text_IlexRed2:
	.string "Red: I've been following it since\n"
	.string "Cinnabar.\p"
	.string "It isn't running from me. It just won't\n"
	.string "sit still. Everything is a game to it.\p"
	.string "…I'm not trying to catch it.\p"
	.string "Giovanni still has Mewtwo. You saw what\n"
	.string "that armor does to it.\p"
	.string "Mewtwo was made from Mew. If anything\n"
	.string "in this world can reach it, Mew can.\p"
	.string "So I keep looking.\p"
	.string "…Missed it again.\p"
	.string "If you see it before I do, {PLAYER}… tell\n"
	.string "it I only want to talk.$"

@ ================================================================ HOENN: the sea route to Mossdeep (Route 124)
@ The first time you're surfing a little way out from Lilycove (FourRegions_GetPendingStoryScript).
@ Mew skims in low over the water, plays round you, and races off east; Red flies in behind you on Charizard.
AoL_EventScript_MewRoute124::
	lockall
	setflag FLAG_AOL_RED_MISSED_MEW_HOENN
	delay 20
	aol_cameo AOL_GFX_MEW, LOCALID_CAMEO_MEW, 3, -7, DIR_SOUTH, 1
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	applymovement LOCALID_CAMEO_MEW, AoL_Movement_SeaMewIn
	waitmovement 0
	waitmoncry
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_CAMEO_MEW, AoL_Movement_SeaMewLoop
	waitmovement 0
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	aol_cameo_burst LOCALID_CAMEO_MEW, 8, 8, 5
	applymovement LOCALID_CAMEO_MEW, AoL_Movement_SeaMewDive
	waitmovement 0
	waitmoncry
	applymovement LOCALID_CAMEO_MEW, AoL_Movement_SeaMewOff
	waitmovement 0
	aol_cameo_out LOCALID_CAMEO_MEW
	delay 40
	@ Red, flying in low behind you, a moment too late
	playmoncry SPECIES_CHARIZARD, CRY_MODE_ENCOUNTER
	aol_cameo OBJ_EVENT_GFX_AOL_RED_CHARIZARD_FLY, LOCALID_CAMEO_RED, -3, -1, DIR_EAST, 3
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	aol_fly LOCALID_CAMEO_RED, -210, -70, 0, 2, 90, 5
	waitmoncry
	msgbox AoL_Text_SeaRed1, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_SeaRed2, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_CHARIZARD, CRY_MODE_NORMAL
	aol_fly LOCALID_CAMEO_RED, 0, 2, 0, -12, 24, 3
	aol_fly LOCALID_CAMEO_RED, 0, -12, 250, -60, 60, 2
	aol_cameo_out LOCALID_CAMEO_RED
	waitmoncry
	releaseall
	end

@ down out of the sky to skim the water ahead of you
AoL_Movement_SeaMewIn:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	face_left
	step_end
@ a lap round you, low over the water
AoL_Movement_SeaMewLoop:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	face_left
	step_end
AoL_Movement_SeaMewDive:
	jump_in_place_left
	jump_in_place_left
	face_right
	step_end
AoL_Movement_SeaMewOff:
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
AoL_Text_SeaRed1:
	.string "Red: …{PLAYER}.\p"
	.string "You saw it. Just now. …Which way?$"
AoL_Text_SeaRed2:
	.string "Red: …East. Out over open water.\p"
	.string "A forest in Johto. Now the sea in Hoenn.\n"
	.string "It never stays anywhere.\p"
	.string "…It's enjoying this.\p"
	.string "You've met Magma and Aqua by now. They\n"
	.string "answer to Giovanni. He's the one making\l"
	.string "them work together.\p"
	.string "He's after more than Plates. He wants\n"
	.string "the Pokémon that made the land and the\l"
	.string "sea.\p"
	.string "And he still has Mewtwo.\p"
	.string "I can't beat Mewtwo, {PLAYER}. Nobody\n"
	.string "can. But Mew might get through to it.\p"
	.string "…Always one step ahead of me.\p"
	.string "Watch yourself out here.$"

@ ================================================================ SINNOH: Route 210's fog
@ The first time you blow away the fog over Route 210's narrows (AoL_EventScript_FogWallClear,
@ age_of_legends_hm.inc). Mew is in the fog: as it rolls back there it is, playing. Then Red lands.
AoL_EventScript_MewFogPrep::
	aol_cameo AOL_GFX_MEW, LOCALID_CAMEO_MEW, 0, -5, DIR_WEST, 1
	return

AoL_EventScript_MewFogScene::
	setflag FLAG_AOL_RED_MISSED_MEW_SINNOH
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	aol_cameo_sparkles LOCALID_CAMEO_MEW, 8, 0, 0, 1, 20, 60, 2
	applymovement LOCALID_CAMEO_MEW, AoL_Movement_FogMewSpins
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	waitmoncry
	delay 16
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	applymovement LOCALID_CAMEO_MEW, AoL_Movement_FogMewOff
	waitmovement 0
	aol_cameo_out LOCALID_CAMEO_MEW
	waitmoncry
	delay 40
	@ Red, out of what's left of the fog: over you, round, and down just ahead
	playmoncry SPECIES_CHARIZARD, CRY_MODE_ENCOUNTER
	aol_cameo OBJ_EVENT_GFX_AOL_RED_CHARIZARD_FLY, LOCALID_CAMEO_RED, 0, -3, DIR_WEST, 3
	aol_fly LOCALID_CAMEO_RED, 200, -80, -200, -64, 60
	delay 20
	aol_fly LOCALID_CAMEO_RED, -200, -70, 0, 16, 76, 1
	@ test 184: Charizard touches down and Red gets off; he looks up the route the way Mew went
	playse SE_M_DOUBLE_TEAM
	aol_cameo_burst LOCALID_CAMEO_RED, 8, 12, 7
	aol_cameo_out LOCALID_CAMEO_RED
	aol_cameo AOL_GFX_CHARIZARD, LOCALID_CAMEO_ZARD, 0, -3, DIR_SOUTH
	aol_cameo OBJ_EVENT_GFX_RED, LOCALID_CAMEO_RED, 0, -3, DIR_SOUTH, 8
	waitmoncry
	delay 12
	applymovement LOCALID_CAMEO_RED, AoL_Movement_CameoRedOffDown
	waitmovement 0
	delay 30
	msgbox AoL_Text_FogRed1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMEO_RED, Common_Movement_FaceDown
	waitmovement 0
	delay 20
	msgbox AoL_Text_FogRed2, MSGBOX_DEFAULT
	closemessage
	@ back on, and away after it
	applymovement LOCALID_CAMEO_RED, AoL_Movement_CameoRedOnUp
	waitmovement 0
	playmoncry SPECIES_CHARIZARD, CRY_MODE_NORMAL
	aol_cameo_out LOCALID_CAMEO_RED
	aol_cameo_out LOCALID_CAMEO_ZARD
	aol_cameo OBJ_EVENT_GFX_AOL_RED_CHARIZARD_FLY, LOCALID_CAMEO_RED, 0, -3, DIR_WEST, 1
	aol_fly LOCALID_CAMEO_RED, 0, 16, 0, -14, 30, 3
	aol_fly LOCALID_CAMEO_RED, 0, -14, -40, -150, 70, 2
	aol_cameo_out LOCALID_CAMEO_RED
	waitmoncry
	return

AoL_Movement_FogMewSpins:
	face_down
	delay_8
	face_right
	delay_8
	face_up
	delay_8
	face_left
	delay_8
	face_down
	jump_in_place_down
	step_end
@ up the route, towards Celestic and Mt. Coronet
AoL_Movement_FogMewOff:
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

AoL_Text_FogRed1:
	.string "Red: …\p"
	.string "…The fog was hiding it.\p"
	.string "It went up the route. Towards Mt.\n"
	.string "Coronet.$"
AoL_Text_FogRed2:
	.string "Red: {PLAYER}. …Three regions now.\p"
	.string "Johto. Hoenn. Sinnoh. It's always gone\n"
	.string "before I land.\p"
	.string "But this is different. It isn't playing\n"
	.string "any more.\p"
	.string "It keeps turning to look at that\n"
	.string "mountain. Something up there is pulling\l"
	.string "at it.\p"
	.string "…Mewtwo, maybe. Giovanni's people are\n"
	.string "all over Sinnoh.\p"
	.string "Whatever he's building, I think it ends\n"
	.string "up there.\p"
	.string "…Still too slow.\p"
	.string "I'll find it. I have to.\p"
	.string "You keep going, {PLAYER}. Don't wait for\n"
	.string "me.$"

@ ================================================================ SINNOH: Mew flies by in Eterna Forest
@ The first time you're up the path from Route 205, where the forest opens out (FourRegions_GetPendingStoryScript).
AoL_EventScript_MewEterna::
	lockall
	setflag FLAG_AOL_MEW_SEEN_ETERNA
	delay 16
	aol_cameo AOL_GFX_MEW, LOCALID_CAMEO_MEW, -8, -1, DIR_EAST, 1
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	applymovement LOCALID_CAMEO_MEW, AoL_Movement_EternaMewAcross
	waitmovement 0
	waitmoncry
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_CAMEO_MEW, AoL_Movement_EternaMewPlays
	waitmovement 0
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	aol_cameo_sparkles LOCALID_CAMEO_MEW, 8, 0, 0, 1, 16, 40, 2
	delay 30
	applymovement LOCALID_CAMEO_MEW, AoL_Movement_EternaMewOff
	waitmovement 0
	aol_cameo_out LOCALID_CAMEO_MEW
	waitmoncry
	delay 20
	releaseall
	end

AoL_Movement_EternaMewAcross:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_right
	walk_right
	face_down
	step_end
@ a lap round you, then it stops in front of you and looks at you
AoL_Movement_EternaMewPlays:
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_left
	face_down
	jump_in_place_down
	step_end
AoL_Movement_EternaMewOff:
	walk_fast_up
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end
