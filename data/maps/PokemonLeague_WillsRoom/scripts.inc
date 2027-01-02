
PokemonLeague_WillsRoom_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Johto_EliteFourRoom_OnFrame
	map_script MAP_SCRIPT_ON_RESUME, Johto_PokemonLeague_WillsRoom_OnResume
	map_script MAP_SCRIPT_ON_LOAD, Johto_EliteFourRoom_OnLoad
	.byte 0

Johto_EliteFourRoom_OnLoad::
	call_if_eq VAR_TEMP_0, 1, Johto_EliteFourRoom_CreateDoor
	end

Johto_EliteFourRoom_CreateDoor::
	setmetatile 5, 11, 0x29D, TRUE
	setmetatile 6, 11, 0x29E, TRUE
	setmetatile 7, 11, 0x29F, TRUE
	setmetatile 5, 12, 0x2A5, TRUE
	setmetatile 6, 12, 0x2A6, TRUE
	setmetatile 7, 12, 0x2A7, TRUE
	return

Johto_PokemonLeague_WillsRoom_OnResume::
	setvar VAR_0x8004, 0
	special DoPokemonLeagueLightingEffect
	end

Johto_EliteFourRoom_OnFrame::
	map_script_2 VAR_TEMP_0, 0, Johto_EliteFourRoom_CloseDoor
	.2byte 0

Johto_EliteFourRoom_CloseDoor::
	lock
	@ Four Regions: the Johto League needs all eight Johto badges
	specialvar VAR_RESULT, FourRegions_GetRegionBadgeCount
	goto_if_ge VAR_RESULT, 8, Johto_EliteFourRoom_CloseDoor_HasBadges
	msgbox Johto_EliteFourRoom_Text_NeedBadges, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_0, 1
	warp MAP_INDIGO_PLATEAU_POKEMON_CENTER, 1
	waitstate
	release
	end
Johto_EliteFourRoom_CloseDoor_HasBadges:
	setflag FLAG_TEMP_2
	applymovement OBJ_EVENT_ID_PLAYER, Johto_JohtoLeague_Movement_WalkUp1
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Johto_JohtoLeague_Movement_WalkUp1
	waitmovement 0
	setmetatile 5, 11, 0x29D, TRUE
	setmetatile 6, 11, 0x29E, TRUE
	setmetatile 7, 11, 0x29F, TRUE
	setmetatile 5, 12, 0x2A5, TRUE
	setmetatile 6, 12, 0x2A6, TRUE
	setmetatile 7, 12, 0x2A7, TRUE
	playse SE_BANG
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 4  @ num shakes
	setvar VAR_0x8007, 4  @ shake delay
	special ShakeCamera
	waitstate
	special DrawWholeMapView
	setvar VAR_TEMP_0, 1
	release
	end

Johto_PokemonLeague_WillsRoom_EventScript_Will::
	lock 
	faceplayer
	goto_if_ge VAR_JOHTO_LEAGUE_STATE, 2, Johto_PokemonLeague_WillsRoom_EventScript_WillDefeated
	msgbox Johto_PokemonLeague_WillsRoom_Text_Before, MSGBOX_DEFAULT
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	aol_rematch_league 1, TRAINER_JOHTO_WILL_1, TRAINER_JOHTO_AOL_RM_WILL, Johto_PokemonLeague_WillsRoom_Text_Beaten @ test 152
	goto Johto_PokemonLeague_WillsRoom_EventScript_WillOnDefeat

Johto_PokemonLeague_WillsRoom_EventScript_WillOnDefeat::
	clearflag FLAG_TEMP_5
	msgbox Johto_PokemonLeague_WillsRoom_Text_Defeat, MSGBOX_DEFAULT
	closemessage
	setmetatile 6, 1, 0x28E, FALSE
	setmetatile 6, 2, 0x296, FALSE	
	playse SE_BANG
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 4  @ num shakes
	setvar VAR_0x8007, 4  @ shake delay
	special ShakeCamera
	waitstate
	special DrawWholeMapView
	setvar VAR_JOHTO_LEAGUE_STATE, 2
	release
	end

Johto_PokemonLeague_WillsRoom_EventScript_WillDefeated::
	msgbox Johto_PokemonLeague_WillsRoom_Text_Defeat, MSGBOX_DEFAULT
	closemessage
	release
	end

Johto_PokemonLeague_WillsRoom_Text_Before:
	.string "Welcome to Pokémon League, {PLAYER}.\p"
	.string "Allow me to introduce myself. I am Will.\p"
	.string "I have trained all around the world,\n"
	.string "making my Psychic-type Pokémon\l"
	.string "powerful.\p"
	.string "And, at last, I've been accepted into\n"
	.string "the Elite Four.\p"
	.string "I can only keep getting better!\p"
	.string "Losing is not an option!$"

Johto_PokemonLeague_WillsRoom_Text_Beaten:
    .string "I… I can't… believe it…$"

Johto_PokemonLeague_WillsRoom_Text_Defeat:
    .string "Even though I was defeated, I\n"
    .string "won't change my course.\p"
    .string "I will continue battling until I\n"
    .string "stand above all Trainers!\p"
    .string "Now, {PLAYER}, move on and\n"
    .string "experience the true ferocity of\l"
    .string "the Elite Four.$"

Johto_JohtoLeague_Movement_WalkUp1:
	walk_up
	step_end

Johto_EliteFourRoom_Text_NeedBadges:
	.string "You need all eight of Johto's\n"
	.string "Badges to challenge the League.$"
