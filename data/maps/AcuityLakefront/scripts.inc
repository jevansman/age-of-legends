AcuityLakefront_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AcuityLakefront_OnTransition
	.byte 0

AcuityLakefront_OnTransition:
	setflag FLAG_SN_HIDE_ACUITYFRONT_BARRY
	goto_if_lt VAR_SINNOH_STORY, 31, AcuityLakefront_OnTransition_End
	goto_if_set FLAG_BADGE07_GET, AcuityLakefront_OnTransition_End
	goto_if_set FLAG_SN_ACUITYFRONT_BARRY_DONE, AcuityLakefront_OnTransition_End
AcuityLakefront_OnTransition_End:
	end




AcuityLakefront_EventScript_PtSign1::
	msgbox AcuityLakefront_Text_PtSign1, MSGBOX_SIGN
	end

AcuityLakefront_Text_PtSign1:
	.string "Lake Acuity ahead$"
