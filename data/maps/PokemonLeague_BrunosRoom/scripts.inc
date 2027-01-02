
PokemonLeague_BrunosRoom_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Johto_EliteFourRoom_OnFrame
	map_script MAP_SCRIPT_ON_RESUME, Johto_PokemonLeague_BrunosRoom_OnResume
	map_script MAP_SCRIPT_ON_LOAD, Johto_EliteFourRoom_OnLoad
	.byte 0

Johto_PokemonLeague_BrunosRoom_OnResume::
	setvar VAR_0x8004, 2
	special DoPokemonLeagueLightingEffect
	end

Johto_PokemonLeague_BrunosRoom_EventScript_Bruno::
	lock 
	faceplayer
	goto_if_ge VAR_JOHTO_LEAGUE_STATE, 4, Johto_PokemonLeague_BrunosRoom_EventScript_BrunoDefeated
	msgbox Johto_PokemonLeague_BrunosRoom_Text_Before, MSGBOX_DEFAULT
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	aol_rematch_league 1, TRAINER_JOHTO_BRUNO_1, TRAINER_JOHTO_AOL_RM_BRUNO, Johto_PokemonLeague_BrunosRoom_Text_Beaten @ test 152
	goto Johto_PokemonLeague_BrunosRoom_EventScript_BrunoOnDefeat

Johto_PokemonLeague_BrunosRoom_EventScript_BrunoOnDefeat::
	clearflag FLAG_TEMP_5	
	msgbox Johto_PokemonLeague_BrunosRoom_Text_Defeat, MSGBOX_DEFAULT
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
	setvar VAR_JOHTO_LEAGUE_STATE, 4
	release
	end

Johto_PokemonLeague_BrunosRoom_EventScript_BrunoDefeated::
	msgbox Johto_PokemonLeague_BrunosRoom_Text_Defeat, MSGBOX_DEFAULT
	closemessage
	release
	end

Johto_PokemonLeague_BrunosRoom_Text_Before:
	.string "I am Bruno of the Elite Four.\p"
	.string "I always train to the extreme because I\n"
	.string "believe in our potential.\p"
	.string "That is how we became strong.\p"
	.string "Can you withstand our power?\p"
	.string "Hm? I see no fear in you. You look\n"
	.string "determined. Perfect for battle!\p"
	.string "Ready, {PLAYER}? You will bow down to\n"
	.string "our overwhelming power!\p"
	.string "Hoo hah!$"

Johto_PokemonLeague_BrunosRoom_Text_Beaten:
    .string "Why? How could we lose?$"

Johto_PokemonLeague_BrunosRoom_Text_Defeat:
    .string "Having lost, I have no right to\n"
    .string "say anything…\p"
    .string "Go face your next challenge!$"
