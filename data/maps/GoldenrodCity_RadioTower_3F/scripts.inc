GoldenrodCity_RadioTower_3F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AoL_EventScript_RadioTowerState
	map_script MAP_SCRIPT_ON_LOAD, AoL_EventScript_RadioShutterLoad
	.byte 0

GoldenrodCity_RadioTower_3F_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_MARC, Johto_GoldenrodCity_RadioTower_3F_Text_ScientistMarcSeen, Johto_GoldenrodCity_RadioTower_3F_Text_ScientistMarcBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, GoldenrodCity_RadioTower_3F_EventScript_Trainer1_Rematch
	msgbox Johto_GoldenrodCity_RadioTower_3F_Text_ScientistMarcAfter, MSGBOX_AUTOCLOSE
	end

GoldenrodCity_RadioTower_3F_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_MARC, Johto_GoldenrodCity_RadioTower_3F_Text_ScientistMarcSeen, Johto_GoldenrodCity_RadioTower_3F_Text_ScientistMarcBeaten
	msgbox Johto_GoldenrodCity_RadioTower_3F_Text_ScientistMarcAfter, MSGBOX_AUTOCLOSE
	end

GoldenrodCity_RadioTower_3F_EventScript_Sign2::
	msgbox Johto_GoldenrodCity_RadioTower_3F_Text_PokemonMusicSign, MSGBOX_SIGN
	end

GoldenrodCity_RadioTower_3F_EventScript_Sign3::
	msgbox Johto_GoldenrodCity_RadioTower_3F_Text_PersonnelSign, MSGBOX_SIGN
	end

Johto_GoldenrodCity_RadioTower_3F_Text_ScientistMarcAfter:
	.string "Bwahahaha…\p"
	.string "I can transmit as strong a signal\n"
	.string "as I need from here.$"

Johto_GoldenrodCity_RadioTower_3F_Text_ScientistMarcSeen:
	.string "An unknown child wandering here?\p"
	.string "Who are you?$"

Johto_GoldenrodCity_RadioTower_3F_Text_ScientistMarcBeaten:
	.string "Tch! I took you too lightly!$"

Johto_GoldenrodCity_RadioTower_3F_Text_PokemonMusicSign:
	.string "Pokémon Music with Host Dj Ben$"

Johto_GoldenrodCity_RadioTower_3F_Text_PersonnelSign:
	.string "3F Personnel$"

