StarkMountain_Room3_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, StarkMountain_Room3_OnFrameSN
	map_script MAP_SCRIPT_ON_TRANSITION, StarkMountain_Room3_OnTransitionSN
	.byte 0

StarkMountain_Room3_OnTransitionSN:
	call StarkMountain_Room3_EventScript_SNVis_STARK_R3
	call StarkMountain_Room3_EventScript_SNVis_STARK_R3_HIDDEN
	@ Age of Legends test 112: no HEATRAN event or sprite here; he's a wild POKeMON in STARK MOUNTAIN.
	end

StarkMountain_Room3_EventScript_SNVis_STARK_R3:
	setflag FLAG_SN_HIDE_STARK_R3
	@ Age of Legends test 108: Platinum's Stark Mountain story (CHARON, BUCK, LOOKER, HEATRAN)
	@ is cut. LUCAS catching HEATRAN here is to come.
	goto StarkMountain_Room3_EventScript_SNVis_STARK_R3_End
	goto_if_unset FLAG_SN_GAME_CLEAR, StarkMountain_Room3_EventScript_SNVis_STARK_R3_End
	goto_if_unset FLAG_SN_STARK_R1_DONE, StarkMountain_Room3_EventScript_SNVis_STARK_R3_End
	goto_if_set FLAG_SN_STARK_R3_DONE, StarkMountain_Room3_EventScript_SNVis_STARK_R3_End
	clearflag FLAG_SN_HIDE_STARK_R3
StarkMountain_Room3_EventScript_SNVis_STARK_R3_End:
	return

StarkMountain_Room3_EventScript_SNVis_STARK_R3_HIDDEN:
	setflag FLAG_SN_HIDE_STARK_R3_HIDDEN
	goto StarkMountain_Room3_EventScript_SNVis_STARK_R3_HIDDEN_End
	clearflag FLAG_SN_HIDE_STARK_R3_HIDDEN
StarkMountain_Room3_EventScript_SNVis_STARK_R3_HIDDEN_End:
	return

StarkMountain_Room3_EventScript_SNCharon::
	setvar VAR_TEMP_E, 1
	goto_if_set FLAG_SN_HIDE_STARK_R3, StarkMountain_Room3_EventScript_SNCharon_End
	lockall
	msgbox StarkMountain_Room3_EventScript_SNCharon_T1, MSGBOX_DEFAULT
	closemessage
	checkfollowernpc
	goto_if_eq VAR_RESULT, FALSE, StarkMountain_Room3_EventScript_SNCharon_NoBuck
	msgbox StarkMountain_Room3_EventScript_SNCharon_T2, MSGBOX_DEFAULT
	closemessage
