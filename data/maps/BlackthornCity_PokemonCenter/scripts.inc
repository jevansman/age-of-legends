BlackthornCity_PokemonCenter_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, BlackthornCity_PokemonCenter_OnTransition
	.byte 0

BlackthornCity_PokemonCenter_OnTransition:
	setrespawn HEAL_LOCATION_JOHTO_BLACKTHORNCITY_POKEMONCENTER
	end

BlackthornCity_PokemonCenter_EventScript_Nurse1::
	setvar VAR_0x800B, LOCALID_BLACKTHORNCITY_POKEMONCENTER_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

BlackthornCity_PokemonCenter_EventScript_Cry2::
	lock
	faceplayer
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox Johto_CherryGrove_Pokecenter_Text_Chansey, MSGBOX_DEFAULT
	waitmoncry
	release
	end

BlackthornCity_PokemonCenter_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_BlackthornCity_PokemonCenter1FGentlemanText, MSGBOX_DEFAULT
	release
	end

BlackthornCity_PokemonCenter_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_BlackthornCity_PokemonCenter1FTwinText, MSGBOX_DEFAULT
	release
	end

BlackthornCity_PokemonCenter_EventScript_Sign5::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

BlackthornCity_PokemonCenter_EventScript_Sign6::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

Johto_BlackthornCity_PokemonCenter1FGentlemanText:
	.string "Deep inside far-off Indigo\n"
	.string "Plateau is the Pokémon League.\p"
	.string "I hear the best Trainers gather\n"
	.string "there from around the country.$"

Johto_BlackthornCity_PokemonCenter1FTwinText:
	.string "There was this move I just had\n"
	.string "to teach my Pokémon.\p"
	.string "So I got the Move Deleter to make\n"
	.string "it forget an old move.$"

