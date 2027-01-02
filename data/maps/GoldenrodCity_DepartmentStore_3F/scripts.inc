GoldenrodCity_DepartmentStore_3F_MapScripts::
	.byte 0

GoldenrodCity_DepartmentStore_3F_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_GoldenrodDeptStore_Text_3FSuperNerd, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_DepartmentStore_3F_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_GoldenrodDeptStore_Text_3FRocker, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_DepartmentStore_3F_EventScript_Clerk3::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart GoldenrodCity_DepartmentStore_3F_EventScript_Clerk3_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
GoldenrodCity_DepartmentStore_3F_EventScript_Clerk3_Items:
	.2byte ITEM_FIRE_STONE
	.2byte ITEM_WATER_STONE
	.2byte ITEM_THUNDER_STONE
	.2byte ITEM_LEAF_STONE  @ test 224: every stone Johto's Pokemon need, Leafeon and Glaceon included
	.2byte ITEM_ICE_STONE
	.2byte ITEM_SUN_STONE
	.2byte ITEM_SHINY_STONE
	.2byte ITEM_DUSK_STONE
	.2byte ITEM_LINKING_CORD  @ Age of Legends: no trading, so trade evolutions use this
	.2byte ITEM_ELECTIRIZER  @ test 224: what this region's own Pokemon evolve with, at the Linking Cord's price
	.2byte ITEM_MAGMARIZER
	.2byte ITEM_PROTECTOR
	.2byte ITEM_RAZOR_CLAW
	.2byte ITEM_RAZOR_FANG
	.2byte ITEM_PRISM_SCALE  @ Feebas (no Berry Blenders, so no Beauty)
	.2byte ITEM_MOON_STONE  @ test 243: everything this region's own Pokemon evolve with is sold here
	.2byte ITEM_OVAL_STONE
	.2byte ITEM_KINGS_ROCK
	.2byte ITEM_METAL_COAT
	.2byte ITEM_DRAGON_SCALE
	.2byte ITEM_BLACK_AUGURITE
	.2byte ITEM_PEAT_BLOCK
	.2byte ITEM_X_SPEED
	.2byte ITEM_X_SPECIAL
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_DEFEND
	.2byte ITEM_DIRE_HIT
	.2byte ITEM_GUARD_SPEC
	.2byte ITEM_X_ACCURACY
	.2byte ITEM_PROTECTIVE_PADS
	.2byte ITEM_ABSORB_BULB
	.2byte ITEM_CELL_BATTERY
	.2byte ITEM_LUMINOUS_MOSS
	pokemartlistend

Johto_GoldenrodDeptStore_Text_3FSuperNerd:
	.string "I, I, I'm really impatient!\p"
	.string "I use X Speed in battle to speed up\n"
	.string "my Pokémon.$"

Johto_GoldenrodDeptStore_Text_3FRocker:
	.string "Hey! When you battle, do you use X\n"
	.string "SPECIAL?\p"
	.string "It's awesome. It really jacks up\n"
	.string "Special Attack!$"

