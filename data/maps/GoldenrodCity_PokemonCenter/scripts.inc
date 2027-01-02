GoldenrodCity_PokemonCenter_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodCity_PokemonCenter_OnTransition
	.byte 0

GoldenrodCity_PokemonCenter_OnTransition:
	setrespawn HEAL_LOCATION_JOHTO_GOLDENRODCITY_POKEMONCENTER
	end

GoldenrodCity_PokemonCenter_EventScript_Nurse1::
	setvar VAR_0x800B, LOCALID_GOLDENRODCITY_POKEMONCENTER_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

GoldenrodCity_PokemonCenter_EventScript_Cry2::
	lock
	faceplayer
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox Johto_CherryGrove_Pokecenter_Text_Chansey, MSGBOX_DEFAULT
	waitmoncry
	release
	end

GoldenrodCity_PokemonCenter_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_GoldenrodCity_PokemonCenter_LassText, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_PokemonCenter_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_GoldenrodCity_PokemonCenter_GameboyKidText1, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_PokemonCenter_EventScript_Chat5::
	lock
	faceplayer
	msgbox Johto_GoldenrodCity_PokemonCenter_GrannyText, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_PokemonCenter_EventScript_Chat6::
	lock
	faceplayer
	msgbox Johto_GoldenrodCity_PokemonCenter_GameboyKidText2, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_PokemonCenter_EventScript_Sign7::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

GoldenrodCity_PokemonCenter_EventScript_Sign8::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

Johto_GoldenrodCity_PokemonCenter_LassText:
	.string "A higher level Pokémon doesn't\n"
	.string "always win.\p"
	.string "After all, it may have a type\n"
	.string "disadvantage.\p"
	.string "I don't think there is a single\n"
	.string "Pokémon that is the toughest.$"

Johto_GoldenrodCity_PokemonCenter_GameboyKidText1:
	.string "This is a special Pokémon Center.\n"
	.string "The roof is made of gold!$"

Johto_GoldenrodCity_PokemonCenter_GrannyText:
	.string "I just love living in the big city!\n"
	.string "I moved here when I was a young\l"
	.string "Trainer, like you!$"

Johto_GoldenrodCity_PokemonCenter_GameboyKidText2:
	.string "I told my brother that the roof is\n"
	.string "made of real gold. He'll believe\l"
	.string "anything!$"

