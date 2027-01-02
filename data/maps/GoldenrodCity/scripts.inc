GoldenrodCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodCity_OnTransitionAoL
	map_script MAP_SCRIPT_ON_LOAD, GoldenrodCity_OnLoadAoL
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, GoldenrodCity_OnWarpAoL
	map_script MAP_SCRIPT_ON_FRAME_TABLE, GoldenrodCity_OnFrameAoL
	.byte 0

@ Age of Legends: the final war's cutaway. ARCEUS sends Judgment back down the ROCKET signal and the top of
@ the RADIO TOWER goes up (VAR_AOL_WAR_SCENE 9; see age_of_legends_war.inc).
@ test 103: ARCEUS's music carries on through the cutaway
GoldenrodCity_OnTransitionAoL:
	call_if_eq VAR_AOL_WAR_SCENE, 9, AoL_EventScript_WarGoldenrodMusic
	end

GoldenrodCity_OnWarpAoL:
	map_script_2 VAR_AOL_WAR_SCENE, 9, AoL_EventScript_WarGoldenrodHide
	.2byte 0

GoldenrodCity_OnFrameAoL:
	map_script_2 VAR_AOL_WAR_SCENE, 9, AoL_EventScript_WarGoldenrod
	.2byte 0

GoldenrodCity_EventScript_Sign1::
	msgbox Johto_GoldenrodCity_Text_RadioTowerSign, MSGBOX_SIGN
	end

GoldenrodCity_EventScript_Sign2::
	msgbox Johto_GoldenrodCity_Text_GameCornerSign, MSGBOX_SIGN
	end

GoldenrodCity_EventScript_Sign3::
	msgbox Johto_GoldenrodCity_Text_StationSign, MSGBOX_SIGN
	end

GoldenrodCity_EventScript_Sign4::
	msgbox Johto_GoldenrodCity_Text_UndergroundSouthSign, MSGBOX_SIGN
	end

GoldenrodCity_EventScript_Sign5::
	msgbox Johto_GoldenrodCity_Text_UndergroundSouthSign, MSGBOX_SIGN
	end

GoldenrodCity_EventScript_Sign6::
	msgbox Johto_GoldenrodCity_Text_BikeShopSign, MSGBOX_SIGN
	end

GoldenrodCity_EventScript_Sign7::
	msgbox Johto_GoldenrodCity_Text_GymSign, MSGBOX_SIGN
	end

GoldenrodCity_EventScript_Sign8::
	msgbox Johto_GoldenrodCity_Text_FlowerShopSign, MSGBOX_SIGN
	end

GoldenrodCity_EventScript_Sign9::
	msgbox Johto_GoldenrodCity_Text_DeptStoreSign, MSGBOX_SIGN
	end

GoldenrodCity_EventScript_Sign10::
	msgbox Johto_GoldenrodCity_Text_NameRaterSign, MSGBOX_SIGN
	end

GoldenrodCity_EventScript_Sign11::
	msgbox Johto_Text_EmptyTrashCan, MSGBOX_SIGN
	end

Johto_GoldenrodCity_Text_RadioTowerSign:
	.string "Goldenrod City Radio Tower$"

Johto_GoldenrodCity_Text_GameCornerSign:
	.string "Your Playground!\p"
	.string "Goldenrod City Game Corner$"

Johto_GoldenrodCity_Text_StationSign:
	.string "Goldenrod City Station$"

Johto_GoldenrodCity_Text_UndergroundSouthSign:
	.string "Underground Entrance$"

Johto_GoldenrodCity_Text_BikeShopSign:
	.string "The World is a Cycle Path!\n"
	.string "Bike Shop$"

Johto_GoldenrodCity_Text_GymSign:
	.string "Goldenrod City Pokémon Gym\n"
	.string "Leader: Whitney\p"
	.string "The Incredibly Pretty Girl!$"

Johto_GoldenrodCity_Text_FlowerShopSign:
	.string "Blooming Beautiful Flower Shop$"

Johto_GoldenrodCity_Text_DeptStoreSign:
	.string "Full Selection of Pokémon Goods!\p"
	.string "Goldenrod City Dept. Store$"

Johto_GoldenrodCity_Text_NameRaterSign:
	.string "Name Rater\p"
	.string "Get Your Pokémon Nicknames Rated$"

Johto_Text_EmptyTrashCan:
	.string "It's empty.$"


GoldenrodCity_OnLoadAoL:
	call AoL_EventScript_GRTowerOnLoad
	end
