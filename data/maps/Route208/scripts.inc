Route208_MapScripts::
	.byte 0

Route208_EventScript_Robert::
	trainerbattle_single TRAINER_EDGAR, Route208_Text_RobertIntro, Route208_Text_RobertDefeat
	msgbox Route208_Text_RobertPost, MSGBOX_AUTOCLOSE
	end

Route208_Text_RobertIntro:
	.string "Gahahaha! You're just a little kid!\p"
	.string "How're you supposed to beat a big man\n"
	.string "like me?$"

Route208_Text_RobertDefeat:
	.string "Oh my, a big man like me got schooled\n"
	.string "by a little kid like you!$"

Route208_Text_RobertPost:
	.string "Wow, you're sure impressive!\p"
	.string "I guess it makes no difference if\n"
	.string "you're young or old in battles.$"

Route208_EventScript_Alexander::
	trainerbattle_single TRAINER_ALBERT, Route208_Text_AlexanderIntro, Route208_Text_AlexanderDefeat
	msgbox Route208_Text_AlexanderPost, MSGBOX_AUTOCLOSE
	end

Route208_Text_AlexanderIntro:
	.string "They call me the Echo Man! Battle with\n"
	.string "me! Yahoo!$"

Route208_Text_AlexanderDefeat:
	.string "Ohh... Yo... Yodelay...$"

Route208_Text_AlexanderPost:
	.string "Here's good advice from the Echo Man!\p"
	.string "If you're at a loss as to where you\n"
	.string "should be going, check the Town Map!$"

Route208_EventScript_Jonathan::
	trainerbattle_single TRAINER_KINDRA, Route208_Text_JonathanIntro, Route208_Text_JonathanDefeat
	msgbox Route208_Text_JonathanPost, MSGBOX_AUTOCLOSE
	end

Route208_Text_JonathanIntro:
	.string "If I beat you, will you share some food\n"
	.string "with me?$"

Route208_Text_JonathanDefeat:
	.string "We were starved for food, and now\n"
	.string "we're starved for a win...$"

Route208_Text_JonathanPost:
	.string "Sigh... I feel even hungrier... Maybe\n"
	.string "I'll chow down some Berries...\p"
	.string "But that's kind of gross. What am I, a\n"
	.string "Pokémon?$"

Route208_EventScript_Kyle::
	trainerbattle_single TRAINER_TAMMY, Route208_Text_KyleIntro, Route208_Text_KyleDefeat
	msgbox Route208_Text_KylePost, MSGBOX_AUTOCLOSE
	end

Route208_Text_KyleIntro:
	.string "This karate man's going to pulverize\n"
	.string "you!$"

Route208_Text_KyleDefeat:
	.string "We got pulverized...$"

Route208_Text_KylePost:
	.string "It's obvious I need to train myself\n"
	.string "and my Pokémon harder.\p"
	.string "Hey, if you've got a Vs. Seeker, you'd\n"
	.string "better put it to good use.\p"
	.string "Nothing beats some repeated battling\n"
	.string "for toughening up your Pokémon.$"

Route208_EventScript_Cody::
	trainerbattle_single TRAINER_TASHA, Route208_Text_CodyIntro, Route208_Text_CodyDefeat
	msgbox Route208_Text_CodyPost, MSGBOX_AUTOCLOSE
	end

Route208_Text_CodyIntro:
	.string "Muhihi... I'll haul you up and out!$"

Route208_Text_CodyDefeat:
	.string "Restraint is my favorite word.\n"
	.string "Like...from crushing my opponents.$"

Route208_Text_CodyPost:
	.string "You need a Good Rod if you want to\n"
	.string "catch good Pokémon.$"

Route208_EventScript_Hannah::
	trainerbattle_single TRAINER_NAOMI, Route208_Text_HannahIntro, Route208_Text_HannahDefeat
	msgbox Route208_Text_HannahPost, MSGBOX_AUTOCLOSE
	end

Route208_Text_HannahIntro:
	.string "Oh, you want to have a battle?\p"
	.string "I was meaning to enter a Contest, but\n"
	.string "beating you won't take long...$"

Route208_Text_HannahDefeat:
	.string "Oh, you have us beaten.$"

Route208_Text_HannahPost:
	.string "You and your Pokémon have so much\n"
	.string "energy.\p"
	.string "I think you would do well in Contests,\n"
	.string "too.$"

Route208_EventScript_William::
	trainerbattle_single TRAINER_MELISSA, Route208_Text_WilliamIntro, Route208_Text_WilliamDefeat, AoL_EventScript_TrainerGift_MELISSA
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route208_EventScript_William_Rematch
	msgbox Route208_Text_WilliamPost, MSGBOX_AUTOCLOSE
	end

