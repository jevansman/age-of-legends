UnionCave_B1F_MapScripts::
	.byte 0

UnionCave_B1F_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_PHILLIP, Johto_UnionCave_B1F_Text_HikerPhillipSeen, Johto_UnionCave_B1F_Text_HikerPhillipBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, UnionCave_B1F_EventScript_Trainer1_Rematch
	msgbox Johto_UnionCave_B1F_Text_HikerPhillipAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_B1F_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_PHILLIP, Johto_UnionCave_B1F_Text_HikerPhillipSeen, Johto_UnionCave_B1F_Text_HikerPhillipBeaten
	msgbox Johto_UnionCave_B1F_Text_HikerPhillipAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_B1F_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_LEONARD, Johto_UnionCave_B1F_Text_HikerLeonardSeen, Johto_UnionCave_B1F_Text_HikerLeonardBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, UnionCave_B1F_EventScript_Trainer2_Rematch
	msgbox Johto_UnionCave_B1F_Text_HikerLeonardAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_B1F_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_LEONARD, Johto_UnionCave_B1F_Text_HikerLeonardSeen, Johto_UnionCave_B1F_Text_HikerLeonardBeaten
	msgbox Johto_UnionCave_B1F_Text_HikerLeonardAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_B1F_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_CALVIN, Johto_UnionCave_B1F_Text_PokemaniacCalvinSeen, Johto_UnionCave_B1F_Text_PokemaniacCalvinBeaten, AoL_EventScript_TrainerGift_JOHTO_CALVIN
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, UnionCave_B1F_EventScript_Trainer3_Rematch
	msgbox Johto_UnionCave_B1F_Text_PokemaniacCalvinAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_B1F_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_CALVIN, Johto_UnionCave_B1F_Text_PokemaniacCalvinSeen, Johto_UnionCave_B1F_Text_PokemaniacCalvinBeaten
	msgbox Johto_UnionCave_B1F_Text_PokemaniacCalvinAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_B1F_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_ANDREW, Johto_UnionCave_B1F_Text_PokemaniacAndrewSeen, Johto_UnionCave_B1F_Text_PokemaniacAndrewBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, UnionCave_B1F_EventScript_Trainer4_Rematch
	msgbox Johto_UnionCave_B1F_Text_PokemaniacAndrewAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_B1F_EventScript_Trainer4_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_ANDREW, Johto_UnionCave_B1F_Text_PokemaniacAndrewSeen, Johto_UnionCave_B1F_Text_PokemaniacAndrewBeaten
	msgbox Johto_UnionCave_B1F_Text_PokemaniacAndrewAfter, MSGBOX_AUTOCLOSE
	end

Johto_UnionCave_B1F_Text_HikerPhillipAfter:
	.string "I've been lost for a long time…\p"
	.string "I don't mind it here, but I am\n"
	.string "soooo hungry!$"

Johto_UnionCave_B1F_Text_HikerPhillipSeen:
	.string "It's been a while since I last saw\n"
	.string "another person.\p"
	.string "Don't be shy. Let's battle!$"

Johto_UnionCave_B1F_Text_HikerPhillipBeaten:
	.string "Uurggh…$"

Johto_UnionCave_B1F_Text_HikerLeonardAfter:
	.string "I live down here.\p"
	.string "You can, too, if you'd like.\p"
	.string "There's plenty of room, you see.$"

Johto_UnionCave_B1F_Text_HikerLeonardSeen:
	.string "What do you know! A visitor!$"

Johto_UnionCave_B1F_Text_HikerLeonardBeaten:
	.string "Wahahah! You're a feisty one!$"

Johto_UnionCave_B1F_Text_PokemaniacCalvinAfter:
	.string "I should compile and announce my\n"
	.string "study findings.\p"
	.string "I might even become famous like\n"
	.string "Prof. Elm.$"

Johto_UnionCave_B1F_Text_PokemaniacCalvinSeen:
	.string "I came all the way here to conduct\n"
	.string "my Pokémon research.\p"
	.string "Let me demonstrate my findings in a\n"
	.string "real battle!$"

Johto_UnionCave_B1F_Text_PokemaniacCalvinBeaten:
	.string "You demonstrated on me!$"

Johto_UnionCave_B1F_Text_PokemaniacAndrewAfter:
	.string "Just me and my Pokémon. I'm delirious\n"
	.string "with joy.$"

Johto_UnionCave_B1F_Text_PokemaniacAndrewSeen:
	.string "Who's there?\p"
	.string "Leave me and my Pokémon alone!$"

Johto_UnionCave_B1F_Text_PokemaniacAndrewBeaten:
	.string "Go… Go away!$"

