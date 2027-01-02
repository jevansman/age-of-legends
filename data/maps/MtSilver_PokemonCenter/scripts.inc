MtSilver_PokemonCenter_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtSilver_PokemonCenter_OnTransition
	.byte 0

MtSilver_PokemonCenter_OnTransition:
	setrespawn HEAL_LOCATION_AOL_MT_SILVER
	end

MtSilver_PokemonCenter_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_MTSILVER_POKEMONCENTER_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

MtSilver_PokemonCenter_EventScript_Chansey::
	lock
	faceplayer
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox Johto_CherryGrove_Pokecenter_Text_Chansey, MSGBOX_DEFAULT
	waitmoncry
	release
	end

MtSilver_PokemonCenter_EventScript_Meara::
	msgbox MtSilver_PokemonCenter_Text_Meara, MSGBOX_NPC
	end

MtSilver_PokemonCenter_Text_Meara:
	.string "I'm a researcher from the Pewter\n"
	.string "City museum.\p"
	.string "An unusual amount of artifacts have\n"
	.string "been found around this mountain,\l"
	.string "so I've come here to investigate.\p"
	.string "There are no records of anyone\n"
	.string "living up here, but the artifacts\l"
	.string "are almost certainly man-made.\p"
	.string "It is really quite mysterious.$"
