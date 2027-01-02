@ ---------------------------------------------------------------- how everyone knows to go to Spear Pillar
@ Tests 181, 183, 186. The war starts in Rowan's lab after the Sinnoh League
@ (AoL_EventScript_RowanLabLeague, age_of_legends_league_home.inc): Steven rings Rowan with the warning. Then two
@ cutaways, and back in the lab Rowan sends you.
@ 10:19am: "gold doesn't need to be on bell tower, I think ho oh should just pickup gold from a random part of
@ johto" (his pick: the Lake of Rage); "Lance doesn't need to be a part of this at all". From test 181: "red
@ finding mew and asking for its help. This should be a cutaway scene of red finally finding it alone"; "Mew can
@ feel or sense the commotion coming from mew two and signal to red that they need to go to him."
@ VAR_AOL_CUTAWAY: 1 the Lake of Rage, 3 Red on Cinnabar, 4 back in Rowan's lab. You're hidden in the cutaways
@ (src/field_player_avatar.c). Each is run by FourRegions_GetPendingStoryScript.

@ (The aol_cameo and aol_fly macros are in age_of_legends_cameo.inc.)

@ ---- 1: the Lake of Rage. Ho-Oh comes down for Gold, burning, and he goes with it.
@ LakeOfRage_OnTransition: Gold's own two spots on the shore are cleared for this one visit (no flags change)
AoL_EventScript_CutLakeSetup::
	goto_if_ne VAR_AOL_CUTAWAY, 1, Common_EventScript_NopReturn
	setobjectxyperm LOCALID_AOL_LAKE_GOLD, 1, 1
	setobjectxyperm 15, 1, 1
	setobjectxyperm 2, 1, 1   @ the fisher at the top of the view
	return

AoL_EventScript_CutGold::
	lockall
	aol_cameo OBJ_EVENT_GFX_HG_GOLD, LOCALID_CAMEO_GOLD, 30, 43, DIR_NORTH, 4
	delay 60
	msgbox AoL_Text_CutGold0, MSGBOX_DEFAULT
	closemessage
	delay 20
	playmoncry SPECIES_HO_OH, CRY_MODE_ENCOUNTER
	applymovement LOCALID_CAMEO_GOLD, Common_Movement_ExclamationMark
	waitmovement 0
	waitmoncry
	msgbox AoL_Text_CutGold1, MSGBOX_DEFAULT
	closemessage
	@ out of the storm it comes, burning red
	aol_cameo AOL_GFX_HOOH, LOCALID_CAMEO_HOOH, 30, 41, DIR_SOUTH, 7
	special LoopWingFlapSE
	aol_fx_tint 4, 6, 12, 70, 20
	aol_fly LOCALID_CAMEO_HOOH, 0, -150, 0, 0, 90, 1
	playmoncry SPECIES_HO_OH, CRY_MODE_NORMAL
	aol_cameo_burst LOCALID_CAMEO_HOOH, 8, -16, 6
	aol_fx_shake 2, 8, 2
	waitmoncry
	msgbox AoL_Text_CutGold2, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_HO_OH, CRY_MODE_WEAK
	aol_cameo_sparkles LOCALID_CAMEO_HOOH, 8, -16, 2, 0, 28, 50, 2
	waitmoncry
	msgbox AoL_Text_CutGold3, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_HO_OH, CRY_MODE_NORMAL
	waitmoncry
	msgbox AoL_Text_CutGold4, MSGBOX_DEFAULT
	closemessage
	@ on its back, and east
	fadescreenswapbuffers FADE_TO_WHITE
	aol_cameo_out LOCALID_CAMEO_GOLD
	aol_cameo_out LOCALID_CAMEO_HOOH
	aol_cameo OBJ_EVENT_GFX_AOL_HOOH_GOLD, LOCALID_CAMEO_HOOH, 30, 41, DIR_EAST, 5
	fadescreenswapbuffers FADE_FROM_WHITE
	playmoncry SPECIES_HO_OH, CRY_MODE_NORMAL
	special LoopWingFlapSE
	aol_fly LOCALID_CAMEO_HOOH, 0, 0, 0, -18, 30, 3
	aol_fly LOCALID_CAMEO_HOOH, 0, -18, 240, -100, 70, 2
	aol_cameo_out LOCALID_CAMEO_HOOH
	waitmoncry
	delay 30
	msgbox AoL_Text_CutMeanwhileRed, MSGBOX_DEFAULT
	closemessage
	setvar VAR_AOL_CUTAWAY, 3
	warp MAP_CINNABAR_ISLAND, 13, 7
	waitstate
	releaseall
	end

