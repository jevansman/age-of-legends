PokemonMansion_2F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, PokemonMansion_2F_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, PokemonMansion_2F_AoLOnTransition
	.byte 0

PokemonMansion_2F_AoLOnTransition::
	call AoL_EventScript_MansionRocketsSetup
	end

PokemonMansion_2F_OnLoad::
	call_if_set FLAG_POKEMON_MANSION_SWITCH_STATE, PokemonMansion_EventScript_PressSwitch_2F
	end

PokemonMansion_2F_EventScript_Statue::
	lockall
	setvar VAR_0x8004, 1
	call PokemonMansion_EventScript_SecretSwitch
	playse SE_UNLOCK
	special DrawWholeMapView
	waitse
	releaseall
	end

PokemonMansion_2F_EventScript_DiaryJuly5th::
	msgbox PokemonMansion_1F_Text_NewMonDiscoveredInGuyanaJungle, MSGBOX_SIGN
	end

PokemonMansion_2F_EventScript_DiaryJuly10th::
	msgbox PokemonMansion_1F_Text_ChristenedDiscoveredMonMew, MSGBOX_SIGN
	end

PokemonMansion_2F_EventScript_Arnie::
	trainerbattle_single TRAINER_BURGLAR_ARNIE, PokemonMansion_1F_Text_ArnieIntro, PokemonMansion_1F_Text_ArnieDefeat
	msgbox PokemonMansion_1F_Text_ArniePostBattle, MSGBOX_AUTOCLOSE
	end

PokemonMansion_Text_PressSecretSwitch::
	.string "A secret switch!\p"
	.string "Press it?$"

PokemonMansion_Text_WhoWouldnt::
	.string "Who wouldn't?$"

PokemonMansion_Text_NotQuiteYet::
	.string "Not quite yet!$"

PokemonMansion_1F_Text_ArnieIntro::
	.string "I can't get out!\n"
	.string "This old place is one big puzzle.$"

PokemonMansion_1F_Text_ArnieDefeat::
	.string "Oh, no!\n"
	.string "My bag of loot!$"

PokemonMansion_1F_Text_ArniePostBattle::
	.string "The switches here open and close\n"
	.string "alternating sets of doors.$"

@ Age of Legends test 108: the diaries are GIOVANNI's lab notes now. The MEWTWO here
@ was made on his orders, and MEW is being kept in this lab.
PokemonMansion_1F_Text_NewMonDiscoveredInGuyanaJungle::
	.string "Lab Notes: July 5\n"
	.string "Guyana, South America.\p"
	.string "After months in the jungle,\n"
	.string "Mew captured.$"

PokemonMansion_1F_Text_ChristenedDiscoveredMonMew::
	.string "Lab Notes: July 10\n"
	.string "Mew delivered to this lab.\p"
	.string "The Boss wants a clone made\n"
	.string "from its DNA.$"

