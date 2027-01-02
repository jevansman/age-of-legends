@ Age of Legends test 110: the Galactic base, down below (the Battle Tower corridor). Two grunts, the
@ door to the drill, and the lift panel at the left end.

FightArea_GalacticBase_Corridor_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FightArea_GalacticBase_Corridor_OnTransition
	.byte 0

FightArea_GalacticBase_Corridor_OnTransition:
	setvar VAR_AOL_GBASE_LIFT, 1
	end

FightArea_GalacticBase_Corridor_EventScript_GruntM::
	trainerbattle_single TRAINER_AOL_GBASE_HALL_M, FightArea_GalacticBase_Corridor_Text_GruntMIntro, FightArea_GalacticBase_Corridor_Text_GruntMDefeat
	msgbox FightArea_GalacticBase_Corridor_Text_GruntMAfter, MSGBOX_AUTOCLOSE
	end

FightArea_GalacticBase_Corridor_EventScript_GruntF::
	trainerbattle_single TRAINER_AOL_GBASE_HALL_F, FightArea_GalacticBase_Corridor_Text_GruntFIntro, FightArea_GalacticBase_Corridor_Text_GruntFDefeat
	msgbox FightArea_GalacticBase_Corridor_Text_GruntFAfter, MSGBOX_AUTOCLOSE
	end

FightArea_GalacticBase_Corridor_EventScript_LiftPanel::
	lockall
	msgbox FightArea_GalacticBase_Corridor_Text_LiftPanel, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FightArea_GalacticBase_Corridor_EventScript_LiftNo
	closemessage
	playse SE_ELEVATOR
	warp MAP_FIGHT_AREA_GALACTIC_BASE_LIFT, 2, 6
	waitstate
	releaseall
	end

FightArea_GalacticBase_Corridor_EventScript_LiftNo::
	releaseall
	end

FightArea_GalacticBase_Corridor_Text_GruntMIntro:
	.string "You came down in the lift?\n"
	.string "Then you're going back up beaten!$"

FightArea_GalacticBase_Corridor_Text_GruntMDefeat:
	.string "Beaten... me...$"

FightArea_GalacticBase_Corridor_Text_GruntMAfter:
	.string "The drill's through that door.\n"
	.string "So's the Commander. Good luck.$"

FightArea_GalacticBase_Corridor_Text_GruntFIntro:
	.string "Hot down here, isn't it?\n"
	.string "That's Stark Mountain's heat!$"

FightArea_GalacticBase_Corridor_Text_GruntFDefeat:
	.string "Too hot to handle...$"

FightArea_GalacticBase_Corridor_Text_GruntFAfter:
	.string "The drill pulls the heat up and we\n"
	.string "send it out along the power lines.\p"
	.string "Where to? Ask the Commander.$"

FightArea_GalacticBase_Corridor_Text_LiftPanel:
	.string "It's the lift.\n"
	.string "Go back up?$"
