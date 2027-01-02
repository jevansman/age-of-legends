LittlerootTown_BirchsLab_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LittlerootTown_BirchsLab_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LittlerootTown_BirchsLab_OnFrame
	.byte 0

@ Age of Legends test 108: BIRCH is only here for the Hoenn League homecoming.
LittlerootTown_BirchsLab_OnTransition:
	call AoL_EventScript_BirchLabSetup
	end

LittlerootTown_BirchsLab_OnFrame:
	map_script_2 VAR_AOL_POST_LEAGUE, 1, AoL_EventScript_BirchLabLeague
	.2byte 0

LittlerootTown_BirchsLab_EventScript_Aide::
	msgbox LittlerootTown_BirchsLab_Text_Aide, MSGBOX_NPC
	end

LittlerootTown_BirchsLab_EventScript_Researcher::
	msgbox LittlerootTown_BirchsLab_Text_Researcher, MSGBOX_NPC
	end

LittlerootTown_BirchsLab_EventScript_Machine::
	msgbox LittlerootTown_BirchsLab_Text_Machine, MSGBOX_SIGN
	end

LittlerootTown_BirchsLab_EventScript_Books::
	msgbox LittlerootTown_BirchsLab_Text_Books, MSGBOX_SIGN
	end

LittlerootTown_BirchsLab_Text_Aide:
	.string "Prof. Birch? He's out doing fieldwork,\n"
	.string "as usual.\p"
	.string "He likes to meet new Trainers at the\n"
	.string "dock when they first sail to Hoenn.$"

LittlerootTown_BirchsLab_Text_Researcher:
	.string "We study where Pokémon live and how\n"
	.string "they get along with each other.$"

LittlerootTown_BirchsLab_Text_Machine:
	.string "It's a serious-looking machine.\n"
	.string "The Prof must use it for research.$"

LittlerootTown_BirchsLab_Text_Books:
	.string "It's crammed with books on Pokémon.$"
