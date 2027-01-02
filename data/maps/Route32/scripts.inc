Route32_MapScripts::
	.byte 0

Route32_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_ALBERT, Johto_Route32_Text_YoungsterAlbert_Seen, Johto_Route32_Text_YoungsterAlbert_Beaten, AoL_EventScript_TrainerGift_JOHTO_ALBERT
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route32_EventScript_Trainer1_Rematch
	msgbox Johto_Route32_Text_YoungsterAlbert_After, MSGBOX_AUTOCLOSE
	end

Route32_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_ALBERT, Johto_Route32_Text_YoungsterAlbert_Seen, Johto_Route32_Text_YoungsterAlbert_Beaten
	msgbox Johto_Route32_Text_YoungsterAlbert_After, MSGBOX_AUTOCLOSE
	end

Route32_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_LIZ, Johto_Route32_Text_PicnickerLiz1_Seen, Johto_Route32_Text_PicnickerLiz1_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route32_EventScript_Trainer2_Rematch
	msgbox Johto_Route32_Text_PicnickerLiz1_After, MSGBOX_AUTOCLOSE
	end

Route32_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_LIZ, Johto_Route32_Text_PicnickerLiz1_Seen, Johto_Route32_Text_PicnickerLiz1_Beaten
	msgbox Johto_Route32_Text_PicnickerLiz1_After, MSGBOX_AUTOCLOSE
	end

Route32_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_ROLAND, Johto_Route32_Text_CamperRoland_Seen, Johto_Route32_Text_CamperRoland_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route32_EventScript_Trainer3_Rematch
	msgbox Johto_Route32_Text_CamperRoland_After, MSGBOX_AUTOCLOSE
	end

Route32_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_ROLAND, Johto_Route32_Text_CamperRoland_Seen, Johto_Route32_Text_CamperRoland_Beaten
	msgbox Johto_Route32_Text_CamperRoland_After, MSGBOX_AUTOCLOSE
	end

Route32_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_RALPH, Johto_Route32_Text_FisherRalph1_Seen, Johto_Route32_Text_FisherRalph1_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route32_EventScript_Trainer4_Rematch
	msgbox Johto_Route32_Text_FisherRalph1_After, MSGBOX_AUTOCLOSE
	end

Route32_EventScript_Trainer4_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_RALPH, Johto_Route32_Text_FisherRalph1_Seen, Johto_Route32_Text_FisherRalph1_Beaten
	msgbox Johto_Route32_Text_FisherRalph1_After, MSGBOX_AUTOCLOSE
	end

Route32_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_HENRY, Johto_Route32_Text_FisherHenry_Seen, Johto_Route32_Text_FisherHenry_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route32_EventScript_Trainer5_Rematch
	msgbox Johto_Route32_Text_FisherHenry_After, MSGBOX_AUTOCLOSE
	end

Route32_EventScript_Trainer5_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_HENRY, Johto_Route32_Text_FisherHenry_Seen, Johto_Route32_Text_FisherHenry_Beaten
	msgbox Johto_Route32_Text_FisherHenry_After, MSGBOX_AUTOCLOSE
	end

Route32_EventScript_Trainer6::
	trainerbattle_single TRAINER_JOHTO_JUSTIN, Johto_Route32_Text_FisherJustin_Seen, Johto_Route32_Text_FisherJustin_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route32_EventScript_Trainer6_Rematch
	msgbox Johto_Route32_Text_FisherJustin_After, MSGBOX_AUTOCLOSE
	end

Route32_EventScript_Trainer6_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_JUSTIN, Johto_Route32_Text_FisherJustin_Seen, Johto_Route32_Text_FisherJustin_Beaten
	msgbox Johto_Route32_Text_FisherJustin_After, MSGBOX_AUTOCLOSE
	end

Route32_EventScript_Trainer7::
	trainerbattle_single TRAINER_JOHTO_GORDON, Johto_Route32_Text_YoungsterGordon_Seen, Johto_Route32_Text_YoungsterGordon_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route32_EventScript_Trainer7_Rematch
	msgbox Johto_Route32_Text_YoungsterGordon_After, MSGBOX_AUTOCLOSE
	end

Route32_EventScript_Trainer7_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_GORDON, Johto_Route32_Text_YoungsterGordon_Seen, Johto_Route32_Text_YoungsterGordon_Beaten
	msgbox Johto_Route32_Text_YoungsterGordon_After, MSGBOX_AUTOCLOSE
	end

Route32_EventScript_Trainer8::
	trainerbattle_single TRAINER_JOHTO_PETER, Johto_Route32_Text_BirdKeeperPeter_Seen, Johto_Route32_Text_BirdKeeperPeter_Beaten, AoL_EventScript_TrainerGift_JOHTO_PETER
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route32_EventScript_Trainer8_Rematch
	msgbox Johto_Route32_Text_BirdKeeperPeter_After, MSGBOX_AUTOCLOSE
	end

