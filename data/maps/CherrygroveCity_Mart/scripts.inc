CherrygroveCity_Mart_MapScripts::
	.byte 0

CherrygroveCity_Mart_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_Cherrygrove_Pokemart_Text_Youngster, MSGBOX_DEFAULT
	release
	end

CherrygroveCity_Mart_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_Cherrygrove_Pokemart_Text_CooltrainerM, MSGBOX_DEFAULT
	release
	end

Johto_Cherrygrove_Pokemart_Text_Youngster:
	.string "When I was walking in the grass, a\n"
	.string "Bug-type Pokémon poisoned my Pokémon!\p"
	.string "I just kept going, but then my Pokémon\n"
	.string "fainted.\p"
	.string "You should keep an Antidote with you.$"

Johto_Cherrygrove_Pokemart_Text_CooltrainerM:
	.string "They've got Poké Balls in again!\p"
	.string "I'm stocking up before they run out.$"