StarkMountain_Room3_EventScript_SNCharon_NoBuck:
	applymovement LOCALID_SN_STARK_R3_CHARON, Common_Movement_FaceDown
	applymovement LOCALID_SN_STARK_R3_GRUNT1, Common_Movement_FaceDown
	applymovement LOCALID_SN_STARK_R3_GRUNT2, Common_Movement_FaceDown
	waitmovement 0
	msgbox StarkMountain_Room3_EventScript_SNCharon_T3, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_EventScript_SNCharon_T4, MSGBOX_DEFAULT
	playmoncry SPECIES_CROAGUNK, CRY_MODE_NORMAL
	waitmoncry
	closemessage
	clearflag FLAG_SN_HIDE_STARK_R3_HIDDEN
	aol_walk_in LOCALID_SN_STARK_CROAGUNK, 8, 11, 0, 4  @ test 127: darts in from off screen
	applymovement LOCALID_SN_STARK_CROAGUNK, StarkMountain_Room3_EventScript_SNCharon_CroagunkGrab
	waitmovement 0
	playse SE_M_STRENGTH
	removeobject LOCALID_SN_STARK_MAGMA_STONE
	waitse
	applymovement LOCALID_SN_STARK_R3_CHARON, Common_Movement_FaceUp
	waitmovement 0
	msgbox StarkMountain_Room3_EventScript_SNCharon_T5, MSGBOX_DEFAULT
	closemessage
	delay 15
	msgbox StarkMountain_Room3_EventScript_SNCharon_T6, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SN_STARK_CROAGUNK, StarkMountain_Room3_EventScript_SNCharon_CroagunkBack
	waitmovement 0
	removeobject LOCALID_SN_STARK_CROAGUNK
	playse SE_M_ROCK_THROW
	removeobject LOCALID_SN_STARK_ROCK_LOOKER
	addobject LOCALID_SN_STARK_R3_LOOKER
	waitse
	applymovement LOCALID_SN_STARK_R3_CHARON, Common_Movement_FaceRight
	waitmovement 0
	msgbox StarkMountain_Room3_EventScript_SNCharon_T7, MSGBOX_DEFAULT
	closemessage
	msgbox StarkMountain_Room3_EventScript_SNCharon_T8, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SN_STARK_R3_GRUNT1, Common_Movement_ExclamationMark
	applymovement LOCALID_SN_STARK_R3_GRUNT2, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox StarkMountain_Room3_EventScript_SNCharon_T9, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_EventScript_SNCharon_T10, MSGBOX_DEFAULT
	closemessage
	delay 15
	msgbox StarkMountain_Room3_EventScript_SNCharon_T11, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SN_STARK_R3_GRUNT1, StarkMountain_Room3_EventScript_SNCharon_GruntRun1
	applymovement LOCALID_SN_STARK_R3_GRUNT2, StarkMountain_Room3_EventScript_SNCharon_GruntRun2
	waitmovement 0
	removeobject LOCALID_SN_STARK_R3_GRUNT1
	removeobject LOCALID_SN_STARK_R3_GRUNT2
	msgbox StarkMountain_Room3_EventScript_SNCharon_T12, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_EventScript_SNCharon_T13, MSGBOX_DEFAULT
	closemessage
	@ test 127: the police come in through the entrance (6,15), one after the other
	setobjectxyperm LOCALID_SN_STARK_POLICE1, 6, 15
	addobject LOCALID_SN_STARK_POLICE1
	playse SE_EXIT
	applymovement LOCALID_SN_STARK_POLICE1, StarkMountain_Room3_Movement_AoLPolice1In
	delay 16
	setobjectxyperm LOCALID_SN_STARK_POLICE2, 6, 15
	addobject LOCALID_SN_STARK_POLICE2
	playse SE_EXIT
	applymovement LOCALID_SN_STARK_POLICE2, StarkMountain_Room3_Movement_AoLPolice2In
	waitmovement 0
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SN_STARK_R3_CHARON
	removeobject LOCALID_SN_STARK_POLICE1
	removeobject LOCALID_SN_STARK_POLICE2
	fadescreen FADE_FROM_BLACK
	msgbox StarkMountain_Room3_EventScript_SNCharon_T14, MSGBOX_DEFAULT
	applymovement LOCALID_SN_STARK_R3_LOOKER, Common_Movement_FacePlayer
	waitmovement 0
	msgbox StarkMountain_Room3_EventScript_SNCharon_T15, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SN_HIDE_STARK_R3
	setflag FLAG_SN_HIDE_STARK_R3_HIDDEN
	setflag FLAG_SN_STARK_R3_DONE
	destroyfollowernpc
	warp MAP_STARK_MOUNTAIN, WARP_ID_NONE, 12, 8
	waitstate
StarkMountain_Room3_EventScript_SNCharon_End:
	end

StarkMountain_Room3_EventScript_SNCharon_CroagunkGrab:
	walk_fast_up
	step_end

StarkMountain_Room3_EventScript_SNCharon_CroagunkBack:
	walk_fast_down
	step_end

StarkMountain_Room3_EventScript_SNCharon_GruntRun1:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

StarkMountain_Room3_EventScript_SNCharon_GruntRun2:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

StarkMountain_Room3_Movement_AoLPolice1In:
	walk_up
	walk_left
	walk_up
	walk_up
	step_end

StarkMountain_Room3_Movement_AoLPolice2In:
	walk_up
	walk_right
	walk_up
	walk_up
	step_end

StarkMountain_Room3_EventScript_SNCharon_T1:
	.string "Charon: ...Cyrus disappeared. Mars and\n"
	.string "Jupiter quit.\p"
	.string "Saturn said he would look after what\n"
	.string "remains of Team Galactic.\p"
	.string "But he won’t join me. So foolish of him!\p"
	.string "So very foolish of the rest of them!\n"
	.string "Throwing away Team Galactic!\p"
	.string "After all the effort we took as a team\n"
	.string "to make it grow...\p"
	.string "That power could have made us rich\n"
	.string "beyond imagination.\p"
	.string "But, enough of that. The Magma Stone\n"
	.string "will be mine.$"

