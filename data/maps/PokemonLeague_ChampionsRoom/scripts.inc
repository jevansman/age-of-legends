.set Johto_LOCALID_LEAGUE_LANCE, 1
.set Johto_LOCALID_LEAGUE_MARY, 2
.set Johto_LOCALID_LEAGUE_OAK, 3

PokemonLeague_ChampionsRoom_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Johto_ChampionRoom_OnFrame
	map_script MAP_SCRIPT_ON_RESUME, Johto_PokemonLeague_ChampionsRoom_OnResume
	.byte 0

Johto_PokemonLeague_ChampionsRoom_OnResume::
	setvar VAR_0x8004, 4
	special DoPokemonLeagueLightingEffect
	end

Johto_ChampionRoom_OnFrame::
	map_script_2 VAR_TEMP_0, 0, Johto_ChampionRoom_CloseDoor
	.2byte 0

Johto_ChampionRoom_CloseDoor::
	lock
	setflag FLAG_TEMP_2
	special DrawWholeMapView
	applymovement OBJ_EVENT_ID_PLAYER, Johto_ChamionRoom_Movement_Enter
	waitmovement 0
	setvar VAR_TEMP_0, 1
	release
	end

Johto_ChamionRoom_Movement_Enter:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

Johto_ChampionRoom_Trigger::
	lock
	applymovement OBJ_EVENT_ID_PLAYER, Johto_JohtoLeague_Movement_WalkUp1
	waitmovement 0
	release
	end

Johto_PokemonLeague_WillsRoom_EventScript_Lance::
	lockall
	call_if_eq VAR_FACING, DIR_EAST, Johto_PokemonLeague_ChampionsRoom_EventScript_AdjustPlayerFacingEast
	call_if_eq VAR_FACING, DIR_SOUTH, Johto_PokemonLeague_ChampionsRoom_EventScript_AdjustPlayerFacingSouth
	call_if_eq VAR_FACING, DIR_WEST, Johto_PokemonLeague_ChampionsRoom_EventScript_AdjustPlayerFacingWest
	faceplayer
	msgbox Johto_PokemonLeague_ChampionsRoom_Text_BattleIntro, MSGBOX_DEFAULT
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	aol_rematch_league 1, TRAINER_JOHTO_LANCE_1, TRAINER_JOHTO_AOL_RM_LANCE, Johto_PokemonLeague_ChampionsRoom_Text_BattleWin @ test 152
	goto Johto_PokemonLeague_WillsRoom_EventScript_LanceWon

Johto_PokemonLeague_WillsRoom_EventScript_LanceWon::
	clearflag FLAG_TEMP_5
	msgbox Johto_PokemonLeague_ChampionsRoom_Text_BattleAfter, MSGBOX_DEFAULT
	closemessage
	setmetatile 6, 1, 0x3F2, FALSE
	setmetatile 6, 2, 0x296, FALSE	
	playse SE_BANG
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 4
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	special DrawWholeMapView
	@ Four Regions: HnS's Mary/Oak interview is story, left out. STORY: the author's story can add to this.
	setvar VAR_JOHTO_LEAGUE_STATE, 6
	warp MAP_POKEMON_LEAGUE_HALL_OF_FAME_JOHTO, 0
	waitstate
	releaseall
	end
Johto_PokemonLeague_ChampionsRoom_EventScript_AdjustPlayerFacingEast::
	applymovement OBJ_EVENT_ID_PLAYER, Johto_PokemonLeague_ChampionsRoom_Movement_AdjustPlayerFacingEast
	waitmovement 0
	return
Johto_PokemonLeague_ChampionsRoom_EventScript_AdjustPlayerFacingSouth::
	applymovement OBJ_EVENT_ID_PLAYER, Johto_PokemonLeague_ChampionsRoom_Movement_AdjustPlayerFacingSouth
	waitmovement 0
	return
Johto_PokemonLeague_ChampionsRoom_EventScript_AdjustPlayerFacingWest::
	applymovement OBJ_EVENT_ID_PLAYER, Johto_PokemonLeague_ChampionsRoom_Movement_AdjustPlayerFacingWest
	waitmovement 0
	return

Johto_PokemonLeague_ChampionsRoom_Movement_AdjustPlayerFacingEast:
	walk_down
	walk_right
	face_up
	step_end
Johto_PokemonLeague_ChampionsRoom_Movement_AdjustPlayerFacingSouth:
	walk_left
	walk_down
	walk_down
	walk_right
	face_up
	step_end
Johto_PokemonLeague_ChampionsRoom_Movement_AdjustPlayerFacingWest:
	walk_down
	walk_left
	face_up
	step_end

Johto_PokemonLeague_ChampionsRoom_Text_BattleIntro:
    .string "Lance: I've been waiting for you.\p"
    .string "{PLAYER}!\p"
    .string "I knew that you, with your skills,\n"
    .string "would eventually reach me here.\p"
    .string "There's no need for words now.\p"
    .string "We will battle to determine who is\n"
    .string "the stronger of the two of us.\p"
    .string "As the most powerful Trainer and as\n"
    .string "the Pokémon League Champion…\p"
    .string "I, Lance the dragon master, accept\n"
    .string "your challenge!$"

Johto_PokemonLeague_ChampionsRoom_Text_BattleWin:
    .string "…It's over.\p"
    .string "But it's an odd feeling.\p"
    .string "I'm not angry that I lost. In fact,\n"
    .string "I feel happy.\p"
    .string "Happy that I witnessed the rise\n"
    .string "of a great new Champion!$"

Johto_PokemonLeague_ChampionsRoom_Text_BattleAfter:
    .string "…Whew.\p"
    .string "You have become truly powerful,\n"
    .string "{PLAYER}.\p"
    .string "Your Pokémon have responded to your\n"
    .string "strong and upstanding nature.\p"
    .string "As a Trainer, you will continue to\n"
    .string "grow strong with your Pokémon.$"

