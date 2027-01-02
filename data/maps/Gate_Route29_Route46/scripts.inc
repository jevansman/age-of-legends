Gate_Route29_Route46_MapScripts::
	.byte 0

Gate_Route29_Route46_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_Gate_Route29_Route46_Text_Officer, MSGBOX_DEFAULT
	release
	end

Gate_Route29_Route46_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_Gate_Route29_Route46_Text_Youngster, MSGBOX_DEFAULT
	release
	end

Johto_Gate_Route29_Route46_Text_Officer:
	.string "You can't climb ledges.\p"
	.string "But you can jump down from\n"
	.string "them to take a shortcut.$"

Johto_Gate_Route29_Route46_Text_Youngster:
	.string "Different kinds of Pokémon\n"
	.string "appear past here.\p"
	.string "If you want to catch them all,\n"
	.string "you have to look everywhere.$"

