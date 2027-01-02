Route29_MapScripts::
	.byte 0

Route29_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_Route29_Text_OldMan1, MSGBOX_DEFAULT
	release
	end

Route29_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_Route29_Text_Youngster, MSGBOX_DEFAULT
	release
	end

Route29_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_Route29_Text_Boy_WaitingForDay, MSGBOX_DEFAULT
	release
	end

Route29_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_Route29_Text_Girl, MSGBOX_DEFAULT
	release
	end

Route29_EventScript_Chat5::
	lock
	faceplayer
	msgbox Johto_Route29_Text_Lass, MSGBOX_DEFAULT
	release
	end

Route29_EventScript_Sign6::
	msgbox Johto_Route29_Text_Sign1, MSGBOX_SIGN
	end

Route29_EventScript_Sign7::
	msgbox Johto_Route29_Text_Sign1, MSGBOX_SIGN
	end

Johto_Route29_Text_OldMan1:
	.string "Pokémon hide in the grass.\n"
	.string "Who knows when they'll pop out…$"

Johto_Route29_Text_Youngster:
	.string "Yo. How are your Pokémon?\p"
	.string "If they're weak and not ready\n"
	.string "for battle, keep out of the grass.$"

Johto_Route29_Text_Boy_WaitingForDay:
	.string "I'm waiting for Pokémon that\n"
	.string "appear only later in the day.$"

Johto_Route29_Text_Girl:
	.string "I wanted to take a break,\n"
	.string "so I saved to record my progress.$"

Johto_Route29_Text_Lass:
	.string "See those ledges?\n"
	.string "It's scary to jump off them.\p"
	.string "But you can go to New Bark\n"
	.string "without walking through the grass.$"

Johto_Route29_Text_Sign1:
	.string "Route 29\p"
	.string "Cherrygrove City - New Bark Town$"

