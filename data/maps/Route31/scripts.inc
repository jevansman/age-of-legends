Route31_MapScripts::
	.byte 0

Route31_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_WADE, Johto_Route31_Text_BugCatcherWade1_Seen, Johto_Route31_Text_BugCatcherWade1_Beaten, AoL_EventScript_TrainerGift_JOHTO_WADE
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route31_EventScript_Trainer1_Rematch
	msgbox Johto_Route31_Text_BugCatcherWade1_After, MSGBOX_AUTOCLOSE
	end

Route31_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_WADE, Johto_Route31_Text_BugCatcherWade1_Seen, Johto_Route31_Text_BugCatcherWade1_Beaten
	msgbox Johto_Route31_Text_BugCatcherWade1_After, MSGBOX_AUTOCLOSE
	end

Route31_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_Route31_Text_CooltrainerM, MSGBOX_DEFAULT
	release
	end

Route31_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_Route31_Text_Youngster, MSGBOX_DEFAULT
	release
	end

Route31_EventScript_Sign4::
	msgbox Johto_Route31_Text_Sign, MSGBOX_SIGN
	end

Route31_EventScript_Sign5::
	msgbox Johto_Route31_Text_DarkCaveSign, MSGBOX_SIGN
	end

Johto_Route31_Text_BugCatcherWade1_After:
	.string "You can catch Pokémon even if\n"
	.string "you have six with you.\p"
	.string "If you catch one, it'll go to\n"
	.string "your Box automatically.$"

Johto_Route31_Text_BugCatcherWade1_Seen:
	.string "I caught a bunch of Pokémon.\n"
	.string "Let me battle with you!$"

Johto_Route31_Text_BugCatcherWade1_Beaten:
	.string "Awwwww…$"

Johto_Route31_Text_CooltrainerM:
	.string "Dark Cave…\p"
	.string "If Pokémon could light it up,\n"
	.string "I'd explore it.$"

Johto_Route31_Text_Youngster:
	.string "I found a good Pokémon in Dark\n"
	.string "Cave.\p"
	.string "I'm going to raise it to take\n"
	.string "on Falkner.\p"
	.string "He's the leader of Violet\n"
	.string "City's Gym.$"

Johto_Route31_Text_Sign:
	.string "Route 31\p"
	.string "Violet City - Cherrygrove City$"

Johto_Route31_Text_DarkCaveSign:
	.string "Dark Cave$"

