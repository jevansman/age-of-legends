RocketHideout_B1F_MapScripts::
	.byte 0

RocketHideout_B1F_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_JED, Johto_RocketHideout_B1F_Text_ScientistJedSeen, Johto_RocketHideout_B1F_Text_ScientistJedBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, RocketHideout_B1F_EventScript_Trainer1_Rematch
	msgbox Johto_RocketHideout_B1F_Text_ScientistJedAfter, MSGBOX_AUTOCLOSE
	end

RocketHideout_B1F_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_JED, Johto_RocketHideout_B1F_Text_ScientistJedSeen, Johto_RocketHideout_B1F_Text_ScientistJedBeaten
	msgbox Johto_RocketHideout_B1F_Text_ScientistJedAfter, MSGBOX_AUTOCLOSE
	end

RocketHideout_B1F_EventScript_Sign2::
	msgbox Johto_RocketHideout_B1F_Text_NothingThere, MSGBOX_SIGN
	end

RocketHideout_B1F_EventScript_Sign3::
	msgbox Johto_RocketHideout_B1F_Text_NothingThere, MSGBOX_SIGN
	end

RocketHideout_B1F_EventScript_Sign4::
	msgbox Johto_RocketHideout_B1F_Text_NothingThere, MSGBOX_SIGN
	end

RocketHideout_B1F_EventScript_Sign5::
	msgbox Johto_RocketHideout_B1F_Text_NothingThere, MSGBOX_SIGN
	end

Johto_RocketHideout_B1F_Text_ScientistJedAfter:
	.string "All right. I'll divulge a secret\n"
	.string "about our hideout.\p"
	.string "That thing on the floor up ahead\n"
	.string "is a warp panel.\p"
	.string "If you step on it, you'll be\n"
	.string "warped back to the entrance.$"

Johto_RocketHideout_B1F_Text_ScientistJedSeen:
	.string "This was once a ninja hideout.\p"
	.string "There are traps to confound\n"
	.string "intruders like you.$"

Johto_RocketHideout_B1F_Text_ScientistJedBeaten:
	.string "I get it…$"

Johto_RocketHideout_B1F_Text_NothingThere:
	.string "A strange panel... Nothing here.$"

