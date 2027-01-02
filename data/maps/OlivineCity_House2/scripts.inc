OlivineCity_House2_MapScripts::
	.byte 0

OlivineCity_House2_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_OlivineCity_Text_PunishmentBoy, MSGBOX_DEFAULT
	release
	end

OlivineCity_House2_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_OlivineCity_Text_PunishmentBro, MSGBOX_DEFAULT
	release
	end

Johto_OlivineCity_Text_PunishmentBoy:
	.string "Whenever I get in trouble,\n"
	.string "big bro always scares me.$"

Johto_OlivineCity_Text_PunishmentBro:
	.string "Along the way to Cianwood,\n"
	.string "there are four deserted islands.\p"
	.string "Bad kids are taken to those\n"
	.string "islands as punishment!$"

