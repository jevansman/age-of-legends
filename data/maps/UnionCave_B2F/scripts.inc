UnionCave_B2F_MapScripts::
	.byte 0

UnionCave_B2F_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_NICK, Johto_UnionCave_B2F_Text_CooltrainermNickSeen, Johto_UnionCave_B2F_Text_CooltrainermNickBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, UnionCave_B2F_EventScript_Trainer1_Rematch
	msgbox Johto_UnionCave_B2F_Text_CooltrainermNickAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_B2F_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_NICK, Johto_UnionCave_B2F_Text_CooltrainermNickSeen, Johto_UnionCave_B2F_Text_CooltrainermNickBeaten
	msgbox Johto_UnionCave_B2F_Text_CooltrainermNickAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_B2F_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_GWEN, Johto_UnionCave_B2F_Text_CooltrainerfGwenSeen, Johto_UnionCave_B2F_Text_CooltrainerfGwenBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, UnionCave_B2F_EventScript_Trainer2_Rematch
	msgbox Johto_UnionCave_B2F_Text_CooltrainerfGwenAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_B2F_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_GWEN, Johto_UnionCave_B2F_Text_CooltrainerfGwenSeen, Johto_UnionCave_B2F_Text_CooltrainerfGwenBeaten
	msgbox Johto_UnionCave_B2F_Text_CooltrainerfGwenAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_B2F_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_EMMA, Johto_UnionCave_B2F_Text_CooltrainerfEmmaSeen, Johto_UnionCave_B2F_Text_CooltrainerfEmmaBeaten, AoL_EventScript_TrainerGift_JOHTO_EMMA
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, UnionCave_B2F_EventScript_Trainer3_Rematch
	msgbox Johto_UnionCave_B2F_Text_CooltrainerfEmmaAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_B2F_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_EMMA, Johto_UnionCave_B2F_Text_CooltrainerfEmmaSeen, Johto_UnionCave_B2F_Text_CooltrainerfEmmaBeaten
	msgbox Johto_UnionCave_B2F_Text_CooltrainerfEmmaAfter, MSGBOX_AUTOCLOSE
	end

Johto_UnionCave_B2F_Text_CooltrainermNickAfter:
	.string "Your Pokémon style is stunning and\n"
	.string "colorful, I admit.\p"
	.string "You'll just keep getting better!$"

Johto_UnionCave_B2F_Text_CooltrainermNickSeen:
	.string "There are two kinds of people.\p"
	.string "Those who have style, and those\n"
	.string "who don't.\p"
	.string "What kind of person are you?$"

Johto_UnionCave_B2F_Text_CooltrainermNickBeaten:
	.string "You've got dazzling style!$"

Johto_UnionCave_B2F_Text_CooltrainerfGwenAfter:
	.string "I'm going to train by myself until I\n"
	.string "improve.$"

Johto_UnionCave_B2F_Text_CooltrainerfGwenSeen:
	.string "I'm in training. Care for a round?$"

Johto_UnionCave_B2F_Text_CooltrainerfGwenBeaten:
	.string "Aww, no! You're too good for me.$"

Johto_UnionCave_B2F_Text_CooltrainerfEmmaAfter:
	.string "Just once a week, a Pokémon comes to\n"
	.string "the water's edge.\p"
	.string "I wanted to see that Pokémon…$"

Johto_UnionCave_B2F_Text_CooltrainerfEmmaSeen:
	.string "If the Pokémon I liked were there,\n"
	.string "I'd go anywhere.\p"
	.string "That's what a real Trainer does.$"

Johto_UnionCave_B2F_Text_CooltrainerfEmmaBeaten:
	.string "I'd rather pet my babies than this!$"

