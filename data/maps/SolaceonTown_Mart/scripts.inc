SolaceonTown_Mart_MapScripts::
	.byte 0

SolaceonTown_Mart_Text_PtNpc1_0:
	.string "I'm stocking up before I go into the\n"
	.string "ruins.\p"
	.string "It's easy to lose track of time in\n"
	.string "there.$"

SolaceonTown_Mart_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox SolaceonTown_Mart_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

SolaceonTown_Mart_Text_PtNpc2_0:
	.string "If you’re not totally happy with Repel,\n"
	.string "consider moving up to a Super Repel.$"

SolaceonTown_Mart_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox SolaceonTown_Mart_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end
