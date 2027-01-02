GoldenrodCity_TrainStation_MapScripts::
	.byte 0

GoldenrodCity_TrainStation_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_GoldenrodMagnetTrainStation_Text_GentlemanPresident, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_TrainStation_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_GoldenrodCity_TrainStation_Text_Boy, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_TrainStation_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_GoldenrodCity_TrainStation_Text_Psychic, MSGBOX_DEFAULT
	release
	end

Johto_GoldenrodMagnetTrainStation_Text_GentlemanPresident:
	.string "I'm the President.\p"
	.string "My dream was to build a train that\n"
	.string "is faster than any Pokémon.\p"
	.string "It really brings Johto much closer\n"
	.string "to Kanto.$"

Johto_GoldenrodCity_TrainStation_Text_Boy:
	.string "You brought the Magnet Train Pass,\n"
	.string "right?$"

Johto_GoldenrodCity_TrainStation_Text_Psychic:
	.string "I thought you had it!$"

