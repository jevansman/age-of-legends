GoldenrodCity_DepartmentStore_6F_MapScripts::
	.byte 0

GoldenrodCity_DepartmentStore_6F_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_GoldenrodDeptStore_Text_6FSuperNerd, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_DepartmentStore_6F_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_GoldenrodDeptStore_Text_6FLass, MSGBOX_DEFAULT
	release
	end

Johto_GoldenrodDeptStore_Text_6FSuperNerd:
	.string "If you're tired, try the vending\n"
	.string "machine's drinks.\p"
	.string "Your Pokémon will love them too.$"

Johto_GoldenrodDeptStore_Text_6FLass:
	.string "Do you listen to Lucky Channel?\p"
	.string "They say if you want to win,\n"
	.string "you should trade Pokémon with as\l"
	.string "many people as possible to get\l"
	.string "different ID numbers.\p"
	.string "However, trading isn't as widely\n"
	.string "available as it once was.$"

