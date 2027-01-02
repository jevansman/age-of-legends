LostTower_1F_MapScripts::
	.byte 0

LostTower_1F_Text_PtNpc1_0:
	.string "This is where spirits rest. Please be\n"
	.string "quiet and respectful.$"

LostTower_1F_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox LostTower_1F_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

LostTower_1F_Text_PtNpc2_0:
	.string "This is the Lost Tower.\p"
	.string "Pokémon who have passed away rest on\n"
	.string "every floor.\p"
	.string "If you’ve come to pay your respects, go\n"
	.string "on up. Please be quiet about it.$"

LostTower_1F_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox LostTower_1F_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end
