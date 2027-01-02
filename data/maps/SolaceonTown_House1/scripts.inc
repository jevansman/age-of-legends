SolaceonTown_House1_MapScripts::
	.byte 0

SolaceonTown_House1_Text_PtNpc1:
	.string "I found a really shiny rock by the\n"
	.string "ruins!\p"
	.string "Mom says I can't bring any more home.\n"
	.string "I have forty.$"

SolaceonTown_House1_EventScript_PtNpc1::
	msgbox SolaceonTown_House1_Text_PtNpc1, MSGBOX_NPC
	end

SolaceonTown_House1_Text_PtNpc2:
	.string "The walls in the Solaceon Ruins are\n"
	.string "covered in strange letters.\p"
	.string "If you look at them for long enough,\n"
	.string "it feels like they look back.$"

SolaceonTown_House1_EventScript_PtNpc2::
	msgbox SolaceonTown_House1_Text_PtNpc2, MSGBOX_NPC
	end
