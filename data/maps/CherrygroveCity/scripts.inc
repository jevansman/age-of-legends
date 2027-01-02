CherrygroveCity_MapScripts::
	.byte 0

CherrygroveCity_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_CherrygroveCity_Text_YoungsterNoPokedex, MSGBOX_DEFAULT
	release
	end

CherrygroveCity_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_CherrygroveCity_Text_TeacherHaveMapCard, MSGBOX_DEFAULT
	release
	end

CherrygroveCity_EventScript_Sign3::
	msgbox Johto_CherrygroveCity_Text_CitySign, MSGBOX_SIGN
	end

Johto_CherrygroveCity_Text_YoungsterNoPokedex:
	.string "Mr. Pokémon's house is still\n"
	.string "farther up ahead.\p"
	.string "He's off travelling again, though.$"

Johto_CherrygroveCity_Text_TeacherHaveMapCard:
	.string "When you're with Pokémon,\n"
	.string "going anywhere is fun.$"

Johto_CherrygroveCity_Text_CitySign:
	.string "Cherrygrove City\p"
	.string "The City of Cute, Fragrant\n"
	.string "Flowers$"

