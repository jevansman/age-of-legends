NationalPark_BugContest_MapScripts::
	.byte 0

NationalPark_BugContest_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_NationalParkBugContest_Text_Contestant2A, MSGBOX_DEFAULT
	release
	end

NationalPark_BugContest_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_NationalParkBugContest_Text_ContestantShaun, MSGBOX_DEFAULT
	release
	end

NationalPark_BugContest_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_NationalParkBugContest_Text_Contestant6A, MSGBOX_DEFAULT
	release
	end

NationalPark_BugContest_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_NationalParkBugContest_Text_ContestantBelinda, MSGBOX_DEFAULT
	release
	end

NationalPark_BugContest_EventScript_Sign5::
	msgbox Johto_NationalParkBugContest_Text_Sign_RelaxationSquare, MSGBOX_SIGN
	end

NationalPark_BugContest_EventScript_Sign6::
	msgbox Johto_NationalParkBugContest_Text_Sign_BattleNotice, MSGBOX_SIGN
	end

NationalPark_BugContest_EventScript_Sign7::
	msgbox Johto_NationalParkBugContest_Text_TrainerTips, MSGBOX_SIGN
	end

NationalPark_BugContest_EventScript_Sign8::
	msgbox Johto_NationalPark_BugContest_Text_Trash, MSGBOX_SIGN
	end

Johto_NationalParkBugContest_Text_Contestant2A:
	.string "Ed: My Parasect puts Pokémon to\n"
	.string "sleep with Spore.$"

Johto_NationalParkBugContest_Text_ContestantShaun:
	.string "Shaun: I'm not concerned about\n"
	.string "winning.\p"
	.string "I'm just looking for rare Pokémon.$"

Johto_NationalParkBugContest_Text_Contestant6A:
	.string "Barry: You should weaken Bug-type\n"
	.string "Pokémon first,\p"
	.string "then throw a Ball.$"

Johto_NationalParkBugContest_Text_ContestantBelinda:
	.string "Belinda: I'm going to win!\n"
	.string "Don't bother me.$"

