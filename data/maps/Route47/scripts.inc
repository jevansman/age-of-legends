Route47_MapScripts::
	.byte 0

Route47_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_DEVIN, Johto_Route47_Text_HikerSeen, Johto_Route47_Text_HikerBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route47_EventScript_Trainer1_Rematch
	msgbox Johto_Route47_Text_HikerAfter, MSGBOX_AUTOCLOSE
	end

Route47_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_DEVIN, Johto_Route47_Text_HikerSeen, Johto_Route47_Text_HikerBeaten
	msgbox Johto_Route47_Text_HikerAfter, MSGBOX_AUTOCLOSE
	end

Route47_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_GRANT, Johto_Route47_Text_CamperSeen, Johto_Route47_Text_CamperBeaten, AoL_EventScript_TrainerGift_JOHTO_GRANT
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route47_EventScript_Trainer2_Rematch
	msgbox Johto_Route47_Text_CamperAfter, MSGBOX_AUTOCLOSE
	end

Route47_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_GRANT, Johto_Route47_Text_CamperSeen, Johto_Route47_Text_CamperBeaten
	msgbox Johto_Route47_Text_CamperAfter, MSGBOX_AUTOCLOSE
	end

Route47_EventScript_Trainer3::
	trainerbattle_double TRAINER_JOHTO_THOM_AND_KAE, Johto_Route47_Text_Couple1Seen, Johto_Route47_Text_Couple1Beaten, Johto_Route104_Text_GinaNotEnoughMons
	msgbox Johto_Route47_Text_Couple1After2, MSGBOX_AUTOCLOSE
	end

Route47_EventScript_Trainer4::
	trainerbattle_double TRAINER_JOHTO_DUFF_AND_EDA, Johto_Route47_Text_Couple2Seen, Johto_Route47_Text_Couple2Beaten, Johto_Route104_Text_GinaNotEnoughMons
	msgbox Johto_Route47_Text_Couple2After1, MSGBOX_AUTOCLOSE
	end

Johto_Route47_Text_HikerAfter:
	.string "After a battle you should always leave\n"
	.string "with a parting laugh!$"

Johto_Route47_Text_HikerSeen:
	.string "Longing for others is...\n"
	.string "what it is. \p"
	.string "But battles are battles,\n"
	.string "so let's go!$"

Johto_Route47_Text_HikerBeaten:
	.string "Wahaha!$"

Johto_Route47_Text_CamperAfter:
	.string "See ya!$"

Johto_Route47_Text_CamperSeen:
	.string "I'm not good with large crowds, so\n"
	.string "I'm camping out here with my\l"
	.string "Pokémon!$"

Johto_Route47_Text_CamperBeaten:
	.string "I should be headed deeper into the\n"
	.string "mountain I guess...$"

Johto_Route47_Text_Couple1After2:
	.string "Kae: I figured you were an ordinary\n"
	.string "lone Trainer. Boy was I wrong!$"

Johto_Route47_Text_Couple1Seen:
	.string "Thom: One plus one is two. But the\n"
	.string "two of us together is much\l"
	.string "stronger!\p"
	.string "Kae: The two of us aren't just some\n"
	.string "boring pair!$"

Johto_Route47_Text_Couple1Beaten:
	.string "Thom: That wasn't what I expected.\l"
	.string "Kae: You're unusual too!$"

Johto_Route47_Text_Couple2After1:
	.string "Duff: Thank you for the awe-\n"
	.string "inspiring battle! Bye!$"

Johto_Route47_Text_Couple2Seen:
	.string "Duff: Watching over my girlfriend\n"
	.string "makes my heart soar!\p"
	.string "Eda: My heart's feelings for my\n"
	.string "boyfriend are as wide and deep\l"
	.string "as the ocean!$"

Johto_Route47_Text_Couple2Beaten:
	.string "Duff: I was no match for you...\l"
	.string "Eda: You are really something...$"

