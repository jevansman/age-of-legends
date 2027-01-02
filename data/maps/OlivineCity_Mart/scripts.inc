OlivineCity_Mart_MapScripts::
	.byte 0

OlivineCity_Mart_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_OlivineCity_Text_MartCooltrainerF, MSGBOX_DEFAULT
	release
	end

OlivineCity_Mart_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_OlivineCity_Text_MartLass, MSGBOX_DEFAULT
	release
	end

Johto_OlivineCity_Text_MartCooltrainerF:
	.string "Do your Pokémon already know\n"
	.string "the move for carrying people\l"
	.string "across water?$"

Johto_OlivineCity_Text_MartLass:
	.string "My Butterfree came from my\n"
	.string "boyfriend overseas.\p"
	.string "It carried some Mail from him.\p"
	.string "Want to know what it says?\p"
	.string "Let's see... Nope! It's a\n"
	.string "secret!$"

