Route219_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route219_OnFrame_AgeOfLegends
	.byte 0

Route219_EventScript_Trenton::
	trainerbattle_single TRAINER_ANGELICA, Route219_Text_TrentonIntro, Route219_Text_TrentonDefeat
	msgbox Route219_Text_TrentonPost, MSGBOX_AUTOCLOSE
	end

Route219_Text_TrentonIntro:
	.string "I love my inflatable tube. So I admire\n"
	.string "jellyfish Pokémon!$"

Route219_Text_TrentonDefeat:
	.string "I'm drifting away...$"

Route219_Text_TrentonPost:
	.string "I wish Professor Rowan would give me\n"
	.string "a Pokédex.\p"
	.string "But that old guy looks kind of scary.$"

Route219_EventScript_Mariel::
	trainerbattle_single TRAINER_BEVERLY, Route219_Text_MarielIntro, Route219_Text_MarielDefeat
	msgbox Route219_Text_MarielPost, MSGBOX_AUTOCLOSE
	end

Route219_Text_MarielIntro:
	.string "I can't swim without my inflatable\n"
	.string "tube. But my Pokémon might be strong!$"

Route219_Text_MarielDefeat:
	.string "They weren't tough, my Pokémon...$"

Route219_Text_MarielPost:
	.string "My mommy said that Professor Rowan is\n"
	.string "really kindhearted.$"

Route219_EventScript_PtSign1::
	msgbox Route219_Text_PtSign1, MSGBOX_SIGN
	end

Route219_Text_PtSign1:
	.string "Route 219\p"
	.string "Sandgem Beach$"

@ Age of Legends: Sandgem's southern dock (master script S01). Ships from
@ the other regions arrive here, below Sandgem Town.
Route219_EventScript_FerrySailor::
	lock
	faceplayer
	setvar VAR_0x8008, FR_REGION_SINNOH
	goto FourRegions_EventScript_RegionFerry
	end

@ Age of Legends: the professor meets you off the ship on your first trip here.
Route219_OnFrame_AgeOfLegends:
	map_script_2 VAR_FR_ARRIVAL_SCENE, FR_REGION_SINNOH, FourRegions_EventScript_ArrivalSinnoh
	.2byte 0
