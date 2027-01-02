OlivineCity_PokemonCenter_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OlivineCity_PokemonCenter_OnTransition
	.byte 0

OlivineCity_PokemonCenter_OnTransition:
	setrespawn HEAL_LOCATION_JOHTO_OLIVINECITY_POKEMONCENTER
	end

OlivineCity_PokemonCenter_EventScript_Nurse1::
	setvar VAR_0x800B, LOCALID_OLIVINECITY_POKEMONCENTER_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

OlivineCity_PokemonCenter_EventScript_Cry2::
	lock
	faceplayer
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox Johto_CherryGrove_Pokecenter_Text_Chansey, MSGBOX_DEFAULT
	waitmoncry
	release
	end

OlivineCity_PokemonCenter_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_OlivineCity_Text_PokecenterFisher, MSGBOX_DEFAULT
	release
	end

OlivineCity_PokemonCenter_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_OlivineCity_Text_PokecenterTeacher, MSGBOX_DEFAULT
	release
	end

OlivineCity_PokemonCenter_EventScript_Sign5::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

OlivineCity_PokemonCenter_EventScript_Sign6::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

Johto_OlivineCity_Text_PokecenterFisher:
	.string "The food at the Olivine Café next\n"
	.string "door really builds you up.\p"
	.string "My Pokémon can move big boulders\n"
	.string "now without breaking a sweat!$"

Johto_OlivineCity_Text_PokecenterTeacher:
	.string "There's a person in Cianwood\n"
	.string "City across the sea.\p"
	.string "I heard him bragging about his\n"
	.string "rare Pokémon all the time.$"

