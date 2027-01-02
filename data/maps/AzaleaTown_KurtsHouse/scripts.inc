AzaleaTown_KurtsHouse_MapScripts::
	.byte 0

AzaleaTown_KurtsHouse_EventScript_Chat1::
	lock
	faceplayer
	goto_if_ge VAR_AOL_SILVER, 2, AzaleaTown_KurtsHouse_EventScript_SlowpokeBack
	msgbox Johto_KurtsHouse_Text_GranddaughterSlowpokeGone, MSGBOX_DEFAULT
	release
	end

@ Age of Legends (handoff 02, item 5): no Apricorns. Kurt moves a Pokemon into
@ a different ball from your bag; the ball itself is his only fee.
AzaleaTown_KurtsHouse_EventScript_Kurt::
	lock
	faceplayer
	msgbox AzaleaTown_KurtsHouse_Text_KurtIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AzaleaTown_KurtsHouse_EventScript_KurtBye
	msgbox AzaleaTown_KurtsHouse_Text_KurtWhichMon, MSGBOX_DEFAULT
	special ChoosePartyMon
	waitstate
	goto_if_ge VAR_0x8004, PARTY_SIZE, AzaleaTown_KurtsHouse_EventScript_KurtBye
	msgbox AzaleaTown_KurtsHouse_Text_KurtWhichBall, MSGBOX_DEFAULT
	closemessage
	special FourRegions_KurtOpenBallBag
	waitstate
	goto_if_eq VAR_RESULT, FALSE, AzaleaTown_KurtsHouse_EventScript_KurtBye
	specialvar VAR_RESULT, FourRegions_KurtCheckBall
	goto_if_eq VAR_RESULT, 1, AzaleaTown_KurtsHouse_EventScript_KurtNotABall
	goto_if_eq VAR_RESULT, 2, AzaleaTown_KurtsHouse_EventScript_KurtMasterBall
	goto_if_eq VAR_RESULT, 3, AzaleaTown_KurtsHouse_EventScript_KurtSameBall
	goto_if_eq VAR_RESULT, 4, AzaleaTown_KurtsHouse_EventScript_KurtEgg
	msgbox AzaleaTown_KurtsHouse_Text_KurtConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AzaleaTown_KurtsHouse_EventScript_KurtBye
	special FourRegions_KurtSwapBall
	playse SE_BALL
	waitse
	msgbox AzaleaTown_KurtsHouse_Text_KurtDone, MSGBOX_DEFAULT
	release
	end

AzaleaTown_KurtsHouse_EventScript_KurtNotABall::
	msgbox AzaleaTown_KurtsHouse_Text_KurtNotABall, MSGBOX_DEFAULT
	release
	end

AzaleaTown_KurtsHouse_EventScript_KurtMasterBall::
	msgbox AzaleaTown_KurtsHouse_Text_KurtMasterBall, MSGBOX_DEFAULT
	release
	end

AzaleaTown_KurtsHouse_EventScript_KurtSameBall::
	msgbox AzaleaTown_KurtsHouse_Text_KurtSameBall, MSGBOX_DEFAULT
	release
	end

AzaleaTown_KurtsHouse_EventScript_KurtEgg::
	msgbox AzaleaTown_KurtsHouse_Text_KurtEgg, MSGBOX_DEFAULT
	release
	end

AzaleaTown_KurtsHouse_EventScript_KurtBye::
	msgbox AzaleaTown_KurtsHouse_Text_KurtBye, MSGBOX_DEFAULT
	release
	end

AzaleaTown_KurtsHouse_EventScript_Sign2::
	msgbox Johto_KurtsHouse_Text_CelebiStatue, MSGBOX_SIGN
	end

AzaleaTown_KurtsHouse_EventScript_Sign3::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

AzaleaTown_KurtsHouse_EventScript_Sign4::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

AzaleaTown_KurtsHouse_EventScript_Sign5::
	msgbox Johto_KurtsHouse_Text_OakPhoto, MSGBOX_SIGN
	end

AzaleaTown_KurtsHouse_EventScript_Sign6::
	msgbox Johto_KurtsHouse_Text_OakPhoto, MSGBOX_SIGN
	end

AzaleaTown_KurtsHouse_Text_KurtIntro:
	.string "Kurt: Hm? I'm Kurt.\n"
	.string "I've made Poké Balls in Azalea all my\l"
	.string "life.\p"
	.string "These days I move Pokémon into new\n"
	.string "Balls instead.\p"
	.string "Bring me the Ball you want and that's all\n"
	.string "I charge. Interested?$"

AzaleaTown_KurtsHouse_Text_KurtWhichMon:
	.string "Kurt: Which Pokémon?$"

AzaleaTown_KurtsHouse_Text_KurtWhichBall:
	.string "Kurt: And which Ball should it\n"
	.string "live in from now on?$"

AzaleaTown_KurtsHouse_Text_KurtConfirm:
	.string "Kurt: I'll move {STR_VAR_1} into\n"
	.string "the {STR_VAR_2}. All right?$"

AzaleaTown_KurtsHouse_Text_KurtDone:
	.string "Kurt: Hup… there!\p"
	.string "{STR_VAR_1} is settled into its\n"
	.string "new {STR_VAR_2}.\p"
	.string "Same Pokémon as ever inside!$"

AzaleaTown_KurtsHouse_Text_KurtNotABall:
	.string "Kurt: That's not a Poké Ball!$"

AzaleaTown_KurtsHouse_Text_KurtMasterBall:
	.string "Kurt: A Master Ball? I won't\n"
	.string "touch that thing. Not ever.$"

AzaleaTown_KurtsHouse_Text_KurtSameBall:
	.string "Kurt: {STR_VAR_1} is already in a\n"
	.string "{STR_VAR_2}!$"

AzaleaTown_KurtsHouse_Text_KurtEgg:
	.string "Kurt: An Egg? Come back once it\n"
	.string "hatches.$"

AzaleaTown_KurtsHouse_Text_KurtBye:
	.string "Kurt: Come back anytime.$"

AzaleaTown_KurtsHouse_EventScript_SlowpokeBack::
	msgbox Johto_KurtsHouse_Text_SlowpokeBack, MSGBOX_DEFAULT
	release
	end

Johto_KurtsHouse_Text_SlowpokeBack:
	.string "The Slowpoke are back in the well!\n"
	.string "Thank you so much!$"

Johto_KurtsHouse_Text_GranddaughterSlowpokeGone:
	.string "The Slowpoke are gone… \n"
	.string "Were they taken away by bad people?$"

Johto_KurtsHouse_Text_CelebiStatue:
	.string "It's a statue of the forest's\n"
	.string "protector.$"

Johto_KurtsHouse_Text_OakPhoto:
	.string "…A young Prof. Oak?$"

