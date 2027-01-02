Route44_MapScripts::
	.byte 0

Route44_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_PHIL, Johto_Route44_Text_PsychicPhilSeen, Johto_Route44_Text_PsychicPhilBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route44_EventScript_Trainer1_Rematch
	msgbox Johto_Route44_Text_PsychicPhilAfter, MSGBOX_AUTOCLOSE
	end

Route44_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_PHIL, Johto_Route44_Text_PsychicPhilSeen, Johto_Route44_Text_PsychicPhilBeaten
	msgbox Johto_Route44_Text_PsychicPhilAfter, MSGBOX_AUTOCLOSE
	end

Route44_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_EDGAR, Johto_Route44_Text_FisherEdgarSeen, Johto_Route44_Text_FisherEdgarBeaten, AoL_EventScript_TrainerGift_JOHTO_EDGAR
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route44_EventScript_Trainer2_Rematch
	msgbox Johto_Route44_Text_FisherEdgarAfter, MSGBOX_AUTOCLOSE
	end

Route44_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_EDGAR, Johto_Route44_Text_FisherEdgarSeen, Johto_Route44_Text_FisherEdgarBeaten
	msgbox Johto_Route44_Text_FisherEdgarAfter, MSGBOX_AUTOCLOSE
	end

Route44_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_WILTON, Johto_Route44_Text_FisherWilton1Seen, Johto_Route44_Text_FisherWilton1Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route44_EventScript_Trainer3_Rematch
	msgbox Johto_Route44_Text_FisherWiltonHugePoliwag, MSGBOX_AUTOCLOSE
	end

Route44_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_WILTON, Johto_Route44_Text_FisherWilton1Seen, Johto_Route44_Text_FisherWilton1Beaten
	msgbox Johto_Route44_Text_FisherWiltonHugePoliwag, MSGBOX_AUTOCLOSE
	end

Route44_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_ZACH, Johto_Route44_Text_PokemaniacZachSeen, Johto_Route44_Text_PokemaniacZachBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route44_EventScript_Trainer4_Rematch
	msgbox Johto_Route44_Text_PokemaniacZachAfter, MSGBOX_AUTOCLOSE
	end

Route44_EventScript_Trainer4_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_ZACH, Johto_Route44_Text_PokemaniacZachSeen, Johto_Route44_Text_PokemaniacZachBeaten
	msgbox Johto_Route44_Text_PokemaniacZachAfter, MSGBOX_AUTOCLOSE
	end

Route44_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_ALLEN, Johto_Route44_Text_CooltrainermAllenSeen, Johto_Route44_Text_CooltrainermAllenBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route44_EventScript_Trainer5_Rematch
	msgbox Johto_Route44_Text_CooltrainermAllenAfter, MSGBOX_AUTOCLOSE
	end

Route44_EventScript_Trainer5_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_ALLEN, Johto_Route44_Text_CooltrainermAllenSeen, Johto_Route44_Text_CooltrainermAllenBeaten
	msgbox Johto_Route44_Text_CooltrainermAllenAfter, MSGBOX_AUTOCLOSE
	end

Route44_EventScript_Trainer6::
	trainerbattle_single TRAINER_JOHTO_CYBIL, Johto_Route44_Text_CooltrainerfCybilSeen, Johto_Route44_Text_CooltrainerfCybilBeaten, AoL_EventScript_TrainerGift_JOHTO_CYBIL
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route44_EventScript_Trainer6_Rematch
	msgbox Johto_Route44_Text_CooltrainerfCybilAfter, MSGBOX_AUTOCLOSE
	end

Route44_EventScript_Trainer6_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_CYBIL, Johto_Route44_Text_CooltrainerfCybilSeen, Johto_Route44_Text_CooltrainerfCybilBeaten
	msgbox Johto_Route44_Text_CooltrainerfCybilAfter, MSGBOX_AUTOCLOSE
	end

Route44_EventScript_Trainer7::
	trainerbattle_single TRAINER_JOHTO_VANCE, Johto_Route44_Text_BirdKeeperVance1Seen, Johto_Route44_Text_BirdKeeperVance1Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route44_EventScript_Trainer7_Rematch
	msgbox Johto_Route44_Text_BirdKeeperVanceBirds, MSGBOX_AUTOCLOSE
	end

