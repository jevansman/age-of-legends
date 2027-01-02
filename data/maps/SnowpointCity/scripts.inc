SnowpointCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SnowpointCity_OnTransitionSN
	.byte 0

SnowpointCity_Text_PtNpc1:
	.string "There is nothing exceptional here.\n"
	.string "That makes Snowpoint unique.\p"
	.string "There's nothing exceptional about me.\n"
	.string "That's what makes me stand out!$"

SnowpointCity_EventScript_PtSign1::
	msgbox SnowpointCity_Text_PtSign1, MSGBOX_SIGN
	end

SnowpointCity_Text_PtSign1:
	.string "Snowpoint City\p"
	.string "City of Snow$"

SnowpointCity_EventScript_PtSign2::
	msgbox SnowpointCity_Text_PtSign2, MSGBOX_SIGN
	end

SnowpointCity_Text_PtSign2:
	.string "Snowpoint City Pokémon Gym\n"
	.string "Leader: Candice\p"
	.string "The Diamond Dust Girl!$"

SnowpointCity_Text_PtNpc2_0:
	.string "Brrr... This snowbound town is always\n"
	.string "freezing cold.\p"
	.string "But the spirits of the Trainers and\n"
	.string "their Pokémon burn hot and bright.\p"
	.string "Especially the Gym Leader.$"

SnowpointCity_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox SnowpointCity_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

SnowpointCity_Text_PtNpc3_0:
	.string "Your scarf looks nice and warm. I wish I\n"
	.string "had one like it.$"

SnowpointCity_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox SnowpointCity_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

SnowpointCity_Text_PtNpc4:
	.string "Only the chosen may enter the\n"
	.string "Snowpoint Temple.\p"
	.string "I’m sorry, but you will have to leave.$"

SnowpointCity_EventScript_PtNpc4::
	msgbox SnowpointCity_Text_PtNpc4, MSGBOX_NPC
	end

SnowpointCity_Text_PtNpc5_0:
	.string "Candice is teaching me about Pokémon.\p"
	.string "She says I have to start by making\n"
	.string "friends with Pokémon.$"

SnowpointCity_EventScript_PtNpc5::
	lock
	faceplayer
	msgbox SnowpointCity_Text_PtNpc5_0, MSGBOX_DEFAULT
	release
	end

SnowpointCity_EventScript_FerrySailor::
	lock
	faceplayer
	@ Age of Legends: Snowpoint is a regional ferry port too.
	setvar VAR_0x8008, FR_REGION_SINNOH
	specialvar VAR_RESULT, FourRegions_AnyFerryDestinationOpen
	goto_if_eq VAR_RESULT, FALSE, SnowpointCity_EventScript_FerryLocal
	msgbox FourRegions_Text_AlsoRegionFerry, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FourRegions_EventScript_RegionFerry
SnowpointCity_EventScript_FerryLocal:
	@ Age of Legends test 109: the BATTLE ZONE is open as soon as you reach SNOWPOINT,
	@ before CANDICE (it used to wait for the League).
	msgbox SnowpointCity_Text_SailToBattleZone, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SnowpointCity_EventScript_FerryNo
	msgbox SnowpointCity_Text_LetsSetSail, MSGBOX_DEFAULT
	closemessage
	@ test 136 (play-test): you used to land facing the sea, so A brought up the Surf prompt
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	warp MAP_FIGHT_AREA, 19, 26
	waitstate
	release
	end

SnowpointCity_EventScript_FerryNo:
	msgbox SnowpointCity_Text_PtNpc1, MSGBOX_DEFAULT
	release
	end
SnowpointCity_Text_SailToBattleZone:
	.string "What is it? Do you want to sail to the\n"
	.string "Fight Area?$"

SnowpointCity_Text_LetsSetSail:
	.string "Aye, aye, then! Let’s set sail!$"

SnowpointCity_OnTransitionSN:
	call SnowpointCity_EventScript_SNVis_SNOW_CYNTHIA
	end

SnowpointCity_EventScript_SNVis_SNOW_CYNTHIA:
	setflag FLAG_SN_HIDE_SNOW_CYNTHIA
	@ Age of Legends test 111: no post-League send-off to the BATTLE ZONE (Platinum)
	goto SnowpointCity_EventScript_SNVis_SNOW_CYNTHIA_End
	goto_if_unset FLAG_SN_GAME_CLEAR, SnowpointCity_EventScript_SNVis_SNOW_CYNTHIA_End
	goto_if_set FLAG_SN_SNOWPOINT_CYNTHIA, SnowpointCity_EventScript_SNVis_SNOW_CYNTHIA_End
	clearflag FLAG_SN_HIDE_SNOW_CYNTHIA
