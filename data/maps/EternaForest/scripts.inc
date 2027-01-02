EternaForest_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EternaForest_OnTransitionSN
	.byte 0

@ AoL NOT IN THIS GAME: Cheryl - NOT IN THIS GAME (hidden by EternaForest_EventScript_AoLNoCheryl since test 112; her Soothe Bell is an item ball). Never runs; kept so the map builds.

@ AoL NOT IN THIS GAME: Cheryl - NOT IN THIS GAME (hidden by EternaForest_EventScript_AoLNoCheryl since test 112; her Soothe Bell is an item ball). Never runs; kept so the map builds.

@ AoL NOT IN THIS GAME: Cheryl - NOT IN THIS GAME (hidden by EternaForest_EventScript_AoLNoCheryl since test 112; her Soothe Bell is an item ball). Never runs; kept so the map builds.

@ AoL NOT IN THIS GAME: Cheryl - NOT IN THIS GAME (hidden by EternaForest_EventScript_AoLNoCheryl since test 112; her Soothe Bell is an item ball). Never runs; kept so the map builds.





EternaForest_EventScript_Jack::
	trainerbattle_single TRAINER_JODY, EternaForest_Text_JackIntro, EternaForest_Text_JackDefeat
	msgbox EternaForest_Text_JackPost, MSGBOX_AUTOCLOSE
	end

EternaForest_Text_JackIntro:
	.string "What's cool, you might ask? No? I'll tell\n"
	.string "you anyway: Bug-type Pokémon!$"

EternaForest_Text_JackDefeat:
	.string "Don't ignore Bug-type Pokémon! That\n"
	.string "really bugs me!$"

EternaForest_Text_JackPost:
	.string "It would seem that coolness alone\n"
	.string "doesn't add up to any wins...$"

EternaForest_EventScript_Briana::
	trainerbattle_single TRAINER_WENDY, EternaForest_Text_BrianaIntro, EternaForest_Text_BrianaDefeat
	msgbox EternaForest_Text_BrianaPost, MSGBOX_AUTOCLOSE
	end

EternaForest_Text_BrianaIntro:
	.string "We're just out on a power walk!$"

EternaForest_Text_BrianaDefeat:
	.string "Oh, you!$"

EternaForest_Text_BrianaPost:
	.string "You can't avoid Bug-type Pokémon ever\n"
	.string "in the forest.\p"
	.string "I didn't have any Antidotes with me,\n"
	.string "either. It was the worst!$"

EternaForest_EventScript_Lindsey::
	trainerbattle_single TRAINER_KEIRA, EternaForest_Text_LindseyIntro, EternaForest_Text_LindseyDefeat
	msgbox EternaForest_Text_LindseyPost, MSGBOX_AUTOCLOSE
	end

EternaForest_Text_LindseyIntro:
	.string "I see it... I see it...\p"
	.string "I see you going down in defeat...$"

EternaForest_Text_LindseyDefeat:
	.string "It is I that has gone down in defeat.$"

EternaForest_Text_LindseyPost:
	.string "The Old Chateau... There should be\n"
	.string "none alive in it...\p"
	.string "And yet there is a pervasive sense of\n"
	.string "a presence...$"

EternaForest_EventScript_Elijah::
	trainerbattle_single TRAINER_JENNIFER, EternaForest_Text_ElijahIntro, EternaForest_Text_ElijahDefeat
	msgbox EternaForest_Text_ElijahPost, MSGBOX_AUTOCLOSE
	end

EternaForest_Text_ElijahIntro:
	.string "When a Trainer and a Pokémon bond as\n"
	.string "one, a wondrous power is born...$"

EternaForest_Text_ElijahDefeat:
	.string "Urmmm... Urrrrmmmmm...$"

EternaForest_Text_ElijahPost:
	.string "There still remain many mysteries yet\n"
	.string "to be solved in this strange world...$"

