GoldenrodCity_House2_MapScripts::
	.byte 0

GoldenrodCity_House2_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_GoldenrodPPSpeechHouse_Text_Man, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_House2_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_GoldenrodPPSpeechHouse_Text_Lass, MSGBOX_DEFAULT
	release
	end

Johto_GoldenrodPPSpeechHouse_Text_Man:
	.string "Once while I was battling, my\n"
	.string "Pokémon couldn't make any moves.\p"
	.string "The Power Points, or PP, of its\n"
	.string "moves were all gone.$"

Johto_GoldenrodPPSpeechHouse_Text_Lass:
	.string "Sometimes, a healthy Pokémon may be\n"
	.string "unable to use its moves.\p"
	.string "If that happens, heal it at a\n"
	.string "Pokémon Center or use an item.$"

