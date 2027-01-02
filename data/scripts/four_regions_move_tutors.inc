@ Four Regions: a Move Reminder in every Pokemon Center, in every region.
@ Free of charge: remembers level-up moves, and makes a Pokemon forget a move.
@ (With HMs used from the bag, any move can be forgotten, HMs included.)

FourRegions_EventScript_MoveReminder::
	lockall
	faceplayer
	msgbox FourRegions_Text_MoveReminderIntro, MSGBOX_DEFAULT
FourRegions_EventScript_MoveReminderMenu::
	message FourRegions_Text_MoveReminderWhat
	waitmessage
	dynmultipush FourRegions_Text_RememberMove, 0
	dynmultipush FourRegions_Text_ForgetMove, 1
	dynmultipush FourRegions_Text_MoveReminderCancel, 2
	dynmultistack 0, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, 0, FourRegions_EventScript_RememberMove
	goto_if_eq VAR_RESULT, 1, FourRegions_EventScript_ForgetMove
	goto FourRegions_EventScript_MoveReminderBye
	end

FourRegions_EventScript_RememberMove::
	msgbox FourRegions_Text_RememberWhichMon, MSGBOX_DEFAULT
	setmoverelearnerstate MOVE_RELEARNER_LEVEL_UP_MOVES
	chooseboxmon SELECT_PC_MON_MOVE_RELEARNER
	waitstate
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, FourRegions_EventScript_MoveReminderMenu
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, FourRegions_EventScript_MoveReminderEgg
	special Special_HasMoveToRelearn
	goto_if_eq VAR_RESULT, FALSE, FourRegions_EventScript_NoMoveToRemember
	msgbox FourRegions_Text_RememberWhichMove, MSGBOX_DEFAULT
	special TeachMoveRelearnerMove
	goto FourRegions_EventScript_MoveReminderMenu
	end

FourRegions_EventScript_NoMoveToRemember::
	msgbox FourRegions_Text_NoMoveToRemember, MSGBOX_DEFAULT
	goto FourRegions_EventScript_MoveReminderMenu
	end

FourRegions_EventScript_ForgetMove::
	msgbox FourRegions_Text_ForgetWhichMon, MSGBOX_DEFAULT
	chooseboxmon SELECT_PC_MON_MOVE_DELETER
	waitstate
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, FourRegions_EventScript_MoveReminderMenu
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, FourRegions_EventScript_MoveReminderEgg
	special GetNumMovesSelectedMonHas
	goto_if_eq VAR_RESULT, 1, FourRegions_EventScript_OnlyOneMove
	msgbox FourRegions_Text_ForgetWhichMove, MSGBOX_DEFAULT
	fadescreen FADE_TO_BLACK
	special MoveDeleterChooseMoveToForget
	fadescreen FADE_FROM_BLACK
	goto_if_eq VAR_0x8005, MAX_MON_MOVES, FourRegions_EventScript_MoveReminderMenu
	special BufferMoveDeleterNicknameAndMove
	msgbox FourRegions_Text_ForgetConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FourRegions_EventScript_MoveReminderMenu
	special MoveDeleterForgetMove
	playfanfare MUS_MOVE_DELETED
	waitfanfare
	msgbox FourRegions_Text_Forgot, MSGBOX_DEFAULT
	goto FourRegions_EventScript_MoveReminderMenu
	end

FourRegions_EventScript_OnlyOneMove::
	special BufferMoveDeleterNicknameAndMove
	msgbox FourRegions_Text_OnlyOneMove, MSGBOX_DEFAULT
	goto FourRegions_EventScript_MoveReminderMenu
	end

FourRegions_EventScript_MoveReminderEgg::
	msgbox FourRegions_Text_MoveReminderEgg, MSGBOX_DEFAULT
	goto FourRegions_EventScript_MoveReminderMenu
	end

FourRegions_EventScript_MoveReminderBye::
	msgbox FourRegions_Text_MoveReminderBye, MSGBOX_DEFAULT
	releaseall
	end

FourRegions_Text_MoveReminderIntro:
	.string "I'm the Move Reminder. Every\n"
	.string "Pokémon Center has one of us.\p"
	.string "I can help a Pokémon remember a\n"
	.string "move, or forget one. Free of charge!$"

FourRegions_Text_MoveReminderWhat:
	.string "What can I do for you?$"

FourRegions_Text_RememberMove:
	.string "Remember a move$"

FourRegions_Text_ForgetMove:
	.string "Forget a move$"

FourRegions_Text_MoveReminderCancel:
	.string "Cancel$"

FourRegions_Text_RememberWhichMon:
	.string "Which Pokémon should remember\n"
	.string "a move?$"

FourRegions_Text_RememberWhichMove:
	.string "Which move should it remember?$"

FourRegions_Text_NoMoveToRemember:
	.string "Sorry, there's no move that\n"
	.string "Pokémon can remember right now.$"

FourRegions_Text_ForgetWhichMon:
	.string "Which Pokémon should forget\n"
	.string "a move?$"

FourRegions_Text_ForgetWhichMove:
	.string "Which move should it forget?$"

FourRegions_Text_ForgetConfirm:
	.string "Make {STR_VAR_1} forget\n"
	.string "{STR_VAR_2}?$"

FourRegions_Text_Forgot:
	.string "{STR_VAR_1} forgot {STR_VAR_2}.$"

FourRegions_Text_OnlyOneMove:
	.string "{STR_VAR_1} only knows one move,\n"
	.string "so it can't forget it.$"

FourRegions_Text_MoveReminderEgg:
	.string "An Egg doesn't know any moves yet!$"

FourRegions_Text_MoveReminderBye:
	.string "Come back any time!$"
