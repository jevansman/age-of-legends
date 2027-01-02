GoldenrodCity_RadioTower_2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AoL_EventScript_RadioTowerState
	.byte 0

GoldenrodCity_RadioTower_2F_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_GoldenrodCity_RadioTower_2F_Text_Teacher, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_RadioTower_2F_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_GoldenrodCity_RadioTower_2F_Text_BuenaShowPromo, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_RadioTower_2F_EventScript_Sign3::
	msgbox Johto_GoldenrodCity_RadioTower_2F_Text_SalesSign, MSGBOX_SIGN
	end

GoldenrodCity_RadioTower_2F_EventScript_Sign4::
	msgbox Johto_GoldenrodCity_RadioTower_2F_Text_OakTalkSign, MSGBOX_SIGN
	end

Johto_GoldenrodCity_RadioTower_2F_Text_Teacher:
	.string "Lullabies on the radio may make\n"
	.string "Pokémon sleep.$"

Johto_GoldenrodCity_RadioTower_2F_Text_BuenaShowPromo:
	.string "Buena: Tune in to my Password\n"
	.string "Show!$"

Johto_GoldenrodCity_RadioTower_2F_Text_SalesSign:
	.string "2F SALES$"

Johto_GoldenrodCity_RadioTower_2F_Text_OakTalkSign:
	.string "Prof. Oak's Pokémon Talk\p"
	.string "The Hottest Show on the Air!$"

