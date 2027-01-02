
PokemonLeague_KarensRoom_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Johto_EliteFourRoom_OnFrame
	map_script MAP_SCRIPT_ON_RESUME, Johto_PokemonLeague_KarensRoom_OnResume
	map_script MAP_SCRIPT_ON_LOAD, Johto_EliteFourRoom_OnLoad
	.byte 0

Johto_PokemonLeague_KarensRoom_OnResume::
	setvar VAR_0x8004, 3
	special DoPokemonLeagueLightingEffect
	end

Johto_PokemonLeague_KarensRoom_EventScript_Karen::
	lock 
	faceplayer
	goto_if_ge VAR_JOHTO_LEAGUE_STATE, 5, Johto_PokemonLeague_KarensRoom_EventScript_KarenDefeated
	msgbox Johto_PokemonLeague_KarensRoom_Text_Before, MSGBOX_DEFAULT
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	aol_rematch_league 1, TRAINER_JOHTO_KAREN_1, TRAINER_JOHTO_AOL_RM_KAREN, Johto_PokemonLeague_KarensRoom_Text_Beaten @ test 152
	goto Johto_PokemonLeague_KarensRoom_EventScript_KarenOnDefeat

Johto_PokemonLeague_KarensRoom_EventScript_KarenOnDefeat::
    clearflag FLAG_TEMP_5
	msgbox Johto_PokemonLeague_KarensRoom_Text_Defeat, MSGBOX_DEFAULT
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
	setvar VAR_JOHTO_LEAGUE_STATE, 5
	release
	end

Johto_PokemonLeague_KarensRoom_EventScript_KarenDefeated::
	msgbox Johto_PokemonLeague_KarensRoom_Text_Defeat, MSGBOX_DEFAULT
	closemessage
	release
	end

Johto_PokemonLeague_KarensRoom_Text_Before:
    .string "I am Karen of the Elite Four.\p"
    .string "You're {PLAYER}? How amusing.\p"
    .string "I love Dark-type Pokémon.\p"
    .string "I find their wild, tough image\n"
    .string "to be so appealing. And they're\l"
    .string "so strong.\p"
    .string "Think you can take them?\n"
    .string "Just try to entertain me.\p"
    .string "Let's go.$"

Johto_PokemonLeague_KarensRoom_Text_Beaten:
    .string "Well, aren't you good. I like that\n"
    .string "in a Trainer.$"

Johto_PokemonLeague_KarensRoom_Text_Defeat:
    .string "Strong Pokémon.\p"
    .string "Weak Pokémon.\p"
    .string "That is only the selfish\n"
    .string "perception of people.\p"
    .string "Truly skilled Trainers should\n"
    .string "try to win with their favorites.\p"
    .string "I like your style. You understand\n"
    .string "what's important.\p"
    .string "Go on--the Champion is waiting.$"

