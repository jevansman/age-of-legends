Route32_PokemonCenter_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route32_PokemonCenter_OnTransition
	.byte 0

Route32_PokemonCenter_OnTransition:
	setrespawn HEAL_LOCATION_JOHTO_ROUTE32_POKEMONCENTER
	end

Route32_PokemonCenter_EventScript_Nurse1::
	setvar VAR_0x800B, LOCALID_ROUTE32_POKEMONCENTER_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

Route32_PokemonCenter_EventScript_Cry2::
	lock
	faceplayer
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox Johto_CherryGrove_Pokecenter_Text_Chansey, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Route32_PokemonCenter_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_Route32_Pokecenter_Text_CooltrainerF, MSGBOX_DEFAULT
	release
	end

Route32_PokemonCenter_EventScript_Sign4::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

Route32_PokemonCenter_EventScript_Sign5::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

Johto_Route32_Pokecenter_Text_CooltrainerF:
	.string "What should I make my Pokémon hold?\p"
	.string "Maybe an item that increases\n"
	.string "Attack power…$"

