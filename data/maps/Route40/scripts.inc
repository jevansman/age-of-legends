Route40_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AoL_OnTransition_SeaStorm  @ test 225
	.byte 0

Route40_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_ELAINE, Johto_Route40_Text_SwimmerfElaineSeen, Johto_Route40_Text_SwimmerfElaineBeaten, AoL_EventScript_TrainerGift_JOHTO_ELAINE
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route40_EventScript_Trainer1_Rematch
	msgbox Johto_Route40_Text_SwimmerfElaineAfter, MSGBOX_AUTOCLOSE
	end

Route40_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_ELAINE, Johto_Route40_Text_SwimmerfElaineSeen, Johto_Route40_Text_SwimmerfElaineBeaten
	msgbox Johto_Route40_Text_SwimmerfElaineAfter, MSGBOX_AUTOCLOSE
	end

Route40_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_Route40_Text_StandingYoungster, MSGBOX_DEFAULT
	release
	end

Route40_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_Route40_Text_Lass1, MSGBOX_DEFAULT
	release
	end

Route40_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_SIMON, Johto_Route40_Text_SwimmermSimonSeen, Johto_Route40_Text_SwimmermSimonBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route40_EventScript_Trainer4_Rematch
	msgbox Johto_Route40_Text_SwimmermSimonAfter, MSGBOX_AUTOCLOSE
	end

Route40_EventScript_Trainer4_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_SIMON, Johto_Route40_Text_SwimmermSimonSeen, Johto_Route40_Text_SwimmermSimonBeaten
	msgbox Johto_Route40_Text_SwimmermSimonAfter, MSGBOX_AUTOCLOSE
	end

Route40_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_PAULA, Johto_Route40_Text_SwimmerfPaulaSeen, Johto_Route40_Text_SwimmerfPaulaBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route40_EventScript_Trainer5_Rematch
	msgbox Johto_Route40_Text_SwimmerfPaulaAfter, MSGBOX_AUTOCLOSE
	end

Route40_EventScript_Trainer5_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_PAULA, Johto_Route40_Text_SwimmerfPaulaSeen, Johto_Route40_Text_SwimmerfPaulaBeaten
	msgbox Johto_Route40_Text_SwimmerfPaulaAfter, MSGBOX_AUTOCLOSE
	end

Route40_EventScript_Trainer6::
	trainerbattle_single TRAINER_JOHTO_RANDALL, Johto_Route40_Text_SwimmermRandallSeen, Johto_Route40_Text_SwimmermRandallBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route40_EventScript_Trainer6_Rematch
	msgbox Johto_Route40_Text_SwimmermRandallAfter, MSGBOX_AUTOCLOSE
	end

Route40_EventScript_Trainer6_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_RANDALL, Johto_Route40_Text_SwimmermRandallSeen, Johto_Route40_Text_SwimmermRandallBeaten
	msgbox Johto_Route40_Text_SwimmermRandallAfter, MSGBOX_AUTOCLOSE
	end

Johto_Route40_Text_SwimmerfElaineAfter:
	.string "I'd say I'm a better swimmer\n"
	.string "than you. Yeah!$"

Johto_Route40_Text_SwimmerfElaineSeen:
	.string "Are you going to Cianwood?\p"
	.string "How about a quick battle\n"
	.string "first?$"

Johto_Route40_Text_SwimmerfElaineBeaten:
	.string "I lost that one!$"

Johto_Route40_Text_StandingYoungster:
	.string "Plenty of tough Trainers sail out of\n"
	.string "Olivine.\p"
	.string "But since you have so many Badges you\n"
	.string "shouldn't do badly at all.$"

Johto_Route40_Text_Lass1:
	.string "Although you can't see it from here,\n"
	.string "Cianwood is across the sea.$"

Johto_Route40_Text_SwimmermSimonAfter:
	.string "Cianwood City is a good\n"
	.string "distance away from here.$"

Johto_Route40_Text_SwimmermSimonSeen:
	.string "You have to warm up before\n"
	.string "going into the water.\p"
	.string "That's basic.$"

Johto_Route40_Text_SwimmermSimonBeaten:
	.string "OK! Uncle! I give!$"

Johto_Route40_Text_SwimmerfPaulaAfter:
	.string "While I float like this,\n"
	.string "the waves carry me along.$"

Johto_Route40_Text_SwimmerfPaulaSeen:
	.string "No inner tube for me.\p"
	.string "I'm hanging on to a sea\n"
	.string "Pokémon!$"

Johto_Route40_Text_SwimmerfPaulaBeaten:
	.string "Ooh, I'm feeling dizzy!$"

Johto_Route40_Text_SwimmermRandallAfter:
	.string "Swimming exercises your\n"
	.string "entire body. It's healthy.$"

Johto_Route40_Text_SwimmermRandallSeen:
	.string "Hey, you're young and fit!\p"
	.string "Don't ride your Pokémon!\n"
	.string "Swim!$"

Johto_Route40_Text_SwimmermRandallBeaten:
	.string "Uh-oh. I lost…$"

