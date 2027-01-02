Route209_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route209_OnTransitionAoL
	map_script MAP_SCRIPT_ON_LOAD, Route209_OnLoadAoL
	.byte 0

@ test 229: the HALLOWED TOWER is a broken heap until the ODD KEYSTONE goes back in
Route209_OnLoadAoL:
	call_if_set FLAG_AOL_SPIRITOMB_ROAMING, AoL_EventScript_HallowedTowerWhole
	call_if_set FLAG_AOL_CAUGHT_ROAMER_SPIRITOMB, AoL_EventScript_HallowedTowerWhole
	call_if_set FLAG_SN_DONE_SPIRITOMB, AoL_EventScript_HallowedTowerWhole
	end

@ test 137: a Galactic grunt flees the Lost Tower with the Dread Plate (AoL_EventScript_Route209Dread)
Route209_OnTransitionAoL:
	setflag FLAG_TEMP_2
	setflag FLAG_TEMP_4 @ test 229: SPIRITOMB, until it comes out of the HALLOWED TOWER
	setvar VAR_TEMP_3, 1
	call_if_set FLAG_SN_GAME_CLEAR, AoL_EventScript_PlateSceneTooLate_Dread
	call_if_unset FLAG_AOL_PLATE_DREAD_SEEN, AoL_EventScript_ClearTemp3
	end

Route209_EventScript_Albert::
	trainerbattle_single TRAINER_SHEILA, Route209_Text_AlbertIntro, Route209_Text_AlbertDefeat, AoL_EventScript_TrainerGift_SHEILA
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route209_EventScript_Albert_Rematch
	msgbox Route209_Text_AlbertPost, MSGBOX_AUTOCLOSE
	end

Route209_EventScript_Albert_Rematch:
	trainerbattle_rematch TRAINER_SHEILA, Route209_Text_AlbertIntro, Route209_Text_AlbertDefeat
	msgbox Route209_Text_AlbertPost, MSGBOX_AUTOCLOSE
	end

Route209_Text_AlbertIntro:
	.string "Let me see how much you've raised your\n"
	.string "Pokémon.$"

Route209_Text_AlbertDefeat:
	.string "Good stuff! Your Pokémon are in\n"
	.string "impeccable condition.$"

Route209_Text_AlbertPost:
	.string "It's obvious you raise your Pokémon\n"
	.string "with a lot of love.$"

Route209_EventScript_Jennifer::
	trainerbattle_single TRAINER_SHIRLEY, Route209_Text_JenniferIntro, Route209_Text_JenniferDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route209_EventScript_Jennifer_Rematch
	msgbox Route209_Text_JenniferPost, MSGBOX_AUTOCLOSE
	end

Route209_EventScript_Jennifer_Rematch:
	trainerbattle_rematch TRAINER_SHIRLEY, Route209_Text_JenniferIntro, Route209_Text_JenniferDefeat
	msgbox Route209_Text_JenniferPost, MSGBOX_AUTOCLOSE
	end

Route209_Text_JenniferIntro:
	.string "Please, let me battle the Pokémon\n"
	.string "you've raised!$"

Route209_Text_JenniferDefeat:
	.string "Giggle... They're raised with a lot of\n"
	.string "care!$"

Route209_Text_JenniferPost:
	.string "Raise your Pokémon with lots of love,\n"
	.string "and they'll bond closely with you.$"

Route209_EventScript_Shelley::
	trainerbattle_single TRAINER_MOLLIE, Route209_Text_ShelleyIntro, Route209_Text_ShelleyDefeat
	msgbox Route209_Text_ShelleyPost, MSGBOX_AUTOCLOSE
	end

Route209_Text_ShelleyIntro:
	.string "Say, honey, where'd you come from?\n"
	.string "What kinds of Pokémon are you with?$"

Route209_Text_ShelleyDefeat:
	.string "Fancy folks like you have fancy\n"
	.string "Pokémon too, it looks like.$"

