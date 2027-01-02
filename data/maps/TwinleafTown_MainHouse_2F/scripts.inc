TwinleafTown_MainHouse_2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TwinleafTown_MainHouse_2F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TwinleafTown_MainHouse_2F_OnFrame
	.byte 0

TwinleafTown_MainHouse_2F_OnTransition:
	call TwinleafTown_MainHouse_2F_EventScript_HideBarry
	end

TwinleafTown_MainHouse_2F_EventScript_HideBarry:
	setflag FLAG_HIDE_PLAYER_ROOM_BARRY
	return

TwinleafTown_MainHouse_2F_OnFrame:
	map_script_2 VAR_TEMP_1, 0, TwinleafTown_MainHouse_2F_EventScript_TV
	.2byte 0

TwinleafTown_MainHouse_2F_EventScript_TV::
	setvar VAR_TEMP_1, 1
	goto_if_ne VAR_SINNOH_STORY, 0, TwinleafTown_MainHouse_2F_EventScript_TV_End
	lockall
	msgbox TwinleafTown_MainHouse_2F_Text_ConcludesProgram, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message TwinleafTown_MainHouse_2F_Text_SeeYouNextWeek
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	releaseall
TwinleafTown_MainHouse_2F_EventScript_TV_End:
	end




TwinleafTown_MainHouse_2F_Text_ConcludesProgram:
	.string "That concludes our special program,\n"
	.string "“Let’s Ask Prof. Rowan!”\p"
	.string "Brought to you by Jubilife TV on\n"
	.string "Nationwide Net!$"
TwinleafTown_MainHouse_2F_Text_SeeYouNextWeek:
	.string "See you next week, same time, same\n"
	.string "channel!$"

