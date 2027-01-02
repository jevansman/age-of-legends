@ ===================================================================== JESSIE, JAMES and MEOWTH (test 118)
@ (design note)
@ game even events with other teams to should have them pop in to as they are scouts for team rocket and travel
@ around and get info for the boss not only about ash and the player. infact in this world they dont even care about
@ pikachu theyre just team rocket grunts with the personalities of jessie and james and meowth from the show."
@ Picks: all four regions; they battle you sometimes (a double); a mix of being caught spying and only being glimpsed
@ radioing GIOVANNI; MEOWTH talks; their teams follow the show region by region.
@ The motto is our own (only "Prepare for trouble" / "make it double" from the show).
@ Objects use FLAG_AOL_HIDE_SCOUTS (set on every map load) and only appear through addobject.

	.macro aol_scouts_motto
	msgbox AoL_Text_ScoutsMotto, MSGBOX_DEFAULT
	.endm

@ ------------------------------------------------------------------ KANTO: ROUTE 4, by MT. MOON (first meeting)
@ Test 121: they don't know you or ASH yet. They're leading TEAM ROCKET's MT. MOON
@ job (the PIXIE PLATE the CLEFAIRY guard) and run out of the cave with it while ASH is talking to you. You and
@ ASH battle them together, PIKACHU blasts them off, and they keep the plate and promise to tell
@ the Boss about you two. Called from AoL_EventScript_AshMTMOON with the player at (36,7), ASH at (36,6),
@ PIKACHU at (37,6) and BROCK at (37,8).
AoL_EventScript_ScoutsRoute4::
	goto_if_set FLAG_AOL_SCOUTS_KANTO_MET, Common_EventScript_NopReturn
	msgbox AoL_Text_SR4_Voice, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	playse SE_EXIT
	@ out of the cave mouth (32,5) one after another: MEOWTH ends up right in front of you (35,7), JESSIE (34,6)
	@ and JAMES (34,8) either side of the ROUTE 4 sign
	addobject LOCALID_AOL_R4_MEOWTH
	setobjectxy LOCALID_AOL_R4_MEOWTH, 32, 5
	applymovement LOCALID_AOL_R4_MEOWTH, AoL_Movement_SR4MeowthOut
	delay 8
	addobject LOCALID_AOL_R4_JESSIE
	setobjectxy LOCALID_AOL_R4_JESSIE, 32, 5
	applymovement LOCALID_AOL_R4_JESSIE, AoL_Movement_SR4JessieOut
	delay 8
	addobject LOCALID_AOL_R4_JAMES
	setobjectxy LOCALID_AOL_R4_JAMES, 32, 5
	applymovement LOCALID_AOL_R4_JAMES, AoL_Movement_SR4JamesOut
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	applymovement LOCALID_AOL_ASH_MTMOON, Common_Movement_FaceLeft
	applymovement LOCALID_AOL_PIKACHU_KMTMOON, Common_Movement_FaceLeft
	applymovement LOCALID_AOL_BROCK_MTMOON, Common_Movement_FaceLeft
	waitmovement LOCALID_AOL_R4_JAMES
	waitmovement LOCALID_AOL_R4_MEOWTH
	@ the PIXIE PLATE itself, in JESSIE's hands while they gloat over it
	aol_plate_inhands AOL_PLATE_ID_PIXIE, LOCALID_AOL_R4_JESSIE
	msgbox AoL_Text_SR4_Plate, MSGBOX_DEFAULT
	aol_plate_pocket
	aol_scouts_motto
	msgbox AoL_Text_SR4_Mission, MSGBOX_DEFAULT
	closemessage
	@ you and ASH v JESSIE and JAMES
	setfollowernpc LOCALID_AOL_ASH_MTMOON, FNPC_ALL_LAND, 0, PARTNER_AOL_ASH_KANTO
	trainerbattle_two_trainers_sn TRAINER_JOHTO_AOL_JESSIE_KANTO, AoL_Text_SR4_JessieDefeat, TRAINER_JOHTO_AOL_JAMES_KANTO, AoL_Text_SR4_JamesDefeat
	destroyfollowernpc
	addobject LOCALID_AOL_ASH_MTMOON
	setobjectxy LOCALID_AOL_ASH_MTMOON, 36, 6
	applymovement LOCALID_AOL_ASH_MTMOON, Common_Movement_FaceLeft
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_SR4_After, MSGBOX_DEFAULT
	closemessage
	@ PIKACHU's THUNDERBOLT; they blast off, plate and all
	playmoncry SPECIES_PIKACHU, CRY_MODE_ENCOUNTER
	applymovement LOCALID_AOL_PIKACHU_KMTMOON, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	playse SE_M_THUNDERBOLT
	aol_fx_bolt 34, 6, 8, 0
	aol_fx_bolt 34, 8, 8, 0
	aol_fx_bolt 35, 7, 8, 0
	aol_fx_wait
	playse SE_M_EXPLOSION
	aol_fx_burst 34, 7, 8, 0, 2
	aol_fx_shake 2, 10, 2
	aol_fx_wait
	applymovement LOCALID_AOL_R4_JESSIE, AoL_Movement_WarBlastOff
	applymovement LOCALID_AOL_R4_JAMES, AoL_Movement_WarBlastOff
	applymovement LOCALID_AOL_R4_MEOWTH, AoL_Movement_WarBlastOff
	msgbox AoL_Text_SR4_BlastOff, MSGBOX_DEFAULT
	closemessage
	waitmovement 0
	removeobject LOCALID_AOL_R4_JESSIE
	removeobject LOCALID_AOL_R4_JAMES
	removeobject LOCALID_AOL_R4_MEOWTH
	setflag FLAG_AOL_HIDE_SCOUTS
	setflag FLAG_AOL_SCOUTS_KANTO_MET
	fadedefaultbgm
	return

