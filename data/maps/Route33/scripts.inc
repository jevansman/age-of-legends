Route33_MapScripts::
	.byte 0

Route33_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_ANTHONY, Johto_Route33_Text_HikerAnthony2Seen, Johto_Route33_Text_HikerAnthony2Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route33_EventScript_Trainer1_Rematch
	msgbox Johto_Route33_Text_HikerAnthony2After, MSGBOX_AUTOCLOSE
	end

Route33_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_ANTHONY, Johto_Route33_Text_HikerAnthony2Seen, Johto_Route33_Text_HikerAnthony2Beaten
	msgbox Johto_Route33_Text_HikerAnthony2After, MSGBOX_AUTOCLOSE
	end

Route33_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_Route33_Text_Lass, MSGBOX_DEFAULT
	release
	end

Johto_Route33_Text_HikerAnthony2After:
	.string "We Hikers are at our best\n"
	.string "in the mountains.$"

Johto_Route33_Text_HikerAnthony2Seen:
	.string "I came through the tunnel,\n"
	.string "but I still have plenty\l"
	.string "of energy left.$"

Johto_Route33_Text_HikerAnthony2Beaten:
	.string "Whoa! You've got more zip\n"
	.string "than me!$"

Johto_Route33_Text_Lass:
	.string "Pant, pant…\p"
	.string "That cave was bigger than\n"
	.string "I'd expected.\p"
	.string "I got too tired exploring\n"
	.string "for Marill, so I came outside.$"

