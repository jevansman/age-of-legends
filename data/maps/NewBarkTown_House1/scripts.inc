NewBarkTown_House1_MapScripts::
	.byte 0

NewBarkTown_House1_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_NewBarkTown_House1_Text_NeighborsDaughter, MSGBOX_DEFAULT
	release
	end

NewBarkTown_House1_EventScript_Sign2::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

NewBarkTown_House1_EventScript_Sign3::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

Johto_NewBarkTown_House1_Text_NeighborsDaughter:
	.string "Pikachu is an evolved Pokémon.\p"
	.string "I was amazed by Prof. Elm's\n"
	.string "findings.\p"
	.string "He's so famous for his research\n"
	.string "on Pokémon evolution.\p"
	.string "…sigh…\p"
	.string "I wish I could be a researcher\n"
	.string "like him…$"

