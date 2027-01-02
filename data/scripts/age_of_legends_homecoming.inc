@ Age of Legends: after STEVEN's funeral MOM phones; OAK told her everything and she
@ wants you home right now. Coming home plays a scene with her. Walking out, OAK passes by: RED has gone to a
@ cave near CERULEAN CITY. CERULEAN CAVE is open, and inside RED is battling MEWTWO; he catches it with an
@ ULTRA BALL. (The tournament ferry sails after that, since RED's tournament team has MEWTWO.)

@ ---------------------------------------------------------------- MOM's call (FourRegions_GetPendingStoryScript)
AoL_EventScript_MomCallHome::
	lockall
	delay 30
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_MomCallHome
	call AoL_EventScript_PhoneHangUp
	setflag FLAG_AOL_MOM_CALLED
	releaseall
	end

@ ---------------------------------------------------------------- home
AoL_EventScript_HomecomingSetup::
	goto_if_unset FLAG_AOL_MOM_CALLED, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_HOMECOMING_DONE, Common_EventScript_NopReturn
	setvar VAR_TEMP_1, 1
	return

@ She sees you, runs to you, holds on, steps back to look at you, holds on again.
AoL_EventScript_Homecoming::
	lockall
	setvar VAR_TEMP_1, 2
	hidefollower
	textcolor NPC_TEXT_COLOR_FEMALE
	delay 30
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, Common_Movement_FacePlayer
	waitmovement 0
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_HomeMom1, MSGBOX_DEFAULT
	closemessage
	sn_walktoplayer LOCALID_PLAYERS_HOUSE_1F_MOM, SN_SPEED_FAST
	waitmovement LOCALID_PLAYERS_HOUSE_1F_MOM
	sn_playerface LOCALID_PLAYERS_HOUSE_1F_MOM
	waitmovement OBJ_EVENT_ID_PLAYER
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, Common_Movement_FacePlayer
	waitmovement 0
	@ she throws her arms round you
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, AoL_Movement_MomHug
	waitmovement 0
	delay 50
	msgbox AoL_Text_HomeMom2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, AoL_Movement_MomLooksAtYou
	waitmovement 0
	delay 30
	msgbox AoL_Text_HomeMom3, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, AoL_Movement_MomHug
	waitmovement 0
	delay 40
	msgbox AoL_Text_HomeMom4, MSGBOX_DEFAULT
	closemessage
	@ test 187: the League-home scene's lines, moved here. She steps back, remembers the League
	@ ("I'll make your favourite"), you sit down at the table and she goes to the stove.
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, AoL_Movement_MomLooksAtYou
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_HomeMomLeagues, MSGBOX_DEFAULT
	closemessage
	@ buffer 1 for you: a finished walk keeps pointing into its buffer, and Mom's walk below rewrites buffer 0
	@ (with both in buffer 0 you got up again and walked the tail end of her path)
	sn_walkto OBJ_EVENT_ID_PLAYER, 5, 4, SN_SPEED_NORMAL, DIR_EAST, 0, 1
	waitmovement OBJ_EVENT_ID_PLAYER
	sn_walkto LOCALID_PLAYERS_HOUSE_1F_MOM, 2, 2, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement LOCALID_PLAYERS_HOUSE_1F_MOM
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, AoL_Movement_MomCooks
	waitmovement 0
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AoL_Text_HomeMomDinner, MSGBOX_DEFAULT
	closemessage
	@ a night in your own bed: everyone rested
	fadescreen FADE_TO_BLACK
	setobjectxy LOCALID_PLAYERS_HOUSE_1F_MOM, 8, 4
	turnobject LOCALID_PLAYERS_HOUSE_1F_MOM, DIR_WEST
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	delay 30
	fadescreen FADE_FROM_BLACK
	msgbox AoL_Text_HomeMom5, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_AOL_HOMECOMING_DONE
	releaseall
	end

AoL_Movement_MomHug:
	walk_in_place_fast_down
	emote_heart
	walk_in_place_slow_down
	walk_in_place_slow_down
	step_end

AoL_Movement_MomLooksAtYou:
	walk_in_place_slow_down
	delay_16
	walk_in_place_slow_down
	step_end

AoL_Movement_MomCooks:
	walk_in_place_up
	delay_16
	walk_in_place_up
	delay_16
	step_end

@ ---------------------------------------------------------------- OAK passes by in PALLET TOWN
AoL_EventScript_PalletOakTipSetup::
	goto_if_unset FLAG_AOL_HOMECOMING_DONE, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_OAK_RED_CERULEAN, Common_EventScript_NopReturn
	setvar VAR_TEMP_7, 1
	return

AoL_EventScript_PalletOakRedTip::
	lockall
	setvar VAR_TEMP_7, 2
	textcolor NPC_TEXT_COLOR_MALE
	setobjectxyperm LOCALID_PALLET_PROF_OAK, 16, 14
	setobjectmovementtype LOCALID_PALLET_PROF_OAK, MOVEMENT_TYPE_FACE_DOWN
	playse SE_EXIT
	addobject LOCALID_PALLET_PROF_OAK
	@ he comes up the path from his lab, sees you, and calls out
	sn_walkto LOCALID_PALLET_PROF_OAK, 21, 9, SN_SPEED_NORMAL, DIR_EAST
	waitmovement LOCALID_PALLET_PROF_OAK
	applymovement LOCALID_PALLET_PROF_OAK, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_OakTip1, MSGBOX_DEFAULT
	closemessage
	sn_walktoplayer LOCALID_PALLET_PROF_OAK, SN_SPEED_NORMAL
	waitmovement LOCALID_PALLET_PROF_OAK
	sn_playerface LOCALID_PALLET_PROF_OAK
	waitmovement OBJ_EVENT_ID_PLAYER
	applymovement LOCALID_PALLET_PROF_OAK, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AoL_Text_OakTip2, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_AOL_OAK_RED_CERULEAN
	setflag FLAG_HIDE_CERULEAN_CAVE_GUARD
	sn_walkto LOCALID_PALLET_PROF_OAK, 16, 14, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement LOCALID_PALLET_PROF_OAK
	playse SE_DOOR
	removeobject LOCALID_PALLET_PROF_OAK
	releaseall
	end

@ ---------------------------------------------------------------- RED and MEWTWO, CERULEAN CAVE B1F
@ the author: the fight is at the end of the cave, on the little platform where MEWTWO is
@ normally found. RED's LAPRAS waits in the water by the steps as the hint that he's up ahead. You find
@ them mid-battle: GENGAR (everything blocked or dodged, down to one SHADOW BALL), ARTICUNO (dodges, ICE
@ BEAM freezes MEWTWO, it breaks out, one PSYCHIC), then CHARIZARD (trading blows, pushed back, BLAZE,
@ FLAMETHROWER, an ULTRA BALL it breaks out of, a dodged FLAMETHROWER, MEGA PUNCH to its knees, ULTRA BALL).
@ The platform was made much bigger for it.
@ MEWTWO stands at (6,16), RED's Pokemon at (11,16), RED at (12,17); you watch from the steps (8,19).
@ RED's Pokemon is one object (OBJ_EVENT_GFX_VAR_4) and MEWTWO another (OBJ_EVENT_GFX_VAR_5); their
@ pictures change by setting the var and re-adding the object.
AoL_EventScript_CaveRedSetup::
	setflag FLAG_AOL_HIDE_CERULEAN_RED
	goto_if_unset FLAG_AOL_OAK_RED_CERULEAN, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_RED_CAUGHT_MEWTWO, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_CERULEAN_RED
	setvar VAR_OBJ_GFX_ID_4, (SPECIES_GENGAR + 0x4000)
	setvar VAR_OBJ_GFX_ID_5, (SPECIES_MEWTWO + 0x4000)
	setvar VAR_TEMP_1, 1
	return

	.macro aol_cb_mon gfx:req, x=11
	setvar VAR_OBJ_GFX_ID_4, \gfx
	removeobject LOCALID_AOL_CB_MON
	setobjectxyperm LOCALID_AOL_CB_MON, \x, 16
	addobject LOCALID_AOL_CB_MON
	.endm

	.macro aol_cb_mewtwo gfx:req
	setvar VAR_OBJ_GFX_ID_5, \gfx
	removeobject LOCALID_AOL_CB_MEWTWO
	addobject LOCALID_AOL_CB_MEWTWO
	.endm

	@ RED throws a ball and the next one comes out
	.macro aol_cb_send species:req
	applymovement LOCALID_AOL_CB_RED, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	aol_fx_ball 13, 17, 8, 0, 11, 16, 8, 0, 1
	aol_fx_wait
	setvar VAR_OBJ_GFX_ID_4, (\species + 0x4000)
	setobjectxyperm LOCALID_AOL_CB_MON, 11, 16
	addobject LOCALID_AOL_CB_MON
	aol_fx_burst 11, 16, 8, 0, 0
	playmoncry \species, CRY_MODE_ENCOUNTER
	waitmoncry
	aol_fx_wait
	.endm

AoL_EventScript_CaveRedMewtwo::
	lockall
	setvar VAR_TEMP_1, 2
	hidefollower
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	playbgm MUS_RG_VS_MEWTWO, FALSE
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	textcolor NPC_TEXT_COLOR_MALE
	@ ------------------------------------------------ GENGAR: nothing gets through
	msgbox AoL_Text_CB_Gengar1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_CB_MON, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	@ SHADOW BALL, stopped dead on a barrier
	aol_fx_shadowball 11, 16, 8, 0, 7, 16, 6, 0, 16, 18
	delay 24
	playse SE_M_BARRIER
	aol_fx_rings 6, 16, 8, 0, 1, 0, 2, 6
	aol_fx_wait
	playse SE_M_REFLECT
	aol_fx_rings 7, 16, 2, 0, 5, 0, 1
	aol_fx_wait
	delay 10
	@ a wave of shadow: MEWTWO is simply not there when it arrives
	playmoncry SPECIES_GENGAR, CRY_MODE_ENCOUNTER
	aol_fx_stream 11, 16, 8, 0, 6, 16, 8, 0, 4, 30
	delay 8
	playse SE_M_TELEPORT
	applymovement LOCALID_AOL_CB_MEWTWO, AoL_Movement_CB_DodgeUp
	waitmovement 0
	aol_fx_wait
	waitmoncry
	applymovement LOCALID_AOL_CB_MEWTWO, AoL_Movement_CB_DodgeBack
	waitmovement 0
	delay 16
	@ one SHADOW BALL back
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	aol_fx_shadowball 6, 16, 8, 0, 11, 16, 8, 0, 20, 18
	aol_fx_wait
	aol_fx_burst 11, 16, 8, 0, 1
	aol_fx_burst 11, 16, 8, 0, 2, 6
	aol_fx_shake 2, 12, 2
	playmoncry SPECIES_GENGAR, CRY_MODE_FAINT
	aol_cb_mon OBJ_EVENT_GFX_AOL_GENGAR_FAINTED
	aol_fx_dizzy 11, 16, 8, -14, LOCALID_AOL_CB_MON
	waitmoncry
	aol_fx_wait
	delay 50
	applymovement LOCALID_AOL_CB_RED, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_CB_Gengar2, MSGBOX_DEFAULT
	closemessage
	aol_lc_return LOCALID_AOL_CB_MON, 11, 16
	aol_fx_wait
	delay 20
	@ ------------------------------------------------ ARTICUNO: frozen solid, for a moment
	msgbox AoL_Text_CB_Articuno1, MSGBOX_DEFAULT
	closemessage
	aol_cb_send SPECIES_ARTICUNO
	delay 10
	@ PSYCHIC, and ARTICUNO lifts over it
	playmoncry SPECIES_MEWTWO, CRY_MODE_NORMAL
	aol_fx_psychic 6, 16, 8, 0, 11, 16, 8, 0
	delay 14
	playse SE_M_WING_ATTACK
	applymovement LOCALID_AOL_CB_MON, AoL_Movement_CB_DodgeDown
	waitmovement 0
	aol_fx_wait
	waitmoncry
	applymovement LOCALID_AOL_CB_MON, AoL_Movement_CB_DodgeDownBack
	waitmovement 0
	@ ICE BEAM
	msgbox AoL_Text_CB_Articuno2, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_ARTICUNO, CRY_MODE_NORMAL
	aol_fx_stream 11, 16, 8, 0, 6, 16, 8, 0, 5, 44
	delay 40
	playse SE_ICE_CRACK
	aol_cb_mewtwo OBJ_EVENT_GFX_AOL_MEWTWO_FROZEN
	delay 2
	aol_fx_tint 1, 8, 10, 30, 16
	aol_fx_sparkles 6, 16, 8, -4, 1, 0, 14, 50, 5
	waitmoncry
	aol_fx_wait
	delay 40
	@ the ice shakes, cracks, and bursts
	playse SE_ICE_CRACK
	applymovement LOCALID_AOL_CB_MEWTWO, AoL_Movement_CB_Rattle
	waitmovement 0
	delay 14
	playse SE_ICE_CRACK
	applymovement LOCALID_AOL_CB_MEWTWO, AoL_Movement_CB_Rattle
	waitmovement 0
	delay 8
	playse SE_ICE_BREAK
	aol_cb_mewtwo (SPECIES_MEWTWO + 0x4000)
	aol_fx_scatter 6, 16, 8, -4, 1, 14, 40, 22
	aol_fx_rings 6, 16, 8, 0, 1, 0, 2, 6
	aol_fx_shake 2, 10, 2
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	waitmoncry
	aol_fx_wait
	delay 10
	@ one PSYCHIC
	aol_fx_psychic 6, 16, 8, 0, 11, 16, 8, 0
	aol_fx_wait
	aol_fx_rings 11, 16, 8, 0, 0, 1, 3, 5
	aol_fx_burst 11, 16, 8, 0, 0
	aol_fx_shake 2, 12, 2
	playmoncry SPECIES_ARTICUNO, CRY_MODE_FAINT
	aol_cb_mon OBJ_EVENT_GFX_AOL_ARTICUNO_FAINTED
	aol_fx_dizzy 11, 16, 8, -14, LOCALID_AOL_CB_MON
	waitmoncry
	aol_fx_wait
	delay 50
	msgbox AoL_Text_CB_Articuno3, MSGBOX_DEFAULT
	closemessage
	aol_lc_return LOCALID_AOL_CB_MON, 11, 16
	aol_fx_wait
	delay 20
	@ ------------------------------------------------ CHARIZARD: the last one
	msgbox AoL_Text_CB_Charizard1, MSGBOX_DEFAULT
	closemessage
	aol_cb_send SPECIES_CHARIZARD
	delay 10
	@ FLAMETHROWER meets SHADOW BALL in the middle
	aol_fx_stream 11, 16, 8, 0, 8, 16, 16, 0, 0, 26
	aol_fx_shadowball 6, 16, 8, 0, 8, 16, 16, 0, 10, 16, 1
	aol_fx_wait
	playse SE_M_EXPLOSION
	aol_fx_burst 8, 16, 16, 0, 3
	aol_fx_shake 2, 14, 2
	aol_fx_wait
	@ PSYCHIC: CHARIZARD takes to the air over it and answers with DRAGON PULSE, which MEWTWO blocks
	aol_fx_psychic 6, 16, 8, 0, 11, 16, 8, 0
	delay 14
	@ test 185: it really takes off now (the new flying sprite, nobody on it); the PSYCHIC passes underneath, the
	@ DRAGON PULSE comes down from the air, and it lands again. The flier is its own object: the standing
	@ CHARIZARD is hidden while it's up (swapping one object's pictures between the two corrupts its frames).
	hideobjectat LOCALID_AOL_CB_MON, MAP_CERULEAN_CAVE_B1F
	aol_cameo OBJ_EVENT_GFX_AOL_CHARIZARD_FLY, LOCALID_CAMEO_ZARD, 11, 16, DIR_WEST, 5
	aol_fly LOCALID_CAMEO_ZARD, 0, 16, 0, 2, 18, 5   @ (the fight is near the top of the screen: no higher than this)
	aol_fx_wait
	playmoncry SPECIES_CHARIZARD, CRY_MODE_NORMAL
	aol_fx_stream 9, 14, 10, 12, 7, 16, 6, 0, 2, 24
	delay 16
	playse SE_M_BARRIER
	aol_fx_rings 6, 16, 8, 0, 1, 0, 3, 6
	aol_fx_wait
	waitmoncry
	aol_fly LOCALID_CAMEO_ZARD, 0, 2, 0, 16, 18, 1
	aol_cameo_out LOCALID_CAMEO_ZARD
	showobjectat LOCALID_AOL_CB_MON, MAP_CERULEAN_CAVE_B1F
	@ both leap clear and go again, harder
	playse SE_LEDGE
	applymovement LOCALID_AOL_CB_MEWTWO, AoL_Movement_CB_HopUp
	applymovement LOCALID_AOL_CB_MON, AoL_Movement_CB_HopUp
	waitmovement LOCALID_AOL_CB_MEWTWO
	waitmovement LOCALID_AOL_CB_MON
	aol_fx_stream 11, 15, 8, 0, 8, 15, 16, 0, 0, 30
	aol_fx_shadowball 6, 15, 8, 0, 8, 15, 16, 0, 8, 14, 1
	aol_fx_wait
	playse SE_M_EXPLOSION
	aol_fx_burst 8, 15, 16, 0, 3
	aol_fx_burst 9, 15, 8, -8, 2, 6
	aol_fx_shake 3, 16, 2
	aol_fx_wait
	playse SE_LEDGE
	applymovement LOCALID_AOL_CB_MEWTWO, AoL_Movement_CB_HopDown
	applymovement LOCALID_AOL_CB_MON, AoL_Movement_CB_HopDown
	waitmovement LOCALID_AOL_CB_MEWTWO
	waitmovement LOCALID_AOL_CB_MON
	@ MEWTWO gets through: SHADOW BALL, then PSYCHIC. CHARIZARD is driven back, close to done
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	aol_fx_shadowball 6, 16, 8, 0, 11, 16, 8, 0, 12, 14
	aol_fx_wait
	aol_fx_burst 11, 16, 8, 0, 1
	aol_fx_shake 2, 10, 2
	playmoncry SPECIES_CHARIZARD, CRY_MODE_WEAK
	applymovement LOCALID_AOL_CB_MON, AoL_Movement_CB_PushedBack
	waitmovement 0
	waitmoncry
	aol_fx_wait
	aol_fx_psychic 6, 16, 8, 0, 12, 16, 8, 0
	aol_fx_wait
	aol_fx_rings 12, 16, 8, 0, 0, 1, 3, 5
	aol_fx_burst 12, 16, 8, 0, 0
	aol_fx_shake 2, 12, 2
	playmoncry SPECIES_CHARIZARD, CRY_MODE_WEAK
	applymovement LOCALID_AOL_CB_MON, AoL_Movement_CB_Rattle
	waitmovement 0
	waitmoncry
	aol_fx_wait
	applymovement LOCALID_AOL_CB_RED, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_CB_Charizard2, MSGBOX_DEFAULT
	closemessage
	aol_fx_wait
	@ BLAZE
	playse SE_M_SACRED_FIRE
	aol_fx_burst 12, 16, 8, 4, 6, 30
	aol_fx_burst 12, 16, 0, -2, 6, 40
	aol_fx_burst 12, 16, 16, -2, 6, 50
	aol_fx_burst 12, 16, 8, -10, 6, 60
	aol_fx_sparkles 12, 16, 8, 0, 2, 2, 14, 70, 3
	aol_fx_rings 12, 16, 8, 0, 4, 0, 3, 8
	aol_fx_tint 4, 7, 12, 50, 16
	aol_fx_burst 12, 16, 8, -4, 6
	aol_fx_burst 12, 16, 2, -8, 6, 10
	aol_fx_burst 12, 16, 14, -8, 6, 20
	playmoncry SPECIES_CHARIZARD, CRY_MODE_ENCOUNTER
	delay 80
	msgbox AoL_Text_CB_Blaze, MSGBOX_DEFAULT
	closemessage
	aol_fx_wait
	applymovement LOCALID_AOL_CB_MON, AoL_Movement_CB_StepIn
	waitmovement 0
	@ FLAMETHROWER, straight through
	msgbox AoL_Text_CB_Charizard3, MSGBOX_DEFAULT
	closemessage
	aol_fx_burst 11, 16, 8, 0, 6
	aol_fx_burst 11, 16, 12, -6, 6, 24
	aol_fx_burst 11, 16, 4, -6, 6, 48
	aol_fx_stream 11, 16, 8, 0, 6, 16, 8, 0, 0, 70
	delay 30
	aol_fx_burst 6, 16, 8, 0, 6
	aol_fx_shake 2, 24, 2
	delay 30
	playse SE_M_EXPLOSION
	aol_fx_burst 6, 16, 8, 0, 3
	aol_fx_burst 6, 16, 2, -8, 2, 6
	aol_fx_burst 6, 16, 14, 4, 6, 12
	playmoncry SPECIES_MEWTWO, CRY_MODE_WEAK
	applymovement LOCALID_AOL_CB_MEWTWO, AoL_Movement_CB_Rattle
	waitmovement 0
	waitmoncry
	aol_fx_wait
	delay 30
	@ an ULTRA BALL: it breaks out
	applymovement LOCALID_AOL_CB_RED, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	aol_fx_ball 13, 17, 8, 0, 6, 16, 8, -4, 0, AOL_BALL_ULTRA
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_CB_MEWTWO
	fadescreenswapbuffers FADE_FROM_WHITE
	setvar VAR_0x8004, 12
	setvar VAR_0x8005, 2
	special AoL_FxBallBreak
	aol_fx_wait
	addobject LOCALID_AOL_CB_MEWTWO
	aol_fx_burst 6, 16, 8, 0, 0
	aol_fx_rings 6, 16, 8, 0, 0, 0, 2, 6
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	aol_fx_shake 1, 8, 2
	waitmoncry
	aol_fx_wait
	applymovement LOCALID_AOL_CB_RED, Common_Movement_ExclamationMark
	waitmovement 0
	@ another FLAMETHROWER: MEWTWO slips it...
	playmoncry SPECIES_CHARIZARD, CRY_MODE_NORMAL
	aol_fx_stream 11, 16, 8, 0, 6, 16, 8, 0, 0, 34
	delay 8
	playse SE_M_TELEPORT
	applymovement LOCALID_AOL_CB_MEWTWO, AoL_Movement_CB_DodgeUp
	waitmovement 0
	aol_fx_wait
	waitmoncry
	applymovement LOCALID_AOL_CB_MEWTWO, AoL_Movement_CB_DodgeBack
	waitmovement 0
	@ ...and CHARIZARD is already there. MEGA PUNCH
	msgbox AoL_Text_CB_Charizard4, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_CB_MON, AoL_Movement_CB_Lunge
	waitmovement 0
	applymovement LOCALID_AOL_CB_MON, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	playse SE_M_MEGA_KICK2
	aol_fx_burst 6, 16, 8, 0, 0
	aol_fx_burst 6, 16, 10, -6, 0, 4
	aol_fx_rings 6, 16, 8, 0, 5, 0, 2, 5
	aol_fx_shake 3, 14, 2
	playmoncry SPECIES_MEWTWO, CRY_MODE_WEAK
	applymovement LOCALID_AOL_CB_MON, AoL_Movement_CB_LungeBack
	waitmovement 0
	aol_cb_mewtwo OBJ_EVENT_GFX_AOL_MEWTWO_KNEEL
	waitmoncry
	aol_fx_wait
	delay 50
	@ the ULTRA BALL
	applymovement LOCALID_AOL_CB_RED, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	aol_fx_ball 13, 17, 8, 0, 6, 16, 8, -4, 0, AOL_BALL_ULTRA
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_CB_MEWTWO
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_ballcatch 12
	aol_fx_wait
	fadeoutbgm 1
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	setflag FLAG_AOL_RED_CAUGHT_MEWTWO
	applymovement LOCALID_AOL_CB_MON, AoL_Movement_LegendHop
	waitmovement 0
	msgbox AoL_Text_CB_Caught, MSGBOX_DEFAULT
	closemessage
	aol_lc_return LOCALID_AOL_CB_MON, 11, 16
	aol_fx_wait
	delay 20
	@ RED turns and sees you
	applymovement LOCALID_AOL_CB_RED, Common_Movement_WalkInPlaceFasterLeft
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox AoL_Text_CC_Red2, MSGBOX_DEFAULT
	closemessage
	@ and he is gone, on LAPRAS
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_AOL_CB_RED
	removeobject LOCALID_AOL_CB_LAPRAS
	setflag FLAG_AOL_HIDE_CERULEAN_RED
	fadescreenswapbuffers FADE_FROM_BLACK
	fadedefaultbgm
	releaseall
	end

