EcruteakCity_House2_MapScripts::
	.byte 0

EcruteakCity_House2_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_Ecruteak_Text_ItemFinderMan, MSGBOX_DEFAULT
	release
	end

Johto_Ecruteak_Text_ItemFinderMan:
	.string "Ecruteak is a very old city.\n"
	.string "Many generations passed down\l"
	.string "their history in books like these.$"

