DragonsDen_Shrine_MapScripts::
	.byte 0

DragonsDen_Shrine_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_DragonsDen_Shrine_Text_Elder2, MSGBOX_DEFAULT
	release
	end

DragonsDen_Shrine_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_DragonsDen_Shrine_Text_Elder3, MSGBOX_DEFAULT
	release
	end

Johto_DragonsDen_Shrine_Text_Elder2:
	.string "It's been quite some time since a\n"
	.string "Trainer has gained our Master's\l"
	.string "rare approval.\p"
	.string "In fact, not since Master Lance.$"

Johto_DragonsDen_Shrine_Text_Elder3:
	.string "You know young Master Lance?\p"
	.string "He looks so much like our Master\n"
	.string "did in his youth.\p"
	.string "It's in their blood.$"

