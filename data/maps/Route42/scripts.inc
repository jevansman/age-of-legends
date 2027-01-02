Route42_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route42_OnTransitionAoL
	.byte 0

@ test 137: the Fist Plate scene at Mt. Mortar's west door (AoL_EventScript_Route42Fist)
Route42_OnTransitionAoL:
	setflag FLAG_TEMP_2
	setvar VAR_TEMP_3, 1
	goto_if_unset FLAG_JOHTO_BADGE06_GET, Common_EventScript_NopReturn
	goto_if_set FLAG_JOHTO_BADGE07_GET, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_PLATE_FIST_SEEN, Common_EventScript_NopReturn
	setvar VAR_TEMP_3, 0
	end

Route42_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_TULLY, Johto_Route42_Text_FisherTullySeen, Johto_Route42_Text_FisherTullyBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route42_EventScript_Trainer1_Rematch
	msgbox Johto_Route42_Text_FisherTullyAfter, MSGBOX_AUTOCLOSE
	end

Route42_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_TULLY, Johto_Route42_Text_FisherTullySeen, Johto_Route42_Text_FisherTullyBeaten
	msgbox Johto_Route42_Text_FisherTullyAfter, MSGBOX_AUTOCLOSE
	end

Route42_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_SHANE, Johto_Route42_Text_PokemaniacShaneSeen, Johto_Route42_Text_PokemaniacShaneBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route42_EventScript_Trainer2_Rematch
	msgbox Johto_Route42_Text_PokemaniacShaneAfter, MSGBOX_AUTOCLOSE
	end

Route42_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_SHANE, Johto_Route42_Text_PokemaniacShaneSeen, Johto_Route42_Text_PokemaniacShaneBeaten
	msgbox Johto_Route42_Text_PokemaniacShaneAfter, MSGBOX_AUTOCLOSE
	end

Route42_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_BENJAMIN, Johto_Route42_Text_HikerBenjaminSeen, Johto_Route42_Text_HikerBenjaminBeaten, AoL_EventScript_TrainerGift_JOHTO_BENJAMIN
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route42_EventScript_Trainer3_Rematch
	msgbox Johto_Route42_Text_HikerBenjaminAfter, MSGBOX_AUTOCLOSE
	end

Route42_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_BENJAMIN, Johto_Route42_Text_HikerBenjaminSeen, Johto_Route42_Text_HikerBenjaminBeaten
	msgbox Johto_Route42_Text_HikerBenjaminAfter, MSGBOX_AUTOCLOSE
	end

Route42_EventScript_Sign4::
	msgbox Johto_Route42_Text_MtMortarSign1, MSGBOX_SIGN
	end

Route42_EventScript_Sign5::
	msgbox Johto_Route42_Text_MtMortarSign1, MSGBOX_SIGN
	end

Route42_EventScript_Sign6::
	msgbox Johto_Route42_Text_Sign1, MSGBOX_SIGN
	end

Route42_EventScript_Sign7::
	msgbox Johto_Route42_Text_Sign1, MSGBOX_SIGN
	end

Johto_Route42_Text_FisherTullyAfter:
	.string "I want to become the Trainer\n"
	.string "Champ using the Pokémon I\l"
	.string "caught myself.\p"
	.string "That's the best part of fishing!$"

Johto_Route42_Text_FisherTullySeen:
	.string "Let me demonstrate the power\n"
	.string "of the Pokémon I caught!$"

Johto_Route42_Text_FisherTullyBeaten:
	.string "What? That's not right.\n"
	.string "I can't believe this!$"

Johto_Route42_Text_PokemaniacShaneAfter:
	.string "You're working on a Pokédex?\p"
	.string "Wow, you must know some\n"
	.string "pretty rare Pokémon!\p"
	.string "May I please see it?\n"
	.string "Please?$"

Johto_Route42_Text_PokemaniacShaneSeen:
	.string "HEY!\p"
	.string "This is my secret place!\n"
	.string "Get lost, you outsider!$"

Johto_Route42_Text_PokemaniacShaneBeaten:
	.string "I should have used my\n"
	.string "Moon Stone…$"

Johto_Route42_Text_HikerBenjaminAfter:
	.string "Losing feels insignificant\n"
	.string "if you look up at the big sky!$"

Johto_Route42_Text_HikerBenjaminSeen:
	.string "Ah, it's good to be outside!\n"
	.string "I feel so free!$"

Johto_Route42_Text_HikerBenjaminBeaten:
	.string "Gahahah! That was a good\n"
	.string "battle!$"

Johto_Route42_Text_MtMortarSign1:
	.string "Mt. Mortar\p"
	.string "Waterfall Cave Inside$"

Johto_Route42_Text_Sign1:
	.string "Route 42\p"
	.string "Ecruteak City - Mahogany Town$"

