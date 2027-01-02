EternaCity_PokemonCenter_F1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EternaCity_PokemonCenter_F1_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

EternaCity_PokemonCenter_F1_EventScript_PtNpc1::
	msgbox EternaCity_PokemonCenter_F1_Text_PtNpc1, MSGBOX_NPC
	end

EternaCity_PokemonCenter_F1_Text_PtNpc1:
	.string "Team Galactic wanted my Pokémon. They\n"
	.string "asked everyone else in here, too.\p"
	.string "I told them no. They creep me out.\p"
	.string "What do they want with them all?$"

EternaCity_PokemonCenter_F1_EventScript_PtNpc2::
	msgbox EternaCity_PokemonCenter_F1_Text_PtNpc2, MSGBOX_NPC
	end

EternaCity_PokemonCenter_F1_Text_PtNpc2:
	.string "When a Pokémon faints, it just means\n"
	.string "it doesn't have the power to battle.\p"
	.string "But it can still use field moves\n"
	.string "outside of battle!$"

EternaCity_PokemonCenter_F1_EventScript_PtNpc3::
	msgbox EternaCity_PokemonCenter_F1_Text_PtNpc3, MSGBOX_NPC
	end

EternaCity_PokemonCenter_F1_Text_PtNpc3:
	.string "A Pokémon's friendship grows when\n"
	.string "you walk together.$"

EternaCity_PokemonCenter_F1_OnTransition:
	setrespawn HEAL_LOCATION_ETERNA_CITY
	end

EternaCity_PokemonCenter_F1_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_ETERNA_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end
