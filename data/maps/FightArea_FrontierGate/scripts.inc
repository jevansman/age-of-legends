FightArea_FrontierGate_MapScripts::
	.byte 0

FightArea_FrontierGate_Text_PtNpc1_0:
	.string "I came all this way, and the road to\n"
	.string "the Battle Frontier's closed!\p"
	.string "At least the Trainers around here know\n"
	.string "how to battle.$"

FightArea_FrontierGate_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox FightArea_FrontierGate_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

FightArea_FrontierGate_Text_PtNpc2_0:
	.string "The five facilities of the Battle\n"
	.string "Frontier are...\p"
	.string "Tower.\p"
	.string "Hall.\p"
	.string "Castle.\p"
	.string "Factory.\p"
	.string "And Arcade.\p"
	.string "How do you make an acronym out of\n"
	.string "that? Thcfa?\p"
	.string "Rearrange those letters, maybe?\n"
	.string "Fatch! Chaft!\p"
	.string "...Nope! Nothing works! Didn’t anyone\n"
	.string "think of this?!$"

FightArea_FrontierGate_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox FightArea_FrontierGate_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

FightArea_FrontierGate_Text_PtNpc3_0:
	.string "The moment that road opens, I’m going\n"
	.string "to be first in line!\p"
	.string "What kinds of Trainers will I see? What\n"
	.string "battles will I experience?$"

FightArea_FrontierGate_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox FightArea_FrontierGate_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

FightArea_FrontierGate_Text_PtNpc4_0:
	.string "Welcome! This is the gate to the\n"
	.string "Battle Frontier.\p"
	.string "I'm sorry, but the road is closed.\n"
	.string "Would you like to know why?$"

FightArea_FrontierGate_Text_PtNpc4_1:
	.string "The five facilities are all being\n"
	.string "rebuilt from the ground up.\p"
	.string "They promise us it will be worth the\n"
	.string "wait. They have promised that for\l"
	.string "quite a while now.$"

FightArea_FrontierGate_Text_PtNpc4_2:
	.string "We hope you enjoy your visit!$"

FightArea_FrontierGate_EventScript_PtNpc4::
	lock
	faceplayer
	msgbox FightArea_FrontierGate_Text_PtNpc4_0, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FightArea_FrontierGate_EventScript_PtNpc4_ExplainBattleCastle
	goto_if_eq VAR_RESULT, NO, FightArea_FrontierGate_EventScript_PtNpc4_EnjoyVisitBattleCastle
	release
	end

FightArea_FrontierGate_EventScript_PtNpc4_ExplainBattleCastle:
	msgbox FightArea_FrontierGate_Text_PtNpc4_1, MSGBOX_DEFAULT
	goto FightArea_FrontierGate_EventScript_PtNpc4_EnjoyVisitBattleCastle
	release
	end

FightArea_FrontierGate_EventScript_PtNpc4_EnjoyVisitBattleCastle:
	msgbox FightArea_FrontierGate_Text_PtNpc4_2, MSGBOX_DEFAULT
	goto FightArea_FrontierGate_EventScript_PtNpc4_AttendantBattleCastleEnd
	release
	end

FightArea_FrontierGate_EventScript_PtNpc4_AttendantBattleCastleEnd:
	release
	end

FightArea_FrontierGate_Text_PtNpc5:
	.string "Every facility is closed until further\n"
	.string "notice. We're very sorry!$"

FightArea_FrontierGate_EventScript_PtNpc5::
	msgbox FightArea_FrontierGate_Text_PtNpc5, MSGBOX_NPC
	end

FightArea_FrontierGate_Text_PtNpc6_0:
	.string "My dream is to battle Palmer of the\n"
	.string "Battle Tower.\p"
	.string "But with the Frontier closed, I can't\n"
	.string "even get near him... I’m heartbroken!$"

FightArea_FrontierGate_EventScript_PtNpc6::
	lock
	faceplayer
	msgbox FightArea_FrontierGate_Text_PtNpc6_0, MSGBOX_DEFAULT
	release
	end
