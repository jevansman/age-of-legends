TurnbackCave_GiratinaRoom_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, AoL_EventScript_DistortionPortalOurResume   @ test 170: the portal, there as you arrive
	map_script MAP_SCRIPT_ON_TRANSITION, TurnbackCave_GiratinaRoom_OnTransitionSN
	map_script MAP_SCRIPT_ON_LOAD, AoL_EventScript_TurnbackRiftLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TurnbackCave_GiratinaRoom_OnFrame
	.byte 0

@ Age of Legends test 165: the portal to the Distortion World opens where the boulder was, once Red has given you
@ Mewtwo (until Giratina is yours). GIRATINA itself waits on the other side now.
TurnbackCave_GiratinaRoom_OnFrame:
	map_script_2 VAR_TEMP_4, 0, AoL_EventScript_TurnbackRiftOpen
	.2byte 0

TurnbackCave_GiratinaRoom_EventScript_PtSign1::
	msgbox TurnbackCave_GiratinaRoom_Text_PtSign1, MSGBOX_SIGN
	end

TurnbackCave_GiratinaRoom_Text_PtSign1:
	.string "An ancient carving...\p"
	.string "“A place where two worlds overlap...”\p"
	.string "In its centre is a round hollow where\n"
	.string "something used to sit.$"

TurnbackCave_GiratinaRoom_EventScript_PtSign2::
	msgbox TurnbackCave_GiratinaRoom_Text_PtSign2, MSGBOX_SIGN
	end

TurnbackCave_GiratinaRoom_Text_PtSign2:
	.string "This is...\p"
	.string "That where life sparkles... That where\n"
	.string "life has faded...\p"
	.string "A place where two worlds overlap...$"

TurnbackCave_GiratinaRoom_EventScript_PtSign3::
	msgbox TurnbackCave_GiratinaRoom_Text_PtSign3, MSGBOX_SIGN
	end

TurnbackCave_GiratinaRoom_Text_PtSign3:
	.string "This is...\p"
	.string "That where life sparkles... That where\n"
	.string "life has faded...\p"
	.string "A place where two worlds overlap...$"

TurnbackCave_GiratinaRoom_EventScript_PtSign4::
	msgbox TurnbackCave_GiratinaRoom_Text_PtSign4, MSGBOX_SIGN
	end

TurnbackCave_GiratinaRoom_Text_PtSign4:
	.string "It's a portal leading to the\n"
	.string "Distortion World...\p"
	.string "It doesn't feel safe to go any closer.$"

TurnbackCave_GiratinaRoom_OnTransitionSN:
	call TurnbackCave_GiratinaRoom_EventScript_AoLVisGrunt
	call TurnbackCave_GiratinaRoom_EventScript_SNVis_GIRATINA
	end

TurnbackCave_GiratinaRoom_EventScript_SNVis_GIRATINA:
	setflag FLAG_SN_HIDE_GIRATINA
	@ Age of Legends: GIRATINA waits here to be caught only once you are WORLD CHAMPION
	@.
	goto TurnbackCave_GiratinaRoom_EventScript_SNVis_GIRATINA_End  @ test 165: GIRATINA is in the Distortion World now
	goto_if_unset FLAG_AOL_WORLD_CHAMPION, TurnbackCave_GiratinaRoom_EventScript_SNVis_GIRATINA_End
	goto_if_set FLAG_SN_DONE_GIRATINA, TurnbackCave_GiratinaRoom_EventScript_SNVis_GIRATINA_End
	clearflag FLAG_SN_HIDE_GIRATINA
TurnbackCave_GiratinaRoom_EventScript_SNVis_GIRATINA_End:
	return

TurnbackCave_GiratinaRoom_EventScript_SNGIRATINA::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_GIRATINA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_GIRATINA, 70 @ test 113: post-World Tournament, same as Mewtwo in Cerulean Cave
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, TurnbackCave_GiratinaRoom_EventScript_GiratinaJoins   @ test 138: beaten, it joins you
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, TurnbackCave_GiratinaRoom_EventScript_SNGIRATINA_Ran
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, TurnbackCave_GiratinaRoom_EventScript_SNGIRATINA_Ran
	setflag FLAG_SN_DONE_GIRATINA
	setflag FLAG_SN_HIDE_GIRATINA
	goto Common_EventScript_RemoveStaticPokemon
	end

