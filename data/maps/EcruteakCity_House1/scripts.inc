EcruteakCity_House1_MapScripts::
	.byte 0

EcruteakCity_House1_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_EcruteakLugiaSpeechHouse_Text_Gramps, MSGBOX_DEFAULT
	release
	end

EcruteakCity_House1_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_EcruteakLugiaSpeechHouse_Text_Youngster, MSGBOX_DEFAULT
	release
	end

Johto_EcruteakLugiaSpeechHouse_Text_Gramps:
	.string "This happened when I was young.\p"
	.string "The sky suddenly turned black. A\n"
	.string "giant flying Pokémon was blocking\l"
	.string "out the sun.\p"
	.string "I wonder what that Pokémon was?\p"
	.string "It was like a bird and a dragon.$"

Johto_EcruteakLugiaSpeechHouse_Text_Youngster:
	.string "Is there really a Pokémon that big?\p"
	.string "If it exists, it must be powerful.$"