EternaForest_EventScript_Phillip::
	trainerbattle_single TRAINER_HOPE, EternaForest_Text_PhillipIntro, EternaForest_Text_PhillipDefeat, AoL_EventScript_TrainerGift_HOPE
	msgbox EternaForest_Text_PhillipPost, MSGBOX_AUTOCLOSE
	end

EternaForest_Text_PhillipIntro:
	.string "Here comes the swarm!$"

EternaForest_Text_PhillipDefeat:
	.string "Whoooh...$"

EternaForest_Text_PhillipPost:
	.string "There's a Pokémon ability named Swarm.$"

EternaForest_EventScript_Donald::
	trainerbattle_single TRAINER_SHANNON, EternaForest_Text_DonaldIntro, EternaForest_Text_DonaldDefeat
	msgbox EternaForest_Text_DonaldPost, MSGBOX_AUTOCLOSE
	end

EternaForest_Text_DonaldIntro:
	.string "My senses tingle... I've spotted a rare\n"
	.string "Pokémon!$"

EternaForest_Text_DonaldDefeat:
	.string "Awawawawah...$"

EternaForest_Text_DonaldPost:
	.string "I thought it was a rare Pokémon, but\n"
	.string "it turned out to be just a Trainer!$"

EternaForest_EventScript_Kody::
	trainerbattle_single TRAINER_MICHELLE, EternaForest_Text_KodyIntro, EternaForest_Text_KodyDefeat
	msgbox EternaForest_Text_KodyPost, MSGBOX_AUTOCLOSE
	end

EternaForest_Text_KodyIntro:
	.string "A strange presence has been felt... It\n"
	.string "is emanating from...you!$"

EternaForest_Text_KodyDefeat:
	.string "Oh, no! My Meditite!$"

EternaForest_Text_KodyPost:
	.string "The Old Chateau... I sense... a\n"
	.string "particularly strong presence there.$"

EternaForest_EventScript_Rachael::
	trainerbattle_single TRAINER_CAROLINE, EternaForest_Text_RachaelIntro, EternaForest_Text_RachaelDefeat
	msgbox EternaForest_Text_RachaelPost, MSGBOX_AUTOCLOSE
	end

EternaForest_Text_RachaelIntro:
	.string "This forest is strange, you know... It\n"
	.string "seems to fill me with energy...$"

EternaForest_Text_RachaelDefeat:
	.string "Your victory... There is nothing\n"
	.string "strange about it.$"

EternaForest_Text_RachaelPost:
	.string "Forests are mystifying... They seem to\n"
	.string "gather such unexplainable energy.$"

EternaForest_EventScript_PtNpc1::
	msgbox EternaForest_Text_PtNpc1, MSGBOX_NPC
	end

EternaForest_Text_PtNpc1:
	.string "I'm searching for Bug-type Pokémon so\n"
	.string "I can win at the Eterna Gym.\p"
	.string "Bug Pokémon are great, you know? They\n"
	.string "grow really fast!$"

EternaForest_EventScript_Sign2::
	msgbox EternaForest_Text_Sign2, MSGBOX_SIGN
	end

EternaForest_Text_Sign2:
	.string "Eterna Forest$"

EternaForest_EventScript_Sign1::
	msgbox EternaForest_Text_Sign1, MSGBOX_SIGN
	end

EternaForest_Text_Sign1:
	.string "Eterna Forest$"

EternaForest_EventScript_SNHoneyTree::
	lock
	goto_if_ne VAR_SN_HONEY_TREE, 18, EternaForest_EventScript_SNHoneyTree_Fresh
	special SinnohHoneyReady
	goto_if_eq VAR_RESULT, TRUE, EternaForest_EventScript_SNHoneyTree_Battle
	msgbox SN_HoneyTree_Text_Wait, MSGBOX_DEFAULT
	release
	end
EternaForest_EventScript_SNHoneyTree_Battle:
	setvar VAR_SN_HONEY_TREE, 0
	setwildbattle SPECIES_WURMPLE, 5
	special SinnohHoneyTreeMon
	msgbox SN_HoneyTree_Text_Mon, MSGBOX_DEFAULT
	closemessage
	dowildbattle
	release
	end
