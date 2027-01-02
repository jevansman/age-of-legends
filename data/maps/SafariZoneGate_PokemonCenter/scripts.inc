SafariZoneGate_PokemonCenter_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SafariZoneGate_PokemonCenter_OnTransition
	.byte 0

SafariZoneGate_PokemonCenter_OnTransition:
	setrespawn HEAL_LOCATION_JOHTO_SAFARIZONEGATE_POKEMONCENTER
	end

SafariZoneGate_PokemonCenter_EventScript_Nurse1::
	setvar VAR_0x800B, LOCALID_SAFARIZONEGATE_POKEMONCENTER_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

SafariZoneGate_PokemonCenter_EventScript_Cry2::
	lock
	faceplayer
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox Johto_CherryGrove_Pokecenter_Text_Chansey, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SafariZoneGate_PokemonCenter_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_SafariZoneGate_PokemonCenter_Text_NPC1, MSGBOX_DEFAULT
	release
	end

SafariZoneGate_PokemonCenter_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_SafariZoneGate_PokemonCenter_Text_NPC2, MSGBOX_DEFAULT
	release
	end

SafariZoneGate_PokemonCenter_EventScript_Chat5::
	lock
	faceplayer
	msgbox Johto_SafariZoneGate_PokemonCenter_Text_SafariSong, MSGBOX_DEFAULT
	release
	end

SafariZoneGate_PokemonCenter_EventScript_Sign6::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

SafariZoneGate_PokemonCenter_EventScript_Sign7::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

Johto_SafariZoneGate_PokemonCenter_Text_NPC1:
	.string "Those who come to a Pokémon Center\n"
	.string "often take good care of their Pokémon.\p"
	.string "Wouldn't you agree?$"

Johto_SafariZoneGate_PokemonCenter_Text_NPC2:
	.string "After a long walk in the mountains to\n"
	.string "find a Pokémon Center, when you're\l"
	.string "just about to fall flat...\p"
	.string "Then it feels like you are in paradise!$"

Johto_SafariZoneGate_PokemonCenter_Text_SafariSong:
	.string "Safari, safari, it is so much fun.\n"
	.string "Safari, safari, so interesting, huh!\p"
	.string "So many Pokémon are waiting for us!\p"
	.string "...That's a song I made up.\n"
	.string "I sing it when I am in the Safari Zone.$"