Route208_EventScript_William_Rematch:
	trainerbattle_rematch TRAINER_MELISSA, Route208_Text_WilliamIntro, Route208_Text_WilliamDefeat
	msgbox Route208_Text_WilliamPost, MSGBOX_AUTOCLOSE
	end

Route208_Text_WilliamIntro:
	.string "You and I!\p"
	.string "Let us create a scene! A fantastic\n"
	.string "tableau of battle!$"

Route208_Text_WilliamDefeat:
	.string "Magnificent! I am aglow with\n"
	.string "inspiration!$"

Route208_Text_WilliamPost:
	.string "That battle will surely become a\n"
	.string "stupendous masterpiece painting!\p"
	.string "I shall title it...\p"
	.string "“My Pokémon Is Fight”!$"

@ Test 229: he used to hand you the ODD KEYSTONE; it's at the top of the LOST TOWER now, and he tells you so.
Route208_EventScript_PtNpc1::
	lock
	faceplayer
	goto_if_set FLAG_AOL_SPIRITOMB_ROAMING, Route208_EventScript_PtNpc1_Done
	msgbox Route208_Text_PtNpc1, MSGBOX_DEFAULT
	release
	end

Route208_EventScript_PtNpc1_Done:
	msgbox Route208_Text_PtNpc1_Done, MSGBOX_DEFAULT
	release
	end

Route208_Text_PtNpc1:
	.string "...Don't say a word. Just listen.\p"
	.string "There's an odd stone at the very top\n"
	.string "of the Lost Tower.\p"
	.string "Take it to the broken stone tower on\n"
	.string "Route 209! Put it back where it\l"
	.string "belongs!$"

Route208_Text_PtNpc1_Done:
	.string "...You put it back, didn't you?\p"
	.string "I heard it from here.$"

Route208_EventScript_PtSign1::
	msgbox Route208_Text_PtSign1, MSGBOX_SIGN
	end

Route208_Text_PtSign1:
	.string "Route 208\p"
	.string "Hearthome City$"

Route208_EventScript_PtSign2::
	msgbox Route208_Text_PtSign2, MSGBOX_SIGN
	end

Route208_Text_PtSign2:
	.string "Berry Master's House\p"
	.string "Free Berries Available$"

Route208_EventScript_PtSign3::
	msgbox Route208_Text_PtSign3, MSGBOX_SIGN
	end

Route208_Text_PtSign3:
	.string "Route 208\p"
	.string "Mt. Coronet$"

Route208_EventScript_PtSign4::
	msgbox Route208_Text_PtSign4, MSGBOX_SIGN
	end

Route208_Text_PtSign4:
	.string "Trainer Tips\p"
	.string "After a Berry is planted, watch the\n"
	.string "color of the soil.\p"
	.string "If the soil is dark, it means it has\n"
	.string "plenty of moisture.\p"
	.string "If the soil is lighter in color, water it\n"
	.string "with your Sprayduck.$"

Route208_EventScript_SNHoneyTree::
	lock
	goto_if_ne VAR_SN_HONEY_TREE, 5, Route208_EventScript_SNHoneyTree_Fresh
	special SinnohHoneyReady
	goto_if_eq VAR_RESULT, TRUE, Route208_EventScript_SNHoneyTree_Battle
	msgbox SN_HoneyTree_Text_Wait, MSGBOX_DEFAULT
	release
	end
Route208_EventScript_SNHoneyTree_Battle:
	setvar VAR_SN_HONEY_TREE, 0
	setwildbattle SPECIES_WURMPLE, 5
	special SinnohHoneyTreeMon
	msgbox SN_HoneyTree_Text_Mon, MSGBOX_DEFAULT
	closemessage
	dowildbattle
	release
	end
Route208_EventScript_SNHoneyTree_Fresh:
	msgbox SN_HoneyTree_Text_Scent, MSGBOX_DEFAULT
	checkitem ITEM_HONEY
	goto_if_eq VAR_RESULT, FALSE, Route208_EventScript_SNHoneyTree_End
	msgbox SN_HoneyTree_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route208_EventScript_SNHoneyTree_End
	removeitem ITEM_HONEY
	setvar VAR_SN_HONEY_TREE, 5
	special SinnohHoneySlather
	msgbox SN_HoneyTree_Text_Done, MSGBOX_DEFAULT
Route208_EventScript_SNHoneyTree_End:
	release
	end
