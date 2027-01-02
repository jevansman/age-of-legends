GoldenrodCity_DepartmentStore_2F_MapScripts::
	.byte 0

GoldenrodCity_DepartmentStore_2F_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_GoldenrodDeptStore_Text_2FGentleman, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_DepartmentStore_2F_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_GoldenrodDeptStore_Text_2FYoungster, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_DepartmentStore_2F_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_GoldenrodDeptStore_Text_2FCooltrainerF, MSGBOX_DEFAULT
	release
	end

Johto_GoldenrodDeptStore_Text_2FGentleman:
	.string "This Dept. Store makes me realize\n"
	.string "that Goldenrod is a big city.\p"
	.string "The selection here is unmatched\n"
	.string "anywhere else.$"

Johto_GoldenrodDeptStore_Text_2FYoungster:
	.string "My PokéNav is full of phone numbers.\p"
	.string "It's hard to decide which ones to keep.$"

Johto_GoldenrodDeptStore_Text_2FCooltrainerF:
	.string "I got my Abra at the Game Corner.\p"
	.string "Now it's my best partner.$"