SnowpointCity_EventScript_SNVis_SNOW_CYNTHIA_End:
	return

SnowpointCity_EventScript_SNTemple::
	goto_if_set FLAG_SN_TEMPLE_OPEN, SnowpointCity_EventScript_SNTemple_End
	lockall
	msgbox SnowpointCity_Text_PtNpc4, MSGBOX_DEFAULT
	goto_if_set FLAG_BADGE07_GET, SnowpointCity_EventScript_SNTemple_Candice
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
	end
SnowpointCity_EventScript_SNTemple_Candice:
	setflag FLAG_SN_TEMPLE_OPEN
	goto_if_set FLAG_SN_GAME_CLEAR, SnowpointCity_EventScript_SNTemple_Late   @ Steven isn't in there any more
	msgbox SnowpointCity_Text_SNCandice, MSGBOX_DEFAULT
	releaseall
	end
SnowpointCity_EventScript_SNTemple_Late:
	msgbox SnowpointCity_Text_SNCandiceLate, MSGBOX_DEFAULT
	releaseall
SnowpointCity_EventScript_SNTemple_End:
	end

SnowpointCity_Text_SNCandiceLate:
	.string "Candice: It’s OK! You can let that\n"
	.string "person in.$"

SnowpointCity_Text_SNCandice:
	.string "Candice: It’s OK! You can let that\n"
	.string "person in.\p"
	.string "A man called Steven asked\n"
	.string "me to send you along.\p"
	.string "He and his friends went into the\n"
	.string "temple to read the old carvings.\p"
	.string "Something about a giant that moved\n"
	.string "the continents… Brrr!$"

SnowpointCity_EventScript_SNCynthia::
	lock
	faceplayer
	msgbox SnowpointCity_Text_SNCyn1, MSGBOX_DEFAULT
	msgbox SnowpointCity_Text_SNCyn2, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SN_SNOWPOINT_CYNTHIA
	sn_walkto LOCALID_SN_SNOW_CYNTHIA, 16, 53, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_SN_SNOW_CYNTHIA
	removeobject LOCALID_SN_SNOW_CYNTHIA
	setflag FLAG_SN_HIDE_SNOW_CYNTHIA
	release
	end

SnowpointCity_Text_SNCyn1:
	.string "Cynthia: I thought you would come. I’m\n"
	.string "glad I waited for you!\p"
	.string "Cynthia: I think it’s good that our\n"
	.string "world is constantly changing.\p"
	.string "Of course, I don’t want it to become\n"
	.string "what only one person wants.\p"
	.string "A world like Cyrus envisions... No one\n"
	.string "would want that.\p"
	.string "The kind of world I want to see is\n"
	.string "where everyone can share their joy.\p"
	.string "Where Pokémon and the people around\n"
	.string "them can be happy for each other.\p"
	.string "I want the world to become a place\n"
	.string "where everyone is smiling.\p"
	.string "The world could be so much better if we\n"
	.string "all tried to make it that way.$"

SnowpointCity_Text_SNCyn2:
	.string "Cynthia: I want you to keep traveling\n"
	.string "to many far-off places.\p"
	.string "I want you to keep meeting all kinds of\n"
	.string "people and Pokémon.\p"
	.string "I came all the way here just so I could\n"
	.string "say that to you.\p"
	.string "Your horizons will expand again if you\n"
	.string "visit the Fight Area as well.\p"
	.string "I hope our paths cross again!$"

SnowpointCity_EventScript_SNPtSNOWPOINTNPCM::
	msgbox SnowpointCity_EventScript_SNPtSNOWPOINTNPCM_Text, MSGBOX_NPC
	end

SnowpointCity_EventScript_SNPtSNOWPOINTNPCM_Text:
	.string "Pokémon are said to have dragged\n"
	.string "Snowpoint City here.\p"
	.string "The Snowpoint Temple is their resting\n"
	.string "place, they say.\p"
	.string "I want to take a look around in the\n"
	.string "Snowpoint Temple.\p"
	.string "But only really tough Trainers are\n"
	.string "allowed inside.$"
