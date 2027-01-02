OlivineCity_PortInside_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, OlivineCity_PortInside_OnFrame_AgeOfLegends
	.byte 0

@ Four Regions: Johto's ferry to the other regions.
OlivineCity_PortInside_EventScript_FerrySailor::
	lock
	faceplayer
	setvar VAR_0x8008, FR_REGION_JOHTO
	goto FourRegions_EventScript_RegionFerry
	end

OlivineCity_PortInside_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_OlivinePort_Text_Youngster, MSGBOX_DEFAULT
	release
	end

OlivineCity_PortInside_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_OlivinePort_Text_CooltrainerF, MSGBOX_DEFAULT
	release
	end

OlivineCity_PortInside_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_OlivinePort_Text_FishingGuru2, MSGBOX_DEFAULT
	release
	end

OlivineCity_PortInside_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_OlivinePort_Text_FishingGuru1, MSGBOX_DEFAULT
	release
	end

Johto_OlivinePort_Text_Youngster:
	.string "S.S. Aqua uses jets to skim\n"
	.string "over the waves!$"

Johto_OlivinePort_Text_CooltrainerF:
	.string "There are lots of Pokémon in Kanto.\p"
	.string "I wish I could go…$"

Johto_OlivinePort_Text_FishingGuru2:
	.string "How many Rods do you have?\p"
	.string "Different Rods catch different\n"
	.string "Pokémon.$"

Johto_OlivinePort_Text_FishingGuru1:
	.string "Shellder are easy to catch here.\p"
	.string "They're kind of rare elsewhere.$"


@ Age of Legends: the professor meets you off the ship on your first trip here.
OlivineCity_PortInside_OnFrame_AgeOfLegends:
	map_script_2 VAR_FR_ARRIVAL_SCENE, FR_REGION_JOHTO, FourRegions_EventScript_ArrivalJohto
	.2byte 0
