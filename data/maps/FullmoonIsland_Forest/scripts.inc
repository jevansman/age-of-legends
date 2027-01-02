FullmoonIsland_Forest_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FullmoonIsland_Forest_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FullmoonIsland_Forest_OnFrame
	.byte 0

@ Age of Legends test 112: "once you go there you see darkrai and cresselia battling. but darkrai
@ will put you in a sleep spell and vanishes and you wake up to them both gone. they are now both roaming
@ pokemon in sinnoh and will be leveled depending on your current level cap." (Their roaming lives in
@ four_regions.c, sAoLRoamers, switched on by FLAG_AOL_FULLMOON_DONE.) Platinum's CRESSELIA and LUNAR WING
@ are gone.
FullmoonIsland_Forest_OnTransition:
	setflag FLAG_AOL_HIDE_FULLMOON_MONS
	setvar VAR_TEMP_1, 0
	goto_if_set FLAG_AOL_FULLMOON_DONE, FullmoonIsland_Forest_OnTransition_End
	goto_if_unset FLAG_AOL_ELDRITCH_ASKED, FullmoonIsland_Forest_OnTransition_End
	clearflag FLAG_AOL_HIDE_FULLMOON_MONS
	setvar VAR_TEMP_1, 1
FullmoonIsland_Forest_OnTransition_End:
	end

FullmoonIsland_Forest_OnFrame:
	map_script_2 VAR_TEMP_1, 1, FullmoonIsland_Forest_EventScript_AoLFight
	.2byte 0

FullmoonIsland_Forest_EventScript_AoLFight::
	lockall
	setvar VAR_TEMP_1, 2
	delay 20
	playse SE_PIN
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	aol_campan 4, -4, 2
	@ DARKRAI opens with DARK PULSE: dark rings roll out at CRESSELIA, who rises over them
	playmoncry SPECIES_DARKRAI, CRY_MODE_NORMAL
	aol_fx_charge 14, 9, 8, 0, 30, 3
	aol_fx_wait
	aol_fx_rings 14, 9, 8, 0, 3, 0, 3, 8
	applymovement LOCALID_AOL_FM_CRESSELIA, FullmoonIsland_Forest_Movement_Hop
	aol_fx_wait
	waitmovement 0
	@ CRESSELIA answers with PSYCHIC
	playmoncry SPECIES_CRESSELIA, CRY_MODE_NORMAL
	waitmoncry
	aol_fx_psychic 13, 6, 8, 0, 14, 9, 8, 0
	aol_fx_wait
	aol_fx_burst 14, 9, 8, 0, 0
	applymovement LOCALID_AOL_FM_DARKRAI, FullmoonIsland_Forest_Movement_Knocked
	aol_fx_wait
	waitmovement 0
	@ DARKRAI's SHADOW BALL hits home
	aol_fx_shadowball 14, 9, 8, -8, 13, 6, 8, 0, 18, 16
	aol_fx_wait
	aol_fx_burst 13, 6, 8, 0, 1
	applymovement LOCALID_AOL_FM_CRESSELIA, FullmoonIsland_Forest_Movement_Knocked
	aol_fx_wait
	waitmovement 0
	@ CRESSELIA's MOONBLAST: pale light gathers, then bursts over DARKRAI
	aol_fx_converge 13, 6, 8, 0, 0, 10, 40, 24
	aol_fx_wait
	aol_fx_psychic 13, 6, 8, 0, 14, 9, 8, 0, 0, 2
	aol_fx_wait
	aol_fx_burst 14, 9, 8, 0, 3
	aol_fx_shake 2, 6, 2
	applymovement LOCALID_AOL_FM_DARKRAI, FullmoonIsland_Forest_Movement_Knocked
	aol_fx_wait
	waitmovement 0
	delay 30
	@ DARKRAI notices you
	applymovement LOCALID_AOL_FM_DARKRAI, Common_Movement_FaceDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_AOL_FM_DARKRAI, Common_Movement_ExclamationMark
	waitmovement 0
	aol_camreturn 2
	applymovement LOCALID_AOL_FM_DARKRAI, FullmoonIsland_Forest_Movement_DarkraiApproach
	waitmovement 0
	playmoncry SPECIES_DARKRAI, CRY_MODE_ENCOUNTER
	waitmoncry
	@ DARK VOID
	msgbox FullmoonIsland_Forest_Text_AoLDarkVoid, MSGBOX_DEFAULT
	closemessage
	aol_fx_sparkles 8, 12, 8, 0, 3, 4, 24, 60
	aol_fx_rings 8, 12, 8, 0, 6, 1, 4, 10
	aol_fx_tint 6, 12, 40, 30, 0
	aol_fx_wait
	msgbox FullmoonIsland_Forest_Text_AoLAsleep, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	aol_fx_stop 1
	removeobject LOCALID_AOL_FM_DARKRAI
	removeobject LOCALID_AOL_FM_CRESSELIA
	setflag FLAG_AOL_HIDE_FULLMOON_MONS
	setflag FLAG_AOL_FULLMOON_DONE
	delay 60
	msgbox FullmoonIsland_Forest_Text_AoLDream, MSGBOX_DEFAULT
	closemessage
	delay 30
	fadescreen FADE_FROM_BLACK
	applymovement OBJ_EVENT_ID_PLAYER, FullmoonIsland_Forest_Movement_LookAround
	waitmovement 0
	msgbox FullmoonIsland_Forest_Text_AoLWokeUp, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

FullmoonIsland_Forest_Movement_Hop:
	jump_in_place_down
	step_end

FullmoonIsland_Forest_Movement_Knocked:
	lock_facing_direction
	walk_in_place_fast_down
	jump_in_place_down
	unlock_facing_direction
	step_end

FullmoonIsland_Forest_Movement_DarkraiApproach:
	walk_slow_down
	walk_slow_left
	walk_slow_left
	walk_slow_left
	walk_slow_left
	walk_slow_down
	face_down
	step_end

FullmoonIsland_Forest_Movement_LookAround:
	face_left
	delay_16
	face_right
	delay_16
	face_up
	delay_16
	step_end

FullmoonIsland_Forest_Text_AoLDarkVoid:
	.string "The dark Pokémon is glaring at\n"
	.string "{PLAYER}...$"

FullmoonIsland_Forest_Text_AoLAsleep:
	.string "{PLAYER} fell into a deep, deep\n"
	.string "sleep...$"

FullmoonIsland_Forest_Text_AoLDream:
	.string "...Darkness everywhere...\p"
	.string "...A pair of cold blue eyes, watching\n"
	.string "from somewhere in the dark...\p"
	.string "...Then a soft, pale light...$"

FullmoonIsland_Forest_Text_AoLWokeUp:
	.string "{PLAYER} woke up!\p"
	.string "The two Pokémon were nowhere to be\n"
	.string "seen...$"