EternaForest_EventScript_SNHoneyTree_Fresh:
	msgbox SN_HoneyTree_Text_Scent, MSGBOX_DEFAULT
	checkitem ITEM_HONEY
	goto_if_eq VAR_RESULT, FALSE, EternaForest_EventScript_SNHoneyTree_End
	msgbox SN_HoneyTree_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EternaForest_EventScript_SNHoneyTree_End
	removeitem ITEM_HONEY
	setvar VAR_SN_HONEY_TREE, 18
	special SinnohHoneySlather
	msgbox SN_HoneyTree_Text_Done, MSGBOX_DEFAULT
EternaForest_EventScript_SNHoneyTree_End:
	release
	end

EternaForest_OnTransitionSN:
	call EternaForest_EventScript_SNVis_CHATEAU_GARDENIA
	call EternaForest_EventScript_AoLNoCheryl
	@ test 137: the Insect Plate scene at the Moss Rock (AoL_EventScript_EternaForestInsect)
	setflag FLAG_TEMP_2
	setvar VAR_TEMP_3, 1
	call_if_set FLAG_BADGE02_GET, AoL_EventScript_PlateSceneTooLate_Insect
	call_if_unset FLAG_AOL_PLATE_INSECT_SEEN, AoL_EventScript_ClearTemp3
	end

@ Age of Legends test 112: CHERYL doesn't walk you through the forest.
@ The story moves straight on to ETERNA (24, what her goodbye at the exit used to set), and her SOOTHE BELL
@ lies where she used to stand.
EternaForest_EventScript_AoLNoCheryl:
	setflag FLAG_HIDE_FOREST_CHERYL
	goto_if_lt VAR_SINNOH_STORY, 22, Common_EventScript_NopReturn
	goto_if_gt VAR_SINNOH_STORY, 23, Common_EventScript_NopReturn
	call_if_eq VAR_SINNOH_STORY, 23, EternaForest_EventScript_AoLDropCheryl
	setvar VAR_SINNOH_STORY, 24
	return

EternaForest_EventScript_AoLDropCheryl:
	destroyfollowernpc
	return

EternaForest_EventScript_SNVis_CHATEAU_GARDENIA:
	setflag FLAG_SN_HIDE_CHATEAU_GARDENIA
	goto_if_unset FLAG_BADGE02_GET, EternaForest_EventScript_SNVis_CHATEAU_GARDENIA_End
	clearflag FLAG_SN_HIDE_CHATEAU_GARDENIA
EternaForest_EventScript_SNVis_CHATEAU_GARDENIA_End:
	return

EternaForest_EventScript_SNGardenia::
	lock
	faceplayer
	msgbox EternaForest_Text_SNGardenia1, MSGBOX_DEFAULT
	msgbox EternaForest_Text_SNGardenia2, MSGBOX_DEFAULT
	release
	end

EternaForest_Text_SNGardenia1:
	.string "Gardenia: Hiya! Were you intrigued by\n"
	.string "the rumors going around, too?\p"
	.string "Gardenia: You know, people’ve been\n"
	.string "talking about the ghost Pokémon of\l"
	.string "the Old Chateau.\p"
	.string "I’ve been hearing rumors about\n"
	.string "sinister shadows, too.$"

EternaForest_Text_SNGardenia2:
	.string "Gardenia: I should check it out myself,\n"
	.string "but going in there is...\p"
	.string "...Well, you know, being that I’m a Gym\n"
	.string "Leader, I’m always busy.\p"
	.string "So, since I’m so busy, I can’t go in. It’s\n"
	.string "not because I’m s-scared!\p"
	.string "S-so, good luck with your\n"
	.string "investigation!$"

EternaForest_EventScript_SNMossRock::
	msgbox EternaForest_EventScript_SNMossRock_Text, MSGBOX_SIGN
	end

EternaForest_EventScript_SNMossRock_Text:
	.string "The rock is covered in moss. It feels\n"
	.string "pleasantly cool.$"


