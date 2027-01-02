CherrygroveCity_House3_MapScripts::
	.byte 0

CherrygroveCity_House3_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_CherrygroveCity_EvolutionHouse_Text_Youngster, MSGBOX_DEFAULT
	release
	end

CherrygroveCity_House3_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_CherrygroveCity_EvolutionHouse_Text_Lass, MSGBOX_DEFAULT
	release
	end

Johto_CherrygroveCity_EvolutionHouse_Text_Youngster:
	.string "Pokémon gain experience in\n"
	.string "battle and change their form.$"

Johto_CherrygroveCity_EvolutionHouse_Text_Lass:
	.string "Pokémon change?\p"
	.string "I would be shocked if one did\n"
	.string "that!$"

