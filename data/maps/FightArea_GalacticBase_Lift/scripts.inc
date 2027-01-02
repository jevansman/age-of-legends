@ Age of Legends test 110: the Galactic base lift. A grunt runs it. VAR_AOL_GBASE_LIFT says where you
@ got in (the lobby sets 0, the corridor below sets 1).

FightArea_GalacticBase_Lift_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FightArea_GalacticBase_Lift_OnFrame
	.byte 0

FightArea_GalacticBase_Lift_OnFrame:
	map_script_2 VAR_TEMP_0, 0, FightArea_GalacticBase_Lift_EventScript_Ride
	.2byte 0

FightArea_GalacticBase_Lift_EventScript_Ride::
	lockall
	setvar VAR_TEMP_0, 1
	applymovement LOCALID_PLAYER, FightArea_GalacticBase_Lift_Movement_PlayerIn
	waitmovement 0
	applymovement LOCALID_GBASE_LIFT_GRUNT, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_eq VAR_AOL_GBASE_LIFT, 1, FightArea_GalacticBase_Lift_EventScript_RideUp
	msgbox FightArea_GalacticBase_Lift_Text_GoingDown, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GBASE_LIFT_GRUNT, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	waitse
	setvar VAR_0x8005, 4
	setvar VAR_0x8006, 0
	special MoveElevator
	delay 20
	applymovement LOCALID_GBASE_LIFT_GRUNT, Common_Movement_FacePlayer
	waitmovement 0
	msgbox FightArea_GalacticBase_Lift_Text_Bottom, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, FightArea_GalacticBase_Lift_Movement_PlayerOut
	waitmovement 0
	warp MAP_FIGHT_AREA_GALACTIC_BASE_CORRIDOR, 1, 3
	waitstate
	releaseall
	end

FightArea_GalacticBase_Lift_EventScript_RideUp::
	msgbox FightArea_GalacticBase_Lift_Text_GoingUp, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GBASE_LIFT_GRUNT, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	waitse
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 4
	special MoveElevator
	delay 20
	applymovement LOCALID_GBASE_LIFT_GRUNT, Common_Movement_FacePlayer
	waitmovement 0
	msgbox FightArea_GalacticBase_Lift_Text_Top, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, FightArea_GalacticBase_Lift_Movement_PlayerOut
	waitmovement 0
	warp MAP_FIGHT_AREA_GALACTIC_BASE_LOBBY, 14, 1
	waitstate
	releaseall
	end

FightArea_GalacticBase_Lift_EventScript_Operator::
	msgbox FightArea_GalacticBase_Lift_Text_GoingDown, MSGBOX_NPC
	end

FightArea_GalacticBase_Lift_Movement_PlayerIn:
	walk_up
	walk_up
	face_down
	step_end

FightArea_GalacticBase_Lift_Movement_PlayerOut:
	walk_down
	walk_down
	step_end

FightArea_GalacticBase_Lift_Text_GoingDown:
	.string "Going down. Way down.\n"
	.string "Hold on to something.$"

FightArea_GalacticBase_Lift_Text_Bottom:
	.string "This is as far down as it goes.\n"
	.string "Commander Mars is at the drill.$"

FightArea_GalacticBase_Lift_Text_GoingUp:
	.string "Going up? Lucky you.\n"
	.string "I'm stuck in here all day.$"

FightArea_GalacticBase_Lift_Text_Top:
	.string "Ground floor. Out you get.$"