TurnbackCave_GiratinaRoom_EventScript_SNGIRATINA_Ran:
	setvar VAR_0x8004, SPECIES_GIRATINA
	goto Common_EventScript_LegendaryFlewAway
	end

@ ---------------------------------------------------------------------------------------------------------
@ Age of Legends test 112: "turnback cave to discover they found the griseous orb". A GALACTIC
@ grunt got lost in the maze after SATURN took the GRISEOUS ORB from the altar and left without him. The orb's
@ item ball is gone: the orb is GALACTIC's now (and GIRATINA takes it in the war).
TurnbackCave_GiratinaRoom_EventScript_AoLVisGrunt:
	setflag FLAG_AOL_HIDE_TURNBACK_GRUNT
	goto_if_set FLAG_AOL_TURNBACK_ORB_SEEN, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_WAR_OVER, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_TURNBACK_GRUNT
	return

TurnbackCave_GiratinaRoom_EventScript_AoLOrbScene::
	goto_if_set FLAG_AOL_HIDE_TURNBACK_GRUNT, TurnbackCave_GiratinaRoom_EventScript_AoLOrbEnd
	lockall
	setvar VAR_TEMP_1, 1
	playse SE_PIN
	applymovement LOCALID_AOL_TURNBACK_GRUNT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_AOL_TURNBACK_GRUNT, Common_Movement_FaceDown
	waitmovement 0
	msgbox TurnbackCave_GiratinaRoom_Text_AoLFinally, MSGBOX_DEFAULT
	closemessage
	sn_walktoplayer LOCALID_AOL_TURNBACK_GRUNT, SN_SPEED_FAST, 0, 0
	waitmovement LOCALID_AOL_TURNBACK_GRUNT
	sn_playerface LOCALID_AOL_TURNBACK_GRUNT, 1
	waitmovement OBJ_EVENT_ID_PLAYER
	msgbox TurnbackCave_GiratinaRoom_Text_AoLLost, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_AOL_TURNBACK_GRUNT, TurnbackCave_GiratinaRoom_Text_AoLDefeat
	msgbox TurnbackCave_GiratinaRoom_Text_AoLOrb1, MSGBOX_DEFAULT
	msgbox TurnbackCave_GiratinaRoom_Text_AoLOrb2, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_AOL_TURNBACK_GRUNT
	setflag FLAG_AOL_HIDE_TURNBACK_GRUNT
	setflag FLAG_AOL_TURNBACK_ORB_SEEN
	fadescreen FADE_FROM_BLACK
	releaseall
TurnbackCave_GiratinaRoom_EventScript_AoLOrbEnd:
	end

TurnbackCave_GiratinaRoom_EventScript_AoLGruntTalk::
	goto TurnbackCave_GiratinaRoom_EventScript_AoLOrbScene

TurnbackCave_GiratinaRoom_Text_AoLFinally:
	.string "A person! Finally, a real person!$"

TurnbackCave_GiratinaRoom_Text_AoLLost:
	.string "I've been lost in this cave for DAYS!\n"
	.string "Every door takes me back to the start!\p"
	.string "...Hang on. You're not from Team\n"
	.string "Galactic. Get away from that altar!$"

TurnbackCave_GiratinaRoom_Text_AoLDefeat:
	.string "Lost the battle AND lost in a cave.\n"
	.string "Great.$"

TurnbackCave_GiratinaRoom_Text_AoLOrb1:
	.string "You know what? I don't even care\n"
	.string "any more.\p"
	.string "Commander Saturn brought me down here\n"
	.string "to dig the Griseous Orb out of that\l"
	.string "altar.\p"
	.string "The orb of Giratina, the Pokémon\n"
	.string "banished to another world...\p"
	.string "He took it and left! He LEFT me!$"

TurnbackCave_GiratinaRoom_Text_AoLOrb2:
	.string "The Boss is collecting all three\n"
	.string "relics. The Orb, the Globe and the\l"
	.string "Crystal. Then he can call all three\l"
	.string "of them down...\p"
	.string "...Hey! Wait! Which way's the exit?!$"