@ ---- 3: Red finds Mew at last, on the shore where they first met. Mew feels Mewtwo.
AoL_EventScript_CutRedMewSetup::
	goto_if_ne VAR_AOL_CUTAWAY, 3, Common_EventScript_NopReturn
	@ Red is alone: everyone else on the island is moved off-screen for this one visit (no flags change)
	setobjectxyperm 1, 1, 19
	setobjectxyperm 2, 1, 19
	setobjectxyperm LOCALID_CINNABAR_BILL, 1, 19
	setobjectxyperm LOCALID_CINNABAR_SEAGALLOP, 1, 19
	setobjectxyperm LOCALID_AOL_ASH_CINNABAR_PC, 1, 19
	setobjectxyperm LOCALID_AOL_ASH_CINNABAR_MANSION, 1, 19
	setobjectxyperm LOCALID_AOL_PIKACHU_KCINNABAR_PC, 1, 19
	setobjectxyperm LOCALID_AOL_PIKACHU_KCINNABAR_MANSION, 1, 19
	setobjectxyperm LOCALID_AOL_CIN_DRILL, 1, 19
	setobjectxyperm LOCALID_AOL_CIN_GRUNT1, 1, 19
	setobjectxyperm LOCALID_AOL_CIN_GRUNT2, 1, 19
	setobjectxyperm LOCALID_AOL_CIN_MOLTRES, 1, 19
	clearflag FLAG_AOL_HIDE_RED_MEW
	setobjectxyperm LOCALID_AOL_RED_CINNABAR, 12, 5
	setobjectmovementtype LOCALID_AOL_RED_CINNABAR, MOVEMENT_TYPE_FACE_RIGHT
	setobjectxyperm LOCALID_AOL_MEW_CINNABAR, 23, 5
	setobjectmovementtype LOCALID_AOL_MEW_CINNABAR, MOVEMENT_TYPE_FACE_LEFT
	return

AoL_EventScript_CutRedMew::
	lockall
	delay 60
	msgbox AoL_Text_CutRed1, MSGBOX_DEFAULT
	closemessage
	delay 30
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	aol_move LOCALID_AOL_MEW_CINNABAR, AoL_Movement_CutMewIn
	waitmoncry
	applymovement LOCALID_AOL_RED_CINNABAR, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_CutRed2, MSGBOX_DEFAULT
	closemessage
	@ it can't settle: it feels Mewtwo, far to the north-east
	playmoncry SPECIES_MEW, CRY_MODE_WEAK
	aol_fx_sparkles 15, 5, 8, -8, 0, 1, 24, 60, 2
	aol_move LOCALID_AOL_MEW_CINNABAR, AoL_Movement_CutMewUneasy
	waitmoncry
	msgbox AoL_Text_CutRed3, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	aol_move LOCALID_AOL_MEW_CINNABAR, AoL_Movement_CutMewPoint
	waitmoncry
	applymovement LOCALID_AOL_RED_CINNABAR, Common_Movement_FaceUp
	waitmovement 0
	msgbox AoL_Text_CutRed4, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_MEW_CINNABAR, AoL_Movement_CutMewNod
	waitmovement 0
	applymovement LOCALID_AOL_RED_CINNABAR, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_CutRed5, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	aol_move LOCALID_AOL_MEW_CINNABAR, AoL_Movement_CutMewHappy
	waitmoncry
	msgbox AoL_Text_CutRed6, MSGBOX_DEFAULT
	closemessage
	@ off they go: Charizard lifts off with Red, Mew beside them
	playse SE_BALL_OPEN
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_RED_CINNABAR
	aol_cameo OBJ_EVENT_GFX_AOL_RED_CHARIZARD_FLY, LOCALID_CAMEO_RED, 12, 5, DIR_EAST, 5
	fadescreenswapbuffers FADE_FROM_WHITE
	playmoncry SPECIES_CHARIZARD, CRY_MODE_ENCOUNTER
	aol_fly LOCALID_CAMEO_RED, 0, 0, 0, -16, 30, 7
	waitmoncry
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	applymovement LOCALID_AOL_MEW_CINNABAR, AoL_Movement_CutMewOff
	aol_fly LOCALID_CAMEO_RED, 0, -16, 240, -110, 76, 2
	aol_cameo_out LOCALID_CAMEO_RED
	removeobject LOCALID_AOL_MEW_CINNABAR
	setflag FLAG_AOL_HIDE_RED_MEW
	waitmoncry
	delay 40
	setvar VAR_AOL_CUTAWAY, 4
	warp MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 6, 4
	waitstate
	releaseall
	end

AoL_Movement_CutMewIn:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_slow_left
	walk_slow_left
	face_left
	step_end
AoL_Movement_CutMewUneasy:
	face_up
	delay_8
	face_right
	delay_8
	jump_in_place_up
	face_up
	delay_8
	face_left
	step_end
AoL_Movement_CutMewPoint:
	walk_up
	walk_right
	face_right
	jump_in_place_right
	face_left
	step_end
AoL_Movement_CutMewNod:
	jump_in_place_left
	emote_exclamation_mark
	step_end
AoL_Movement_CutMewHappy:
	walk_fast_down
	walk_fast_left
	walk_fast_up
	walk_fast_right
	jump_in_place_left
	face_left
	step_end
AoL_Movement_CutMewOff:
	walk_fast_up
	walk_fast_right
	walk_fast_up
	walk_fast_right
	walk_fast_up
	walk_fast_right
	walk_fast_up
	walk_fast_right
	walk_fast_up
	walk_fast_right
	step_end

