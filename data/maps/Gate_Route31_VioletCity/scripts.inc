Gate_Route31_VioletCity_MapScripts::
	.byte 0

Gate_Route31_VioletCity_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_Gate_Route31_VioletCity_Text_Policeman, MSGBOX_DEFAULT
	release
	end

Gate_Route31_VioletCity_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_Gate_Route31_VioletCity_Text_CooltrainerF, MSGBOX_DEFAULT
	release
	end

Johto_Gate_Route31_VioletCity_Text_Policeman:
	.string "Hi there! Did you visit\n"
	.string "Sprout Tower?$"

Johto_Gate_Route31_VioletCity_Text_CooltrainerF:
	.string "I saw the cutest Pokémon out\n"
	.string "there.\p"
	.string "It looked a lot like Pikachu!$"