@ dodges are jumps out of the way and back
AoL_Movement_CB_DodgeUp:
	lock_facing_direction
	jump_2_up
	unlock_facing_direction
	step_end

AoL_Movement_CB_DodgeBack:
	lock_facing_direction
	jump_2_down
	unlock_facing_direction
	step_end

AoL_Movement_CB_DodgeDown:
	lock_facing_direction
	jump_2_down
	unlock_facing_direction
	step_end

AoL_Movement_CB_DodgeDownBack:
	lock_facing_direction
	jump_2_up
	unlock_facing_direction
	step_end

AoL_Movement_CB_HopUp:
	lock_facing_direction
	jump_up
	unlock_facing_direction
	step_end

AoL_Movement_CB_HopDown:
	lock_facing_direction
	jump_down
	unlock_facing_direction
	step_end

AoL_Movement_CB_Rattle:
	lock_facing_direction
	walk_in_place_faster_left
	walk_in_place_faster_left
	unlock_facing_direction
	step_end

AoL_Movement_CB_PushedBack:
	lock_facing_direction
	walk_fast_right
	unlock_facing_direction
	step_end

AoL_Movement_CB_StepIn:
	walk_left
	step_end

@ MEGA PUNCH: CHARIZARD runs right up to MEWTWO, hits it, and springs back
AoL_Movement_CB_Lunge:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

