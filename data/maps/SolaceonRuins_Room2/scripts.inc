SolaceonRuins_Room2_MapScripts::
	.byte 0

SolaceonRuins_Room2_Text_PtNpc1:
	.string "They say Defog is in the deepest room.\p"
	.string "But I take one wrong staircase and I’m\n"
	.string "back at the start! Every time!$"

SolaceonRuins_Room2_Text_PtNpc1Found:
	.string "You found Defog? How did you get all\n"
	.string "the way down there?\p"
	.string "I’ve been in this room since breakfast.$"

SolaceonRuins_Room2_EventScript_PtNpc1::
	lock
	faceplayer
	goto_if_set FLAG_ITEM_SOLACEONRUINS_ROOM7_HM05, SolaceonRuins_Room2_EventScript_PtNpc1Found
	msgbox SolaceonRuins_Room2_Text_PtNpc1, MSGBOX_DEFAULT
	release
	end

SolaceonRuins_Room2_EventScript_PtNpc1Found:
	msgbox SolaceonRuins_Room2_Text_PtNpc1Found, MSGBOX_DEFAULT
	release
	end
