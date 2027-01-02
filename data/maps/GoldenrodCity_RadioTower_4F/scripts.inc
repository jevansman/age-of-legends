GoldenrodCity_RadioTower_4F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodCity_RadioTower_4F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, GoldenrodCity_RadioTower_4F_OnFrame
	.byte 0

@ test 163 (Plates plan): if you're carrying Kiyo's FIST PLATE, PROTON comes for you (and it) as you arrive
GoldenrodCity_RadioTower_4F_OnTransition:
	call AoL_EventScript_ProtonFistSetup
	goto AoL_EventScript_RadioTowerState

GoldenrodCity_RadioTower_4F_OnFrame:
	map_script_2 VAR_TEMP_4, 1, AoL_EventScript_ProtonFistApproach
	.2byte 0

GoldenrodCity_RadioTower_4F_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_RICH, Johto_GoldenrodCity_RadioTower_4F4_Text_ScientistRichSeen, Johto_GoldenrodCity_RadioTower_4F4_Text_ScientistRichBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, GoldenrodCity_RadioTower_4F_EventScript_Trainer1_Rematch
	msgbox Johto_GoldenrodCity_RadioTower_4F4_Text_ScientistRichAfter, MSGBOX_AUTOCLOSE
	end

GoldenrodCity_RadioTower_4F_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_RICH, Johto_GoldenrodCity_RadioTower_4F4_Text_ScientistRichSeen, Johto_GoldenrodCity_RadioTower_4F4_Text_ScientistRichBeaten
	msgbox Johto_GoldenrodCity_RadioTower_4F4_Text_ScientistRichAfter, MSGBOX_AUTOCLOSE
	end

GoldenrodCity_RadioTower_4F_EventScript_Sign2::
	msgbox Johto_GoldenrodCity_RadioTower_4F4_Text_ProductionSign, MSGBOX_SIGN
	end

GoldenrodCity_RadioTower_4F_EventScript_Sign3::
	msgbox Johto_GoldenrodCity_RadioTower_4F4_Text_Studio2Sign, MSGBOX_SIGN
	end

Johto_GoldenrodCity_RadioTower_4F4_Text_ScientistRichAfter:
	.string "Do you honestly believe you can stop\n"
	.string "Team Rocket?$"

Johto_GoldenrodCity_RadioTower_4F4_Text_ScientistRichSeen:
	.string "Most excellent.\p"
	.string "This Radio Tower will fulfill our\n"
	.string "grand design.$"

Johto_GoldenrodCity_RadioTower_4F4_Text_ScientistRichBeaten:
	.string "Hmmm…\p"
	.string "All grand plans come with snags.$"

Johto_GoldenrodCity_RadioTower_4F4_Text_ProductionSign:
	.string "4F Production$"

Johto_GoldenrodCity_RadioTower_4F4_Text_Studio2Sign:
	.string "4F Studio 2$"

