Gate_EcruteakCity_Route38_MapScripts::
	.byte 0

Gate_EcruteakCity_Route38_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_Route38_Text_EcruteakGateOfficer, MSGBOX_DEFAULT
	release
	end

Johto_Route38_Text_EcruteakGateOfficer:
	.string "Where did you say you're from?\p"
	.string "Pallet Town? In Kanto?\p"
	.string "Prof. Oak lives over there,\n"
	.string "right?\p"
	.string "You've come a long way to get\n"
	.string "here.$"

