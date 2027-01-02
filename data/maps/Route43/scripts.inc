Route43_MapScripts::
	.byte 0

Route43_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_SPENCER, Johto_Route43_Text_CamperSpencerSeen, Johto_Route43_Text_CamperSpencerBeaten, AoL_EventScript_TrainerGift_JOHTO_SPENCER
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route43_EventScript_Trainer1_Rematch
	msgbox Johto_Route43_Text_CamperSpencerAfter, MSGBOX_AUTOCLOSE
	end

Route43_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_SPENCER, Johto_Route43_Text_CamperSpencerSeen, Johto_Route43_Text_CamperSpencerBeaten
	msgbox Johto_Route43_Text_CamperSpencerAfter, MSGBOX_AUTOCLOSE
	end

Route43_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_TIFFANY, Johto_Route43_Text_PicnickerTiffanySeen, Johto_Route43_Text_PicnickerTiffanyBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route43_EventScript_Trainer2_Rematch
	msgbox Johto_Route43_Text_PicnickerTiffanyWantsPicnic, MSGBOX_AUTOCLOSE
	end

Route43_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_TIFFANY, Johto_Route43_Text_PicnickerTiffanySeen, Johto_Route43_Text_PicnickerTiffanyBeaten
	msgbox Johto_Route43_Text_PicnickerTiffanyWantsPicnic, MSGBOX_AUTOCLOSE
	end

Route43_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_BEN, Johto_Route43_Text_PokemaniacBenSeen, Johto_Route43_Text_PokemaniacBenBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route43_EventScript_Trainer3_Rematch
	msgbox Johto_Route43_Text_PokemaniacBenAfter, MSGBOX_AUTOCLOSE
	end

Route43_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_BEN, Johto_Route43_Text_PokemaniacBenSeen, Johto_Route43_Text_PokemaniacBenBeaten
	msgbox Johto_Route43_Text_PokemaniacBenAfter, MSGBOX_AUTOCLOSE
	end

Route43_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_MARVIN, Johto_Route43_Text_FisherMarvinSeen, Johto_Route43_Text_FisherMarvinBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route43_EventScript_Trainer4_Rematch
	msgbox Johto_Route43_Text_FisherMarvinAfter, MSGBOX_AUTOCLOSE
	end

Route43_EventScript_Trainer4_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_MARVIN, Johto_Route43_Text_FisherMarvinSeen, Johto_Route43_Text_FisherMarvinBeaten
	msgbox Johto_Route43_Text_FisherMarvinAfter, MSGBOX_AUTOCLOSE
	end

Route43_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_RON, Johto_Route43_Text_PokemaniacRonSeen, Johto_Route43_Text_PokemaniacRonBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route43_EventScript_Trainer5_Rematch
	msgbox Johto_Route43_Text_PokemaniacRonAfter, MSGBOX_AUTOCLOSE
	end

Route43_EventScript_Trainer5_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_RON, Johto_Route43_Text_PokemaniacRonSeen, Johto_Route43_Text_PokemaniacRonBeaten
	msgbox Johto_Route43_Text_PokemaniacRonAfter, MSGBOX_AUTOCLOSE
	end

Route43_EventScript_Trainer6::
	trainerbattle_single TRAINER_JOHTO_BRENT, Johto_Route43_Text_PokemaniacBrentSeen, Johto_Route43_Text_PokemaniacBrentBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route43_EventScript_Trainer6_Rematch
	msgbox Johto_Route43_Text_PokemaniacBrentAfter, MSGBOX_AUTOCLOSE
	end

Route43_EventScript_Trainer6_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_BRENT, Johto_Route43_Text_PokemaniacBrentSeen, Johto_Route43_Text_PokemaniacBrentBeaten
	msgbox Johto_Route43_Text_PokemaniacBrentAfter, MSGBOX_AUTOCLOSE
	end

Route43_EventScript_Sign7::
	msgbox Johto_Route43_Sign2, MSGBOX_SIGN
	end

Route43_EventScript_Sign8::
	msgbox Johto_Route43_Sign2, MSGBOX_SIGN
	end

Route43_EventScript_Sign9::
	msgbox Johto_Route43_TrainerTips, MSGBOX_SIGN
	end

Johto_Route43_Text_CamperSpencerAfter:
	.string "What is going on at Lake of Rage?\p"
	.string "We were planning to camp there.$"

Johto_Route43_Text_CamperSpencerSeen:
	.string "I can do so much with my\n"
	.string "Pokémon--it's super-fun!$"

Johto_Route43_Text_CamperSpencerBeaten:
	.string "Losing isn't fun at all…$"

Johto_Route43_Text_PicnickerTiffanyWantsPicnic:
	.string "I'm having a picnic with Pokémon.\p"
	.string "Won't you join us?$"

Johto_Route43_Text_PicnickerTiffanySeen:
	.string "Are you going to Lake of Rage too?\p"
	.string "Let's play for a little while!$"

Johto_Route43_Text_PicnickerTiffanyBeaten:
	.string "I played too much!$"

Johto_Route43_Text_PokemaniacBenAfter:
	.string "What else do I like besides\n"
	.string "Pokémon?\p"
	.string "Mary on the radio. I bet she's\n"
	.string "cute!$"

Johto_Route43_Text_PokemaniacBenSeen:
	.string "I love Pokémon!\p"
	.string "That's why I started--and why I'll\n"
	.string "keep on collecting Pokémon!$"

Johto_Route43_Text_PokemaniacBenBeaten:
	.string "How could you do this to me?$"

Johto_Route43_Text_FisherMarvinAfter:
	.string "A Lure Ball is the best for catching\n"
	.string "hooked Pokémon.\p"
	.string "It's much more effective than an Ultra\n"
	.string "Ball.$"

Johto_Route43_Text_FisherMarvinSeen:
	.string "I'm in a slump.\p"
	.string "Maybe it's the gear I'm using.\p"
	.string "Let's battle for a change of pace!$"

Johto_Route43_Text_FisherMarvinBeaten:
	.string "I lost, but I feel better anyway.$"

Johto_Route43_Text_PokemaniacRonAfter:
	.string "It's okay for people to like\n"
	.string "different types of Pokémon.\p"
	.string "Pokémon isn't just about having the\n"
	.string "most powerful one.$"

Johto_Route43_Text_PokemaniacRonSeen:
	.string "Would you get this?\p"
	.string "Some {RIVAL} guy made fun of my\n"
	.string "Pokémon!\p"
	.string "Darn it! My Pokémon's great!$"

Johto_Route43_Text_PokemaniacRonBeaten:
	.string "My Nidoking did pretty right on!$"

Johto_Route43_Text_PokemaniacBrentAfter:
	.string "I'd be happy just to own a single\n"
	.string "rare Pokémon.$"

Johto_Route43_Text_PokemaniacBrentSeen:
	.string "Hey! Do you have any rare\n"
	.string "Pokémon?$"

Johto_Route43_Text_PokemaniacBrentBeaten:
	.string "Oh, my poor Pokémon! Darlings!$"

Johto_Route43_Sign2:
	.string "Route 43\p"
	.string "Lake of Rage - Mahogany Town$"

Johto_Route43_TrainerTips:
	.string "Trainer Tips\p"
	.string "All Pokémon have pros and cons\n"
	.string "depending on their types.\p"
	.string "If their types differ, a higher-\n"
	.string "level Pokémon may lose in battle.\p"
	.string "Learn which types are strong and\n"
	.string "weak against your Pokémon's type.$"