StarkMountain_Room3_EventScript_SNCharon_T2:
	.string "Buck: Hey, you! Team Galactic! What’s\n"
	.string "going on here?!$"

StarkMountain_Room3_EventScript_SNCharon_T3:
	.string "Charon: Eh? What’s this, then? Chased\n"
	.string "me here, have you?\p"
	.string "I like seeing children try their best,\n"
	.string "but too bad for you--you’re too late.\p"
	.string "With this Magma Stone I will let awaken\n"
	.string "the legendary Heatran!\p"
	.string "I will control the volcano’s eruptions\n"
	.string "to extort money by the millions!\p"
	.string "Fear me! For I am Charon! The boss of\n"
	.string "the reborn Team Galactic!$"

StarkMountain_Room3_EventScript_SNCharon_T4:
	.string "???: Go, go, go!$"

StarkMountain_Room3_EventScript_SNCharon_T5:
	.string "Charon: No! The Magma Stone!\p"
	.string "What?! What is going on?!$"

StarkMountain_Room3_EventScript_SNCharon_T6:
	.string "???: Excellent work, Croagunk!$"

StarkMountain_Room3_EventScript_SNCharon_T7:
	.string "Looker: Pah!\p"
	.string "Disguising myself as a boulder for\n"
	.string "stakeout was not easy!$"

StarkMountain_Room3_EventScript_SNCharon_T8:
	.string "Now, old-timer, the International\n"
	.string "Police cordially requests your\l"
	.string "cooperation.\p"
	.string "I am sure you have much to tell us\n"
	.string "about the new Team Galactic.\p"
	.string "With Cyrus, Mars, and Jupiter gone, you\n"
	.string "are all that is left.$"

StarkMountain_Room3_EventScript_SNCharon_T9:
	.string "Grunt 1: Hey! It’s the International\n"
	.string "Police!$"

StarkMountain_Room3_EventScript_SNCharon_T10:
	.string "Grunt 2: Yeah! It’s the International\n"
	.string "Police all right!\p"
	.string "There’s only one thing to be done!$"

StarkMountain_Room3_EventScript_SNCharon_T11:
	.string "Grunt 1: Run away! Grunt 2: Run away!$"

StarkMountain_Room3_EventScript_SNCharon_T12:
	.string "Charon: Gah... What a mess...\p"
	.string "...Uh, International Police? What are\n"
	.string "you saying? I know nothing!\p"
	.string "A new Team Galactic? Extorting with\n"
	.string "Heatran?\p"
	.string "Merely the blathering of this harmless\n"
	.string "old man! All said in jest!\p"
	.string "Besides, among Team Galactic’s\n"
	.string "Commanders, I was the most junior...$"

StarkMountain_Room3_EventScript_SNCharon_T13:
	.string "Looker: You can tell us all about it. We\n"
	.string "have plenty of time.\p"
	.string "Oh, no, no. No resisting arrest. You\n"
	.string "can’t win three-on-one, no?\p"
	.string "OK, Officers, over here, if you will.$"

StarkMountain_Room3_EventScript_SNCharon_T14:
	.string "Looker: He is an old man. This heat\n"
	.string "cannot be good for him.\p"
	.string "Quickly, take him somewhere cool. Yes,\n"
	.string "the cooler will do!$"

StarkMountain_Room3_EventScript_SNCharon_T15:
	.string "Looker: {PLAYER}!\p"
	.string "And you, unfamiliar boy! I wish to say\n"
	.string "something.\p"
	.string "First, it is too hot! Let us exit this\n"
	.string "environment!$"

StarkMountain_Room3_OnFrameSN:
	map_script_2 VAR_TEMP_E, 0, StarkMountain_Room3_EventScript_SNCharon
	.2byte 0

