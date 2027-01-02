@ Test 122: SHAMOUTI ISLAND's POKéMON CENTER (scripts in data/scripts/age_of_legends_johto_t122.inc)
ShamoutiIsland_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ShamoutiIsland_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

ShamoutiIsland_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_SHAMOUTI_ISLAND
	end
