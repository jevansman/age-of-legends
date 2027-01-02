JubilifeCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, JubilifeCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

JubilifeCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_JUBILIFE_CITY
	end

JubilifeCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_JUBILIFE_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

JubilifeCity_PokemonCenter_1F_EventScript_PtNpc1::
	msgbox JubilifeCity_PokemonCenter_1F_Text_PtNpc1, MSGBOX_NPC
	end

JubilifeCity_PokemonCenter_1F_Text_PtNpc1:
	.string "You can still catch a Pokémon if you\n"
	.string "already have six traveling with you.\p"
	.string "It automatically gets sent to the PC\n"
	.string "network in Pokémon Centers.\p"
	.string "Knowing that, I can keep on catching\n"
	.string "more and more Pokémon!\p"
	.string "It'll make it more fun to check the PC\n"
	.string "in any Pokémon Center!$"

JubilifeCity_PokemonCenter_1F_EventScript_PtNpc2::
	msgbox JubilifeCity_PokemonCenter_1F_Text_PtNpc2, MSGBOX_NPC
	end

JubilifeCity_PokemonCenter_1F_Text_PtNpc2:
	.string "Did you know the PC looks after every\n"
	.string "Pokémon you've ever caught?\p"
	.string "Whichever region they came from,\n"
	.string "they're all in there waiting for you.$"

JubilifeCity_PokemonCenter_1F_EventScript_PtNpc3::
	msgbox JubilifeCity_PokemonCenter_1F_Text_PtNpc3, MSGBOX_NPC
	end

JubilifeCity_PokemonCenter_1F_Text_PtNpc3:
	.string "You know how Pokémon have types like\n"
	.string "Water, Fire, and Grass?\p"
	.string "Well, all types have strengths and\n"
	.string "weaknesses against other types.$"
