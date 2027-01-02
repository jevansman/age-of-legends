PokmonLeague_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PokmonLeague_OnTransition
	.byte 0

@ test 236: only the far side of VICTORY ROAD opens the north landing spot for FLY (until then you land at the south POKeMON CENTER)
PokmonLeague_OnTransition:
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_lt VAR_TEMP_1, 45, PokmonLeague_EventScript_ReachedNorth
	end

PokmonLeague_EventScript_ReachedNorth:
	setflag FLAG_AOL_FLY_SINNOH_LEAGUE
	return

PokmonLeague_EventScript_PtSign1::
	msgbox PokmonLeague_Text_PtSign1, MSGBOX_SIGN
	end

PokmonLeague_Text_PtSign1:
	.string "Victory Road Ahead$"

PokmonLeague_EventScript_PtSign2::
	msgbox PokmonLeague_Text_PtSign2, MSGBOX_SIGN
	end

PokmonLeague_Text_PtSign2:
	.string "Pokémon League Ahead$"
