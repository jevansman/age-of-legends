Route26_MapScripts::
	.byte 0

Route26_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_RICHARD, Johto_Route26_Text_PsychicRichardSeen, Johto_Route26_Text_PsychicRichardBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route26_EventScript_Trainer1_Rematch
	msgbox Johto_Route26_Text_PsychicRichardAfter, MSGBOX_AUTOCLOSE
	end

Route26_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_RICHARD, Johto_Route26_Text_PsychicRichardSeen, Johto_Route26_Text_PsychicRichardBeaten
	msgbox Johto_Route26_Text_PsychicRichardAfter, MSGBOX_AUTOCLOSE
	end

Route26_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_JAKE, Johto_Route26_Text_CooltrainermJakeSeen, Johto_Route26_Text_CooltrainermJakeBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route26_EventScript_Trainer2_Rematch
	msgbox Johto_Route26_Text_CooltrainermJakeAfter, MSGBOX_AUTOCLOSE
	end

Route26_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_JAKE, Johto_Route26_Text_CooltrainermJakeSeen, Johto_Route26_Text_CooltrainermJakeBeaten
	msgbox Johto_Route26_Text_CooltrainermJakeAfter, MSGBOX_AUTOCLOSE
	end

Route26_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_JOYCE, Johto_Route26_Text_CooltrainerfJoyceSeen, Johto_Route26_Text_CooltrainerfJoyceBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route26_EventScript_Trainer3_Rematch
	msgbox Johto_Route26_Text_CooltrainerfJoyceAfter, MSGBOX_AUTOCLOSE
	end

Route26_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_JOYCE, Johto_Route26_Text_CooltrainerfJoyceSeen, Johto_Route26_Text_CooltrainerfJoyceBeaten
	msgbox Johto_Route26_Text_CooltrainerfJoyceAfter, MSGBOX_AUTOCLOSE
	end

Route26_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_GAVEN, Johto_Route26_Text_CooltrainermGavenSeen, Johto_Route26_Text_CooltrainermGavenBeaten, AoL_EventScript_TrainerGift_JOHTO_GAVEN
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route26_EventScript_Trainer4_Rematch
	msgbox Johto_Route26_Text_CooltrainermGavenAfter, MSGBOX_AUTOCLOSE
	end

Route26_EventScript_Trainer4_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_GAVEN, Johto_Route26_Text_CooltrainermGavenSeen, Johto_Route26_Text_CooltrainermGavenBeaten
	msgbox Johto_Route26_Text_CooltrainermGavenAfter, MSGBOX_AUTOCLOSE
	end

Johto_Route26_Text_PsychicRichardAfter:
	.string "People and Pokémon grow from their\n"
	.string "experiences.\p"
	.string "Don't get lazy and complacent.$"

Johto_Route26_Text_PsychicRichardSeen:
	.string "Wow, look at all those Badges!\n"
	.string "I'm impressed.\p"
	.string "But you're not satisfied by just\n"
	.string "collecting them, right?$"

Johto_Route26_Text_PsychicRichardBeaten:
	.string "Good battle!$"

Johto_Route26_Text_CooltrainermJakeAfter:
	.string "It's going to be tough to win at\n"
	.string "the League.\p"
	.string "I need to do some more training.\p"
	.string "I hear that the League's Elite\n"
	.string "Four are tougher than Gym Leaders.$"

Johto_Route26_Text_CooltrainermJakeSeen:
	.string "I'm making my final preparations\n"
	.string "for the Pokémon League.$"

Johto_Route26_Text_CooltrainermJakeBeaten:
	.string "I blew it!$"

Johto_Route26_Text_CooltrainerfJoyceAfter:
	.string "I've defeated eight Gym Leaders,\n"
	.string "so I was feeling confident.\p"
	.string "I'll have to try harder next time.$"

Johto_Route26_Text_CooltrainerfJoyceSeen:
	.string "Since you've come this far,\n"
	.string "you must be good.\p"
	.string "I'm going to give this battle\n"
	.string "everything I've got!$"

Johto_Route26_Text_CooltrainerfJoyceBeaten:
	.string "No! I don't believe this!$"

Johto_Route26_Text_CooltrainermGavenAfter:
	.string "To get to Pokémon League, you have\n"
	.string "to get through Victory Road.\p"
	.string "But Victory Road is tough.\p"
	.string "Practically nobody goes there!$"

Johto_Route26_Text_CooltrainermGavenSeen:
	.string "By experiencing tough battles, you\n"
	.string "gain power.$"

Johto_Route26_Text_CooltrainermGavenBeaten:
	.string "Gaah! Life is even tougher!$"

