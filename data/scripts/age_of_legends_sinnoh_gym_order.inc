@ Age of Legends: "no it must be done in exact order". Sinnoh's gyms go Roark, Gardenia,
@ Fantina, Maylene, Crasher Wake, Byron, Candice, Volkner, like Kanto's (age_of_legends_kanto_gym_order.inc). Walk into a
@ gym without the badge before it and you are stopped at the door and put back outside. Checked once per map load
@ from each gym's ON_FRAME table (VAR_TEMP_9 is free in all seven gyms).

AoL_EventScript_SinnohGymOrder_End::
	end

AoL_EventScript_SinnohGymOrder_Eterna::
	setvar VAR_TEMP_9, 1
	goto_if_set FLAG_BADGE01_GET, AoL_EventScript_SceneGate_Eterna  @ test 163: scene gate
	lockall
	msgbox AoL_Text_SinnohGymOrder_Eterna, MSGBOX_DEFAULT
	closemessage
	warp MAP_ETERNA_CITY, 2
	waitstate
	releaseall
	end

AoL_Text_SinnohGymOrder_Eterna:
	.string "Whoa, hold on there!\p"
	.string "Gardenia only battles Trainers\n"
	.string "with the Coal Badge.\p"
	.string "Go and beat Roark in\n"
	.string "Oreburgh City first!$"

AoL_EventScript_SinnohGymOrder_Hearthome::
	setvar VAR_TEMP_9, 1
	goto_if_set FLAG_BADGE02_GET, AoL_EventScript_SinnohGymOrder_End
	lockall
	msgbox AoL_Text_SinnohGymOrder_Hearthome, MSGBOX_DEFAULT
	closemessage
	warp MAP_HEARTHOME_CITY, 12
	waitstate
	releaseall
	end

AoL_Text_SinnohGymOrder_Hearthome:
	.string "Whoa, hold on there!\p"
	.string "Fantina only battles Trainers\n"
	.string "with the Forest Badge.\p"
	.string "Go and beat Gardenia in\n"
	.string "Eterna City first!$"

AoL_EventScript_SinnohGymOrder_Veilstone::
	setvar VAR_TEMP_9, 1
	goto_if_set FLAG_BADGE03_GET, AoL_EventScript_SceneGate_Veilstone  @ test 163: scene gate
	lockall
	msgbox AoL_Text_SinnohGymOrder_Veilstone, MSGBOX_DEFAULT
	closemessage
	warp MAP_VEILSTONE_CITY, 11
	waitstate
	releaseall
	end

AoL_Text_SinnohGymOrder_Veilstone:
	.string "Whoa, hold on there!\p"
	.string "Maylene only battles Trainers\n"
	.string "with the Relic Badge.\p"
	.string "Go and beat Fantina in\n"
	.string "Hearthome City first!$"

AoL_EventScript_SinnohGymOrder_Pastoria::
	setvar VAR_TEMP_9, 1
	goto_if_set FLAG_BADGE04_GET, AoL_EventScript_SceneGate_Pastoria  @ test 163: scene gate
	lockall
	msgbox AoL_Text_SinnohGymOrder_Pastoria, MSGBOX_DEFAULT
	closemessage
	warp MAP_PASTORIA_CITY, 1
	waitstate
	releaseall
	end

AoL_Text_SinnohGymOrder_Pastoria:
	.string "Whoa, hold on there!\p"
	.string "Crasher Wake only battles Trainers\n"
	.string "with the Cobble Badge.\p"
	.string "Go and beat Maylene in\n"
	.string "Veilstone City first!$"

AoL_EventScript_SinnohGymOrder_Canalave::
	setvar VAR_TEMP_9, 1
	goto_if_unset FLAG_BADGE05_GET, AoL_EventScript_SinnohGymOrder_CanalaveNo
	@ Chapter 4 notes: Iron Island before the 6th badge. Byron's out there until the
	@ Lustrous Globe scene is done (FLAG_AOL_IRON_GLOBE_SEEN).
	goto_if_set FLAG_AOL_IRON_GLOBE_SEEN, AoL_EventScript_SceneGate_Canalave  @ test 163: scene gate
	goto_if_set FLAG_BADGE06_GET, AoL_EventScript_SinnohGymOrder_End
	lockall
	msgbox AoL_Text_SinnohGymOrder_ByronAway, MSGBOX_DEFAULT
	closemessage
	warp MAP_CANALAVE_CITY, 1
	waitstate
	releaseall
	end
AoL_EventScript_SinnohGymOrder_CanalaveNo:
	lockall
	msgbox AoL_Text_SinnohGymOrder_Canalave, MSGBOX_DEFAULT
	closemessage
	warp MAP_CANALAVE_CITY, 1
	waitstate
	releaseall
	end

AoL_Text_SinnohGymOrder_Canalave:
	.string "Whoa, hold on there!\p"
	.string "Byron only battles Trainers\n"
	.string "with the Fen Badge.\p"
	.string "Go and beat Crasher Wake in\n"
	.string "Pastoria City first!$"

AoL_EventScript_SinnohGymOrder_Snowpoint::
	setvar VAR_TEMP_9, 1
	goto_if_set FLAG_BADGE06_GET, AoL_EventScript_SceneGate_Snowpoint  @ test 163: scene gate
	lockall
	msgbox AoL_Text_SinnohGymOrder_Snowpoint, MSGBOX_DEFAULT
	closemessage
	warp MAP_SNOWPOINT_CITY, 6
	waitstate
	releaseall
	end

AoL_Text_SinnohGymOrder_Snowpoint:
	.string "Whoa, hold on there!\p"
	.string "Candice only battles Trainers\n"
	.string "with the Mine Badge.\p"
	.string "Go and beat Byron in\n"
	.string "Canalave City first!$"

AoL_EventScript_SinnohGymOrder_Sunyshore::
	setvar VAR_TEMP_9, 1
	goto_if_set FLAG_BADGE07_GET, AoL_EventScript_SceneGate_Sunyshore  @ test 163: scene gate
	lockall
	msgbox AoL_Text_SinnohGymOrder_Sunyshore, MSGBOX_DEFAULT
	closemessage
	warp MAP_SUNYSHORE_CITY, 8
	waitstate
	releaseall
	end

AoL_Text_SinnohGymOrder_Sunyshore:
	.string "Whoa, hold on there!\p"
	.string "Volkner only battles Trainers\n"
	.string "with the Icicle Badge.\p"
	.string "Go and beat Candice in\n"
	.string "Snowpoint City first!$"

AoL_Text_SinnohGymOrder_ByronAway:
	.string "Gym guide: Sorry, the Gym's closed!\n"
	.string "Byron isn't here.\p"
	.string "Word is Team Galactic are digging\n"
	.string "in his old mine on Iron Island.\p"
	.string "He went straight out there. Ask\n"
	.string "Eldritch at the docks for a ride!$"