AoL_Movement_SR4JessieOut:
	walk_fast_down
	walk_fast_right
	walk_fast_right
	step_end

AoL_Movement_SR4JamesOut:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	step_end

AoL_Movement_SR4MeowthOut:
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	step_end

AoL_Text_SR4_Voice:
	.string "???: Move it, move it! Before those\n"
	.string "pink puffballs come after us!$"

AoL_Text_ScoutsMotto:
	.string "Jessie: Prepare for trouble!\p"
	.string "James: And make it double!\p"
	.string "Jessie: Watching from the shadows,\n"
	.string "sharp as a thorn...\p"
	.string "James: ...reporting to the Boss from\n"
	.string "dusk until morn!\p"
	.string "Jessie: Jessie!\p"
	.string "James: James!\p"
	.string "Jessie: Team Rocket's eyes are\n"
	.string "watching, day and night!\p"
	.string "Meowth: Meowth, that's right!$"

AoL_Text_SR4_Plate:
	.string "Jessie: Ha! One Pixie Plate, fresh\n"
	.string "out of Mt. Moon!\p"
	.string "James: Those Clefairy guarded it like\n"
	.string "their lives depended on it…\p"
	.string "Meowth: And now it's ours! Da Boss is\n"
	.string "gonna give us a big fat raise!\p"
	.string "Jessie: …Hm? And who are you\n"
	.string "supposed to be?\p"
	.string "Ash: That Plate belongs to the\n"
	.string "Clefairy! Give it back!\p"
	.string "James: Give it back? Did you hear\n"
	.string "that, Jessie?\p"
	.string "Jessie: Kids these days. No manners\n"
	.string "at all. Allow us to introduce\l"
	.string "ourselves…$"

AoL_Text_SR4_Mission:
	.string "Ash: Team Rocket? So you two are the\n"
	.string "ones in charge down there!\p"
	.string "Jessie: This whole mission is ours,\n"
	.string "and nobody spoils it. Least of all\l"
	.string "two brats who've never been heard of.\p"
	.string "Ash: {PLAYER}, let's take them on\n"
	.string "together! Pikachu, I choose you!$"

AoL_Text_SR4_JessieDefeat:
	.string "Jessie: How dare you!$"

AoL_Text_SR4_JamesDefeat:
	.string "James: Well, that didn't go to plan…$"

AoL_Text_SR4_After:
	.string "Jessie: Beaten… by a couple of\n"
	.string "brats?!\p"
	.string "James: Jessie, the Plate! We still\n"
	.string "have the Plate!\p"
	.string "Meowth: Den let's scram while we're\n"
	.string "ahead!\p"
	.string "Ash: Oh no you don't!\n"
	.string "Pikachu, Thunderbolt!$"

AoL_Text_SR4_BlastOff:
	.string "Jessie: The Boss is going to hear all\n"
	.string "about you two twerps!\p"
	.string "Jessie, James and Meowth: Team\n"
	.string "Rocket's blasting off agaaaain!\p"
	.string "Meowth: …but we still got da\n"
	.string "plaaaaate!$"

