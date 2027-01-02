GoldenrodCity_DepartmentStore_1F_MapScripts::
	.byte 0

GoldenrodCity_DepartmentStore_1F_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_GoldenrodDeptStore1_Text_PokefanF, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_DepartmentStore_1F_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_GoldenrodDeptStore1_Text_BugCatcher, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_DepartmentStore_1F_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_GoldenrodDeptStore1_Text_Gentleman, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_DepartmentStore_1F_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_GoldenrodDeptStor1_Text_Receptionist, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_DepartmentStore_1F_EventScript_Sign5::
	msgbox Johto_GoldenrodDeptStore1_Text_Directory, MSGBOX_SIGN
	end

Johto_GoldenrodDeptStore1_Text_PokefanF:
	.string "I'm raring to shop again today!$"

Johto_GoldenrodDeptStore1_Text_BugCatcher:
	.string "Mom's good at bargain hunting.\p"
	.string "She always buys stuff at lower\n"
	.string "prices.$"

Johto_GoldenrodDeptStore1_Text_Gentleman:
	.string "The Dept. Store has a decent\n"
	.string "selection.\p"
	.string "But some items are only available\n"
	.string "as Game Corner prizes.$"

Johto_GoldenrodDeptStor1_Text_Receptionist:
	.string "Welcome to Goldenrod Dept. Store.$"

Johto_GoldenrodDeptStore1_Text_Directory:
	.string "1F SERVICE COUNTER\n"
	.string "YOU ARE HERE.\p"
	.string "2F Trainer's Market\p"
	.string "3F Battle Collection\p"
	.string "4F Medicine Box\p"
	.string "5F TM Corner\p"
	.string "6F Tranquil Square\p"
	.string "Rooftop Lookout$"

