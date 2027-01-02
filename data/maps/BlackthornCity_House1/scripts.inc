BlackthornCity_House1_MapScripts::
	.byte 0

BlackthornCity_House1_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_BlackthornCity_House1_Text_Granny, MSGBOX_DEFAULT
	release
	end

Johto_BlackthornCity_House1_Text_Granny:
	.string "A clan of Trainers who can freely\n"
	.string "command dragons live right here in\l"
	.string "Blackthorn.\p"
	.string "As a result, there are many legends\n"
	.string "about dragons in this town.$"