@ ------------------------------------------------------------------ SINNOH: VEILSTONE, the GALACTIC HQ door
@ (design note)
@ battle through this part with another character from our story"; then "2 but make it so dawn and brock split up
@ with us to do someting else and me and ash go do this together to give dawn and brock an excuse to not be there".
@ After LAKE ACUITY, walking up to the locked HQ door: ASH, PIKACHU, DAWN and BROCK catch you up; JESSIE, JAMES and
@ MEOWTH are caught with GALACTIC's storage key; you and ASH battle them; PIKACHU blasts them off and they drop the
@ key; DAWN and BROCK go to tell ROWAN; ASH waits for you in the warehouse (AoL_EventScript_WHRaid).
AoL_EventScript_VeilRockets::
	lockall
	msgbox VeilstoneCity_Text_SNHQLocked, MSGBOX_DEFAULT
	closemessage
	sn_walkto OBJ_EVENT_ID_PLAYER, 41, 16, SN_SPEED_NORMAL, DIR_SOUTH, 0, 0
	waitmovement OBJ_EVENT_ID_PLAYER
	@ (every walker gets a fixed movement afterwards, so it lets go of the shared path buffer it walked from)
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_VR_AshCall, MSGBOX_DEFAULT
	closemessage
	@ Age of Legends playtest fix: the four stay hidden on map load (they used to stand on the plaza stairs and
	@ block the only way up to this door); show them just for the scene.
	clearflag FLAG_AOL_HIDE_VEIL_FRIENDS
	addobject LOCALID_AOL_VEIL_DAWN
	addobject LOCALID_AOL_VEIL_ASH
	addobject LOCALID_AOL_VEIL_PIKACHU
	sn_walkto LOCALID_AOL_VEIL_ASH, 41, 17, SN_SPEED_FAST, DIR_NORTH, 0, 0
	sn_walkto LOCALID_AOL_VEIL_PIKACHU, 42, 17, SN_SPEED_FAST, DIR_NORTH, 0, 1
	sn_walkto LOCALID_AOL_VEIL_DAWN, 40, 17, SN_SPEED_FAST, DIR_NORTH, 0, 2
	@ BROCK comes up the plaza behind ASH (the stairs below are a different height, so he starts on ASH's tile)
	delay 12
	addobject LOCALID_AOL_VEIL_BROCK
	setobjectxy LOCALID_AOL_VEIL_BROCK, 47, 22
	sn_walkto LOCALID_AOL_VEIL_BROCK, 39, 17, SN_SPEED_FAST, DIR_NORTH, 0, 3
	waitmovement LOCALID_AOL_VEIL_ASH
	waitmovement LOCALID_AOL_VEIL_PIKACHU
	waitmovement LOCALID_AOL_VEIL_DAWN
	waitmovement LOCALID_AOL_VEIL_BROCK
	applymovement LOCALID_AOL_VEIL_ASH, Common_Movement_FaceUp
	applymovement LOCALID_AOL_VEIL_PIKACHU, Common_Movement_FaceUp
	applymovement LOCALID_AOL_VEIL_DAWN, Common_Movement_FaceUp
	applymovement LOCALID_AOL_VEIL_BROCK, Common_Movement_FaceUp
	waitmovement 0
	msgbox AoL_Text_VR_Talk, MSGBOX_DEFAULT
	closemessage
	@ PIKACHU hears something round the corner
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	applymovement LOCALID_AOL_VEIL_PIKACHU, Common_Movement_ExclamationMark
	waitmovement 0
	waitmoncry
	applymovement LOCALID_AOL_VEIL_PIKACHU, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	addobject LOCALID_AOL_VEIL_JESSIE
	addobject LOCALID_AOL_VEIL_JAMES
	addobject LOCALID_AOL_VEIL_MEOWTH
	aol_campan 6, -3
	msgbox AoL_Text_VR_Hiding, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_VEIL_MEOWTH, Common_Movement_FaceDown
	waitmovement 0
	applymovement LOCALID_AOL_VEIL_MEOWTH, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_VR_UhOh, MSGBOX_DEFAULT
	closemessage
	aol_camreturn
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	applymovement LOCALID_AOL_VEIL_ASH, Common_Movement_FaceRight
	applymovement LOCALID_AOL_VEIL_DAWN, Common_Movement_FaceRight
	applymovement LOCALID_AOL_VEIL_BROCK, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_VR_AshSees, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	sn_walkto LOCALID_AOL_VEIL_JESSIE, 44, 16, SN_SPEED_NORMAL, DIR_WEST, 0, 0
	sn_walkto LOCALID_AOL_VEIL_JAMES, 44, 17, SN_SPEED_NORMAL, DIR_WEST, 0, 1
	sn_walkto LOCALID_AOL_VEIL_MEOWTH, 45, 16, SN_SPEED_NORMAL, DIR_WEST, 0, 2
	waitmovement LOCALID_AOL_VEIL_JESSIE
	waitmovement LOCALID_AOL_VEIL_JAMES
	waitmovement LOCALID_AOL_VEIL_MEOWTH
	applymovement LOCALID_AOL_VEIL_JESSIE, Common_Movement_FaceLeft
	applymovement LOCALID_AOL_VEIL_JAMES, Common_Movement_FaceLeft
	applymovement LOCALID_AOL_VEIL_MEOWTH, Common_Movement_FaceLeft
	waitmovement 0
	aol_scouts_motto
	msgbox AoL_Text_VR_Business, MSGBOX_DEFAULT
	closemessage
	@ you and ASH v JESSIE and JAMES
	setfollowernpc LOCALID_AOL_VEIL_ASH, FNPC_ALL_LAND, 0, PARTNER_AOL_ASH_SINNOH
	trainerbattle_two_trainers_sn TRAINER_JOHTO_AOL_JESSIE_SINNOH, AoL_Text_VR_JessieDefeat, TRAINER_JOHTO_AOL_JAMES_SINNOH, AoL_Text_VR_JamesDefeat
	destroyfollowernpc
	addobject LOCALID_AOL_VEIL_ASH
	setobjectxy LOCALID_AOL_VEIL_ASH, 41, 17
	applymovement LOCALID_AOL_VEIL_ASH, Common_Movement_FaceRight
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_VR_AfterBattle, MSGBOX_DEFAULT
	closemessage
	@ PIKACHU's THUNDERBOLT
	playmoncry SPECIES_PIKACHU, CRY_MODE_ENCOUNTER
	applymovement LOCALID_AOL_VEIL_PIKACHU, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	playse SE_M_THUNDERBOLT
	aol_fx_bolt 44, 16, 8, 0
	aol_fx_bolt 45, 16, 8, 0
	aol_fx_wait
	playse SE_M_EXPLOSION
	aol_fx_burst 44, 16, 8, 0, 2
	aol_fx_shake 2, 10, 2
	aol_fx_wait
	applymovement LOCALID_AOL_VEIL_JESSIE, AoL_Movement_WarBlastOff
	applymovement LOCALID_AOL_VEIL_JAMES, AoL_Movement_WarBlastOff
	applymovement LOCALID_AOL_VEIL_MEOWTH, AoL_Movement_WarBlastOff
	msgbox AoL_Text_VR_KeyFalls, MSGBOX_DEFAULT
	msgbox AoL_Text_WarBlastingOff, MSGBOX_DEFAULT
	closemessage
	waitmovement 0
	removeobject LOCALID_AOL_VEIL_JESSIE
	removeobject LOCALID_AOL_VEIL_JAMES
	removeobject LOCALID_AOL_VEIL_MEOWTH
	setflag FLAG_AOL_HIDE_SCOUTS
	playse SE_SHINY
	aol_fx_sparkles 44, 10, 8, 0, 2, 0, 8, 30
	aol_fx_wait
	fadedefaultbgm
	@ the key
	playse SE_RG_BALL_CLICK
	sn_walkto LOCALID_AOL_VEIL_ASH, 43, 16, SN_SPEED_FAST, DIR_EAST, 0, 0
	waitmovement LOCALID_AOL_VEIL_ASH
	msgbox AoL_Text_VR_AshKey, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_AOL_VEIL_ASH, 42, 16, SN_SPEED_NORMAL, DIR_WEST, 0, 0
	waitmovement LOCALID_AOL_VEIL_ASH
	applymovement LOCALID_AOL_VEIL_ASH, Common_Movement_FaceLeft
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_VR_AshGiovanni, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_VR_DawnBrock, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_AOL_VEIL_DAWN, 46, 24, SN_SPEED_NORMAL, 0, 0, 0
	sn_walkto LOCALID_AOL_VEIL_BROCK, 47, 24, SN_SPEED_NORMAL, 0, 0, 1
	waitmovement LOCALID_AOL_VEIL_DAWN
	waitmovement LOCALID_AOL_VEIL_BROCK
	removeobject LOCALID_AOL_VEIL_DAWN
	removeobject LOCALID_AOL_VEIL_BROCK
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_VR_AshGo, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_AOL_VEIL_ASH, 47, 24, SN_SPEED_FAST, 0, 0, 0
	sn_walkto LOCALID_AOL_VEIL_PIKACHU, 48, 24, SN_SPEED_FAST, 0, 0, 1
	waitmovement LOCALID_AOL_VEIL_ASH
	waitmovement LOCALID_AOL_VEIL_PIKACHU
	removeobject LOCALID_AOL_VEIL_ASH
	removeobject LOCALID_AOL_VEIL_PIKACHU
	setflag FLAG_AOL_HIDE_VEIL_FRIENDS
	setflag FLAG_AOL_VEIL_ROCKETS_DONE
	clearflag FLAG_AOL_HIDE_WH_ASH
	@ Chapter 4 replay: the two grunts guarding the warehouse door (across town, off screen) have gone in
	removeobject LOCALID_SN_WH_GRUNT0
	removeobject LOCALID_SN_WH_GRUNT1
	setflag FLAG_SN_HIDE_WH_GRUNTS
	releaseall
	end

AoL_Text_VR_AshCall:
	.string "Ash: {PLAYER}! Hey!$"

AoL_Text_VR_Talk:
	.string "Ash: You saw what happened at the\n"
	.string "lakes too, huh?\p"
	.string "Dawn: All three of them… gone, just\n"
	.string "like that.\p"
	.string "Brock: We've been watching this place\n"
	.string "since morning. That door hasn't opened\l"
	.string "once.$"

AoL_Text_VR_Hiding:
	.string "James: …and one Galactic storage key,\n"
	.string "fresh from a grunt's pocket!\p"
	.string "Jessie: The Boss lent those Galactic\n"
	.string "fools his Mewtwo. He wants to know\l"
	.string "exactly what they're doing with it.\p"
	.string "Meowth: So we sneak into their\n"
	.string "warehouse, take a peek, and report\l"
	.string "back. Easy as…$"

AoL_Text_VR_UhOh:
	.string "Meowth: …Uh-oh.$"

AoL_Text_VR_AshSees:
	.string "Ash: Team Rocket?!$"

AoL_Text_VR_Business:
	.string "Ash: What are you doing in Veilstone?!\p"
	.string "Jessie: The Boss's business, twerp.\n"
	.string "Not yours!\p"
	.string "Ash: {PLAYER}, let's take them on\n"
	.string "together!$"

AoL_Text_VR_JessieDefeat:
	.string "Jessie: Not AGAIN!$"

AoL_Text_VR_JamesDefeat:
	.string "James: Beaten by twerps… times two!$"

AoL_Text_VR_AfterBattle:
	.string "Jessie: You haven't seen the last of…\p"
	.string "Ash: Pikachu! Thunderbolt!$"

AoL_Text_VR_KeyFalls:
	.string "Meowth: The key! I dropped the key!$"

AoL_Text_VR_AshKey:
	.string "Ash: They dropped something…\p"
	.string "It's a key. It says Galactic on it!\p"
	.string "Brock: That has to be for the\n"
	.string "Galactic warehouse across town.$"

AoL_Text_VR_AshGiovanni:
	.string "Ash: Team Rocket spying on Galactic…\n"
	.string "and that Mewtwo at the lakes was\l"
	.string "Giovanni's.\p"
	.string "I've been chasing Team Rocket since\n"
	.string "Kanto. Every time, it leads back to\l"
	.string "him.$"

AoL_Text_VR_DawnBrock:
	.string "Dawn: Somebody has to tell Professor\n"
	.string "Rowan what happened at the lakes.\p"
	.string "Brock: Dawn and I will head to\n"
	.string "Sandgem. Ash, you and {PLAYER} check\l"
	.string "out that warehouse. Carefully!\p"
	.string "Dawn: Good luck, you two!$"

AoL_Text_VR_AshGo:
	.string "Ash: {PLAYER}, let's do this together!\p"
	.string "I'll meet you inside the warehouse!$"

@ ------------------------------------------------------------------ the GALACTIC warehouse raid, you and ASH
@ ASH (11,9) and PIKACHU wait inside; two pairs of grunts, each a double battle with ASH; ASH opens the back door
@ with the key, gives you the GALACTIC KEY (it opens the HQ's front door too) and goes on ahead.
AoL_EventScript_WHRaid::
	lockall
	setvar VAR_TEMP_1, 1
	sn_walkto OBJ_EVENT_ID_PLAYER, 10, 9, SN_SPEED_NORMAL, DIR_EAST, 0, 0
	waitmovement OBJ_EVENT_ID_PLAYER
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	applymovement LOCALID_AOL_WH_ASH, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_WH_Ash1, MSGBOX_DEFAULT
	closemessage
	@ the first pair, from the west
	applymovement LOCALID_AOL_WH_GRUNT1, Common_Movement_ExclamationMark
	applymovement LOCALID_AOL_WH_GRUNT2, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_WH_Grunts1, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_AOL_WH_GRUNT1, 10, 7, SN_SPEED_FAST, DIR_SOUTH, 0, 0
	sn_walkto LOCALID_AOL_WH_GRUNT2, 11, 7, SN_SPEED_FAST, DIR_SOUTH, 0, 1
	waitmovement LOCALID_AOL_WH_GRUNT1
	waitmovement LOCALID_AOL_WH_GRUNT2
	applymovement LOCALID_AOL_WH_GRUNT1, Common_Movement_FaceDown
	applymovement LOCALID_AOL_WH_GRUNT2, Common_Movement_FaceDown
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	applymovement LOCALID_AOL_WH_ASH, Common_Movement_FaceUp
	waitmovement 0
	setfollowernpc LOCALID_AOL_WH_ASH, FNPC_ALL_LAND, 0, PARTNER_AOL_ASH_SINNOH
	trainerbattle_two_trainers_sn TRAINER_JOHTO_AOL_WH_GRUNT_1, AoL_Text_WH_Grunt1Defeat, TRAINER_JOHTO_AOL_WH_GRUNT_2, AoL_Text_WH_Grunt2Defeat
	destroyfollowernpc
	addobject LOCALID_AOL_WH_ASH
	setobjectxy LOCALID_AOL_WH_ASH, 11, 9
	applymovement LOCALID_AOL_WH_ASH, Common_Movement_FaceUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox AoL_Text_WH_Grunts1After, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_AOL_WH_GRUNT1
	removeobject LOCALID_AOL_WH_GRUNT2
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox AoL_Text_WH_Ash2, MSGBOX_DEFAULT
	closemessage
	@ the back door
	sn_walkto OBJ_EVENT_ID_PLAYER, 14, 7, SN_SPEED_NORMAL, DIR_NORTH, 0, 0
	sn_walkto LOCALID_AOL_WH_ASH, 13, 7, SN_SPEED_NORMAL, DIR_NORTH, 0, 1
	sn_walkto LOCALID_AOL_WH_PIKACHU, 12, 7, SN_SPEED_NORMAL, DIR_NORTH, 0, 2
	waitmovement OBJ_EVENT_ID_PLAYER
	waitmovement LOCALID_AOL_WH_ASH
	waitmovement LOCALID_AOL_WH_PIKACHU
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	applymovement LOCALID_AOL_WH_ASH, Common_Movement_FaceUp
	applymovement LOCALID_AOL_WH_PIKACHU, Common_Movement_FaceUp
	waitmovement 0
	applymovement LOCALID_AOL_WH_GRUNT3, Common_Movement_ExclamationMark
	applymovement LOCALID_AOL_WH_GRUNT4, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_WH_Grunts2, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_AOL_WH_GRUNT3, 13, 6, SN_SPEED_FAST, DIR_SOUTH, 0, 0
	sn_walkto LOCALID_AOL_WH_GRUNT4, 14, 6, SN_SPEED_FAST, DIR_SOUTH, 0, 1
	waitmovement LOCALID_AOL_WH_GRUNT3
	waitmovement LOCALID_AOL_WH_GRUNT4
	applymovement LOCALID_AOL_WH_GRUNT3, Common_Movement_FaceDown
	applymovement LOCALID_AOL_WH_GRUNT4, Common_Movement_FaceDown
	waitmovement 0
	setfollowernpc LOCALID_AOL_WH_ASH, FNPC_ALL_LAND, 0, PARTNER_AOL_ASH_SINNOH
	trainerbattle_two_trainers_sn TRAINER_JOHTO_AOL_WH_GRUNT_3, AoL_Text_WH_Grunt3Defeat, TRAINER_JOHTO_AOL_WH_GRUNT_4, AoL_Text_WH_Grunt4Defeat
	destroyfollowernpc
	addobject LOCALID_AOL_WH_ASH
	setobjectxy LOCALID_AOL_WH_ASH, 13, 7
	applymovement LOCALID_AOL_WH_ASH, Common_Movement_FaceUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox AoL_Text_WH_Grunts2After, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_AOL_WH_GRUNT3
	removeobject LOCALID_AOL_WH_GRUNT4
	fadescreenswapbuffers FADE_FROM_BLACK
	@ the key
	sn_walkto LOCALID_AOL_WH_ASH, 14, 3, SN_SPEED_NORMAL, DIR_NORTH, 0, 0
	waitmovement LOCALID_AOL_WH_ASH
	applymovement LOCALID_AOL_WH_ASH, Common_Movement_FaceUp
	waitmovement 0
	msgbox AoL_Text_WH_KerChunk, MSGBOX_DEFAULT
	closemessage
	playse SE_UNLOCK
	waitse
	setflag FLAG_SN_VEIL_STORAGE_OPEN
	applymovement LOCALID_AOL_WH_ASH, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_WH_AshKey, MSGBOX_DEFAULT
	giveitem ITEM_GALACTIC_KEY
	msgbox AoL_Text_WH_AshAhead, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_AOL_WH_PIKACHU, 13, 3, SN_SPEED_FAST, DIR_NORTH, 0, 0
	waitmovement LOCALID_AOL_WH_PIKACHU
	applymovement LOCALID_AOL_WH_ASH, Common_Movement_WalkUp
	waitmovement 0
	removeobject LOCALID_AOL_WH_ASH
	playse SE_EXIT
	applymovement LOCALID_AOL_WH_PIKACHU, AoL_Movement_WHPikachuOut
	waitmovement 0
	removeobject LOCALID_AOL_WH_PIKACHU
	setflag FLAG_AOL_HIDE_WH_ASH
	setflag FLAG_AOL_HIDE_WH_GRUNTS
	setflag FLAG_AOL_WH_RAID_DONE
	releaseall
	end

AoL_EventScript_WHAshTalk::
	msgbox AoL_Text_WH_Ash1, MSGBOX_NPC
	end

AoL_Movement_WHPikachuOut:
	walk_right
	walk_up
	step_end

AoL_Text_WH_Ash1:
	.string "Ash: There you are!\p"
	.string "The key's for the back door. But\n"
	.string "Galactic's got grunts all over this\l"
	.string "place…$"

@ Chapter 4 notes: no ages anywhere in the game.
AoL_Text_WH_Grunts1:
	.string "Grunt: Hey! Who let you two into\n"
	.string "Galactic's warehouse?!\p"
	.string "Grunt: Get 'em!$"

AoL_Text_WH_Grunt1Defeat:
	.string "Grunt: You're kidding me!$"

AoL_Text_WH_Grunt2Defeat:
	.string "Grunt: That Pikachu is no joke…$"

AoL_Text_WH_Grunts1After:
	.string "Grunt: Fall back! Fall back!$"

AoL_Text_WH_Ash2:
	.string "Ash: Come on, {PLAYER}! The back door!$"

AoL_Text_WH_Grunts2:
	.string "Grunt: Not one step further! The\n"
	.string "Commanders said nobody gets through!$"

AoL_Text_WH_Grunt3Defeat:
	.string "Grunt: Ugh… the Commanders are going\n"
	.string "to kill me.$"

AoL_Text_WH_Grunt4Defeat:
	.string "Grunt: Two of them?! That's not fair!$"

AoL_Text_WH_Grunts2After:
	.string "Grunt: We'll tell the Commanders!\n"
	.string "You'll be sorry!$"

AoL_Text_WH_KerChunk:
	.string "Ash: Let's see if Team Rocket's key\n"
	.string "actually works…\p"
	.string "…Ker-chunk!\p"
	.string "It's open!$"

AoL_Text_WH_AshKey:
	.string "Ash: {PLAYER}, you hang on to this.\n"
	.string "I bet it opens their front door too.$"

AoL_Text_WH_AshAhead:
	.string "Ash: Pikachu and I will scout ahead.\n"
	.string "Catch up with us!$"

@ ===================================================================== test 128: three more JESSIE and JAMES scenes
@ (design note): his 7 Dec brief (scouts who pop into other teams' events, sometimes
@ caught spying, sometimes only glimpsed radioing GIOVANNI). My picks, one per region they were missing from or
@ light in: KANTO's POKeMON TOWER (they come for MR. FUJI), HOENN's MT. CHIMNEY (they've been tailing MAGMA), and
@ SINNOH's LAKE VALOR (glimpsed reporting AZELF's capture). They walk in from off screen and back out the same way.

@ ------------------------------------------------------------------ KANTO: the top of the POKeMON TOWER
@ Called from MR. FUJI's script once his three grunts are beaten: their bosses come back up the stairs to take him
@ (his notes are burned, so GIOVANNI will take the man who wrote them). A double battle, then they run.
AoL_EventScript_TowerScouts::
	goto_if_set FLAG_AOL_SCOUTS_TOWER_DONE, Common_EventScript_NopReturn
	goto_if_unset FLAG_HIDE_TOWER_ROCKET_1, Common_EventScript_NopReturn
	goto_if_unset FLAG_HIDE_TOWER_ROCKET_2, Common_EventScript_NopReturn
	goto_if_unset FLAG_HIDE_TOWER_ROCKET_3, Common_EventScript_NopReturn
	specialvar VAR_TEMP_2, GetPlayerFacingDirection
	msgbox AoL_Text_PTJJ_Voice, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	aol_crew_in LOCALID_AOL_PT_JESSIE, LOCALID_AOL_PT_JAMES, LOCALID_AOL_PT_MEOWTH, flags=3
	@ test 137: Meowth's carrying the TOXIC PLATE they've just taken from the Tower
	msgbox AoL_Text_PTJJ1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_PT_MEOWTH, Common_Movement_FaceDown
	waitmovement 0
	aol_plate_inhands AOL_PLATE_ID_TOXIC, LOCALID_AOL_PT_MEOWTH
	msgbox AoL_Text_PTJJ2, MSGBOX_DEFAULT
	aol_plate_pocket
	applymovement LOCALID_AOL_PT_MEOWTH, Common_Movement_FacePlayer
	waitmovement 0
	aol_scouts_motto
	closemessage
	setvar VAR_0x8004, PARTY_SIZE
	specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	goto_if_lt VAR_RESULT, 2, AoL_EventScript_TowerScoutsSingles
	trainerbattle_two_trainers_sn TRAINER_JOHTO_AOL_JESSIE_PTOWER, AoL_Text_PTJJ_JessieDefeat, TRAINER_JOHTO_AOL_JAMES_PTOWER, AoL_Text_PTJJ_JamesDefeat
	goto AoL_EventScript_TowerScoutsAfter
AoL_EventScript_TowerScoutsSingles:
	msgbox AoL_Text_SR4_OneAtATimeMansion, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_AOL_JESSIE_PTOWER, AoL_Text_PTJJ_JessieDefeat
	trainerbattle_no_intro TRAINER_JOHTO_AOL_JAMES_PTOWER, AoL_Text_PTJJ_JamesDefeat
AoL_EventScript_TowerScoutsAfter:
	msgbox AoL_Text_PTJJAfter, MSGBOX_DEFAULT
	closemessage
	aol_crew_out LOCALID_AOL_PT_JESSIE, LOCALID_AOL_PT_JAMES, LOCALID_AOL_PT_MEOWTH, flags=4
	setflag FLAG_AOL_SCOUTS_TOWER_DONE
	fadedefaultbgm
	@ back round to MR. FUJI
	call_if_eq VAR_TEMP_2, DIR_NORTH, AoL_EventScript_ScoutsFaceNorth
	call_if_eq VAR_TEMP_2, DIR_WEST, AoL_EventScript_ScoutsFaceWest
	call_if_eq VAR_TEMP_2, DIR_EAST, AoL_EventScript_ScoutsFaceEast
	call_if_eq VAR_TEMP_2, DIR_SOUTH, AoL_EventScript_ScoutsFaceSouth
	return

AoL_EventScript_ScoutsFaceNorth:
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	return
AoL_EventScript_ScoutsFaceWest:
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	return
AoL_EventScript_ScoutsFaceEast:
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	return
AoL_EventScript_ScoutsFaceSouth:
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	return

AoL_Text_PTJJ_Voice:
	.string "???: Da balloon's on da roof! Now grab da\n"
	.string "old geezer an' let's scram!$"

AoL_Text_PTJJ1:
	.string "Jessie: Our Grunts! Who knocked out\n"
	.string "all of our Grunts?!\p"
	.string "James: Jessie… it's the twerp from\n"
	.string "Mt. Moon.\p"
	.string "Meowth: Every time we got a good\n"
	.string "thing goin'!$"

AoL_Text_PTJJ2:
	.string "Mr. Fuji: …So he's found me at last.\p"
	.string "Jessie: The Boss says you used to work\n"
	.string "for him, old man.\p"
	.string "James: Your notes went up in smoke, so\n"
	.string "the Boss will settle for the man who\l"
	.string "wrote them.\p"
	.string "Meowth: And we already pried dis Toxic\n"
	.string "Plate off da old shrine downstairs!\p"
	.string "Nobody walks out on da Boss!\n"
	.string "But first, dis twerp!$"

AoL_Text_PTJJ_JessieDefeat:
	.string "Jessie: Twice?! By the same twerp?!$"

AoL_Text_PTJJ_JamesDefeat:
	.string "James: The balloon's going to leave\n"
	.string "without us…$"

AoL_Text_PTJJAfter:
	.string "Jessie: Fine! Keep the old man!\n"
	.string "He's all bones anyway!\p"
	.string "James: The Boss won't be happy…\p"
	.string "Meowth: Da Boss is NEVER happy.\n"
	.string "But at least we still got da Plate!\p"
	.string "Back to da balloon! RUN!$"

@ ------------------------------------------------------------------ HOENN: MT. CHIMNEY
@ Called at the end of the FLAME PLATE scene, once MAXIE has gone: they've been tailing MAGMA up the mountain for
@ the Boss (he doesn't trust MAXIE) and come up the path still on the radio. A double battle, then they run.
AoL_EventScript_ChimneyScouts::
	goto_if_set FLAG_AOL_SCOUTS_CHIMNEY_DONE, Common_EventScript_NopReturn
	msgbox AoL_Text_MCJJ_Voice, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	aol_crew_in LOCALID_AOL_MC_JESSIE, LOCALID_AOL_MC_JAMES, LOCALID_AOL_MC_MEOWTH, flags=3
	msgbox AoL_Text_MCJJ1, MSGBOX_DEFAULT
	aol_scouts_motto
	closemessage
	setvar VAR_0x8004, PARTY_SIZE
	specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	goto_if_lt VAR_RESULT, 2, AoL_EventScript_ChimneyScoutsSingles
	trainerbattle_two_trainers_sn TRAINER_JOHTO_AOL_JESSIE_CHIMNEY, AoL_Text_MCJJ_JessieDefeat, TRAINER_JOHTO_AOL_JAMES_CHIMNEY, AoL_Text_MCJJ_JamesDefeat
	goto AoL_EventScript_ChimneyScoutsAfter
AoL_EventScript_ChimneyScoutsSingles:
	msgbox AoL_Text_SR4_OneAtATimeMansion, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_AOL_JESSIE_CHIMNEY, AoL_Text_MCJJ_JessieDefeat
	trainerbattle_no_intro TRAINER_JOHTO_AOL_JAMES_CHIMNEY, AoL_Text_MCJJ_JamesDefeat
AoL_EventScript_ChimneyScoutsAfter:
	msgbox AoL_Text_MCJJAfter, MSGBOX_DEFAULT
	closemessage
	aol_crew_out LOCALID_AOL_MC_JESSIE, LOCALID_AOL_MC_JAMES, LOCALID_AOL_MC_MEOWTH, flags=4
	setflag FLAG_AOL_SCOUTS_CHIMNEY_DONE
	fadedefaultbgm
	return

AoL_Text_MCJJ_Voice:
	.string "???: …Yes, Boss. Maxie has the\n"
	.string "Plate. We saw the whole thing.$"

AoL_Text_MCJJ1:
	.string "Jessie: You AGAIN?! Kanto, Johto,\n"
	.string "and now Hoenn?!\p"
	.string "James: Boss, I'll have to call you\n"
	.string "back…\p"
	.string "Meowth: Da Boss don't trust Maxie as\n"
	.string "far as he can throw him.\p"
	.string "So we been tailin' Magma all over dis\n"
	.string "volcano. An' now we gotta deal wit'\l"
	.string "YOU!$"

AoL_Text_MCJJ_JessieDefeat:
	.string "Jessie: Even in Hoenn?!$"

AoL_Text_MCJJ_JamesDefeat:
	.string "James: It's far too hot for this…$"

AoL_Text_MCJJAfter:
	.string "Jessie: Grr! Fine! Run and tell\n"
	.string "Steven whatever you like!\p"
	.string "James: Our report's already sent\n"
	.string "anyway.\p"
	.string "Meowth: Back down da mountain!\n"
	.string "Move it!$"

@ ------------------------------------------------------------------ SINNOH: LAKE VALOR
@ Called at the end of the LAKE VALOR scene, once SATURN and MEWTWO have gone: they come up the path from the
@ lakefront still reporting to GIOVANNI, walk right into you, and run. No battle (VEILSTONE has one).
AoL_EventScript_ValorScouts::
	goto_if_set FLAG_AOL_SCOUTS_VALOR_DONE, Common_EventScript_NopReturn
	delay 30
	msgbox AoL_Text_LVJJ_Voice, MSGBOX_DEFAULT
	closemessage
	aol_crew_in LOCALID_AOL_LVS_JESSIE, LOCALID_AOL_LVS_JAMES, LOCALID_AOL_LVS_MEOWTH, flags=9  @ in through the cavern door (Chapter 4 replay)
	msgbox AoL_Text_LVJJ1, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_AOL_LVS_JESSIE, Common_Movement_ExclamationMark
	applymovement LOCALID_AOL_LVS_JAMES, Common_Movement_ExclamationMark
	applymovement LOCALID_AOL_LVS_MEOWTH, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	msgbox AoL_Text_LVJJ2, MSGBOX_DEFAULT
	closemessage
	aol_crew_out LOCALID_AOL_LVS_JESSIE, LOCALID_AOL_LVS_JAMES, LOCALID_AOL_LVS_MEOWTH, flags=4
	setflag FLAG_AOL_SCOUTS_VALOR_DONE
	fadedefaultbgm
	return

AoL_Text_LVJJ_Voice:
	.string "???: …Yes, Boss. Saturn has Azelf.\n"
	.string "Your Mewtwo did all the heavy\l"
	.string "lifting.$"

AoL_Text_LVJJ1:
	.string "Jessie: Out of the way, you. We're on\n"
	.string "official business for the…$"

AoL_Text_LVJJ2:
	.string "Jessie: …YOU?! What are you doing\n"
	.string "in Sinnoh?!\p"
	.string "James: Boss, I'll… call you back.\p"
	.string "Meowth: Da Boss said keep our heads\n"
	.string "down in Sinnoh. Dis ain't heads down!\p"
	.string "Jessie: Retreat! We were never here!$"
