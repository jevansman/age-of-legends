Gate_AzaleaTown_IlexForest_MapScripts::
	.byte 0

Gate_AzaleaTown_IlexForest_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_Gate_AzaleaTown_IlexForest_Text_Officer, MSGBOX_DEFAULT
	release
	end

Gate_AzaleaTown_IlexForest_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_Gate_AzaleaTown_IlexForest_Text_Granny, MSGBOX_DEFAULT
	release
	end

Johto_Gate_AzaleaTown_IlexForest_Text_Officer:
	.string "Ilex Forest is big.\n"
	.string "Be careful!\n"
	.string "Don't get lost.$"

Johto_Gate_AzaleaTown_IlexForest_Text_Granny:
	.string "The Ilex Forest is watched\n"
	.string "over by its protector.\p"
	.string "Stay out of mischief!$"

