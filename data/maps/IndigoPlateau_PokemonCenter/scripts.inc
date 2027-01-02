IndigoPlateau_PokemonCenter_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, IndigoPlateau_PokemonCenter_OnTransition
	.byte 0

IndigoPlateau_PokemonCenter_OnTransition:
	setrespawn HEAL_LOCATION_JOHTO_INDIGOPLATEAU_POKEMONCENTER
	setvar VAR_JOHTO_LEAGUE_STATE, 1
	end

IndigoPlateau_PokemonCenter_EventScript_Nurse1::
	setvar VAR_0x800B, LOCALID_INDIGOPLATEAU_POKEMONCENTER_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

IndigoPlateau_PokemonCenter_EventScript_Cry2::
	lock
	faceplayer
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox Johto_CherryGrove_Pokecenter_Text_Chansey, MSGBOX_DEFAULT
	waitmoncry
	release
	end

IndigoPlateau_PokemonCenter_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_IndigoPlateau_Text_CooltrainerM, MSGBOX_DEFAULT
	release
	end

IndigoPlateau_PokemonCenter_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_IndigoPlateau_Text_ShigyNinja, MSGBOX_DEFAULT
	release
	end

Johto_IndigoPlateau_Text_CooltrainerM:
	.string "At the Pokémon League, you'll get\n"
	.string "tested by the Elite Four.\p"
	.string "You have to beat them all. If you\n"
	.string "lose, you have to start all over!$"

Johto_IndigoPlateau_Text_ShigyNinja:
	.string "Congrats on making it here!\p"
	.string "I've seen tons of Trainers come\n"
	.string "through here over the years, and\l"
	.string "all of them are wonderfully unique.\p"
	.string "You should be proud of yourself\n"
	.string "for getting this far!\p"
	.string "Now, go get 'em!$"

