HearthomeCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, HearthomeCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

HearthomeCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_HEARTHOME_CITY
	end

HearthomeCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_HEARTHOME_CITY_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

HearthomeCity_PokemonCenter_1F_Text_PtNpc1_0:
	.string "Have you been to Jubilife City?\p"
	.string "The buildings are so tall! I walked\n"
	.string "around looking up at them until I\l"
	.string "bumped into one.$"

HearthomeCity_PokemonCenter_1F_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox HearthomeCity_PokemonCenter_1F_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

HearthomeCity_PokemonCenter_1F_Text_PtNpc2_0:
	.string "Hello! Have you been to Amity Square?\p"
	.string "Some Pokémon can come for a walk with\n"
	.string "you there. It's lovely!$"

HearthomeCity_PokemonCenter_1F_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox HearthomeCity_PokemonCenter_1F_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

HearthomeCity_PokemonCenter_1F_Text_PtNpc3_0:
	.string "Fantina, the Gym Leader, likes\n"
	.string "Contests, too.\p"
	.string "That lady has a huge appetite for\n"
	.string "experiencing everything in life!$"

HearthomeCity_PokemonCenter_1F_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox HearthomeCity_PokemonCenter_1F_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end
