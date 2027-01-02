GoldenrodCity_DepartmentStore_7F_MapScripts::
	.byte 0

GoldenrodCity_DepartmentStore_7F_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_GoldenrodDeptStore_Text_RoofPokefanF, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_DepartmentStore_7F_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_GoldenrodDeptStore_Text_RoofPokefanM, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_DepartmentStore_7F_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_GoldenrodDeptStore_Text_RoofBugCatcher, MSGBOX_DEFAULT
	release
	end

Johto_GoldenrodDeptStore_Text_RoofPokefanF:
	.string "Whew, I'm tired.\p"
	.string "I sometimes come up to the rooftop\n"
	.string "to take a break from shopping.$"

Johto_GoldenrodDeptStore_Text_RoofPokefanM:
	.string "There's something I really want,\n"
	.string "but I don't have the necessary cash…\p"
	.string "Maybe I'll sell off the Berries I've\n"
	.string "collected…$"

Johto_GoldenrodDeptStore_Text_RoofBugCatcher:
	.string "My Pokémon always get paralyzed or\n"
	.string "poisoned when the chips are down…\p"
	.string "So I came to buy some Full Heal.\p"
	.string "I wonder if there's any left?$"

