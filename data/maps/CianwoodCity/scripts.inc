CianwoodCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AoL_OnTransition_SeaStorm  @ test 225
	.byte 0

CianwoodCity_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_CianwoodCity_Text_PokefanM, MSGBOX_DEFAULT
	release
	end

CianwoodCity_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_CianwoodCity_Text_Youngster, MSGBOX_DEFAULT
	release
	end

CianwoodCity_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_CianwoodCity_Text_Lass, MSGBOX_DEFAULT
	release
	end

CianwoodCity_EventScript_Sign4::
	msgbox Johto_CianwoodCity_Text_Sign, MSGBOX_SIGN
	end

CianwoodCity_EventScript_Sign5::
	msgbox Johto_CianwoodCity_Text_PharmacySign, MSGBOX_SIGN
	end

CianwoodCity_EventScript_Sign6::
	msgbox Johto_CianwoodCity_Text_GymSign, MSGBOX_SIGN
	end

CianwoodCity_EventScript_Sign7::
	msgbox Johto_CianwoodCity_Text_Safari, MSGBOX_SIGN
	end

Johto_CianwoodCity_Text_PokefanM:
	.string "Boulders to the north of town can\n"
	.string "be crushed.\p"
	.string "They may be hiding something.\p"
	.string "Your Pokémon could use Rock Smash\n"
	.string "to break them.$"

Johto_CianwoodCity_Text_Youngster:
	.string "If you use Fly, you can get back\n"
	.string "to Olivine instantly.$"

Johto_CianwoodCity_Text_Lass:
	.string "Chuck, the Gym Leader, spars with his\n"
	.string "Fighting-type Pokémon.$"

Johto_CianwoodCity_Text_Sign:
	.string "Cianwood City\p"
	.string "A Port Surrounded by Rough Seas$"

Johto_CianwoodCity_Text_PharmacySign:
	.string "500 Years of Tradition\p"
	.string "Cianwood City Pharmacy\p"
	.string "We Await Your Medicinal Queries$"

Johto_CianwoodCity_Text_GymSign:
	.string "Cianwood City Pokémon Gym\p"
	.string "Leader: Chuck\p"
	.string "His Roaring Fists Do the Talking$"

Johto_CianwoodCity_Text_Safari:
	.string "Cliff Edge Cave\n"
	.string "Road to the Safari Zone.$"

