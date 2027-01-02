AzaleaTown_Mart_MapScripts::
	.byte 0

AzaleaTown_Mart_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_AzaleaMart_Text_BugCatcher, MSGBOX_DEFAULT
	release
	end

AzaleaTown_Mart_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_AzaleaMart_Text_CooltrainerM, MSGBOX_DEFAULT
	release
	end

Johto_AzaleaMart_Text_BugCatcher:
	.string "A Great Ball is better for catching\n"
	.string "Pokémon than a Poké Ball.\p"
	.string "But Kurt's might be better sometimes.$"

Johto_AzaleaMart_Text_CooltrainerM:
	.string "Are you able to buy a Great Ball?\n"
	.string "All I can buy are Poké Balls.\p"
	.string "I heard that more items become\n"
	.string "available to buy when you earn\l"
	.string "Gym Badges!\p"
	.string "I wish Kurt would make me some\n"
	.string "of his custom Balls.$"

