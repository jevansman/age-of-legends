GoldenrodCity_DepartmentStore_5F_MapScripts::
	.byte 0

GoldenrodCity_DepartmentStore_5F_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_GoldenrodDeptStore_Text_Girl, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_DepartmentStore_5F_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_GoldenrodDeptStore_Text_5FLass, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_DepartmentStore_5F_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_GoldenrodDeptStore_Text_5FPokefanM, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_DepartmentStore_5F_EventScript_Clerk4::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart GoldenrodCity_DepartmentStore_5F_EventScript_Clerk4_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
GoldenrodCity_DepartmentStore_5F_EventScript_Clerk4_Items:
	.2byte ITEM_TM_PROTECT
	.2byte ITEM_TM_PAYBACK
	.2byte ITEM_TM_RECYCLE
	.2byte ITEM_TM_PSYCH_UP
	.2byte ITEM_TM_WHIRLWIND
	.2byte ITEM_TM_TELEPORT
	.2byte ITEM_TM_SCREECH
	.2byte ITEM_TM_SNORE
	.2byte ITEM_TM_SPITE
	.2byte ITEM_TM_SCARY_FACE
	.2byte ITEM_TM_ICY_WIND
	.2byte ITEM_TM_SWEET_SCENT
	.2byte ITEM_TM_WEATHER_BALL
	.2byte ITEM_TM_POISON_TAIL
	.2byte ITEM_TM_POWER_SWAP
	.2byte ITEM_TM_WONDER_ROOM
	.2byte ITEM_TM_TELEKINESIS
	.2byte ITEM_TM_SMACK_DOWN
	.2byte ITEM_TM_QUASH
	.2byte ITEM_TM_ACROBATICS
	.2byte ITEM_TM_STRUGGLE_BUG
	.2byte ITEM_TM_ELECTROWEB
	.2byte ITEM_TM_VENOM_DRENCH
	.2byte ITEM_TM_SPEED_SWAP
	.2byte ITEM_TM_SNOWSCAPE
	.2byte ITEM_TM_POUNCE
	.2byte ITEM_TM_TRAILBLAZE
	pokemartlistend

Johto_GoldenrodDeptStore_Text_Girl:
	.string "I taught my Pokémon Return. It hits\n"
	.string "harder the more they like you!$"

Johto_GoldenrodDeptStore_Text_5FLass:
	.string "TMs never wear out, you know.\p"
	.string "Buy one and you can teach it to\n"
	.string "every Pokémon that can learn it!$"

Johto_GoldenrodDeptStore_Text_5FPokefanM:
	.string "You can't rename a Pokémon you get\n"
	.string "in a trade.\p"
	.string "The name is a reflection of the\n"
	.string "original Trainer's feelings for it.$"

