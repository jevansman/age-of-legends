BlackthornCity_Mart_MapScripts::
	.byte 0

BlackthornCity_Mart_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_BlackthornMart_Text_BlackBelt, MSGBOX_DEFAULT
	release
	end

BlackthornCity_Mart_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_BlackthornMart_Text_CooltrainerM, MSGBOX_DEFAULT
	release
	end

Johto_BlackthornMart_Text_BlackBelt:
	.string "Max Repel keeps weak Pokémon away\n"
	.string "from you.\p"
	.string "It's the longest lasting of the\n"
	.string "Repel sprays.$"

Johto_BlackthornMart_Text_CooltrainerM:
	.string "You can't buy Max Revive, but it\n"
	.string "fully restores a fainted Pokémon.\p"
	.string "Beware--it won't restore PP, the\n"
	.string "Power Points needed for moves.$"

