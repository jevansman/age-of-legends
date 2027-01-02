GoldenrodCity_Gym_MapScripts::
	.byte 0

GoldenrodCity_Gym_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_GoldenrodCity_Gym_Text_GymGuide, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_Gym_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_CARRIE, Johto_GoldenrodCity_Gym_Text_LassCarrieSeen, Johto_GoldenrodCity_Gym_Text_LassCarrieBeaten
	msgbox Johto_GoldenrodCity_Gym_Text_LassCarrieAfter, MSGBOX_AUTOCLOSE
	end

GoldenrodCity_Gym_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_VICTORIA, Johto_GoldenrodCity_Gym_Text_BeautyVictoriaSeen, Johto_GoldenrodCity_Gym_Text_BeautyVictoriaBeaten
	msgbox Johto_GoldenrodCity_Gym_Text_BeautyVictoriaAfter, MSGBOX_AUTOCLOSE
	end

@ Four Regions: WHITNEY, Johto's gym leader no. 3. STORY: the author's story can add to this.
GoldenrodCity_Gym_EventScript_Leader4::
	aol_rematch_check 1, AoL_EventScript_RM_WHITNEY @ Age of Legends test 152
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_BADGE03_GET, GoldenrodCity_Gym_EventScript_Leader4_Defeated
	msgbox Johto_GoldenrodCity_Gym_Text_WhitneyBefore, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_WHITNEY_1, Johto_GoldenrodCity_Gym_Text_WhitneyShouldntBeSoSerious
	message GoldenrodCity_Gym_EventScript_Leader4_Text_GotBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_JOHTO_BADGE03_GET
	giveitem ITEM_TM_ATTRACT @ test 131: no STRENGTH here any more (you've had it since FUCHSIA)
	msgbox GoldenrodCity_Gym_EventScript_Leader4_Text_AfterBadge, MSGBOX_DEFAULT
	msgbox AoL_Text_JohtoBlock_WhitneyWayOpen, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_Gym_EventScript_Leader4_Defeated:
	msgbox Johto_GoldenrodCity_Gym_Text_WhitneyYouMeanie, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_Gym_EventScript_Leader4_Text_GotBadge:
	.string "{PLAYER} received the Plain Badge\n"
	.string "from Whitney.$"

GoldenrodCity_Gym_EventScript_Leader4_Text_AfterBadge:
	.string "Whitney: That TM is Attract.\n"
	.string "It makes the most of my charm!$"

GoldenrodCity_Gym_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_SAMANTHA, Johto_GoldenrodCity_Gym_Text_BeautySamanthaSeen, Johto_GoldenrodCity_Gym_Text_BeautySamanthaBeaten
	msgbox Johto_GoldenrodCity_Gym_Text_BeautySamanthaAfter, MSGBOX_AUTOCLOSE
	end

GoldenrodCity_Gym_EventScript_Trainer6::
	trainerbattle_single TRAINER_JOHTO_BRIDGET, Johto_GoldenrodCity_Gym_Text_LassBridgetSeen, Johto_GoldenrodCity_Gym_Text_LassBridgetBeaten
	msgbox Johto_GoldenrodCity_Gym_Text_LassBridgetAfter, MSGBOX_AUTOCLOSE
	end

Johto_GoldenrodCity_Gym_Text_GymGuide:
	.string "Yo! Champ in the making!\p"
	.string "This Gym is home to Whitney, the\n"
	.string "master of Normal-type Pokémon.\p"
	.string "Be cautious of her cute team.\p"
	.string "Some of the Pokémon in this gym\n"
	.string "have the newly discovered Fairy\l"
	.string "type as well.\p"
	.string "Check Route 34 if you need a\n"
	.string "Fighting-type or Poison-type.$"

Johto_GoldenrodCity_Gym_Text_LassCarrieAfter:
	.string "Do my Pokémon think I'm cute?$"

Johto_GoldenrodCity_Gym_Text_LassCarrieSeen:
	.string "Don't let my Pokémon's cute looks\n"
	.string "fool you.\p"
	.string "They can whip you!$"

Johto_GoldenrodCity_Gym_Text_LassCarrieBeaten:
	.string "Darn… I thought you were weak…$"

Johto_GoldenrodCity_Gym_Text_BeautyVictoriaAfter:
	.string "Wow, you must be good to beat me!\n"
	.string "Keep it up!$"

Johto_GoldenrodCity_Gym_Text_BeautyVictoriaSeen:
	.string "Oh, you are a cute little Trainer!\p"
	.string "I like you, but I won't hold back!$"

Johto_GoldenrodCity_Gym_Text_BeautyVictoriaBeaten:
	.string "Let's see… Oops, it's over?$"

Johto_GoldenrodCity_Gym_Text_WhitneyYouMeanie:
	.string "Waaaaah!\p"
	.string "Waaaaah!\p"
	.string "…Snivel, hic… …You meanie!$"

Johto_GoldenrodCity_Gym_Text_WhitneyBefore:
	.string "Hi! I'm Whitney!\p"
	.string "Everyone was into Pokémon, so I got\n"
	.string "into it too!\p"
	.string "Pokémon are super-cute!\p"
	.string "You want to battle? I'm warning\n"
	.string "you- I'm good!$"

Johto_GoldenrodCity_Gym_Text_WhitneyShouldntBeSoSerious:
	.string "Sob…\p"
	.string "…Waaaaaaah! You're mean!\p"
	.string "You shouldn't be so serious! You…\n"
	.string "you child, you!$"

Johto_GoldenrodCity_Gym_Text_BeautySamanthaAfter:
	.string "I taught Meowth moves for taking on\n"
	.string "any type…$"

Johto_GoldenrodCity_Gym_Text_BeautySamanthaSeen:
	.string "Give it your best shot, or I'll take\n"
	.string "you down!$"

Johto_GoldenrodCity_Gym_Text_BeautySamanthaBeaten:
	.string "No! Oh, Meowth, I'm so sorry!$"

Johto_GoldenrodCity_Gym_Text_LassBridgetAfter:
	.string "I'm trying to beat Whitney, but…\n"
	.string "It's depressing.\p"
	.string "I'm okay! If I lose, I'll just try\n"
	.string "harder next time!$"

Johto_GoldenrodCity_Gym_Text_LassBridgetSeen:
	.string "I like cute Pokémon better than\n"
	.string "strong Pokémon.\p"
	.string "But I have strong and cute Pokémon!$"

Johto_GoldenrodCity_Gym_Text_LassBridgetBeaten:
	.string "Oh, no, no, no!$"

