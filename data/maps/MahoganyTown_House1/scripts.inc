MahoganyTown_House1_MapScripts::
	.byte 0

MahoganyTown_House1_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_MahoganyRedGyaradosHouse_Text_BlackBelt, MSGBOX_DEFAULT
	release
	end

Johto_MahoganyRedGyaradosHouse_Text_BlackBelt:
	.string "A red Gyarados lived in the Lake\n"
	.string "of Rage, until Gold caught it.\p"
	.string "Its offspring still reside there,\n"
	.string "they say. Red, just like it!$"

