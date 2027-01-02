AzaleaTown_PokemonCenter_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AzaleaTown_PokemonCenter_OnTransition
	.byte 0

AzaleaTown_PokemonCenter_OnTransition:
	setrespawn HEAL_LOCATION_JOHTO_AZALEATOWN_POKEMONCENTER
	end

AzaleaTown_PokemonCenter_EventScript_Nurse1::
	setvar VAR_0x800B, LOCALID_AZALEATOWN_POKEMONCENTER_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

AzaleaTown_PokemonCenter_EventScript_Cry2::
	lock
	faceplayer
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox Johto_CherryGrove_Pokecenter_Text_Chansey, MSGBOX_DEFAULT
	waitmoncry
	release
	end

AzaleaTown_PokemonCenter_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_AzaleaPokecenter_Text_PokefanF, MSGBOX_DEFAULT
	release
	end

AzaleaTown_PokemonCenter_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_AzaleaPokecenter_Text_FishingGuru, MSGBOX_DEFAULT
	release
	end

AzaleaTown_PokemonCenter_EventScript_Chat5::
	lock
	faceplayer
	msgbox Johto_AzaleaPokecenter_Text_Gentleman, MSGBOX_DEFAULT
	release
	end

AzaleaTown_PokemonCenter_EventScript_Sign6::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

AzaleaTown_PokemonCenter_EventScript_Sign7::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

Johto_AzaleaPokecenter_Text_PokefanF:
	.string "Do you know about Berries?\p"
	.string "Crack one open, hollow it out and\n"
	.string "fit it with a special device.\p"
	.string "Then you can catch Pokémon with it.\p"
	.string "Before Poké Balls were invented,\n"
	.string "everyone used Berries.$"

Johto_AzaleaPokecenter_Text_FishingGuru:
	.string "Bill's PC can store up to 30\n"
	.string "Pokémon per Box.$"

Johto_AzaleaPokecenter_Text_Gentleman:
	.string "Do your Pokémon know field moves?\p"
	.string "Those moves can be used even if\n"
	.string "your Pokémon has fainted.$"

