EcruteakCity_MapScripts::
	.byte 0

EcruteakCity_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_EcruteakCity_Text_Lass1, MSGBOX_DEFAULT
	release
	end

EcruteakCity_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_EcruteakCity_Text_Gramps2, MSGBOX_DEFAULT
	release
	end

EcruteakCity_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_EcruteakCity_Text_Gramps1, MSGBOX_DEFAULT
	release
	end

EcruteakCity_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_EcruteakCity_Text_Gramps3, MSGBOX_DEFAULT
	release
	end

EcruteakCity_EventScript_Chat5::
	lock
	faceplayer
	msgbox Johto_EcruteakCity_Text_Fisher, MSGBOX_DEFAULT
	release
	end

EcruteakCity_EventScript_Chat6::
	lock
	faceplayer
	msgbox Johto_EcruteakCity_Text_Lass2, MSGBOX_DEFAULT
	release
	end

EcruteakCity_EventScript_Chat7::
	lock
	faceplayer
	msgbox Johto_EcruteakCity_Text_Youngster, MSGBOX_DEFAULT
	release
	end

EcruteakCity_EventScript_Sign8::
	msgbox Johto_EcruteakCity_Text_GymSign, MSGBOX_SIGN
	end

EcruteakCity_EventScript_Sign9::
	msgbox Johto_EcruteakCity_Text_DanceTheaterSign, MSGBOX_SIGN
	end

EcruteakCity_EventScript_Sign10::
	msgbox Johto_EcruteakCity_Text_OfficeSign, MSGBOX_SIGN
	end

EcruteakCity_EventScript_Sign11::
	msgbox Johto_EcruteakCity_Text_BurnedTowerSign, MSGBOX_SIGN
	end

EcruteakCity_EventScript_Sign12::
	msgbox Johto_EcruteakCity_Text_Sign, MSGBOX_SIGN
	end

Johto_EcruteakCity_Text_Lass1:
	.string "I'm going to practice at the Dance\n"
	.string "Theater. Care to join me?$"

Johto_EcruteakCity_Text_Gramps2:
	.string "Ah, child. Have you learned to\n"
	.string "dance like the Kimono Girls?\p"
	.string "If you go to their Dance Theater,\n"
	.string "an odd old man will give you\l"
	.string "something nice, I hear.$"

Johto_EcruteakCity_Text_Gramps1:
	.string "Ecruteak used to have two towers:\n"
	.string "one each in the east and west.$"

Johto_EcruteakCity_Text_Gramps3:
	.string "In the distant past…\p"
	.string "This tower burned in a fire. Three\n"
	.string "nameless Pokémon perished in it.\p"
	.string "A rainbow-colored Pokémon descended\n"
	.string "from the sky and resurrected them…\p"
	.string "It's a legend that has been passed\n"
	.string "down by Ecruteak Gym Leaders.\p"
	.string "Me?\p"
	.string "I was a Trainer way back when.\n"
	.string "Hohoho!$"

Johto_EcruteakCity_Text_Fisher:
	.string "I heard a rumor about Olivine\n"
	.string "Lighthouse.\p"
	.string "The Pokémon that serves as the\n"
	.string "beacon fell ill. Sounds like they\l"
	.string "are in trouble.$"

Johto_EcruteakCity_Text_Lass2:
	.string "The tower that used to be here…\p"
	.string "My grandma told me it used to be\n"
	.string "much taller.\p"
	.string "I hear there are ghosts in it now.$"

Johto_EcruteakCity_Text_Youngster:
	.string "I hear Pokémon are rampaging at the\n"
	.string "Lake of Rage. I'd like to see that.$"

Johto_EcruteakCity_Text_GymSign:
	.string "Ecruteak City Pokémon Gym\n"
	.string "Leader: Morty\p"
	.string "The Mystic Seer of the Future$"

Johto_EcruteakCity_Text_DanceTheaterSign:
	.string "Ecruteak Dance Theater$"

Johto_EcruteakCity_Text_OfficeSign:
	.string "Barrier Station to Bell Tower\p"
	.string "No Trespassing by the Unworthy.$"

Johto_EcruteakCity_Text_BurnedTowerSign:
	.string "Burned Tower\p"
	.string "It was destroyed by a mysterious\n"
	.string "fire.\p"
	.string "Please stay away, as it is unsafe.$"

Johto_EcruteakCity_Text_Sign:
	.string "Ecruteak City\n"
	.string "A Historical City\p"
	.string "Where the Past Meets the Present$"

