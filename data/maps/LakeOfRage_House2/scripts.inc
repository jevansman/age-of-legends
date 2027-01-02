LakeOfRage_House2_MapScripts::
	.byte 0

LakeOfRage_House2_EventScript_Chat1::
	goto_if_set FLAG_AOL_MAHOGANY_DONE, AoL_EventScript_LakeQuietAgain  @ test 225
	lock
	faceplayer
	msgbox Johto_LakeOfRage_House2_Text_MenInBlack, MSGBOX_DEFAULT
	release
	end

Johto_LakeOfRage_House2_Text_MenInBlack:
	.string "The Lake hasn't been normal since\n"
	.string "those men wearing black arrived.$"

