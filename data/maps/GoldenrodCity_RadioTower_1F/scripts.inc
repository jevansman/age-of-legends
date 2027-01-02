GoldenrodCity_RadioTower_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AoL_EventScript_RadioTowerState
	.byte 0

GoldenrodCity_RadioTower_1F_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_RadioTower1F_Text_ReceptionistWelcome, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_RadioTower_1F_EventScript_Sign2::
	msgbox Johto_RadioTower1F_Text_Directory, MSGBOX_SIGN
	end

GoldenrodCity_RadioTower_1F_EventScript_Sign3::
	msgbox Johto_RadioTower1F_Text_Directory, MSGBOX_SIGN
	end

Johto_RadioTower1F_Text_ReceptionistWelcome:
	.string "Welcome!$"

Johto_RadioTower1F_Text_Directory:
	.string "1F RECEPTION\n"
	.string "2F SALES\p"
	.string "3F Personnel\n"
	.string "4F Production\p"
	.string "5F Director's Office$"

