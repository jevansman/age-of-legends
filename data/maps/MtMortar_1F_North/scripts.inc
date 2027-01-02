MtMortar_1F_North_MapScripts::
	.byte 0

MtMortar_1F_North_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_MARKUS, Johto_MountMortar2_Text_SupernerdMarkusSeen, Johto_MountMortar2_Text_SupernerdMarkusBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MtMortar_1F_North_EventScript_Trainer1_Rematch
	msgbox Johto_MountMortar2_Text_SupernerdMarkusAfter, MSGBOX_AUTOCLOSE
	end

MtMortar_1F_North_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_MARKUS, Johto_MountMortar2_Text_SupernerdMarkusSeen, Johto_MountMortar2_Text_SupernerdMarkusBeaten
	msgbox Johto_MountMortar2_Text_SupernerdMarkusAfter, MSGBOX_AUTOCLOSE
	end

MtMortar_1F_North_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_MILLER, Johto_MountMortar2_Text_PokemaniacMillerSeen, Johto_MountMortar2_Text_PokemaniacMillerBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MtMortar_1F_North_EventScript_Trainer2_Rematch
	msgbox Johto_MountMortar2_Text_PokemaniacMillerAfter, MSGBOX_AUTOCLOSE
	end

MtMortar_1F_North_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_MILLER, Johto_MountMortar2_Text_PokemaniacMillerSeen, Johto_MountMortar2_Text_PokemaniacMillerBeaten
	msgbox Johto_MountMortar2_Text_PokemaniacMillerAfter, MSGBOX_AUTOCLOSE
	end

Johto_MountMortar2_Text_SupernerdMarkusAfter:
	.string "I came to explore Mt. Mortar,\n"
	.string "but I got separated from my\l"
	.string "partner…\p"
	.string "Did you run into a Trainer\n"
	.string "who uses a Seadra that knows\l"
	.string "Waterfall?$"

Johto_MountMortar2_Text_SupernerdMarkusSeen:
	.string "Hey! Hugh!$"

Johto_MountMortar2_Text_SupernerdMarkusBeaten:
	.string "I mistook you for someone\n"
	.string "else…$"

Johto_MountMortar2_Text_PokemaniacMillerAfter:
	.string "A while back, this karate dude\n"
	.string "wanted to battle.\p"
	.string "He was ridiculously good.\n"
	.string "He just thrashed us silly.\p"
	.string "He went in deeper saying it\n"
	.string "was for his training.\p"
	.string "I wonder how he is?$"

Johto_MountMortar2_Text_PokemaniacMillerSeen:
	.string "I'm not losing this time!$"

Johto_MountMortar2_Text_PokemaniacMillerBeaten:
	.string "I lost to some kid...?$"

