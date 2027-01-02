EcruteakCity_PokemonCenter_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EcruteakCity_PokemonCenter_OnTransition
	.byte 0

EcruteakCity_PokemonCenter_OnTransition:
	setrespawn HEAL_LOCATION_JOHTO_ECRUTEAKCITY_POKEMONCENTER
	end

EcruteakCity_PokemonCenter_EventScript_Nurse1::
	setvar VAR_0x800B, LOCALID_ECRUTEAKCITY_POKEMONCENTER_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

EcruteakCity_PokemonCenter_EventScript_Cry2::
	lock
	faceplayer
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox Johto_CherryGrove_Pokecenter_Text_Chansey, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EcruteakCity_PokemonCenter_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_EcruteakCity_PokemonCenter1F_Text_GymGuide, MSGBOX_DEFAULT
	release
	end

EcruteakCity_PokemonCenter_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_EcruteakCity_PokemonCenter1F_Text_PokefanM, MSGBOX_DEFAULT
	release
	end

EcruteakCity_PokemonCenter_EventScript_Chat5::
	lock
	faceplayer
	msgbox Johto_EcruteakCity_PokemonCenter1F_Text_CooltrainerF, MSGBOX_DEFAULT
	release
	end

EcruteakCity_PokemonCenter_EventScript_Sign6::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

EcruteakCity_PokemonCenter_EventScript_Sign7::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

Johto_EcruteakCity_PokemonCenter1F_Text_GymGuide:
	.string "Lake of Rage…\p"
	.string "The appearance of a Gyarados\n"
	.string "swarm…\p"
	.string "I smell a conspiracy. I know it!$"

Johto_EcruteakCity_PokemonCenter1F_Text_PokefanM:
	.string "The way the Kimono Girls dance is\n"
	.string "marvelous.\p"
	.string "Just like the way they use their\n"
	.string "Pokémon.$"

Johto_EcruteakCity_PokemonCenter1F_Text_CooltrainerF:
	.string "Morty, the Gym Leader, is soooo\n"
	.string "cool.\p"
	.string "His Pokémon are really tough too.$"

