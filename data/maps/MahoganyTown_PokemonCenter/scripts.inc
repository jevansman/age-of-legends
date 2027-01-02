MahoganyTown_PokemonCenter_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MahoganyTown_PokemonCenter_OnTransition
	.byte 0

MahoganyTown_PokemonCenter_OnTransition:
	setrespawn HEAL_LOCATION_JOHTO_MAHOGANYTOWN_POKEMONCENTER
	end

MahoganyTown_PokemonCenter_EventScript_Nurse1::
	setvar VAR_0x800B, LOCALID_MAHOGANYTOWN_POKEMONCENTER_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

MahoganyTown_PokemonCenter_EventScript_Cry2::
	lock
	faceplayer
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox Johto_CherryGrove_Pokecenter_Text_Chansey, MSGBOX_DEFAULT
	waitmoncry
	release
	end

MahoganyTown_PokemonCenter_EventScript_Chat3::
	goto_if_set FLAG_AOL_MAHOGANY_DONE, AoL_EventScript_MahoganyRocketsRan  @ test 225
	lock
	faceplayer
	msgbox Johto_MahoganyTown_PokemonCenter_Text_PokefanM, MSGBOX_DEFAULT
	release
	end

MahoganyTown_PokemonCenter_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_MahoganyTown_PokemonCenter_Text_Youngster, MSGBOX_DEFAULT
	release
	end

MahoganyTown_PokemonCenter_EventScript_Chat5::
	lock
	faceplayer
	msgbox Johto_MahoganyTown_PokemonCenter_Text_CooltrainerF, MSGBOX_DEFAULT
	release
	end

MahoganyTown_PokemonCenter_EventScript_Sign6::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

MahoganyTown_PokemonCenter_EventScript_Sign7::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

Johto_MahoganyTown_PokemonCenter_Text_PokefanM:
	.string "What's this? Team Rocket has come\n"
	.string "back?\p"
	.string "I saw some men in black at Lake of\n"
	.string "Rage…$"

Johto_MahoganyTown_PokemonCenter_Text_Youngster:
	.string "I stop my Pokémon from evolving too\n"
	.string "early.\p"
	.string "I make them learn certain moves\n"
	.string "before I let them evolve.$"

Johto_MahoganyTown_PokemonCenter_Text_CooltrainerF:
	.string "Pokémon do become stronger when they\n"
	.string "evolve,\p"
	.string "but they also learn moves more\n"
	.string "slowly.$"

