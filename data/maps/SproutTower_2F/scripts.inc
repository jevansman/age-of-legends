SproutTower_2F_MapScripts::
	.byte 0

SproutTower_2F_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_EDMOND, Johto_SproutTower_Text_SageEdmond_Seen, Johto_SproutTower_Text_SageEdmond_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, SproutTower_2F_EventScript_Trainer1_Rematch
	msgbox Johto_SproutTower_Text_SageEdmond_AfterBattle, MSGBOX_AUTOCLOSE
	end

SproutTower_2F_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_EDMOND, Johto_SproutTower_Text_SageEdmond_Seen, Johto_SproutTower_Text_SageEdmond_Beaten
	msgbox Johto_SproutTower_Text_SageEdmond_AfterBattle, MSGBOX_AUTOCLOSE
	end

SproutTower_2F_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_NICO, Johto_SproutTower_Text_SageNico_Seen, Johto_SproutTower_Text_SageNico_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, SproutTower_2F_EventScript_Trainer2_Rematch
	msgbox Johto_SproutTower_Text_SageNico_AfterBattle, MSGBOX_AUTOCLOSE
	end

SproutTower_2F_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_NICO, Johto_SproutTower_Text_SageNico_Seen, Johto_SproutTower_Text_SageNico_Beaten
	msgbox Johto_SproutTower_Text_SageNico_AfterBattle, MSGBOX_AUTOCLOSE
	end

Johto_SproutTower_Text_SageEdmond_AfterBattle:
	.string "I tried to copy Bellsprout's\n"
	.string "gentle movements for battle…\p"
	.string "But I didn't train well enough.$"

Johto_SproutTower_Text_SageEdmond_Seen:
	.string "…Sway like leaves in the wind…$"

Johto_SproutTower_Text_SageEdmond_Beaten:
	.string "Oh, I'm weak!$"

Johto_SproutTower_Text_SageNico_AfterBattle:
	.string "The flexible pillar protects the\n"
	.string "Tower, even from earthquakes.$"

Johto_SproutTower_Text_SageNico_Seen:
	.string "However hard we battle,\n"
	.string "the Tower will stand strong.$"

Johto_SproutTower_Text_SageNico_Beaten:
	.string "I fought hard but I'm too weak.$"

