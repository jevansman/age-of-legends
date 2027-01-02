SproutTower_1F_MapScripts::
	.byte 0

SproutTower_1F_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_SproutTower_Text_1F_Teacher, MSGBOX_DEFAULT
	release
	end

SproutTower_1F_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_SproutTower_Text_1F_Sage2, MSGBOX_DEFAULT
	release
	end

SproutTower_1F_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_SproutTower_Text_1F_Sage1, MSGBOX_DEFAULT
	release
	end

SproutTower_1F_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_CHOW, Johto_SproutTower_Text_SageChow_Seen, Johto_SproutTower_Text_SageChow_Beaten, AoL_EventScript_TrainerGift_JOHTO_CHOW
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, SproutTower_1F_EventScript_Trainer4_Rematch
	msgbox Johto_SproutTower_Text_SageChow_AfterBattle, MSGBOX_AUTOCLOSE
	end

SproutTower_1F_EventScript_Trainer4_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_CHOW, Johto_SproutTower_Text_SageChow_Seen, Johto_SproutTower_Text_SageChow_Beaten
	msgbox Johto_SproutTower_Text_SageChow_AfterBattle, MSGBOX_AUTOCLOSE
	end

SproutTower_1F_EventScript_Chat5::
	lock
	faceplayer
	msgbox Johto_SproutTower_Text_1F_Granny, MSGBOX_DEFAULT
	release
	end

Johto_SproutTower_Text_1F_Teacher:
	.string "See the pillar shaking?\p"
	.string "People are training upstairs.$"

Johto_SproutTower_Text_1F_Sage2:
	.string "Sprout Tower was built long ago\n"
	.string "as a place for Pokémon training.$"

Johto_SproutTower_Text_1F_Sage1:
	.string "Only if you reach the top will\n"
	.string "you obtain a TM.$"

Johto_SproutTower_Text_SageChow_AfterBattle:
	.string "All living beings coexist\n"
	.string "through cooperation.\p"
	.string "We must always be thankful\n"
	.string "for this.$"

Johto_SproutTower_Text_SageChow_Seen:
	.string "We stand guard in this tower.\p"
	.string "Here, we express our gratitude\n"
	.string "to honor all Pokémon.$"

Johto_SproutTower_Text_SageChow_Beaten:
	.string "Th-Thank you!$"

Johto_SproutTower_Text_1F_Granny:
	.string "A Bellsprout over 100 feet\n"
	.string "tall…\p"
	.string "People say that it became the\n"
	.string "center pillar here.$"