AoL_Movement_CB_LungeBack:
	lock_facing_direction
	jump_2_right
	jump_2_right
	unlock_facing_direction
	step_end

@ ---------------------------------------------------------------- the tournament ferry waits for RED
@ this used to end here, so Lilycove, the port nearest Mt. Pyre, sailed nowhere
@ just when Mom calls you home. It offers the other regions now, then the S.S. Tidal as before.
AoL_EventScript_WT_FerryNotYet::
	msgbox AoL_Text_WT_FerryNotYet, MSGBOX_DEFAULT
AoL_EventScript_WT_LilycoveRegions::
	setvar VAR_0x8008, FR_REGION_HOENN
	msgbox FourRegions_Text_AlsoRegionFerry, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FourRegions_EventScript_RegionFerry
	goto LilycoveCity_Harbor_EventScript_FerryAttendantTickets

@ ---------------------------------------------------------------- text
AoL_Text_MomCallHome::
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "Phone: Mom\p"
	.string "Mom: {PLAYER}? Oh, {PLAYER}!\n"
	.string "It's really you!\p"
	.string "Prof. Oak came by the house.\n"
	.string "He told me everything.\p"
	.string "That mountain. The fighting.\n"
	.string "That poor Steven…\p"
	.string "I've been sitting by this phone\n"
	.string "all day. I couldn't eat a thing.\p"
	.string "You come home. Right now.\n"
	.string "Do you hear me? Right now.\p"
	.string "… … …I love you.\p"
	.string "Click!$"