Route209_Text_ShelleyPost:
	.string "While working the ranch, I get to raise\n"
	.string "my Pokémon, too.\p"
	.string "I'd say it's the best of both worlds!$"

Route209_EventScript_Richard::
	trainerbattle_single TRAINER_GARRET, Route209_Text_RichardIntro, Route209_Text_RichardDefeat
	msgbox Route209_Text_RichardPost, MSGBOX_AUTOCLOSE
	end

Route209_Text_RichardIntro:
	.string "I jog every morning to keep my\n"
	.string "Pokémon fit.$"

Route209_Text_RichardDefeat:
	.string "Oops! You threw off my running rhythm.$"

Route209_Text_RichardPost:
	.string "Nothing beats being fit and healthy!\p"
	.string "Come on, won't you run with me? To a\n"
	.string "better tomorrow!$"

Route209_EventScript_Raul::
	trainerbattle_single TRAINER_MARK, Route209_Text_RaulIntro, Route209_Text_RaulDefeat
	msgbox Route209_Text_RaulPost, MSGBOX_AUTOCLOSE
	end

Route209_Text_RaulIntro:
	.string "Jogging is about rhythm. Battling is\n"
	.string "about rhythm, too!$"

Route209_Text_RaulDefeat:
	.string "It's a goal of sorts, I'd say!$"

Route209_Text_RaulPost:
	.string "If I get out of rhythm, I can't get my\n"
	.string "act together.$"

Route209_EventScript_Danielle::
	trainerbattle_single TRAINER_GRUNT_MT_CHIMNEY_1, Route209_Text_DanielleIntro, Route209_Text_DanielleDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route209_EventScript_Danielle_Rematch
	msgbox Route209_Text_DaniellePost, MSGBOX_AUTOCLOSE
	end

Route209_EventScript_Danielle_Rematch:
	trainerbattle_rematch TRAINER_GRUNT_MT_CHIMNEY_1, Route209_Text_DanielleIntro, Route209_Text_DanielleDefeat
	msgbox Route209_Text_DaniellePost, MSGBOX_AUTOCLOSE
	end

Route209_Text_DanielleIntro:
	.string "Hi, hi! I'm a Pokémon!$"

Route209_Text_DanielleDefeat:
	.string "So sad... So bitter...$"

Route209_Text_DaniellePost:
	.string "I don't want to be a Trainer. I want to\n"
	.string "be a Pokémon!$"

Route209_EventScript_EmmaLil::
	trainerbattle_double TRAINER_LUIS, Route209_Text_EmmaLilIntro, Route209_Text_EmmaLilDefeat, Route209_Text_EmmaLilNotEnough
	msgbox Route209_Text_EmmaLilPost, MSGBOX_AUTOCLOSE
	end

Route209_Text_EmmaLilIntro:
	.string "Emma: We're tough because we battle\n"
	.string "together!$"

Route209_Text_EmmaLilDefeat:
	.string "Emma: Waaah!$"

Route209_Text_EmmaLilPost:
	.string "Emma: That was awesome! Are you maybe\n"
	.string "a Pokémon genius?\p"
	.string "You're well deserving of respect!$"

Route209_Text_EmmaLilNotEnough:
	.string "We won't talk to people who have only\n"
	.string "one Pokémon!$"

Route209_EventScript_TySue::
	trainerbattle_double TRAINER_DOMINIK, Route209_Text_TySueIntro, Route209_Text_TySueDefeat, Route209_Text_TySueNotEnough
	msgbox Route209_Text_TySuePost, MSGBOX_AUTOCLOSE
	end

Route209_Text_TySueIntro:
	.string "Ty: You're not supposed to intrude on\n"
	.string "my time with Sue!$"

Route209_Text_TySueDefeat:
	.string "Ty: I only have eyes for Sue. Maybe\n"
	.string "that's why we lost?$"

