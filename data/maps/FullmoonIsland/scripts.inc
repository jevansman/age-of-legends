FullmoonIsland_MapScripts::
	.byte 0

FullmoonIsland_EventScript_PtNpc1::
	lock
	faceplayer
	@ Age of Legends test 112: ELDRITCH waits by his boat.
	call_if_set FLAG_AOL_FULLMOON_DONE, FullmoonIsland_EventScript_AoLAfterScene
	msgbox FullmoonIsland_Text_SailBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FullmoonIsland_EventScript_SailNo
	msgbox CanalaveCity_Text_SailorAllAboard, MSGBOX_DEFAULT
	closemessage
	warp MAP_CANALAVE_CITY, 14, 47
	waitstate
	release
	end

FullmoonIsland_EventScript_SailNo:
	msgbox FullmoonIsland_Text_AllRightThen, MSGBOX_DEFAULT
	release
	end
FullmoonIsland_EventScript_AoLAfterScene:
	goto_if_set FLAG_AOL_FULLMOON_TOLD, Common_EventScript_NopReturn
	setflag FLAG_AOL_FULLMOON_TOLD
	msgbox CanalaveCity_Text_AoLEldritchHeard, MSGBOX_DEFAULT
	return

FullmoonIsland_Text_SailBack:
	.string "Eldritch: Should we sail back to\n"
	.string "Canalave?$"

FullmoonIsland_Text_AllRightThen:
	.string "All right, then. Tell me if you’d like to\n"
	.string "return to Canalave.$"
