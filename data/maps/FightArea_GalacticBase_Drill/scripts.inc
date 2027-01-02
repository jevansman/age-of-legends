@ Age of Legends test 110: the drill (the Battle Tower's battle room). The battle court is ripped up
@ for a drill boring into STARK MOUNTAIN; its heat powers GIOVANNI's relay pylons. MARS battles you
@ across it, then leaves through the back door to CHARON's lab.

FightArea_GalacticBase_Drill_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, FightArea_GalacticBase_Drill_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FightArea_GalacticBase_Drill_OnFrame
	.byte 0

@ once you've shut the drill down, its glow has gone cold
FightArea_GalacticBase_Drill_OnLoad:
	goto_if_unset FLAG_AOL_GBASE_DRILL_OFF, FightArea_GalacticBase_Drill_OnLoadEnd
	.include "data/maps/FightArea_GalacticBase_Drill/cool_drill.inc"
FightArea_GalacticBase_Drill_OnLoadEnd:
	end

FightArea_GalacticBase_Drill_OnFrame:
	map_script_2 VAR_TEMP_0, 0, FightArea_GalacticBase_Drill_EventScript_Enter
	.2byte 0

FightArea_GalacticBase_Drill_EventScript_Enter::
	setvar VAR_TEMP_0, 1
	goto_if_set FLAG_AOL_GBASE_DRILL_OFF, FightArea_GalacticBase_Drill_EventScript_EnterEnd
	lockall
	call FightArea_GalacticBase_Drill_EventScript_Rumble
	goto_if_set FLAG_AOL_GBASE_HIDE_MARS, FightArea_GalacticBase_Drill_EventScript_EnterRelease
	@ the camera looks up across the drill to MARS
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, FightArea_GalacticBase_Drill_Movement_CameraUp
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_GBASE_MARS, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox FightArea_GalacticBase_Drill_Text_MarsIntro, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, FightArea_GalacticBase_Drill_Movement_CameraDown
	waitmovement 0
	special RemoveCameraObject
	trainerbattle_no_intro TRAINER_AOL_GBASE_MARS, FightArea_GalacticBase_Drill_Text_MarsDefeat
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, FightArea_GalacticBase_Drill_Movement_CameraUp
	waitmovement 0
	msgbox FightArea_GalacticBase_Drill_Text_MarsAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GBASE_MARS, FightArea_GalacticBase_Drill_Movement_MarsLeaves
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_GBASE_MARS
	setflag FLAG_AOL_GBASE_HIDE_MARS
	applymovement LOCALID_CAMERA, FightArea_GalacticBase_Drill_Movement_CameraDown
	waitmovement 0
	special RemoveCameraObject
FightArea_GalacticBase_Drill_EventScript_EnterRelease::
	releaseall
FightArea_GalacticBase_Drill_EventScript_EnterEnd::
	end

FightArea_GalacticBase_Drill_EventScript_Rumble::
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	return

FightArea_GalacticBase_Drill_Movement_CameraUp:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

FightArea_GalacticBase_Drill_Movement_CameraDown:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	step_end

FightArea_GalacticBase_Drill_Movement_MarsLeaves:
	face_up
	delay_8
	walk_up
	set_invisible
	step_end

FightArea_GalacticBase_Drill_EventScript_Mars::
	msgbox FightArea_GalacticBase_Drill_Text_MarsAfter, MSGBOX_NPC
	end

FightArea_GalacticBase_Drill_EventScript_Drill::
	goto_if_set FLAG_AOL_GBASE_DRILL_OFF, FightArea_GalacticBase_Drill_EventScript_DrillOff
	msgbox FightArea_GalacticBase_Drill_Text_Drill, MSGBOX_SIGN
	end

FightArea_GalacticBase_Drill_EventScript_DrillOff::
	msgbox FightArea_GalacticBase_Drill_Text_DrillOff, MSGBOX_SIGN
	end

FightArea_GalacticBase_Drill_Text_MarsIntro:
	.string "Mars: Hey! YOU again?! Who let you\n"
	.string "down here?\p"
	.string "Ugh, that useless guard.\n"
	.string "I'll deal with him later.\p"
	.string "Hear that? That's my drill.\n"
	.string "It goes all the way down into\l"
	.string "Stark Mountain.\p"
	.string "The heat down there never runs out.\n"
	.string "We pull it up and send it along\l"
	.string "Giovanni's pylons.\p"
	.string "And it runs the tower on our roof.\n"
	.string "Giovanni's signal comes all the way\l"
	.string "from Goldenrod, and our dishes send\l"
	.string "it out across all of Sinnoh.\p"
	.string "Team Rocket gets its power.\n"
	.string "Team Galactic gets paid.\l"
	.string "Pretty smart, huh?\p"
	.string "And you want to switch it off.\n"
	.string "Yeah, I don't think so!$"

FightArea_GalacticBase_Drill_Text_MarsDefeat:
	.string "No way!\n"
	.string "My Pokémon...!$"

FightArea_GalacticBase_Drill_Text_MarsAfter:
	.string "Mars: Fine! Go bother Charon.\n"
	.string "He's through the back.\p"
	.string "He'll talk your ear off.\n"
	.string "Nobody else listens to him.\p"
	.string "Ugh! I need a break from this place.$"

FightArea_GalacticBase_Drill_Text_Drill:
	.string "A huge drill bores down into the\n"
	.string "ground. Hot air roars up the shaft!$"

FightArea_GalacticBase_Drill_Text_DrillOff:
	.string "The drill has stopped.\n"
	.string "Cool air drifts up the shaft.$"
