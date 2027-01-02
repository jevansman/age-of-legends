VioletCity_Mart_MapScripts::
	.byte 0

VioletCity_Mart_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_VioletCity_Mart_Text_Granny, MSGBOX_DEFAULT
	release
	end

VioletCity_Mart_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_VioletCity_Mart_Text_CooltrainerM, MSGBOX_DEFAULT
	release
	end

Johto_VioletCity_Mart_Text_Granny:
	.string "When you first catch a Pokémon,\n"
	.string "it may be weak.\p"
	.string "But it will eventually grow to\n"
	.string "be strong.\p"
	.string "It's important to treat Pokémon\n"
	.string "with love.$"

Johto_VioletCity_Mart_Text_CooltrainerM:
	.string "Pokémon can hold items like\n"
	.string "Potion and Antidote.\p"
	.string "But they don't appear to know\n"
	.string "how to use man-made items.$"