AoL_Text_HomeMom1::
	.string "Mom: {PLAYER}!$"

AoL_Text_HomeMom2::
	.string "Mom: Oh, look at you…\n"
	.string "You're really here.\p"
	.string "Every time that phone rang,\n"
	.string "I thought…\p"
	.string "… … … … … …$"

AoL_Text_HomeMom3::
	.string "Mom: I'm not crying.\n"
	.string "I'm just glad, that's all.\p"
	.string "I missed you. Every single day.\p"
	.string "Prof. Oak says you were very brave.\n"
	.string "I'd rather have you safe than brave.\p"
	.string "…But I'm so proud of you.$"

AoL_Text_HomeMom4::
	.string "Mom: I love you, {PLAYER}.\n"
	.string "Don't you ever forget it.$"

AoL_Text_HomeMomLeagues::
	.string "Mom: Oh! And the Champion of Sinnoh,\n"
	.string "on top of everything!\p"
	.string "That's four Leagues! Four!\p"
	.string "I meant it about the bigger shelf.\p"
	.string "Sit down, sit down.\n"
	.string "I'll make your favourite.$"

AoL_Text_HomeMomDinner::
	.string "Mom: Dinner, then your own bed\n"
	.string "tonight. Champion's orders.\p"
	.string "Well… Mom's orders. No arguments!$"

