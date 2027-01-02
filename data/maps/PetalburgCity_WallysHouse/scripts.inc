PetalburgCity_WallysHouse_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PetalburgCity_WallysHouse_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PetalburgCity_WallysHouse_OnWarp
	.byte 0

PetalburgCity_WallysHouse_OnWarp:
	map_script_2 VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_WallysHouse_EventScript_PlayerWallysDadFaceEachOther
	.2byte 0

PetalburgCity_WallysHouse_EventScript_PlayerWallysDadFaceEachOther::
	turnobject LOCALID_PLAYER, DIR_EAST
	turnobject LOCALID_WALLYS_HOUSE_WALLYS_DAD, DIR_WEST
	end

PetalburgCity_WallysHouse_OnFrame:
	map_script_2 VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_WallysHouse_EventScript_GiveHMSurf
	.2byte 0

PetalburgCity_WallysHouse_EventScript_GiveHMSurf::
	lockall
	msgbox PetalburgCity_WallysHouse_Text_PleaseExcuseUs, MSGBOX_DEFAULT
@ Age of Legends test 131: one copy of each HM in the whole game, so this one gives a TM instead
	giveitem ITEM_TM_RETURN
	setflag FLAG_RECEIVED_HM_SURF
	msgbox PetalburgCity_WallysHouse_Text_SurfGoAllSortsOfPlaces, MSGBOX_DEFAULT
	setvar VAR_PETALBURG_CITY_STATE, 5
	releaseall
	end

PetalburgCity_WallysHouse_EventScript_WallysDad::
	@ Age of Legends test 113: just a couple who live in PETALBURG.
	msgbox PetalburgCity_WallysHouse_Text_AoLDad, MSGBOX_NPC
	end

PetalburgCity_WallysHouse_EventScript_WallysMom::
	msgbox PetalburgCity_WallysHouse_Text_AoLMom, MSGBOX_NPC
	end

PetalburgCity_WallysHouse_Text_AoLDad:
	.string "We moved to Petalburg for the peace\n"
	.string "and quiet.\p"
	.string "Then Norman opened his Gym up the\n"
	.string "road. So much for the quiet!$"

PetalburgCity_WallysHouse_Text_AoLMom:
	.string "Trainers come from all over Hoenn to\n"
	.string "take on Norman.\p"
	.string "He doesn't go easy on anyone.$"

PetalburgCity_WallysHouse_Text_PleaseExcuseUs:
	.string "{PLAYER}{KUN}! Please excuse us for\n"
	.string "dragging you here this way.\p"
	.string "But our Wally's become very healthy\n"
	.string "since he went to Verdanturf Town.\p"
	.string "We owe it all to you!\p"
	.string "When Wally left town, you helped\n"
	.string "him catch a Pokémon, right?\p"
	.string "I think that made Wally really\n"
	.string "happy.\p"
	.string "Actually, not just Wally.\n"
	.string "It made me, his father, happy too.\p"
	.string "Happy that he's gained such a great\n"
	.string "friend as you.\p"
	.string "This isn't a bribe or anything, but\n"
	.string "I'd really like you to have this.$"

PetalburgCity_WallysHouse_Text_SurfGoAllSortsOfPlaces:
	.string "Return gets stronger the closer you\n"
	.string "and your Pokémon become.$"

