SproutTower_3F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SproutTower_3F_OnTransitionAoL
	.byte 0

SproutTower_3F_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_NEAL, Johto_SproutTower_Text_SageNeal_Seen, Johto_SproutTower_Text_SageNeal_Beaten, AoL_EventScript_TrainerGift_JOHTO_NEAL
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, SproutTower_3F_EventScript_Trainer1_Rematch
	msgbox Johto_SproutTower_Text_SageNeal_AfterBattle, MSGBOX_AUTOCLOSE
	end

SproutTower_3F_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_NEAL, Johto_SproutTower_Text_SageNeal_Seen, Johto_SproutTower_Text_SageNeal_Beaten
	msgbox Johto_SproutTower_Text_SageNeal_AfterBattle, MSGBOX_AUTOCLOSE
	end

SproutTower_3F_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_JIN, Johto_SproutTower_Text_SageJin_Seen, Johto_SproutTower_Text_SageJin_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, SproutTower_3F_EventScript_Trainer2_Rematch
	msgbox Johto_SproutTower_Text_SageJin_AfterBattle, MSGBOX_AUTOCLOSE
	end

SproutTower_3F_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_JIN, Johto_SproutTower_Text_SageJin_Seen, Johto_SproutTower_Text_SageJin_Beaten
	msgbox Johto_SproutTower_Text_SageJin_AfterBattle, MSGBOX_AUTOCLOSE
	end

SproutTower_3F_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_TROY, Johto_SproutTower_Text_SageTroy_Seen, Johto_SproutTower_Text_SageTroy_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, SproutTower_3F_EventScript_Trainer3_Rematch
	goto_if_unset FLAG_AOL_HIDE_SPROUT_ROOF, AoL_EventScript_SageTroySprout
	msgbox Johto_SproutTower_Text_SageTroy_AfterBattle, MSGBOX_AUTOCLOSE
	end

SproutTower_3F_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_TROY, Johto_SproutTower_Text_SageTroy_Seen, Johto_SproutTower_Text_SageTroy_Beaten
	goto_if_unset FLAG_AOL_HIDE_SPROUT_ROOF, AoL_EventScript_SageTroySprout
	msgbox Johto_SproutTower_Text_SageTroy_AfterBattle, MSGBOX_AUTOCLOSE
	end

SproutTower_3F_EventScript_Trainer4::
Johto_SproutTower_Text_SageNeal_AfterBattle:
	.string "Let there be light on your\n"
	.string "journey.$"

Johto_SproutTower_Text_SageNeal_Seen:
	.string "The Elder's TM lights even\n"
	.string "pitch-black darkness.$"

Johto_SproutTower_Text_SageNeal_Beaten:
	.string "It is my head that is bright!$"

Johto_SproutTower_Text_SageJin_AfterBattle:
	.string "As Pokémon grow stronger,\n"
	.string "so does the Trainer.\p"
	.string "No, wait. As the Trainer\n"
	.string "grows stronger, so do the\l"
	.string "Pokémon.$"

Johto_SproutTower_Text_SageJin_Seen:
	.string "I train to find enlightenment\n"
	.string "in Pokémon!$"

Johto_SproutTower_Text_SageJin_Beaten:
	.string "My training is incomplete…$"

Johto_SproutTower_Text_SageTroy_AfterBattle:
	.string "It is not far to the Elder.$"

Johto_SproutTower_Text_SageTroy_Seen:
	.string "Let me see how much you trust\n"
	.string "your Pokémon.$"

Johto_SproutTower_Text_SageTroy_Beaten:
	.string "Yes, your trust is real!$"

