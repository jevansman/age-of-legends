Gate_NationalPark_MapScripts::
	.byte 0

Gate_NationalPark_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_Route35NationalParkGate_Text_WeHoldContests, MSGBOX_DEFAULT
	release
	end

Gate_NationalPark_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_Route35NationalParkGate_Text_WeHoldContests, MSGBOX_DEFAULT
	release
	end

Gate_NationalPark_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_Route35NationalParkGate_Text_Rocker, MSGBOX_DEFAULT
	release
	end

Gate_NationalPark_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_Route35NationalParkGate_Text_YoungsterWonders, MSGBOX_DEFAULT
	release
	end

Gate_NationalPark_EventScript_Chat5::
	lock
	faceplayer
	msgbox Johto_Route35NationalParkGate_Text_BC2, MSGBOX_DEFAULT
	release
	end

Gate_NationalPark_EventScript_Chat6::
	lock
	faceplayer
	msgbox Johto_Route35NationalParkGate_Text_Beauty, MSGBOX_DEFAULT
	release
	end

Johto_Route35NationalParkGate_Text_WeHoldContests:
	.string "They've stopped the Bug-Catching\n"
	.string "Contest a while back.\p"
	.string "You can still catch every bug from it in\n"
	.string "the Park, though.$"

Johto_Route35NationalParkGate_Text_Rocker:
	.string "I love bird Pokémon! I found a\n"
	.string "Dark-type bird in the park\l"
	.string "last night!$"

Johto_Route35NationalParkGate_Text_YoungsterWonders:
	.string "I miss the Bug-Catching Contest.\p"
	.string "The bugs are all still in the Park,\n"
	.string "though!$"

Johto_Route35NationalParkGate_Text_BC2:
	.string "I caught a whopping Scyther!$"

Johto_Route35NationalParkGate_Text_Beauty:
	.string "He always wins these contests!$"

