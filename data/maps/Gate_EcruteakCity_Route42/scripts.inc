Gate_EcruteakCity_Route42_MapScripts::
	.byte 0

Gate_EcruteakCity_Route42_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_Route42_Text_EcruteakGateOfficer, MSGBOX_DEFAULT
	release
	end

Johto_Route42_Text_EcruteakGateOfficer:
	.string "Mt. Mortar is like a maze\n"
	.string "inside.\p"
	.string "Be careful. Don't get lost\n"
	.string "in there.$"

