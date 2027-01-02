RocketHideout_B3F_MapScripts::
	.byte 0

RocketHideout_B3F_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_MITCH, Johto_RocketHideout_B3F_Text_ScientistMitchSeen, Johto_RocketHideout_B3F_Text_ScientistMitchBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, RocketHideout_B3F_EventScript_Trainer1_Rematch
	msgbox Johto_RocketHideout_B3F_Text_ScientistMitchAfter, MSGBOX_AUTOCLOSE
	end

RocketHideout_B3F_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_MITCH, Johto_RocketHideout_B3F_Text_ScientistMitchSeen, Johto_RocketHideout_B3F_Text_ScientistMitchBeaten
	msgbox Johto_RocketHideout_B3F_Text_ScientistMitchAfter, MSGBOX_AUTOCLOSE
	end

RocketHideout_B3F_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_ROSS, Johto_RocketHideout_B3F_Text_ScientistRossSeen, Johto_RocketHideout_B3F_Text_ScientistRossBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, RocketHideout_B3F_EventScript_Trainer2_Rematch
	msgbox Johto_RocketHideout_B3F_Text_ScientistRossAfter, MSGBOX_AUTOCLOSE
	end

RocketHideout_B3F_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_ROSS, Johto_RocketHideout_B3F_Text_ScientistRossSeen, Johto_RocketHideout_B3F_Text_ScientistRossBeaten
	msgbox Johto_RocketHideout_B3F_Text_ScientistRossAfter, MSGBOX_AUTOCLOSE
	end

Johto_RocketHideout_B3F_Text_ScientistMitchAfter:
	.string "If we turn up the power of our\n"
	.string "radio signal for broadcast\l"
	.string "nationwide…\p"
	.string "The very thought excites me!$"

Johto_RocketHideout_B3F_Text_ScientistMitchSeen:
	.string "I don't care that Pokémon are hurt\n"
	.string "by our experiment.$"

Johto_RocketHideout_B3F_Text_ScientistMitchBeaten:
	.string "Thinking is my strong suit, not\n"
	.string "battling.$"

Johto_RocketHideout_B3F_Text_ScientistRossAfter:
	.string "A radio signal that drives\n"
	.string "Pokémon mad…\p"
	.string "My experiment is a complete\n"
	.string "success.\p"
	.string "My promotion is assured. This\n"
	.string "loss means absolutely nothing.$"

Johto_RocketHideout_B3F_Text_ScientistRossSeen:
	.string "I used to work for Silph, but now\n"
	.string "I run research for Team Rocket.\p"
	.string "A meddlesome child like you needs\n"
	.string "to be punished.$"

Johto_RocketHideout_B3F_Text_ScientistRossBeaten:
	.string "A mere tactical error cost me…$"


RocketHideout_B3F_EventScript_AoLPlatesMap::
	msgbox RocketHideout_B3F_Text_AoLPlatesMap, MSGBOX_SIGN
	end

RocketHideout_B3F_Text_AoLPlatesMap:
	.string "Papers are spread across the table.\p"
	.string "There's a map of Johto with four places\n"
	.string "circled in red.\p"
	.string "Shamouti Island - Sky Plate\n"
	.string "Mt. Mortar - Fist Plate\p"
	.string "Slowpoke Well - Mind Plate\n"
	.string "Whirl Islands - Splash Plate\p"
	.string "Every circle has been crossed out.\p"
	.string "Someone has scribbled in the margin:\n"
	.string "“Indigo Plateau. League's shut.\l"
	.string "Go now.”$"
