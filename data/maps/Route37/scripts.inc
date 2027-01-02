Route37_MapScripts::
	.byte 0

Route37_EventScript_Trainer1::
	trainerbattle_double TRAINER_JOHTO_ANN_AND_ANNE, Johto_Route37_Text_TwinsAnnAndAnne1_Seen, Johto_Route37_Text_TwinsAnnAndAnne1_Beaten, Johto_Route104_Text_GinaNotEnoughMons
	msgbox Johto_Route37_Text_TwinsAnnAndAnne1_After, MSGBOX_AUTOCLOSE
	end

Route37_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_GREG, Johto_Route37_Text_PsychicGreg_Seen, Johto_Route37_Text_PsychicGreg_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route37_EventScript_Trainer2_Rematch
	msgbox Johto_Route37_Text_PsychicGreg_After, MSGBOX_AUTOCLOSE
	end

Route37_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_GREG, Johto_Route37_Text_PsychicGreg_Seen, Johto_Route37_Text_PsychicGreg_Beaten
	msgbox Johto_Route37_Text_PsychicGreg_After, MSGBOX_AUTOCLOSE
	end

Route37_EventScript_Sign3::
	msgbox Johto_Route37_Text_Sign, MSGBOX_SIGN
	end

Johto_Route37_Text_TwinsAnnAndAnne1_After:
	.string "Ann: I can tell what my sister and\n"
	.string "my Pokémon are thinking.$"

Johto_Route37_Text_TwinsAnnAndAnne1_Seen:
	.string "Ann: Anne and I are in this\n"
	.string "together!$"

Johto_Route37_Text_TwinsAnnAndAnne1_Beaten:
	.string "Ann & Anne: Nnn… A little too\n"
	.string "strong.$"

Johto_Route104_Text_GinaNotEnoughMons:
	.string "Oh? Only one Pokémon?\n"
	.string "Then, we don't battle with you.\p"
	.string "If there's only one Pokémon, it will\n"
	.string "be lonesome. That's not nice.$"

Johto_Route37_Text_PsychicGreg_After:
	.string "Putting Pokémon to sleep or paralyzing\n"
	.string "them are good battle techniques.$"

Johto_Route37_Text_PsychicGreg_Seen:
	.string "Pokémon can't do a thing if they are\n"
	.string "asleep.\p"
	.string "I'll show you how scary that is!$"

Johto_Route37_Text_PsychicGreg_Beaten:
	.string "I lost. That's pretty sad…$"

Johto_Route37_Text_Sign:
	.string "Route 37\n"
	.string "Ecruteak City Ahead$"

