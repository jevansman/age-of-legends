CianwoodHouse2_MapScripts::
	.byte 0

CianwoodHouse2_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_CianwoodCity_Text_LugiaHouseTwin, MSGBOX_DEFAULT
	release
	end

CianwoodHouse2_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_CianwoodCity_Text_LugiaHouseTeacher, MSGBOX_DEFAULT
	release
	end

CianwoodHouse2_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_CianwoodCity_Text_LugiaHouseLass, MSGBOX_DEFAULT
	release
	end

Johto_CianwoodCity_Text_LugiaHouseTwin:
	.string "I've heard that the whirlpools\n"
	.string "around the islands are caused by\l"
	.string "the sea creature.\p"
	.string "You might need a special move\n"
	.string "to get past them.$"

Johto_CianwoodCity_Text_LugiaHouseTeacher:
	.string "You came from Olivine?\p"
	.string "Do you remember the four islands along\n"
	.string "the way?\p"
	.string "I heard that a mythical sea creature is\n"
	.string "hiding in them.$"

Johto_CianwoodCity_Text_LugiaHouseLass:
	.string "I heard that you can only see it\n"
	.string "if you have a Silver Wing.\p"
	.string "It must have the same scent as\n"
	.string "the creature.$"

