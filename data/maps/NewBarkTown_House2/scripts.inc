NewBarkTown_House2_MapScripts::
	.byte 0

NewBarkTown_House2_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_NewBarkTown_House2_Text_ElmsSon, MSGBOX_DEFAULT
	release
	end

NewBarkTown_House2_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_NewBarkTown_House2_Text_ElmsWife, MSGBOX_DEFAULT
	release
	end

NewBarkTown_House2_EventScript_Sign3::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

NewBarkTown_House2_EventScript_Sign4::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

Johto_NewBarkTown_House2_Text_ElmsSon:
	.string "When I grow up, I'm going to\n"
	.string "help my dad!\p"
	.string "I'm going to be a great\n"
	.string "Pokémon professor!$"

Johto_NewBarkTown_House2_Text_ElmsWife:
	.string "Oh, hello! My husband's always\n"
	.string "so busy--I hope he's OK.\p"
	.string "When he's caught up in his\n"
	.string "Pokémon research, he even\l"
	.string "forgets to eat.$"

Johto_Text_BookShelf:
	.string "It's filled with all sorts of books.$"

