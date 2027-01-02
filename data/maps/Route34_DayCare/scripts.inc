Route34_DayCare_MapScripts::
	.byte 0

Route34_DayCare_EventScript_Sign1::
	msgbox Johto_Route34_DayCare_Text_Bookshelf1, MSGBOX_SIGN
	end

Route34_DayCare_EventScript_Sign2::
	msgbox Johto_Route34_DayCare_Text_Bookshelf2, MSGBOX_SIGN
	end

Route34_DayCare_EventScript_Sign3::
	msgbox Johto_Route34_DayCare_Text_Bookshelf4, MSGBOX_SIGN
	end

Route34_DayCare_EventScript_Sign4::
	msgbox Johto_Route34_DayCare_Text_Bookshelf3, MSGBOX_SIGN
	end

Johto_Route34_DayCare_Text_Bookshelf1:
	.string "A dictionary!\p"
	.string "{PLAYER} opened the dictionary to\n"
	.string "a random page.\p"
	.string "'babe'\n"
	.string "A noun, meaning infant or baby.\p"
	.string "{PLAYER} put away the dictionary.$"

Johto_Route34_DayCare_Text_Bookshelf2:
	.string "A book about Pokémon!\p"
	.string "{PLAYER} flipped through\n"
	.string "the book.\p"
	.string "It must have the word\n"
	.string "Pokémon written on every page.\p"
	.string "{PLAYER} put away the book.$"

Johto_Route34_DayCare_Text_Bookshelf4:
	.string "A book of Pokémon abilities!\p"
	.string "{PLAYER} flipped through\n"
	.string "the book.\p"
	.string "Pichu -> Static\l"
	.string "Cleffa -> Cute Charm\l"
	.string "Igglybuff -> Cute Charm\l"
	.string "Tyrogue -> Guts\l"
	.string "Smoochum -> Oblivious\l"
	.string "Elekid -> Static\l"
	.string "Magby -> Flame Body\p"
	.string "{PLAYER} put away the book.$"

Johto_Route34_DayCare_Text_Bookshelf3:
	.string "A book of word assocations!\p"
	.string "{PLAYER} flipped through\n"
	.string "the book.\p"
	.string "Pichu -> Cute\l"
	.string "Cleffa -> Cute\l"
	.string "Igglybuff -> Song\l"
	.string "Tyrogue -> Fighting\l"
	.string "Smoochum -> Ice\l"
	.string "Elekid -> Electric\l"
	.string "Magby -> Fire\p"
	.string "{PLAYER} put away the book.$"