Route209_Text_TySuePost:
	.string "Ty: Sue, even in defeat, you're so\n"
	.string "beautiful...!$"

Route209_Text_TySueNotEnough:
	.string "Ty: I don't want to do anything\n"
	.string "without Sue...\p"
	.string "Bring two Pokémon at least, OK?$"

Route209_EventScript_PtNpc1::
	msgbox Route209_Text_PtNpc1, MSGBOX_NPC
	end

Route209_Text_PtNpc1:
	.string "Where departed Pokémon sleep... This\n"
	.string "is the Lost Tower.$"

Route209_EventScript_PtSign1::
	msgbox Route209_Text_PtSign1, MSGBOX_SIGN
	end

Route209_Text_PtSign1:
	.string "Route 209\p"
	.string "Hearthome City$"

Route209_EventScript_PtSign2::
	msgbox Route209_Text_PtSign2, MSGBOX_SIGN
	end

Route209_Text_PtSign2:
	.string "Route 209\p"
	.string "Solaceon Town$"

Route209_EventScript_PtSign3::
	msgbox Route209_Text_PtSign3, MSGBOX_SIGN
	end

Route209_Text_PtSign3:
	.string "Trainer Tips\p"
	.string "You may register one of the Key\n"
	.string "Items in your Bag for instant use.\p"
	.string "Simply press SELECT to use the\n"
	.string "registered item instantly.$"

@ The HALLOWED TOWER is AoL_EventScript_HallowedTower now (data/scripts/age_of_legends_t229.inc).

Route209_EventScript_SNFisher::
	lock
	faceplayer
	goto_if_set FLAG_SN_RECEIVED_GOOD_ROD, Route209_EventScript_SNFisher_Done
	msgbox Route209_EventScript_SNFisher_Ask, MSGBOX_YESNO
	giveitem ITEM_GOOD_ROD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SN_RECEIVED_GOOD_ROD
Route209_EventScript_SNFisher_Done:
	msgbox Route209_EventScript_SNFisher_After, MSGBOX_DEFAULT
	release
	end
Route209_EventScript_SNFisher_Ask:
	.string "Hmm! Good Rod is really good!\p"
	.string "Wouldn’t you agree?$"

Route209_EventScript_SNFisher_After:
	.string "First, you face any body of water, then\n"
	.string "you use your fishing rod.\p"
	.string "Next, you must focus! If a Pokémon\n"
	.string "bites, “!” appears.\p"
	.string "That’s your cue to reel it in!$"

Route209_EventScript_SNHoneyTree::
	lock
	goto_if_ne VAR_SN_HONEY_TREE, 6, Route209_EventScript_SNHoneyTree_Fresh
	special SinnohHoneyReady
	goto_if_eq VAR_RESULT, TRUE, Route209_EventScript_SNHoneyTree_Battle
	msgbox SN_HoneyTree_Text_Wait, MSGBOX_DEFAULT
	release
	end
Route209_EventScript_SNHoneyTree_Battle:
	setvar VAR_SN_HONEY_TREE, 0
	setwildbattle SPECIES_WURMPLE, 5
	special SinnohHoneyTreeMon
	msgbox SN_HoneyTree_Text_Mon, MSGBOX_DEFAULT
	closemessage
	dowildbattle
	release
	end
Route209_EventScript_SNHoneyTree_Fresh:
	msgbox SN_HoneyTree_Text_Scent, MSGBOX_DEFAULT
	checkitem ITEM_HONEY
	goto_if_eq VAR_RESULT, FALSE, Route209_EventScript_SNHoneyTree_End
	msgbox SN_HoneyTree_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route209_EventScript_SNHoneyTree_End
	removeitem ITEM_HONEY
	setvar VAR_SN_HONEY_TREE, 6
	special SinnohHoneySlather
	msgbox SN_HoneyTree_Text_Done, MSGBOX_DEFAULT
Route209_EventScript_SNHoneyTree_End:
	release
	end
