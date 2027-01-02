Gate_MahoganyTown_Route43_MapScripts::
	.byte 0

Gate_MahoganyTown_Route43_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_Route43MahoganyGate_Text_Officer, MSGBOX_DEFAULT
	release
	end

Johto_Route43MahoganyGate_Text_Officer:
	.string "Only people headed up to Lake of\n"
	.string "Rage have been through here lately.$"