Route44_EventScript_Trainer7_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_VANCE, Johto_Route44_Text_BirdKeeperVance1Seen, Johto_Route44_Text_BirdKeeperVance1Beaten
	msgbox Johto_Route44_Text_BirdKeeperVanceBirds, MSGBOX_AUTOCLOSE
	end

Route44_EventScript_Sign8::
	msgbox Johto_Route44_Text_Sign1, MSGBOX_SIGN
	end

Route44_EventScript_Sign9::
	msgbox Johto_Route44_Text_Sign2, MSGBOX_SIGN
	end

Johto_Route44_Text_PsychicPhilAfter:
	.string "It's important to have conviction\n"
	.string "on your side.$"

Johto_Route44_Text_PsychicPhilSeen:
	.string "I'm gonna win, for sure!$"

Johto_Route44_Text_PsychicPhilBeaten:
	.string "Arrgh… That's a shocking loss…$"

Johto_Route44_Text_FisherEdgarAfter:
	.string "That's 100 wins to 101 losses.\p"
	.string "I won't battle again for a while.$"

Johto_Route44_Text_FisherEdgarSeen:
	.string "I fish until I can't anymore.\p"
	.string "I also battle until I drop.\p"
	.string "That's my relationship with my\n"
	.string "Pokémon.$"

Johto_Route44_Text_FisherEdgarBeaten:
	.string "Hmmmm… This isn't right.$"

Johto_Route44_Text_FisherWiltonHugePoliwag:
	.string "That Poliwag that got away…\n"
	.string "it was huge.\p"
	.string "I swear it must've been\n"
	.string "16 feet long!$"

Johto_Route44_Text_FisherWilton1Seen:
	.string "Aack!\p"
	.string "You made me lose a Poliwag!\n"
	.string "What are you going to do about it?$"

Johto_Route44_Text_FisherWilton1Beaten:
	.string "Just forget about it.$"

Johto_Route44_Text_PokemaniacZachAfter:
	.string "If a Pokémon has different colors\n"
	.string "from usual, it's more valuable.\p"
	.string "What? You mean that's not true?$"

Johto_Route44_Text_PokemaniacZachSeen:
	.string "I'll do anything to get my hands\n"
	.string "on rare Pokémon!$"

Johto_Route44_Text_PokemaniacZachBeaten:
	.string "Oooh, your Pokémon are so\n"
	.string "appealing.$"

Johto_Route44_Text_CooltrainermAllenAfter:
	.string "Wow. You have a lot of Badges.\p"
	.string "No wonder you're so tough.\p"
	.string "I wonder if Ecruteak Gym's Morty\n"
	.string "is still in training?\p"
	.string "He really hammered me.$"

Johto_Route44_Text_CooltrainermAllenSeen:
	.string "I can tell you're a good Trainer\n"
	.string "by looking at you.\p"
	.string "I'm good at Pokémon, and I can\n"
	.string "see that you are too.$"

Johto_Route44_Text_CooltrainermAllenBeaten:
	.string "Tch! It's a total loss on my part.$"

Johto_Route44_Text_CooltrainerfCybilAfter:
	.string "We all get better by experiencing\n"
	.string "many battles.\p"
	.string "I battled a lot to become what I\n"
	.string "am today--an elite.$"

Johto_Route44_Text_CooltrainerfCybilSeen:
	.string "You look strong.\p"
	.string "Good Trainers seek tough\n"
	.string "opponents instinctively.$"

Johto_Route44_Text_CooltrainerfCybilBeaten:
	.string "Nope! This won't do at all.$"

Johto_Route44_Text_BirdKeeperVanceBirds:
	.string "Articuno, Zapdos and Moltres are\n"
	.string "the three legendary bird Pokémon.\p"
	.string "I heard there are other legendary\n"
	.string "birds, though.$"

Johto_Route44_Text_BirdKeeperVance1Seen:
	.string "Do you know about the legendary\n"
	.string "bird Pokémon?$"

Johto_Route44_Text_BirdKeeperVance1Beaten:
	.string "Whew! You're hot stuff.$"

Johto_Route44_Text_Sign1:
	.string "Route 44\n"
	.string "Ice Path Ahead$"

Johto_Route44_Text_Sign2:
	.string "Route 44\p"
	.string "Mahogany Town - Blackthorn City$"

