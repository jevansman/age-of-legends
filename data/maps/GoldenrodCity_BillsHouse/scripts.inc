GoldenrodCity_BillsHouse_MapScripts::
	.byte 0

GoldenrodCity_BillsHouse_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_BillHouse_Text_MomBeforeEcruteak, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_BillsHouse_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_BillHouse_Text_SisterStorageSystem, MSGBOX_DEFAULT
	release
	end

Johto_BillHouse_Text_MomBeforeEcruteak:
	.string "Oh, you collect Pokémon? My son\n"
	.string "Bill is an expert.\p"
	.string "He just got called to the Pokémon\n"
	.string "Center in Ecruteak City.\p"
	.string "My husband went off to the Game\n"
	.string "Corner without being called…$"

Johto_BillHouse_Text_SisterStorageSystem:
	.string "My big brother Bill made the PC\n"
	.string "Pokémon storage system.$"

