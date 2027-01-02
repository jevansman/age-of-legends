@ Age of Legends test 148: Nuzlocke messages (aol_rules.c picks one from FourRegions_GetPendingStoryScript)

AoL_EventScript_NuzlockeFallenOne::
	lockall
	msgbox AoL_Text_NuzlockeFallenOne, MSGBOX_DEFAULT
	releaseall
	end

AoL_EventScript_NuzlockeFallenMany::
	lockall
	msgbox AoL_Text_NuzlockeFallenMany, MSGBOX_DEFAULT
	releaseall
	end

AoL_EventScript_NuzlockeFromPC::
	lockall
	msgbox AoL_Text_NuzlockeFromPC, MSGBOX_DEFAULT
	releaseall
	end

AoL_EventScript_NuzlockeRunOver::
	lockall
	msgbox AoL_Text_NuzlockeRunOver, MSGBOX_DEFAULT
	releaseall
	end

AoL_EventScript_HardcoreGameOver::
	lockall
	playbgm MUS_NONE, FALSE
	msgbox AoL_Text_HardcoreGameOver, MSGBOX_DEFAULT
	special AoL_NuzlockeGameOver
	end

AoL_Text_LinkDeskClosed::
	.string "I'm sorry. This desk is closed\n"
	.string "until further notice.$"

AoL_Text_NuzlockeGiftWarning::
	.string "By your Nuzlocke rules, this will\n"
	.string "be your one Pokémon from this area.\p"
	.string "Go ahead?$"

AoL_Text_NuzlockeFallenOne:
	.string "{STR_VAR_2} fell in battle.\p"
	.string "It rests in the Memorial box now.$"

AoL_Text_NuzlockeFallenMany:
	.string "{STR_VAR_3} of your Pokémon fell\n"
	.string "in battle.\p"
	.string "They rest in the Memorial box now.$"

AoL_Text_NuzlockeFromPC:
	.string "Every Pokémon with you has fallen.\p"
	.string "{STR_VAR_1} came out of the PC\n"
	.string "to join you.$"

AoL_Text_NuzlockeRunOver:
	.string "You have no Pokémon left to\n"
	.string "battle with.\p"
	.string "Your Nuzlocke run is over, and the\n"
	.string "rules are lifted.\p"
	.string "Your fallen Pokémon are back with\n"
	.string "you, rested and healed.$"

AoL_Text_HardcoreGameOver:
	.string "Your whole team fell.\p"
	.string "Your Hardcore Nuzlocke run is over.\p"
	.string "This save will be erased, and the\n"
	.string "game will start again.$"

gText_AoL_NoBallNuzlocke::
	.string "The Nuzlocke rules won't let you\n"
	.string "catch this Pokémon.$"
