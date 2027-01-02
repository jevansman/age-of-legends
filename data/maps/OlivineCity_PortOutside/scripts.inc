OlivineCity_PortOutside_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AoL_OnTransition_SeaStorm  @ test 225
	.byte 0

OlivineCity_PortOutside_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_OlivineCity_PortOutside_Text_PortFisherman1, MSGBOX_DEFAULT
	release
	end

OlivineCity_PortOutside_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_OlivineCity_PortOutside_Text_Fisherman2, MSGBOX_DEFAULT
	release
	end

Johto_OlivineCity_PortOutside_Text_PortFisherman1:
	.string "Fast Ship S.S. Aqua used to sail to\n"
	.string "Kanto on Mondays and Fridays. But\l"
	.string "now, it sails almost constantly!$"

Johto_OlivineCity_PortOutside_Text_Fisherman2:
	.string "Aw yeah, I'm fishin'.$"

