IcePath_B1F_MapScripts::
	.byte 0

IcePath_B1F_EventScript_Sign1::
	msgbox Johto_IcePath_B1F_Text_Sign, MSGBOX_SIGN
	end

Johto_IcePath_B1F_Text_Sign:
	.string "DANGER CRACKED ICE\n"
	.string "GO FAST ON BICYCLE\l"
	.string "SWITCH GEARS BY\l"
	.string "PRESSING ...\l"
	.string "The sign is faded...$"


@ Four Regions: Heart & Soul's cracked-ice puzzle skip button (dropped by the import).
IcePath_B1F_EventScript_PuzzleSkipButton::
	lock
	msgbox IcePath_B1F_Text_PuzzleSkipButton, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, IcePath_B1F_EventScript_PuzzleSkipButtonNo
	warp MAP_ICE_PATH_B1F, 15, 12
	waitstate
	release
	end

IcePath_B1F_EventScript_PuzzleSkipButtonNo::
	release
	end

IcePath_B1F_Text_PuzzleSkipButton:
	.string "Would you like to skip this\n"
	.string "puzzle?$"
