TinTower_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TinTower_1F_OnTransitionAoL   @ test 180: the Bell Tower scene
	.byte 0

TinTower_1F_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_TinTower_1F_Sage2_Text, MSGBOX_DEFAULT
	release
	end

TinTower_1F_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_TinTower_1F_Sage4_Text2, MSGBOX_DEFAULT
	release
	end

TinTower_1F_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_TinTower_1F_Sage6_Text2, MSGBOX_DEFAULT
	release
	end

Johto_TinTower_1F_Sage2_Text:
	.string "When the Brass Tower burned down,\n"
	.string "three nameless Pokémon were said\l"
	.string "to have perished. It was tragic.\p"
	.string "However…\p"
	.string "A rainbow-colored Pokémon…\n"
	.string "In other words…\p"
	.string "Ho-Oh descended from the sky and\n"
	.string "gave new life to the three Pokémon.\p"
	.string "They are…\n"
	.string "Suicune, Entei and Raikou.\p"
	.string "That is what they say.$"

Johto_TinTower_1F_Sage4_Text2:
	.string "The legendary Pokémon are said\n"
	.string "to embody three powers…\p"
	.string "The lightning that struck the Tower.\n"
	.string "The fire that burned the Tower.\p"
	.string "And the rain that put out the fire…$"

Johto_TinTower_1F_Sage6_Text2:
	.string "Of the legendary Pokémon, Suicune\n"
	.string "is said to be the closest to Ho-Oh.\p"
	.string "I hear there may also be a link to\n"
	.string "Pokémon known as Unown.\p"
	.string "The Pokémon Unown must be sharing a\n"
	.string "cooperative bond with Suicune.$"

