Route36_MapScripts::
	.byte 0

Route36_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_Route36_Text_Lass1, MSGBOX_DEFAULT
	release
	end

Route36_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_MARK, Johto_Route36_Text_PsychicMarkSeen, Johto_Route36_Text_PsychicMarkBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route36_EventScript_Trainer2_Rematch
	msgbox Johto_Route36_Text_PsychicMarkAfter, MSGBOX_AUTOCLOSE
	end

Route36_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_MARK, Johto_Route36_Text_PsychicMarkSeen, Johto_Route36_Text_PsychicMarkBeaten
	msgbox Johto_Route36_Text_PsychicMarkAfter, MSGBOX_AUTOCLOSE
	end

Route36_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_ALAN, Johto_Route36_Text_SchoolboyAlan1Seen, Johto_Route36_Text_SchoolboyAlan1Beaten, AoL_EventScript_TrainerGift_JOHTO_ALAN
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route36_EventScript_Trainer3_Rematch
	msgbox Johto_Route36_Text_SchoolboyAlanAfter, MSGBOX_AUTOCLOSE
	end

Route36_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_ALAN, Johto_Route36_Text_SchoolboyAlan1Seen, Johto_Route36_Text_SchoolboyAlan1Beaten
	msgbox Johto_Route36_Text_SchoolboyAlanAfter, MSGBOX_AUTOCLOSE
	end

Route36_EventScript_Sign4::
	msgbox Johto_Route36_Text_Sign_RuinsNorth, MSGBOX_SIGN
	end

Route36_EventScript_Sign5::
	msgbox Johto_Route36_Text_Tips1, MSGBOX_SIGN
	end

Johto_Route36_Text_Lass1:
	.string "Be careful at night on this route!\p"
	.string "I saw a Pokémon that looked like\n"
	.string "Growlithe, but it had a scary aura\l"
	.string "to it.$"

Johto_Route36_Text_PsychicMarkAfter:
	.string "I'd be strong if only I could tell\n"
	.string "what my opponent was thinking.$"

Johto_Route36_Text_PsychicMarkSeen:
	.string "I'm going to read your thoughts!$"

Johto_Route36_Text_PsychicMarkBeaten:
	.string "I misread you!$"

Johto_Route36_Text_SchoolboyAlanAfter:
	.string "Darn. I study five hours a day too.\p"
	.string "There's more to learning than just\n"
	.string "reading books.$"

Johto_Route36_Text_SchoolboyAlan1Seen:
	.string "Thanks to my studies, I'm ready\n"
	.string "for any Pokémon!$"

Johto_Route36_Text_SchoolboyAlan1Beaten:
	.string "Oops! Computation error?$"

Johto_Route36_Text_Sign_RuinsNorth:
	.string "Ruins of Alph\n"
	.string "North Entrance$"

Johto_Route36_Text_Tips1:
	.string "Trainer Tips\n"
	.string "Pokémon stats vary--even within\l"
	.string "the same species.\p"
	.string "Their stats may be similar at first.\p"
	.string "However, differences will become\n"
	.string "pronounced as the Pokémon grow.$"

