OlivineCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OlivineCity_OnTransition
	.byte 0

@ Test 122: the ECRUTEAK battle with ASH is cut, so saves waiting for it move on.
OlivineCity_OnTransition:
	call_if_eq VAR_AOL_ASH_JOHTO, 2, AoL_EventScript_AshSkipEcruteak
	call AoL_EventScript_SeaStorm  @ test 225
	end

OlivineCity_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_OlivineCity_Text_Sailor2, MSGBOX_DEFAULT
	release
	end

OlivineCity_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_OlivineCity_Text_Sailor1, MSGBOX_DEFAULT
	release
	end

OlivineCity_EventScript_Sign3::
	msgbox Johto_OlivineCity_Text_GymSign, MSGBOX_SIGN
	end

OlivineCity_EventScript_Sign4::
	msgbox Johto_OlivineCity_Text_LighthouseSign, MSGBOX_SIGN
	end

OlivineCity_EventScript_Sign5::
	msgbox Johto_OlivineCity_Text_PortSign, MSGBOX_SIGN
	end

OlivineCity_EventScript_Sign6::
	msgbox Johto_OlivineCity_Text_Sign, MSGBOX_SIGN
	end

OlivineCity_EventScript_Sign7::
	msgbox Johto_OlivineCity_Text_CafeSign, MSGBOX_SIGN
	end

Johto_OlivineCity_Text_Sailor2:
	.string "The league has Jasmine\n"
	.string "pegged as the sixth\l"
	.string "strongest Gym Leader!\p"
	.string "Hah! That's a load of crud.\p"
	.string "There's no way Pryce could\n"
	.string "hurt Jasmine's Steel-type\l"
	.string "Pokémon!\p"
	.string "Bureaucracy if you ask me.\p"
	.string "She's something to be feared,\n"
	.string "that's for sure!$"

Johto_OlivineCity_Text_Sailor1:
	.string "Dark roads are dangerous\n"
	.string "at night.\p"
	.string "But in the pitch-black of\n"
	.string "night, the sea is even more\l"
	.string "treacherous!\p"
	.string "Without the beacon of the\n"
	.string "Lighthouse to guide it,\l"
	.string "no ship can sail.$"

Johto_OlivineCity_Text_GymSign:
	.string "Olivine City Pokémon Gym\n"
	.string "Leader: Jasmine\p"
	.string "The Steel-Clad Defense Girl$"

Johto_OlivineCity_Text_LighthouseSign:
	.string "Olivine Lighthouse\n"
	.string "Also known as the Glitter\l"
	.string "Lighthouse$"

Johto_OlivineCity_Text_PortSign:
	.string "Olivine Port\n"
	.string "Fast Ship Pier$"

Johto_OlivineCity_Text_Sign:
	.string "Olivine City\p"
	.string "The Port Closest to Foreign Lands$"

Johto_OlivineCity_Text_CafeSign:
	.string "Olivine Café\n"
	.string "Where strong sailors enjoy hearty meals\l"
	.string "of strength$"