Route32_EventScript_Trainer8_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_PETER, Johto_Route32_Text_BirdKeeperPeter_Seen, Johto_Route32_Text_BirdKeeperPeter_Beaten
	msgbox Johto_Route32_Text_BirdKeeperPeter_After, MSGBOX_AUTOCLOSE
	end

Route32_EventScript_Chat9::
	lock
	faceplayer
	msgbox Johto_VioletCity_Text_LiquidJustice, MSGBOX_DEFAULT
	release
	end

Route32_EventScript_Sign10::
	msgbox Johto_Route32_Text_Sign1, MSGBOX_SIGN
	end

Route32_EventScript_Sign11::
	msgbox Johto_Route32_Text_Sign2, MSGBOX_SIGN
	end

Route32_EventScript_Sign12::
	msgbox Johto_Route32_Text_Sign3, MSGBOX_SIGN
	end

Johto_Route32_Text_YoungsterAlbert_After:
	.string "I'm going to try to be the\n"
	.string "best with my favorites.\p"
	.string "I'm not using the same tough\n"
	.string "Pokémon as everyone else.$"

Johto_Route32_Text_YoungsterAlbert_Seen:
	.string "I haven't seen you around before.\n"
	.string "So you think you are pretty tough?$"

Johto_Route32_Text_YoungsterAlbert_Beaten:
	.string "You're strong!$"

Johto_Route32_Text_PicnickerLiz1_After:
	.string "I was having a nice chat too.$"

Johto_Route32_Text_PicnickerLiz1_Seen:
	.string "Uh-huh. Yeah, and you know…\p"
	.string "Pardon? Battle? I'm on the phone.\n"
	.string "Oh, all right. But make it fast.$"

Johto_Route32_Text_PicnickerLiz1_Beaten:
	.string "Oh! I've got to relieve\n"
	.string "my anger!$"

Johto_Route32_Text_CamperRoland_After:
	.string "If you don't want to battle,\n"
	.string "just avoid eye contact.$"

Johto_Route32_Text_CamperRoland_Seen:
	.string "That glance… It's intriguing.$"

Johto_Route32_Text_CamperRoland_Beaten:
	.string "Hmmm. This is disappointing.$"

Johto_Route32_Text_FisherRalph1_After:
	.string "Fishing is a lifelong\n"
	.string "passion.\p"
	.string "Pokémon are lifelong friends!$"

Johto_Route32_Text_FisherRalph1_Seen:
	.string "I'm really good at both\n"
	.string "fishing and Pokémon.\p"
	.string "I'm not about to lose to any kid!$"

Johto_Route32_Text_FisherRalph1_Beaten:
	.string "Tch! I tried to rush\n"
	.string "things…$"

Johto_Route32_Text_FisherHenry_After:
	.string "Freshly caught Pokémon are\n"
	.string "no match for properly raised ones.$"

Johto_Route32_Text_FisherHenry_Seen:
	.string "My Pokémon? Freshly caught!$"

Johto_Route32_Text_FisherHenry_Beaten:
	.string "Splash?$"

Johto_Route32_Text_FisherJustin_After:
	.string "Calm, collected… The essence of\n"
	.string "fishing and Pokémon is the same.$"

Johto_Route32_Text_FisherJustin_Seen:
	.string "Whoa!\p"
	.string "You made me lose that fish!$"

Johto_Route32_Text_FisherJustin_Beaten:
	.string "Sploosh!$"

Johto_Route32_Text_YoungsterGordon_After:
	.string "The grass is full of\n"
	.string "clingy things.$"

Johto_Route32_Text_YoungsterGordon_Seen:
	.string "I found some good Pokémon\n"
	.string "in the grass!\p"
	.string "I think they'll do it for me!$"

Johto_Route32_Text_YoungsterGordon_Beaten:
	.string "Darn. I thought I could win.$"

Johto_Route32_Text_BirdKeeperPeter_After:
	.string "I should train again at the\n"
	.string "Gym in Violet City.$"

Johto_Route32_Text_BirdKeeperPeter_Seen:
	.string "That Badge! It's from Violet City!\n"
	.string "You beat Falkner?$"

Johto_Route32_Text_BirdKeeperPeter_Beaten:
	.string "I know what my weaknesses are.$"

Johto_VioletCity_Text_LiquidJustice:
	.string "Look around!\p"
	.string "It's easy to see what Pokémon\n"
	.string "you can catch in an area without\l"
	.string "having to run around in tall\l"
	.string "grass all day!$"

Johto_Route32_Text_Sign1:
	.string "Route 32\p"
	.string "Violet City - Azalea Town$"

Johto_Route32_Text_Sign2:
	.string "Ruins of Alph\n"
	.string "East Entrance$"

Johto_Route32_Text_Sign3:
	.string "Union Cave\n"
	.string "Ahead$"

