VioletCity_TrainerSchool_MapScripts::
	.byte 0

VioletCity_TrainerSchool_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_VioletCity_TrainerSchool_Text_GameboyKid1, MSGBOX_DEFAULT
	release
	end

VioletCity_TrainerSchool_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_VioletCity_TrainerSchool_Text_GameboyKid2, MSGBOX_DEFAULT
	release
	end

VioletCity_TrainerSchool_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_VioletCity_TrainerSchool_Text_Youngster2, MSGBOX_DEFAULT
	release
	end

VioletCity_TrainerSchool_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_VioletCity_TrainerSchool_Text_Youngster1, MSGBOX_DEFAULT
	release
	end

VioletCity_TrainerSchool_EventScript_Chat5::
	lock
	faceplayer
	msgbox Johto_VioletCity_TrainerSchool_Text_Teacher, MSGBOX_DEFAULT
	release
	end

VioletCity_TrainerSchool_EventScript_Chat6::
	lock
	faceplayer
	msgbox Johto_VioletCity_TrainerSchool_Text_Twin, MSGBOX_DEFAULT
	release
	end

VioletCity_TrainerSchool_EventScript_Sign7::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

VioletCity_TrainerSchool_EventScript_Sign8::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

Johto_VioletCity_TrainerSchool_Text_GameboyKid1:
	.string "Notable Pokémon available in an\n"
	.string "area can be seen in the overworld!\p"
	.string "But make sure to check routes\n"
	.string "by day and by night!$"

Johto_VioletCity_TrainerSchool_Text_GameboyKid2:
	.string "Berries in the Johto region are\n"
	.string "good for healing and making Balls.\p"
	.string "Berries in Kanto are good for\n"
	.string "reducing a Pokémon's stats.\p"
	.string "The Dojo in Kanto helps Pokémon\n"
	.string "perfect individual stats.$"

Johto_VioletCity_TrainerSchool_Text_Youngster2:
	.string "Be aware that your opponents\n"
	.string "now use teams with better type\l"
	.string "coverage, so expect a much\l"
	.string "more challenging journey ahead.$"

Johto_VioletCity_TrainerSchool_Text_Youngster1:
	.string "Pokémon previously thought to\n"
	.string "only evolve through trade can\p"
	.string "evolve with a Linking Cord.\p"
	.string "It works on Machoke, Graveler,\n"
	.string "Kadabra and Haunter.\p"
	.string "Items like the Metal Coat work\n"
	.string "the same way: use them straight\l"
	.string "from your Bag.$"

Johto_VioletCity_TrainerSchool_Text_Teacher:
	.string "Certain Pokémon start off weak and\n"
	.string "require much more EXP to become\l"
	.string "strong than others do.\p"
	.string "For example, Larvitar is quite weak\n"
	.string "but will eventually become a\l"
	.string "mighty Tyranitar, at the cost of\l"
	.string "much EXP.\p"
	.string "Only the most dedicated Trainers\n"
	.string "should attempt to train such a\l"
	.string "Pokémon.$"

Johto_VioletCity_TrainerSchool_Text_Twin:
	.string "Our teacher says the Exp. Share is the\n"
	.string "best study aid there is!\p"
	.string "Switch it on, and your whole team learns\n"
	.string "from every battle, even the Pokémon\l"
	.string "sitting it out.\p"
	.string "Switch it off, and only the ones that\n"
	.string "battle get stronger.\l"
	.string "That's good for training one up.\p"
	.string "I keep mine on. I'm way too impatient to\n"
	.string "train them one at a time!$"

