PokemonLeague_HallOfFame_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PokemonLeague_HallOfFame_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PokemonLeague_HallOfFame_OnWarp
	.byte 0

PokemonLeague_HallOfFame_OnWarp::
	map_script_2 VAR_TEMP_1, 0, PokemonLeague_HallOfFame_EventScript_TurnPlayerNorth
	.2byte 0

PokemonLeague_HallOfFame_EventScript_TurnPlayerNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

PokemonLeague_HallOfFame_OnFrame::
	map_script_2 VAR_TEMP_1, 0, PokemonLeague_HallOfFame_EventScript_EnterRoom
	.2byte 0

PokemonLeague_HallOfFame_EventScript_EnterRoom::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	applymovement LOCALID_PLAYER, PokemonLeague_HallOfFame_Movement_EnterRoom
	waitmovement 0
	applymovement LOCALID_HALL_OF_FAME_PROF_OAK, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 18
	call_if_unset FLAG_AOL_KANTO_NEW_ERA, AoL_EventScript_HallOfFameKantoText
	call_if_set FLAG_AOL_KANTO_NEW_ERA, AoL_EventScript_HallOfFameJohtoText
	closemessage
	applymovement LOCALID_HALL_OF_FAME_PROF_OAK, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	dofieldeffect FLDEFF_HALL_OF_FAME_RECORD_FRLG
	waitfieldeffect FLDEFF_HALL_OF_FAME_RECORD_FRLG
	delay 40
	setvar VAR_TEMP_1, 1
	call EventScript_SetDefeatedEliteFourFlagsVars
	call_if_unset FLAG_AOL_KANTO_NEW_ERA, AoL_EventScript_HallOfFameKantoRespawn
	call_if_set FLAG_AOL_KANTO_NEW_ERA, AoL_EventScript_HallOfFameJohtoRespawn
	setflag FLAG_AOL_KANTO_NEW_ERA @ Blue is at Viridian Gym from here on; the FireRed set never returns
	fadescreenspeed FADE_TO_BLACK, 24
	special EnterHallOfFame
	waitstate
	releaseall
	end

PokemonLeague_HallOfFame_Movement_EnterRoom::
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

PokemonLeague_HallOfFame_Text_OakCongratulations::
	.string "Oak: Er-hem!\n"
	.string "Congratulations, {PLAYER}!\p"
	.string "This floor is the Pokémon Hall of\n"
	.string "Fame.\p"
	.string "Pokémon League Champions are\n"
	.string "honored for their exploits here.\p"
	.string "Their Pokémon are also recorded in\n"
	.string "the Hall of Fame.\p"
	.string "{PLAYER}!\p"
	.string "You have worked hard to become\n"
	.string "the new League Champion.\p"
	.string "Congratulations, {PLAYER}, you and\n"
	.string "your Pokémon are HALL OF FAMERS!$"


@ Age of Legends: one League for Kanto and Johto.
AoL_EventScript_HallOfFameKantoText:
	msgbox PokemonLeague_HallOfFame_Text_OakCongratulations
	return

AoL_EventScript_HallOfFameJohtoText:
	msgbox AoL_Text_HallOfFameJohto
	return

AoL_EventScript_HallOfFameKantoRespawn:
	setrespawn HEAL_LOCATION_PALLET_TOWN
	return

AoL_EventScript_HallOfFameJohtoRespawn:
	setrespawn HEAL_LOCATION_JOHTO_NEW_BARK_TOWN
	return

AoL_Text_HallOfFameJohto:
	.string "Oak: Er-hem! {PLAYER}!\p"
	.string "Kanto's Champion, and now Johto's.\n"
	.string "Nobody has done that since Gold.\p"
	.string "Your Pokémon from Johto will be\n"
	.string "recorded here beside your first\l"
	.string "team. Johto's level cap is lifted!$"