AoL_Text_HomeMom5::
	.string "Mom: Good morning, sleepyhead!\n"
	.string "You slept like a rock.\p"
	.string "It's so nice having you home,\n"
	.string "{PLAYER}.\p"
	.string "Go on, then. I know you can't sit\n"
	.string "still for long.\p"
	.string "Just call your mother once in\n"
	.string "a while, OK?$"

AoL_Text_OakTip1::
	.string "Oak: Hey! {PLAYER}!$"

AoL_Text_OakTip2::
	.string "Oak: Home at last! Your mother has\n"
	.string "hardly slept. I'm glad you're safe.\p"
	.string "And I never did get to say it. Four\n"
	.string "regions, four Leagues, and Champion of\l"
	.string "every one of them.\p"
	.string "No Trainer has ever done that. Not one.\p"
	.string "Pallet Town is proud of you, {PLAYER}.\p"
	.string "Oh! Red popped into the lab this\n"
	.string "morning. Didn't say much, as usual.\p"
	.string "“A cave. Near Cerulean.” That was all I\n"
	.string "got out of him!\p"
	.string "Off training, I expect. Knowing him,\n"
	.string "anyway.$"

AoL_Text_CB_Gengar1::
	.string "Red: …Gengar. Again.$"

AoL_Text_CB_Gengar2::
	.string "Red: …One hit.$"