@ ---------------------------------------------------------------------------------------------------------
@ Age of Legends test 112: "use stark mountain to find that theyve discovered the Adamant
@ Crystal". GALACTIC's drill (FightArea_GalacticBase_*) bored all the way into this room: the shaft is the
@ hole at the top (6,2). One grunt was left behind to pack up. You beat him, he blurts out what CHARON took,
@ and the camera goes up to the empty shaft.
StarkMountain_Room3_EventScript_AoLCrystalScene::
	goto_if_set FLAG_AOL_STARK_CRYSTAL_SEEN, StarkMountain_Room3_EventScript_AoLCrystalEnd
	goto_if_unset FLAG_AOL_GBASE_DRILL_OFF, StarkMountain_Room3_EventScript_AoLStillShaking
	lockall
	setvar VAR_TEMP_1, 1
	playse SE_PIN
	applymovement LOCALID_AOL_STARK_GRUNT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_AOL_STARK_GRUNT, Common_Movement_FaceDown
	waitmovement 0
	msgbox StarkMountain_Room3_Text_AoLGruntSpotted, MSGBOX_DEFAULT
	closemessage
	sn_walktoplayer LOCALID_AOL_STARK_GRUNT, SN_SPEED_FAST, 0, 0
	waitmovement LOCALID_AOL_STARK_GRUNT
	sn_playerface LOCALID_AOL_STARK_GRUNT, 1
	waitmovement OBJ_EVENT_ID_PLAYER
	msgbox StarkMountain_Room3_Text_AoLGruntIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_AOL_STARK_GRUNT, StarkMountain_Room3_Text_AoLGruntDefeat
	msgbox StarkMountain_Room3_Text_AoLGruntBlurts, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_AoLGruntOops, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_AOL_STARK_GRUNT
	setflag FLAG_AOL_STARK_CRYSTAL_SEEN
	fadescreen FADE_FROM_BLACK
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, StarkMountain_Room3_Movement_AoLCameraUp
	waitmovement 0
	msgbox StarkMountain_Room3_Text_AoLShaft, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, StarkMountain_Room3_Movement_AoLCameraDown
	waitmovement 0
	special RemoveCameraObject
	releaseall
StarkMountain_Room3_EventScript_AoLCrystalEnd:
	end

@ nobody has to go to the Battle Tower first, and the grunt here says the drill is dead: until it is, the shaking
@ sends you back a step
StarkMountain_Room3_EventScript_AoLStillShaking:
	lockall
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	msgbox StarkMountain_Room3_Text_AoLStillShaking, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, StarkMountain_Room3_Movement_AoLBackOff
	waitmovement 0
	releaseall
	end

StarkMountain_Room3_Movement_AoLBackOff:
	walk_down
	step_end

StarkMountain_Room3_Text_AoLStillShaking:
	.string "The whole cavern is shaking!\n"
	.string "It’s too dangerous to go any further.\p"
	.string "Team Galactic’s drill must still be\n"
	.string "running under the Battle Tower…$"

@ talked to before the trigger (he only stands here until the scene has played)
StarkMountain_Room3_EventScript_AoLGruntTalk::
	goto StarkMountain_Room3_EventScript_AoLCrystalScene

StarkMountain_Room3_Movement_AoLCameraUp:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

StarkMountain_Room3_Movement_AoLCameraDown:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

StarkMountain_Room3_Text_AoLGruntSpotted:
	.string "Wh-what?! A kid?!$"

StarkMountain_Room3_Text_AoLGruntIntro:
	.string "The drill's dead, everyone's cleared\n"
	.string "out, and I'm stuck down here packing\l"
	.string "up the gear!\p"
	.string "This is all your fault, isn't it?!$"

StarkMountain_Room3_Text_AoLGruntDefeat:
	.string "Ugh! This day just keeps getting\n"
	.string "worse!$"

StarkMountain_Room3_Text_AoLGruntBlurts:
	.string "Fine, you win! Doesn't matter anyway!\p"
	.string "The drill broke through right up there,\n"
	.string "and Charon pulled the Adamant Crystal\l"
	.string "out of the rock before you showed up!\p"
	.string "The crystal of Dialga, master of time!\p"
	.string "The Boss is collecting all three\n"
	.string "relics. The Crystal, the Globe and the\l"
	.string "Orb. Then nobody can stop him!$"

StarkMountain_Room3_Text_AoLGruntOops:
	.string "...Uh. Forget I said that.$"

StarkMountain_Room3_Text_AoLShaft:
	.string "At the top of the cavern, a shaft has\n"
	.string "been drilled clean through the rock...\p"
	.string "...and at its end, a perfectly round\n"
	.string "hollow, still warm.\p"
	.string "Something was cut out of here.$"
