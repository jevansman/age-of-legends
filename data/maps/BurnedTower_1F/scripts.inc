BurnedTower_1F_MapScripts::
	.byte 0

BurnedTower_1F_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_NARD, Johto_BurnedTower_Text_NardSeen, Johto_BurnedTower_Text_NardBeaten, AoL_EventScript_TrainerGift_JOHTO_NARD
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, BurnedTower_1F_EventScript_Trainer1_Rematch
	msgbox Johto_BurnedTower_Text_NardAfter, MSGBOX_AUTOCLOSE
	end

BurnedTower_1F_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_NARD, Johto_BurnedTower_Text_NardSeen, Johto_BurnedTower_Text_NardBeaten
	msgbox Johto_BurnedTower_Text_NardAfter, MSGBOX_AUTOCLOSE
	end

BurnedTower_1F_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_RICHARDO, Johto_BurnedTower_Text_RichardoSeen, Johto_BurnedTower_Text_RichardoBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, BurnedTower_1F_EventScript_Trainer2_Rematch
	msgbox Johto_BurnedTower_Text_RichardoAfter, MSGBOX_AUTOCLOSE
	end

BurnedTower_1F_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_RICHARDO, Johto_BurnedTower_Text_RichardoSeen, Johto_BurnedTower_Text_RichardoBeaten
	msgbox Johto_BurnedTower_Text_RichardoAfter, MSGBOX_AUTOCLOSE
	end

Johto_BurnedTower_Text_NardAfter:
	.string "The reason this tower's burned is\n"
	.string "that it was hit by lightning.\p"
	.string "The fire I'm breathing is tiny\n"
	.string "in comparison...$"

Johto_BurnedTower_Text_NardSeen:
	.string "Don't worry!\p"
	.string "We fire-breathers know the true\n"
	.string "power of fire better than anyone!$"

Johto_BurnedTower_Text_NardBeaten:
	.string "Thanks for such a heated battle!$"

Johto_BurnedTower_Text_RichardoAfter:
	.string "Maybe a life of crime isn't for\n"
	.string "me...$"

Johto_BurnedTower_Text_RichardoSeen:
	.string "I'm practicing my stealing in the\n"
	.string "Burned Tower! Don't try\l"
	.string "this at home!$"

Johto_BurnedTower_Text_RichardoBeaten:
	.string "Pfffffffffffffff.$"

