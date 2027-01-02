RuinsOfAlph_Lab_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RuinsOfAlph_Lab_OnFrameAoL
	.byte 0

RuinsOfAlph_Lab_OnFrameAoL:
	map_script_2 VAR_AOL_SILVER, 4, AoL_EventScript_AlphFluteStolen
	.2byte 0

RuinsOfAlph_Lab_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_RuinsOfAlph_Lab_Text_Scientist2, MSGBOX_DEFAULT
	release
	end

RuinsOfAlph_Lab_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_RuinsOfAlph_Lab_Text_Scientist1, MSGBOX_DEFAULT
	release
	end

Johto_RuinsOfAlph_Lab_Text_Scientist2:
	.string "There are odd patterns drawn on the\n"
	.string "walls of the Ruins.\p"
	.string "They must be the keys for unraveling\n"
	.string "the Ruins' mystery.$"

Johto_RuinsOfAlph_Lab_Text_Scientist1:
	.string "The Ruins are about 1500 years old.\p"
	.string "But it's not known why they were\n"
	.string "built--or by whom.$"

