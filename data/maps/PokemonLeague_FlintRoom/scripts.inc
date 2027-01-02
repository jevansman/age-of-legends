PokemonLeague_FlintRoom_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PokemonLeague_FlintRoom_OnFrame
	map_script MAP_SCRIPT_ON_LOAD, PokemonLeague_FlintRoom_OnLoad
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PokemonLeague_FlintRoom_OnWarp
	.byte 0

PokemonLeague_FlintRoom_OnWarp:
	map_script_2 VAR_TEMP_1, 0, PokemonLeague_FlintRoom_EventScript_PlayerTurnNorth
	.2byte 0

PokemonLeague_FlintRoom_EventScript_PlayerTurnNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

PokemonLeague_FlintRoom_OnFrame:
	map_script_2 VAR_ELITE_4_STATE, 2, PokemonLeague_FlintRoom_EventScript_WalkInCloseDoor
	.2byte 0

PokemonLeague_FlintRoom_EventScript_WalkInCloseDoor::
	lockall
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
	setvar VAR_ELITE_4_STATE, 3
	releaseall
	end

PokemonLeague_FlintRoom_OnLoad:
	call_if_set FLAG_DEFEATED_ELITE_4_GLACIA, PokemonLeague_FlintRoom_EventScript_ResetAdvanceToNextRoom
	call_if_eq VAR_ELITE_4_STATE, 3, PokemonLeague_FlintRoom_EventScript_CloseDoor
	end

PokemonLeague_FlintRoom_EventScript_ResetAdvanceToNextRoom::
	call PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	return

PokemonLeague_FlintRoom_EventScript_CloseDoor::
	call PokemonLeague_EliteFour_EventScript_CloseDoor
	return

PokemonLeague_FlintRoom_EventScript_Glacia::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_ELITE_4_GLACIA, PokemonLeague_FlintRoom_EventScript_PostBattleSpeech
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox PokemonLeague_FlintRoom_Text_IntroSpeech, MSGBOX_DEFAULT
	goto_if_set FLAG_SN_GAME_CLEAR, PokemonLeague_FlintRoom_EventScript_SNRematchBattle
	trainerbattle_no_intro TRAINER_GLACIA, PokemonLeague_FlintRoom_Text_Defeat
PokemonLeague_FlintRoom_EventScript_SNAfterBattle:
	goto PokemonLeague_FlintRoom_EventScript_Defeated
	end

PokemonLeague_FlintRoom_EventScript_PostBattleSpeech::
	msgbox PokemonLeague_FlintRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
	release
	end

PokemonLeague_FlintRoom_EventScript_Defeated::
	setflag FLAG_DEFEATED_ELITE_4_GLACIA
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	msgbox PokemonLeague_FlintRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
	release
	end

@ Chapter 4 notes: FLINT's room only said "..." (a leftover from the base game's
@ silent GLACIA slot). Proper lines for the FLINT you meet outside SUNYSHORE GYM.
PokemonLeague_FlintRoom_Text_IntroSpeech:
	.string "Flint: Hey! There you are!\p"
	.string "I heard you got Volkner fired up\n"
	.string "again. Thanks for that!\p"
	.string "I'm Flint of the Elite Four, and my\n"
	.string "Fire Pokémon are burning to battle!\p"
	.string "Come on! Let's see how hot you\n"
	.string "really are!$"

PokemonLeague_FlintRoom_Text_Defeat:
	.string "Flint: ...Whew! Burnt right down\n"
	.string "to cinders...\p"
	.string "You're the real deal!$"

PokemonLeague_FlintRoom_Text_PostBattleSpeech:
	.string "Flint: Go on! The next room's\n"
	.string "waiting for you.\p"
	.string "Keep that fire going all the way\n"
	.string "to the top!$"

PokemonLeague_FlintRoom_EventScript_SNRematchBattle:
	cleartrainerflag TRAINER_JOHTO_AOL_RM_FLINT4 @ test 152: the Sinnoh rematch is the pool
	trainerbattle_no_intro TRAINER_JOHTO_AOL_RM_FLINT4, PokemonLeague_FlintRoom_Text_Defeat
	goto PokemonLeague_FlintRoom_EventScript_SNAfterBattle
