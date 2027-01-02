MtMortar_2F_MapScripts::
	.byte 0

MtMortar_2F_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_HUGH, Johto_MtMortar_2F_Text_SupernerdHughSeen, Johto_MtMortar_2F_Text_SupernerdHughBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MtMortar_2F_EventScript_Trainer1_Rematch
	msgbox Johto_MtMortar_2F_Text_SupernerdHughAfter, MSGBOX_AUTOCLOSE
	end

MtMortar_2F_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_HUGH, Johto_MtMortar_2F_Text_SupernerdHughSeen, Johto_MtMortar_2F_Text_SupernerdHughBeaten
	msgbox Johto_MtMortar_2F_Text_SupernerdHughAfter, MSGBOX_AUTOCLOSE
	end

Johto_MtMortar_2F_Text_SupernerdHughAfter:
	.string "I'm investigating Mt. Mortar,\n"
	.string "but my pal's gone Awol.\p"
	.string "Have you seen a Trainer who\n"
	.string "has a Slowpoke that can use\l"
	.string "Strength?$"

Johto_MtMortar_2F_Text_SupernerdHughSeen:
	.string "Yo! Markus!$"

Johto_MtMortar_2F_Text_SupernerdHughBeaten:
	.string "Sorry, my mistake.\n"
	.string "I misjudged you.$"

