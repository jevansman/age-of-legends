
PokemonLeague_KogasRoom_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Johto_EliteFourRoom_OnFrame
	map_script MAP_SCRIPT_ON_RESUME, Johto_PokemonLeague_KogasRoom_OnResume
	map_script MAP_SCRIPT_ON_LOAD, Johto_EliteFourRoom_OnLoad
	.byte 0

Johto_PokemonLeague_KogasRoom_OnResume::
	setvar VAR_0x8004, 1
	special DoPokemonLeagueLightingEffect
	end

Johto_PokemonLeague_KogasRoom_EventScript_Koga::
	lock 
	faceplayer
	goto_if_ge VAR_JOHTO_LEAGUE_STATE, 3, Johto_PokemonLeague_KogasRoom_EventScript_KogaDefeated
	msgbox Johto_PokemonLeague_KogasRoom_Text_Before, MSGBOX_DEFAULT
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	aol_rematch_league 1, TRAINER_JOHTO_KOGA_1, TRAINER_JOHTO_AOL_RM_KOGA, Johto_PokemonLeague_KogasRoom_Text_Beaten @ test 152
	goto Johto_PokemonLeague_KogasRoom_EventScript_KogaOnDefeat

Johto_PokemonLeague_KogasRoom_EventScript_KogaOnDefeat::
	clearflag FLAG_TEMP_5
	msgbox Johto_PokemonLeague_KogasRoom_Text_Defeat, MSGBOX_DEFAULT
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
	setvar VAR_JOHTO_LEAGUE_STATE, 3
	release
	end

Johto_PokemonLeague_KogasRoom_EventScript_KogaDefeated::
	msgbox Johto_PokemonLeague_KogasRoom_Text_Defeat, MSGBOX_DEFAULT
	closemessage
	release
	end

Johto_PokemonLeague_KogasRoom_Text_Before:
    .string "Fwahahahaha!\p"
    .string "I am Koga of the Elite Four.\p"
    .string "I live in shadows, a ninja!\p"
    .string "My intricate style will confound\n"
    .string "and destroy you!\p"
    .string "Confusion, sleep, poison…\p"
    .string "Prepare to be the victim of my\n"
    .string "sinister technique!\p"
    .string "Fwahahahaha!\p"
    .string "Pokémon is not merely about brute\n"
    .string "force--you shall see soon enough!$"

Johto_PokemonLeague_KogasRoom_Text_Beaten:
    .string "Ah!\n"
    .string "You have proven your worth!$"

Johto_PokemonLeague_KogasRoom_Text_Defeat:
    .string "I subjected you to everything I\n"
    .string "could muster.\p"
    .string "But my efforts failed. I must hone\n"
    .string "my skills.\p"
    .string "Go on to the next room, and put\n"
    .string "your abilities to test!$"
