Route26North_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route26North_OnTransitionAoL
	.byte 0

@ test 241: from here the Indigo Plateau is on Johto's Fly map (Route 22: Kanto's)
Route26North_OnTransitionAoL:
	clearflag FLAG_AOL_INDIGO_FROM_KANTO
	end

Route26North_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_BETH, Johto_Route26_Text_CooltrainerfBethSeen, Johto_Route26_Text_CooltrainerfBethBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route26North_EventScript_Trainer1_Rematch
	msgbox Johto_Route26_Text_CooltrainerfBethAfter, MSGBOX_AUTOCLOSE
	end

Route26North_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_BETH, Johto_Route26_Text_CooltrainerfBethSeen, Johto_Route26_Text_CooltrainerfBethBeaten
	msgbox Johto_Route26_Text_CooltrainerfBethAfter, MSGBOX_AUTOCLOSE
	end

Route26North_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_JAKE, Johto_Route26_Text_CooltrainermJakeSeen, Johto_Route26_Text_CooltrainermJakeBeaten, AoL_EventScript_TrainerGift_JOHTO_JAKE
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route26North_EventScript_Trainer2_Rematch
	msgbox Johto_Route26_Text_CooltrainermJakeAfter, MSGBOX_AUTOCLOSE
	end

Route26North_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_JAKE, Johto_Route26_Text_CooltrainermJakeSeen, Johto_Route26_Text_CooltrainermJakeBeaten
	msgbox Johto_Route26_Text_CooltrainermJakeAfter, MSGBOX_AUTOCLOSE
	end

Route26North_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_JOYCE, Johto_Route26_Text_CooltrainerfJoyceSeen, Johto_Route26_Text_CooltrainerfJoyceBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route26North_EventScript_Trainer3_Rematch
	msgbox Johto_Route26_Text_CooltrainerfJoyceAfter, MSGBOX_AUTOCLOSE
	end

Route26North_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_JOYCE, Johto_Route26_Text_CooltrainerfJoyceSeen, Johto_Route26_Text_CooltrainerfJoyceBeaten
	msgbox Johto_Route26_Text_CooltrainerfJoyceAfter, MSGBOX_AUTOCLOSE
	end

Johto_Route26_Text_CooltrainerfBethAfter:
	.string "Pokémon are in-valuable, lifelong\n"
	.string "partners.$"

Johto_Route26_Text_CooltrainerfBethSeen:
	.string "I lost to a Trainer named {RIVAL}.\p"
	.string "He was really strong, but…\p"
	.string "It was as if he absolutely had to\n"
	.string "win at any cost.\p"
	.string "I felt sorry for his Pokémon.$"

Johto_Route26_Text_CooltrainerfBethBeaten:
	.string "Pokémon aren't tools of war.$"

