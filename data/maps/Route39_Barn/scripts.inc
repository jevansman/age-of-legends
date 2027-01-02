Route39_Barn_MapScripts::
	.byte 0

Route39_Barn_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_Route39_Text_BarnTwinMoomooIsSick, MSGBOX_DEFAULT
	release
	end

Route39_Barn_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_Route39_Text_BarnTwinMoomooIsSick, MSGBOX_DEFAULT
	release
	end

Johto_Route39_Text_BarnTwinMoomooIsSick:
	.string "This is Moomoo! She gives the best\n"
	.string "milk in all of Johto.\p"
	.string "Mom sells it over in the house.$"

