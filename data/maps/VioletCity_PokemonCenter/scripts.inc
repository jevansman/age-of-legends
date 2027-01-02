VioletCity_PokemonCenter_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VioletCity_PokemonCenter_OnTransition
	.byte 0

VioletCity_PokemonCenter_OnTransition:
	setrespawn HEAL_LOCATION_JOHTO_VIOLETCITY_POKEMONCENTER
	end

VioletCity_PokemonCenter_EventScript_Nurse1::
	setvar VAR_0x800B, LOCALID_VIOLETCITY_POKEMONCENTER_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

VioletCity_PokemonCenter_EventScript_Cry2::
	lock
	faceplayer
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox Johto_CherryGrove_Pokecenter_Text_Chansey, MSGBOX_DEFAULT
	waitmoncry
	release
	end

VioletCity_PokemonCenter_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_VioletCity_PokeCenter_Text_Gentleman, MSGBOX_DEFAULT
	release
	end

VioletCity_PokemonCenter_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_VioletCity_PokeCenter_Text_Youngster, MSGBOX_DEFAULT
	release
	end

VioletCity_PokemonCenter_EventScript_Chat5::
	lock
	faceplayer
	msgbox Johto_VioletCity_PokeCenter_Text_GameboyKid, MSGBOX_DEFAULT
	release
	end

VioletCity_PokemonCenter_EventScript_Chat6::
	lock
	faceplayer
	msgbox Johto_VioletCity_PokeCenter_Text_BooksAreGreat, MSGBOX_DEFAULT
	release
	end

VioletCity_PokemonCenter_EventScript_Sign7::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

VioletCity_PokemonCenter_EventScript_Sign8::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

@ Age of Legends test 109: it was you, in KANTO, just before you came to JOHTO.
Johto_VioletCity_PokeCenter_Text_Gentleman:
	.string "Have you heard the news from Kanto?\p"
	.string "Team Rocket took over Silph Co.,\n"
	.string "and their Boss turned out to be\l"
	.string "the Viridian Gym Leader!\p"
	.string "A young Trainer sent the lot of\n"
	.string "them packing, they say.\p"
	.string "…Hold on. That was you, wasn't it?\p"
	.string "Then keep your eyes open. I've seen\n"
	.string "Rocket types around Johto lately.$"

@ Chapter 4 notes: "No point in anyone in the games saying what level pokemon will obey you."
Johto_VioletCity_PokeCenter_Text_Youngster:
	.string "Pokémon are smart. They can tell\n"
	.string "when a Trainer really cares.\p"
	.string "Treat them well, and they'll give\n"
	.string "you everything in battle.$"

Johto_VioletCity_PokeCenter_Text_GameboyKid:
	.string "A guy named Bill made the\n"
	.string "Pokémon PC storage system.$"

Johto_VioletCity_PokeCenter_Text_BooksAreGreat:
	.string "While my Pokémon are recovering\n"
	.string "I love to read a good book.$"

