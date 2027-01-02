CherrygroveCity_PokemonCenter_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CherrygroveCity_PokemonCenter_OnTransition
	.byte 0

CherrygroveCity_PokemonCenter_OnTransition:
	setrespawn HEAL_LOCATION_JOHTO_CHERRYGROVECITY_POKEMONCENTER
	end

CherrygroveCity_PokemonCenter_EventScript_Nurse1::
	setvar VAR_0x800B, LOCALID_CHERRYGROVECITY_POKEMONCENTER_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

CherrygroveCity_PokemonCenter_EventScript_Cry2::
	lock
	faceplayer
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox Johto_CherryGrove_Pokecenter_Text_Chansey, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CherrygroveCity_PokemonCenter_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_CherryGrove_Pokecenter_Text_Lass, MSGBOX_DEFAULT
	release
	end

CherrygroveCity_PokemonCenter_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_CherryGrove_Pokecenter_Text_Fisher, MSGBOX_DEFAULT
	release
	end

CherrygroveCity_PokemonCenter_EventScript_Chat5::
	lock
	faceplayer
	msgbox Johto_CherryGrove_Pokecenter_Text_Gentleman, MSGBOX_DEFAULT
	release
	end

CherrygroveCity_PokemonCenter_EventScript_Sign6::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

CherrygroveCity_PokemonCenter_EventScript_Sign7::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

Johto_CherryGrove_Pokecenter_Text_Chansey:
	.string "Chansey: Chaan! Sii!$"

Johto_CherryGrove_Pokecenter_Text_Lass:
	.string "They say a watched pot never\n"
	.string "boils. But watching the clock\l"
	.string "in the Pokécenter makes time fly!$"

Johto_CherryGrove_Pokecenter_Text_Fisher:
	.string "It's great. I can store any number\n"
	.string "of Pokémon, and it's all free.$"

Johto_CherryGrove_Pokecenter_Text_Gentleman:
	.string "That PC is free for any\n"
	.string "Trainer to use.$"

