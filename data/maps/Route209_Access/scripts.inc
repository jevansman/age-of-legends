Route209_Access_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route209_Access_OnTransitionSN
	.byte 0

Route209_Access_EventScript_PtNpc1::
	msgbox Route209_Access_Text_PtNpc1, MSGBOX_NPC
	end

Route209_Access_Text_PtNpc1:
	.string "There's an old heap of stones up\n"
	.string "ahead, all covered in moss.\p"
	.string "I wonder what it is? It's got me very\n"
	.string "curious.$"

Route209_Access_OnTransitionSN:
	call Route209_Access_EventScript_SNVis_R209_BARRY
	end

Route209_Access_EventScript_SNVis_R209_BARRY:
	setflag FLAG_SN_HIDE_R209_BARRY
	goto_if_unset FLAG_BADGE03_GET, Route209_Access_EventScript_SNVis_R209_BARRY_End
	goto_if_defeated TRAINER_CELINA, Route209_Access_EventScript_SNVis_R209_BARRY_End
	goto_if_defeated TRAINER_BIANCA, Route209_Access_EventScript_SNVis_R209_BARRY_End
	goto_if_defeated TRAINER_HAYDEN, Route209_Access_EventScript_SNVis_R209_BARRY_End
Route209_Access_EventScript_SNVis_R209_BARRY_End:
	return










