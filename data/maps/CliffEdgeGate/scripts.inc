CliffEdgeGate_MapScripts::
	.byte 0

CliffEdgeGate_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_CliffEdgeGate_Text_IntroOpen, MSGBOX_DEFAULT
	release
	end

CliffEdgeGate_EventScript_Sign2::
	msgbox Johto_CliffEdgeGate_Text_SignOpen, MSGBOX_SIGN
	end

Johto_CliffEdgeGate_Text_IntroOpen:
	.string "Did you know? There's a Safari Zone\n"
	.string "just around the corner.\p"
	.string "It's really fun!\n"
	.string "You will see many different kinds of\l"
	.string "Pokémon, and it's all you can catch!\p"
	.string "There is no reason not to go, right?\n"
	.string "Just around the corner.$"

Johto_CliffEdgeGate_Text_SignOpen:
	.string "Everything Is Thrilling!\n"
	.string "Explore to Find Wild Pokémon!\l"
	.string "Warden Baoba's Safari Zone\l"
	.string "Up and Running!$"

