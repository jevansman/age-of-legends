GoldenrodCity_DepartmentStore_4F_MapScripts::
	.byte 0

GoldenrodCity_DepartmentStore_4F_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_GoldenrodDeptStore_Text_4FBugCatcher, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_DepartmentStore_4F_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_GoldenrodDeptStore_Text_4FCooltrainerM, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_DepartmentStore_4F_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_GoldenrodDeptStore_Text_4FGameboyKid, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_DepartmentStore_4F_EventScript_Clerk4::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart GoldenrodCity_DepartmentStore_4F_EventScript_Clerk4_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
GoldenrodCity_DepartmentStore_4F_EventScript_Clerk4_Items:
	.2byte ITEM_PROTEIN
	.2byte ITEM_CALCIUM
	.2byte ITEM_IRON
	.2byte ITEM_ZINC
	.2byte ITEM_CARBOS
	.2byte ITEM_HP_UP
	.2byte ITEM_POWER_WEIGHT
	.2byte ITEM_POWER_BRACER
	.2byte ITEM_POWER_BELT
	.2byte ITEM_POWER_LENS
	.2byte ITEM_POWER_BAND
	.2byte ITEM_POWER_ANKLET
	pokemartlistend

Johto_GoldenrodDeptStore_Text_4FBugCatcher:
	.string "Iron adds to your Pokémon's\n"
	.string "Defense.$"

Johto_GoldenrodDeptStore_Text_4FCooltrainerM:
	.string "Hey. I love strong Pokémon.\p"
	.string "I feed them Protein to crank up\n"
	.string "their Attack.$"

Johto_GoldenrodDeptStore_Text_4FGameboyKid:
	.string "They say some Pokémon only evolve\n"
	.string "when they're traded. Pfft…\p"
	.string "Machoke, Kadabra, Haunter and, um,\n"
	.string "Graveler…\p"
	.string "All they need is a Linking Cord. They\n"
	.string "sell them one floor down, on 3F!$"

