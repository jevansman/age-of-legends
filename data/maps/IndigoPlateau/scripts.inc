IndigoPlateau_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, IndigoPlateau_OnTransitionAoL
	map_script MAP_SCRIPT_ON_FRAME_TABLE, IndigoPlateau_OnFrameAoL
	.byte 0

@ test 137: Lance waits outside the first time you come back with eight Johto badges (the Blank Plate)
IndigoPlateau_OnFrameAoL:
	map_script_2 VAR_TEMP_3, 0, AoL_EventScript_IndigoLanceBlank
	.2byte 0

@ Age of Legends: the one Indigo Plateau, for both regions' town maps.
IndigoPlateau_OnTransitionAoL:
	setworldmapflag FLAG_WORLD_MAP_INDIGO_PLATEAU_EXTERIOR
	setflag FLAG_VISITED_JOHTO_POKEMON_LEAGUE
	setflag FLAG_TEMP_1
	setvar VAR_TEMP_3, 1
	goto_if_unset FLAG_JOHTO_BADGE08_GET, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_PLATE_BLANK_SEEN, Common_EventScript_NopReturn
	goto_if_set FLAG_JOHTO_CHAMPION_DEFEATED, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_1
	setvar VAR_TEMP_3, 0
	end

IndigoPlateau_EventScript_Sign1::
	msgbox Johto_IndigoPlateau_Text_Sign, MSGBOX_SIGN
	end

Johto_IndigoPlateau_Text_Sign:
	.string "Indigo Plateau\p"
	.string "The Ultimate Goal for Trainers!\p"
	.string "Pokémon League HQ$"

