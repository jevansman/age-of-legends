Gate_RuinsOfAlph_Route36_MapScripts::
	.byte 0

Gate_RuinsOfAlph_Route36_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_Gate_RuinsOfAlph_Route36_Text_Officer, MSGBOX_DEFAULT
	release
	end

Gate_RuinsOfAlph_Route36_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_Gate_RuinsOfAlph_Route36_Text_PokefanM, MSGBOX_DEFAULT
	release
	end

Gate_RuinsOfAlph_Route36_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_Gate_RuinsOfAlph_Route36_Text_Youngster, MSGBOX_DEFAULT
	release
	end

Johto_Gate_RuinsOfAlph_Route36_Text_Officer:
	.string "Ruins of Alph\p"
	.string "A Look-and-Touch Tourist Site\p"
	.string "Try the sliding stone panels!$"

Johto_Gate_RuinsOfAlph_Route36_Text_PokefanM:
	.string "You're studying the Ruins?\p"
	.string "I see a scientist in the making.$"

Johto_Gate_RuinsOfAlph_Route36_Text_Youngster:
	.string "There are drawings on stone\n"
	.string "panels.\p"
	.string "I tried moving them.\n"
	.string "I wonder what they are.$"