@ ---- 4: back in Rowan's lab. He sends you, and the war is on.
AoL_EventScript_CutHome::
	lockall
	setvar VAR_AOL_CUTAWAY, 0
	setvar VAR_0x8004, 1
	special AoL_SetPlayerVisible
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	applymovement LOCALID_SANDGEM_LAB_ROWAN, Common_Movement_FaceDown
	waitmovement 0
	textcolor NPC_TEXT_COLOR_MALE
	delay 40
	msgbox AoL_Text_RowanWar5, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	fadescreen FADE_FROM_BLACK
	msgbox AoL_Text_RowanWar6, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_AOL_ROWAN_LEAGUE_DONE
	setflag FLAG_AOL_WAR_READY
	clearflag FLAG_HIDE_OAK_IN_HIS_LAB
	setvar VAR_AOL_WAR, 1
	releaseall
	end

@ A save made between the Sinnoh League and the war before test 186 (at home in Pallet): Rowan rings with the
@ news the first time you're outdoors, so it can't be stuck. Never runs in a game played from test 186 on.
AoL_EventScript_WarOldSaveCall::
	lockall
	delay 30
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_WarOldSaveCall
	call AoL_EventScript_PhoneHangUp
	setflag FLAG_AOL_WAR_READY
	setvar VAR_AOL_WAR, 1
	releaseall
	end

@ ---- text (all drafts)
AoL_Text_CutMeanwhileLake:
	.string "Meanwhile, at the Lake of Rage…$"
AoL_Text_CutMeanwhileRed:
	.string "Meanwhile, on Cinnabar Island…$"

AoL_Text_CutGold0:
	.string "Gold: …Quiet out here today.\p"
	.string "Not one Gyarados on the water. Even the\n"
	.string "Magikarp have gone to the bottom.\p"
	.string "Pokémon only hide like that when\n"
	.string "something big is coming.$"
AoL_Text_CutGold1:
	.string "Gold: That cry…!\p"
	.string "I know that cry!$"
AoL_Text_CutGold2:
	.string "Gold: Ho-Oh?! What are you doing all the\n"
	.string "way out here?\p"
	.string "Easy, easy… You're burning up. I can\n"
	.string "feel it from here.\p"
	.string "The Sages have a saying about you. “It\n"
	.string "flies to wherever the world's balance\l"
	.string "breaks.”\p"
	.string "So something's breaking. Something bad\n"
	.string "enough to bring you down out of the\l"
	.string "sky.\p"
	.string "…And you came to find me first.$"
AoL_Text_CutGold3:
	.string "Gold: Where is it? Show me.\p"
	.string "…East. Past Kanto. All the way to\n"
	.string "Sinnoh?\p"
	.string "It's Giovanni, isn't it? Archer said the\n"
	.string "Boss was looking further afield.\p"
	.string "All right. I told you on the Bell Tower,\n"
	.string "if you ever needed me, I'd come.$"
AoL_Text_CutGold4:
	.string "Gold: Sinnoh… {PLAYER}'s over there\n"
	.string "right now, taking on the League.\p"
	.string "If anybody's already in the middle of\n"
	.string "this, it's them.\p"
	.string "Then that's two of us. Take me to it,\n"
	.string "Ho-Oh.\p"
	.string "Fast as you can fly!$"

AoL_Text_CutRed1:
	.string "Red: …\p"
	.string "…Back where it started.\p"
	.string "Kanto. Johto. Hoenn. Sinnoh. A forest,\n"
	.string "the open sea, a wall of fog.\p"
	.string "Every time I landed, it was already\n"
	.string "gone.\p"
	.string "…So I stopped chasing.\p"
	.string "This is where I let it go. If it comes\n"
	.string "back anywhere, it's here.$"
AoL_Text_CutRed2:
	.string "Red: …Mew.\p"
	.string "…Took you long enough.\p"
	.string "You led me round four regions. Did you\n"
	.string "enjoy that?\p"
	.string "…Yeah. I thought so.$"
AoL_Text_CutRed3:
	.string "Red: …What is it?\p"
	.string "You're shaking.\p"
	.string "You never shake.$"
AoL_Text_CutRed4:
	.string "Red: …North-east. Over the sea.\p"
	.string "Sinnoh. The mountain.\p"
	.string "…Mewtwo?$"
AoL_Text_CutRed5:
	.string "Red: …You can feel it from here.\p"
	.string "It's in pain. Giovanni is pushing it\n"
	.string "further than that armor can hold.\p"
	.string "It was made from you. Of course you can\n"
	.string "feel it.\p"
	.string "…I couldn't free it in the Mansion. I\n"
	.string "wasn't enough. Nobody is.\p"
	.string "But it might listen to you.\p"
	.string "That's why I've been looking, Mew. Not\n"
	.string "to catch you.\p"
	.string "…I need your help.$"
AoL_Text_CutRed6:
	.string "Red: …Thank you.\p"
	.string "Then we go. Now.\p"
	.string "Charizard! One more flight!$"
