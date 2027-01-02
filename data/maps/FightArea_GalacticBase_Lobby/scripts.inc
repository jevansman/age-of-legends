@ Age of Legends test 110: Team Galactic has taken over the Battle Tower in the
@ Battle Zone. Grunts on the counters, two battle you, the third counter's grunt guards the lift.

FightArea_GalacticBase_Lobby_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FightArea_GalacticBase_Lobby_OnTransition
	.byte 0

FightArea_GalacticBase_Lobby_OnTransition:
	setvar VAR_AOL_GBASE_LIFT, 0
	@ once the drill is off, TEAM GALACTIC has cleared out (the lift guard too, if you never beat him)
	call_if_set FLAG_AOL_GBASE_DRILL_OFF, FightArea_GalacticBase_Lobby_EventScript_HideGuard
	end

FightArea_GalacticBase_Lobby_EventScript_HideGuard::
	setflag FLAG_AOL_GBASE_HIDE_GUARD
	return

FightArea_GalacticBase_Lobby_EventScript_Counter1::
	msgbox FightArea_GalacticBase_Lobby_Text_Counter1, MSGBOX_NPC
	end

FightArea_GalacticBase_Lobby_EventScript_Counter2::
	msgbox FightArea_GalacticBase_Lobby_Text_Counter2, MSGBOX_NPC
	end

FightArea_GalacticBase_Lobby_EventScript_Counter4::
	msgbox FightArea_GalacticBase_Lobby_Text_Counter4, MSGBOX_NPC
	end

FightArea_GalacticBase_Lobby_EventScript_GruntM::
	trainerbattle_single TRAINER_AOL_GBASE_LOBBY_M, FightArea_GalacticBase_Lobby_Text_GruntMIntro, FightArea_GalacticBase_Lobby_Text_GruntMDefeat
	msgbox FightArea_GalacticBase_Lobby_Text_GruntMAfter, MSGBOX_AUTOCLOSE
	end

FightArea_GalacticBase_Lobby_EventScript_GruntF::
	trainerbattle_single TRAINER_AOL_GBASE_LOBBY_F, FightArea_GalacticBase_Lobby_Text_GruntFIntro, FightArea_GalacticBase_Lobby_Text_GruntFDefeat
	msgbox FightArea_GalacticBase_Lobby_Text_GruntFAfter, MSGBOX_AUTOCLOSE
	end

FightArea_GalacticBase_Lobby_EventScript_Guard::
	trainerbattle_single TRAINER_AOL_GBASE_GUARD, FightArea_GalacticBase_Lobby_Text_GuardIntro, FightArea_GalacticBase_Lobby_Text_GuardDefeat, FightArea_GalacticBase_Lobby_EventScript_GuardLeaves
	goto FightArea_GalacticBase_Lobby_EventScript_GuardLeaves
	end

FightArea_GalacticBase_Lobby_EventScript_GuardLeaves::
	lockall
	msgbox FightArea_GalacticBase_Lobby_Text_GuardAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GBASE_GUARD, FightArea_GalacticBase_Lobby_Movement_GuardToDoor
	waitmovement 0
	opendoor 14, 1
	waitdooranim
	applymovement LOCALID_GBASE_GUARD, FightArea_GalacticBase_Lobby_Movement_GuardIn
	waitmovement 0
	closedoor 14, 1
	waitdooranim
	removeobject LOCALID_GBASE_GUARD
	setflag FLAG_AOL_GBASE_HIDE_GUARD
	releaseall
	end

FightArea_GalacticBase_Lobby_Movement_GuardToDoor:
	walk_up
	walk_up
	walk_up
	step_end

FightArea_GalacticBase_Lobby_Movement_GuardIn:
	walk_up
	set_invisible
	step_end

FightArea_GalacticBase_Lobby_EventScript_Notice::
	msgbox FightArea_GalacticBase_Lobby_Text_Notice, MSGBOX_SIGN
	end

FightArea_GalacticBase_Lobby_Text_Counter1:
	.string "The Battle Tower? Not any more.\n"
	.string "Team Galactic runs this place now.$"

FightArea_GalacticBase_Lobby_Text_Counter2:
	.string "Feel that rumble under the floor?\n"
	.string "That's the drill.\p"
	.string "Don't ask me what it's for.\n"
	.string "I just sit at this counter.$"

FightArea_GalacticBase_Lobby_Text_Counter4:
	.string "Seen the tower we built on the roof?\n"
	.string "The drill down below powers it.\p"
	.string "It passes on a signal for some big\n"
	.string "shot in Kanto. GIO-something.\p"
	.string "He pays well, anyway.$"

FightArea_GalacticBase_Lobby_Text_GruntMIntro:
	.string "Hey! This building belongs to\n"
	.string "Team Galactic now!$"

FightArea_GalacticBase_Lobby_Text_GruntMDefeat:
	.string "Aw, come on...$"

FightArea_GalacticBase_Lobby_Text_GruntMAfter:
	.string "Go on then. The guard at the lift\n"
	.string "won't let you past anyway.$"

FightArea_GalacticBase_Lobby_Text_GruntFIntro:
	.string "The whole Battle Zone is ours!\n"
	.string "Nobody gets near the drill!$"

FightArea_GalacticBase_Lobby_Text_GruntFDefeat:
	.string "Huh?! How?!$"

FightArea_GalacticBase_Lobby_Text_GruntFAfter:
	.string "That drill never stops.\n"
	.string "Day and night, it never stops.$"

FightArea_GalacticBase_Lobby_Text_GuardIntro:
	.string "Nobody goes down in the lift.\n"
	.string "Commander's orders!$"

FightArea_GalacticBase_Lobby_Text_GuardDefeat:
	.string "Wha--? Seriously?$"

FightArea_GalacticBase_Lobby_Text_GuardAfter:
	.string "Fine! Commander Mars will sort\n"
	.string "you out. She's down at the drill.\p"
	.string "I'm telling her you're coming!$"

FightArea_GalacticBase_Lobby_Text_Notice:
	.string "Team Galactic Notice\p"
	.string "This Battle Tower is closed.\n"
	.string "It is a signal tower now.\p"
	.string "Our work here powers the future.$"