AoL_Text_CB_Articuno1::
	.string "Red: …Articuno.$"

AoL_Text_CB_Articuno2::
	.string "Red: …Ice Beam.$"

AoL_Text_CB_Articuno3::
	.string "Red: …It broke the ice.\n"
	.string "…Come back.$"

AoL_Text_CB_Charizard1::
	.string "Red: …Charizard.\n"
	.string "…You're all I have left.$"

AoL_Text_CB_Charizard2::
	.string "Red: …Charizard!$"

AoL_Text_CB_Blaze::
	.string "Charizard's Blaze flared up!$"

AoL_Text_CB_Charizard3::
	.string "Red: …Flamethrower!$"

AoL_Text_CB_Charizard4::
	.string "Red: …Mega Punch!$"

AoL_Text_CB_Caught::
	.string "Red caught Mewtwo!\p"
	.string "Red's Pokédex is complete!$"

AoL_Text_CC_Red2::
	.string "Red: …{PLAYER}.\p"
	.string "…It wanted me to find it.\p"
	.string "…That's all of them.\n"
	.string "…See you at the tournament.$"

AoL_Text_WT_FerryNotYet::
	.string "The ferries to the World Tournament\n"
	.string "haven't started sailing yet.\p"
	.string "We're still waiting to hear from\n"
	.string "some of the invited Trainers.$"
