LavenderTown_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LavenderTown_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LavenderTown_OnFrame_AgeOfLegends
	.byte 0

LavenderTown_OnFrame_AgeOfLegends:
	map_script_2 VAR_TEMP_5, 1, AoL_EventScript_RedSightings
	map_script_2 VAR_TEMP_6, 1, LavenderTown_EventScript_AoLFujiConfess
	.2byte 0

LavenderTown_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_LAVENDER_TOWN
	call AoL_EventScript_RedSightingsSetup
	call LavenderTown_EventScript_AoLFujiSetup
	setvar VAR_MAP_SCENE_S_S_ANNE_2F_CORRIDOR, 1
	setflag FLAG_HIDE_SS_ANNE_RIVAL
	end

LavenderTown_EventScript_LittleGirl::
	lock
	faceplayer
	msgbox LavenderTown_Text_DoYouBelieveInGhosts, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, LavenderTown_EventScript_LittleGirlBelieve
	msgbox LavenderTown_Text_JustImaginingWhiteHand
	release
	end

LavenderTown_EventScript_LittleGirlBelieve::
	msgbox LavenderTown_Text_SoThereAreBelievers
	release
	end

LavenderTown_EventScript_WorkerM::
	msgbox LavenderTown_Text_TownKnownAsMonGraveSite, MSGBOX_NPC
	end

LavenderTown_EventScript_Boy::
	msgbox LavenderTown_Text_GhostsAppearedInTower, MSGBOX_NPC
	end

LavenderTown_EventScript_TownSign::
	msgbox LavenderTown_Text_TownSign, MSGBOX_SIGN
	end

LavenderTown_EventScript_SilphScopeNotice::
	msgbox LavenderTown_Text_SilphScopeNotice, MSGBOX_SIGN
	end

LavenderTown_EventScript_VolunteerHouseSign::
	msgbox LavenderTown_Text_VolunteerPokemonHouse, MSGBOX_SIGN
	end

LavenderTown_EventScript_PokemonTowerSign::
	msgbox LavenderTown_Text_PokemonTowerSign, MSGBOX_SIGN
	end

LavenderTown_Text_DoYouBelieveInGhosts::
	.string "Do you believe in ghosts?$"

LavenderTown_Text_SoThereAreBelievers::
	.string "Really?\n"
	.string "So there are believers…$"

LavenderTown_Text_JustImaginingWhiteHand::
	.string "Hahaha, I guess not.\p"
	.string "That white hand on your shoulder…\n"
	.string "I'm just imagining it.$"

LavenderTown_Text_TownKnownAsMonGraveSite::
	.string "This town is known as the grave\n"
	.string "site of Pokémon.\p"
	.string "Memorial services are held in\n"
	.string "Pokémon Tower.$"

LavenderTown_Text_GhostsAppearedInTower::
	.string "Ghosts appeared in Pokémon Tower.\p"
	.string "I think they're the spirits of\n"
	.string "Pokémon that the Rockets killed.$"

LavenderTown_Text_TownSign::
	.string "Lavender Town\n"
	.string "The Noble Purple Town$"

LavenderTown_Text_SilphScopeNotice::
	.string "New Silph Scope!\n"
	.string "Make the Invisible Plain to See!\p"
	.string "Silph Co.$"

LavenderTown_Text_VolunteerPokemonHouse::
	.string "Lavender Volunteer\n"
	.string "Pokémon House$"

LavenderTown_Text_PokemonTowerSign::
	.string "Pokémon Tower\n"
	.string "Becalm the Spirits of Pokémon$"


@ Age of Legends test 118: MR. FUJI's confession plays by itself the next time you
@ walk into LAVENDER after the POKeMON MANSION (VAR_AOL_KANTO_STORY >= 3). He comes out of his house to you.
LavenderTown_EventScript_AoLFujiSetup::
	setflag FLAG_AOL_HIDE_LAVENDER_FUJI
	setvar VAR_TEMP_6, 0
	goto_if_set FLAG_AOL_FUJI_CONFESSED, LavenderTown_EventScript_AoLFujiSetupEnd
	goto_if_unset FLAG_GOT_POKE_FLUTE, LavenderTown_EventScript_AoLFujiSetupEnd
	goto_if_lt VAR_AOL_KANTO_STORY, 3, LavenderTown_EventScript_AoLFujiSetupEnd
	setvar VAR_TEMP_6, 1
LavenderTown_EventScript_AoLFujiSetupEnd:
	return

LavenderTown_EventScript_AoLFujiConfess::
	lockall
	setvar VAR_TEMP_6, 2
	delay 20
	opendoor 10, 11
	waitdooranim
	clearflag FLAG_AOL_HIDE_LAVENDER_FUJI
	addobject LOCALID_AOL_LAV_FUJI
	applymovement LOCALID_AOL_LAV_FUJI, Common_Movement_WalkDown
	waitmovement LOCALID_AOL_LAV_FUJI
	closedoor 10, 11
	waitdooranim
	msgbox LavenderTown_Text_AoLFujiWait, MSGBOX_DEFAULT
	closemessage
	sn_walktoplayer LOCALID_AOL_LAV_FUJI, SN_SPEED_NORMAL, 0, 0
	waitmovement LOCALID_AOL_LAV_FUJI
	sn_playerface LOCALID_AOL_LAV_FUJI, 1
	waitmovement OBJ_EVENT_ID_PLAYER
	playbgm MUS_RG_SLOW_PALLET, FALSE
	msgbox LavenderTown_VolunteerPokemonHouse_Text_AoLFujiConfess, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_AOL_FUJI_CONFESSED
	sn_walkto LOCALID_AOL_LAV_FUJI, 10, 12, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_AOL_LAV_FUJI
	opendoor 10, 11
	waitdooranim
	applymovement LOCALID_AOL_LAV_FUJI, Common_Movement_WalkUp
	waitmovement LOCALID_AOL_LAV_FUJI
	removeobject LOCALID_AOL_LAV_FUJI
	setflag FLAG_AOL_HIDE_LAVENDER_FUJI
	closedoor 10, 11
	waitdooranim
	fadedefaultbgm
	releaseall
	end

LavenderTown_Text_AoLFujiWait:
	.string "Mr. Fuji: {PLAYER}!\n"
	.string "Please, wait a moment!$"
