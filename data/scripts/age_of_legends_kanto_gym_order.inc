@ Age of Legends test 129: "Kantos gyms should be in an exact order, not optional."
@ Brock, Misty, Surge, Erika, Koga, Sabrina, Blaine, Giovanni. Walk into a gym without the badge before it and the
@ GYM GUIDE stops you at the door and you are put back outside (Viridian already stays locked until 7 badges).
@ Checked once per map load from each gym's ON_FRAME table (VAR_TEMP_9 is free in all six gyms).

AoL_EventScript_KantoGymOrder_End::
	end

AoL_EventScript_KantoGymOrder_Cerulean::
	setvar VAR_TEMP_9, 1
	goto_if_set FLAG_KANTO_BADGE01_GET, AoL_EventScript_KantoGymOrder_End
	lockall
	msgbox AoL_Text_KantoGymOrder_Cerulean, MSGBOX_DEFAULT
	closemessage
	warp MAP_CERULEAN_CITY, 4
	waitstate
	releaseall
	end

AoL_Text_KantoGymOrder_Cerulean:
	.string "Whoa, hold on there!\p"
	.string "Misty only battles Trainers\n"
	.string "with the Boulder Badge.\p"
	.string "Go and beat Brock in\n"
	.string "Pewter City first!$"

AoL_EventScript_KantoGymOrder_Vermilion::
	setvar VAR_TEMP_9, 1
	goto_if_set FLAG_KANTO_BADGE02_GET, AoL_EventScript_KantoGymOrder_End
	lockall
	msgbox AoL_Text_KantoGymOrder_Vermilion, MSGBOX_DEFAULT
	closemessage
	warp MAP_VERMILION_CITY, 9
	waitstate
	releaseall
	end

AoL_Text_KantoGymOrder_Vermilion:
	.string "Whoa, hold on there!\p"
	.string "Lt. Surge only battles Trainers\n"
	.string "with the Cascade Badge.\p"
	.string "Go and beat Misty in\n"
	.string "Cerulean City first!$"

AoL_EventScript_KantoGymOrder_Celadon::
	setvar VAR_TEMP_9, 1
	goto_if_set FLAG_KANTO_BADGE03_GET, AoL_EventScript_SceneGate_Celadon  @ test 163: scene gate
	lockall
	msgbox AoL_Text_KantoGymOrder_Celadon, MSGBOX_DEFAULT
	closemessage
	warp MAP_CELADON_CITY, 6
	waitstate
	releaseall
	end

AoL_Text_KantoGymOrder_Celadon:
	.string "Whoa, hold on there!\p"
	.string "Erika only battles Trainers\n"
	.string "with the Thunder Badge.\p"
	.string "Go and beat Lt. Surge in\n"
	.string "Vermilion City first!$"

AoL_EventScript_KantoGymOrder_Fuchsia::
	setvar VAR_TEMP_9, 1
	goto_if_set FLAG_KANTO_BADGE04_GET, AoL_EventScript_SceneGate_Fuchsia  @ test 163: scene gate
	lockall
	msgbox AoL_Text_KantoGymOrder_Fuchsia, MSGBOX_DEFAULT
	closemessage
	warp MAP_FUCHSIA_CITY, 4
	waitstate
	releaseall
	end

AoL_Text_KantoGymOrder_Fuchsia:
	.string "Whoa, hold on there!\p"
	.string "Koga only battles Trainers\n"
	.string "with the Rainbow Badge.\p"
	.string "Go and beat Erika in\n"
	.string "Celadon City first!$"

AoL_EventScript_KantoGymOrder_Saffron::
	setvar VAR_TEMP_9, 1
	goto_if_set FLAG_KANTO_BADGE05_GET, AoL_EventScript_SceneGate_Saffron  @ test 163: scene gate
	lockall
	msgbox AoL_Text_KantoGymOrder_Saffron, MSGBOX_DEFAULT
	closemessage
	warp MAP_SAFFRON_CITY, 3
	waitstate
	releaseall
	end

AoL_Text_KantoGymOrder_Saffron:
	.string "Whoa, hold on there!\p"
	.string "Sabrina only battles Trainers\n"
	.string "with the Soul Badge.\p"
	.string "Go and beat Koga in\n"
	.string "Fuchsia City first!$"

AoL_EventScript_KantoGymOrder_Cinnabar::
	setvar VAR_TEMP_9, 1
	goto_if_set FLAG_KANTO_BADGE06_GET, AoL_EventScript_SceneGate_Cinnabar  @ test 163: scene gate
	lockall
	msgbox AoL_Text_KantoGymOrder_Cinnabar, MSGBOX_DEFAULT
	closemessage
	warp MAP_CINNABAR_ISLAND, 1
	waitstate
	releaseall
	end

AoL_Text_KantoGymOrder_Cinnabar:
	.string "Whoa, hold on there!\p"
	.string "Blaine only battles Trainers\n"
	.string "with the Marsh Badge.\p"
	.string "Go and beat Sabrina in\n"
	.string "Saffron City first!$"
