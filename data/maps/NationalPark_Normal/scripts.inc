NationalPark_Normal_MapScripts::
	.byte 0

NationalPark_Normal_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_NationalPark_Normal_Text_Lass, MSGBOX_DEFAULT
	release
	end

NationalPark_Normal_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_NationalPark_Normal_Text_Youngster2, MSGBOX_DEFAULT
	release
	end

NationalPark_Normal_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_NationalPark_Normal_Text_Youngster1, MSGBOX_DEFAULT
	release
	end

NationalPark_Normal_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_BEVERLY, Johto_NationalPark_Normal_Text_PokefanFBeverly1_Seen, Johto_NationalPark_Normal_Text_PokefanFBeverly1_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, NationalPark_Normal_EventScript_Trainer4_Rematch
	msgbox Johto_NationalPark_Normal_Text_PokefanFBeverly_After, MSGBOX_AUTOCLOSE
	end

NationalPark_Normal_EventScript_Trainer4_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_BEVERLY, Johto_NationalPark_Normal_Text_PokefanFBeverly1_Seen, Johto_NationalPark_Normal_Text_PokefanFBeverly1_Beaten
	msgbox Johto_NationalPark_Normal_Text_PokefanFBeverly_After, MSGBOX_AUTOCLOSE
	end

NationalPark_Normal_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_JACK, Johto_NationalPark_Normal_Text_SchoolboyJack1_Seen, Johto_NationalPark_Normal_Text_SchoolboyJack1_Beaten, AoL_EventScript_TrainerGift_JOHTO_JACK
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, NationalPark_Normal_EventScript_Trainer5_Rematch
	msgbox Johto_NationalPark_Normal_Text_SchoolboyJack_After, MSGBOX_AUTOCLOSE
	end

NationalPark_Normal_EventScript_Trainer5_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_JACK, Johto_NationalPark_Normal_Text_SchoolboyJack1_Seen, Johto_NationalPark_Normal_Text_SchoolboyJack1_Beaten
	msgbox Johto_NationalPark_Normal_Text_SchoolboyJack_After, MSGBOX_AUTOCLOSE
	end

NationalPark_Normal_EventScript_Trainer6::
	trainerbattle_single TRAINER_JOHTO_KRISE, Johto_NationalPark_Normal_Text_LassKrise_Seen, Johto_NationalPark_Normal_Text_LassKrise_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, NationalPark_Normal_EventScript_Trainer6_Rematch
	msgbox Johto_NationalPark_Normal_Text_LassKrise_After, MSGBOX_AUTOCLOSE
	end

NationalPark_Normal_EventScript_Trainer6_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_KRISE, Johto_NationalPark_Normal_Text_LassKrise_Seen, Johto_NationalPark_Normal_Text_LassKrise_Beaten
	msgbox Johto_NationalPark_Normal_Text_LassKrise_After, MSGBOX_AUTOCLOSE
	end

NationalPark_Normal_EventScript_Trainer7::
	trainerbattle_single TRAINER_JOHTO_WILLIAM, Johto_NationalPark_Normal_Text_PokefanmWilliam_Seen, Johto_NationalPark_Normal_Text_PokefanmWilliam_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, NationalPark_Normal_EventScript_Trainer7_Rematch
	msgbox Johto_NationalPark_Normal_Text_PokefanmWilliam_After, MSGBOX_AUTOCLOSE
	end

NationalPark_Normal_EventScript_Trainer7_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_WILLIAM, Johto_NationalPark_Normal_Text_PokefanmWilliam_Seen, Johto_NationalPark_Normal_Text_PokefanmWilliam_Beaten
	msgbox Johto_NationalPark_Normal_Text_PokefanmWilliam_After, MSGBOX_AUTOCLOSE
	end

NationalPark_Normal_EventScript_Sign8::
	msgbox Johto_NationalPark_BugContest_Text_Trash, MSGBOX_SIGN
	end

NationalPark_Normal_EventScript_Sign9::
	msgbox Johto_NationalParkBugContest_Text_Sign_RelaxationSquare, MSGBOX_SIGN
	end

NationalPark_Normal_EventScript_Sign10::
	msgbox Johto_NationalParkBugContest_Text_Sign_BattleNotice, MSGBOX_SIGN
	end

NationalPark_Normal_EventScript_Sign11::
	msgbox Johto_NationalParkBugContest_Text_TrainerTips, MSGBOX_SIGN
	end

NationalPark_Normal_EventScript_Sign12::
	msgbox Johto_NationalPark_BugContest_Text_Trash, MSGBOX_SIGN
	end

Johto_NationalPark_Normal_Text_Lass:
	.string "Look! Check out my bag!\p"
	.string "I printed out my favorites from my\n"
	.string "Pokédex and stuck them on my bag.$"

Johto_NationalPark_Normal_Text_Youngster2:
	.string "I get the other guy's Pokédex sticker\n"
	.string "if I win.$"

Johto_NationalPark_Normal_Text_Youngster1:
	.string "I'm playing with stickers I printed\n"
	.string "from my Pokédex.$"

Johto_NationalPark_Normal_Text_PokefanFBeverly_After:
	.string "I must say, your Pokémon are quite\n"
	.string "cute, too.$"

Johto_NationalPark_Normal_Text_PokefanFBeverly1_Seen:
	.string "My Pokémon are simply darling.\p"
	.string "Let me tell you how proud my\n"
	.string "darlings make me.$"

Johto_NationalPark_Normal_Text_PokefanFBeverly1_Beaten:
	.string "I can beat you in pride, but…$"

Johto_NationalPark_Normal_Text_SchoolboyJack_After:
	.string "There is a lot to learn.\p"
	.string "For example…\p"
	.string "There are over 300 kinds of TMs.\p"
	.string "Traded Pokémon level up faster.$"

Johto_NationalPark_Normal_Text_SchoolboyJack1_Seen:
	.string "The world of Pokémon is deep.\p"
	.string "There are still lots of things we\n"
	.string "don't know.\p"
	.string "But I know more than you do!$"

Johto_NationalPark_Normal_Text_SchoolboyJack1_Beaten:
	.string "Wha-wha-what?$"

Johto_NationalPark_Normal_Text_LassKrise_After:
	.string "I thought you were staring at me\n"
	.string "because I'm cute!$"

Johto_NationalPark_Normal_Text_LassKrise_Seen:
	.string "Hello? Why are you staring at me?\p"
	.string "Oh, a battle?$"

Johto_NationalPark_Normal_Text_LassKrise_Beaten:
	.string "…Hmmm…$"

Johto_NationalPark_Normal_Text_PokefanmWilliam_After:
	.string "I lost the battle, but my Pokémon win\n"
	.string "the prize for being most lovely.$"

Johto_NationalPark_Normal_Text_PokefanmWilliam_Seen:
	.string "We adore our Pokémon, even if they\n"
	.string "dislike us.\p"
	.string "That's what being a FAN is about.$"

Johto_NationalPark_Normal_Text_PokefanmWilliam_Beaten:
	.string "M-my Pokémon!$"

Johto_NationalPark_BugContest_Text_Trash:
	.string "Nothing here.$"

Johto_NationalParkBugContest_Text_Sign_RelaxationSquare:
	.string "Relaxation Square\n"
	.string "National Park$"

Johto_NationalParkBugContest_Text_Sign_BattleNotice:
	.string "What is this notice?\p"
	.string "Please battle only in the grass.\p"
	.string "National Park Warden's Office$"

Johto_NationalParkBugContest_Text_TrainerTips:
	.string "The Bug-Catching Contest is over, but\n"
	.string "all of its Pokémon still live in the\l"
	.string "grass here.$"

