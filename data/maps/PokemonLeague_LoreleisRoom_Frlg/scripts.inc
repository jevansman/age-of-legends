PokemonLeague_LoreleisRoom_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, PokemonLeague_LoreleisRoom_OnResume
	map_script MAP_SCRIPT_ON_LOAD, PokemonLeague_LoreleisRoom_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, PokemonLeague_LoreleisRoom_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PokemonLeague_LoreleisRoom_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PokemonLeague_LoreleisRoom_OnFrame
	.byte 0

PokemonLeague_LoreleisRoom_OnResume::
	setvar VAR_0x8004, 0
	call PokemonLeague_EventScript_DoLightingEffect
	end

PokemonLeague_LoreleisRoom_OnLoad::
	call_if_set FLAG_DEFEATED_LORELEI, PokemonLeague_LoreleisRoom_EventScript_SetDoorOpen
	call_if_eq VAR_MAP_SCENE_POKEMON_LEAGUE, 1, PokemonLeague_LoreleisRoom_EventScript_CloseEntry
	end

PokemonLeague_LoreleisRoom_EventScript_CloseEntry::
	call PokemonLeague_EventScript_CloseEntry
	return

PokemonLeague_LoreleisRoom_EventScript_SetDoorOpen::
	call PokemonLeague_EventScript_SetDoorOpen
	return

PokemonLeague_LoreleisRoom_OnTransition::
	call AoL_EventScript_KantoE4Gfx_Loreleis
	setworldmapflag FLAG_WORLD_MAP_POKEMON_LEAGUE_LORELEIS_ROOM
	end

PokemonLeague_LoreleisRoom_OnWarp::
	map_script_2 VAR_TEMP_1, 0, PokemonLeague_LoreleisRoom_EventScript_TurnPlayerNorth
	.2byte 0

PokemonLeague_LoreleisRoom_EventScript_TurnPlayerNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

PokemonLeague_LoreleisRoom_OnFrame::
	map_script_2 VAR_MAP_SCENE_POKEMON_LEAGUE, 0, PokemonLeague_LoreleisRoom_EventScript_EnterRoom
	.2byte 0

PokemonLeague_LoreleisRoom_EventScript_EnterRoom::
	lockall
	@ Age of Legends: once you're Kanto's Champion you can't
	@ challenge Kanto's League again until you've beaten Johto's.
	specialvar VAR_RESULT, FourRegions_IsKantoChampionDefeated
	goto_if_eq VAR_RESULT, FALSE, PokemonLeague_LoreleisRoom_EventScript_EnterRoomOk
	@ One shared League: it reopens as Johto's (HeartGold set) once you hold Johto's eight badges.
	goto_if_set FLAG_JOHTO_BADGE08_GET, PokemonLeague_LoreleisRoom_EventScript_JohtoTowerCheck
	msgbox AoL_Text_KantoLeagueClosed, MSGBOX_DEFAULT
	closemessage
	warp MAP_INDIGO_PLATEAU_POKEMON_CENTER_1F, 4, 2
	waitstate
	releaseall
	end

@ Age of Legends test 137: the Embedded Tower (Route 47, Oak's call after the 7th Johto badge) is
@ required. Until it's done (VAR_AOL_JOHTO_STORY 1) the new Elite Four "isn't ready yet".
PokemonLeague_LoreleisRoom_EventScript_JohtoTowerCheck:
	goto_if_set FLAG_JOHTO_CHAMPION_DEFEATED, PokemonLeague_LoreleisRoom_EventScript_EnterRoomOk
	goto_if_ge VAR_AOL_JOHTO_STORY, 2, PokemonLeague_LoreleisRoom_EventScript_EnterRoomOk   @ test 180: the Bell Tower too (was 1)
	msgbox AoL_Text_JohtoLeagueNotReady, MSGBOX_DEFAULT
	closemessage
	warp MAP_INDIGO_PLATEAU_POKEMON_CENTER_1F, 4, 2
	waitstate
	releaseall
	end

AoL_Text_JohtoLeagueNotReady:
	.string "A voice comes over the speaker.\p"
	.string "“The new Elite Four isn't ready yet.\n"
	.string "Come back soon.”$"

PokemonLeague_LoreleisRoom_EventScript_EnterRoomOk:
	call PokemonLeague_EventScript_EnterRoom
	setvar VAR_MAP_SCENE_POKEMON_LEAGUE, 1
	releaseall
	end

PokemonLeague_LoreleisRoom_EventScript_Lorelei::
	lock
	faceplayer
	goto_if_set FLAG_AOL_KANTO_NEW_ERA, AoL_EventScript_KantoE4_WILL
	famechecker FAMECHECKER_LORELEI, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005
	goto_if_set FLAG_DEFEATED_LORELEI, PokemonLeague_LoreleisRoom_EventScript_PostBattle
	famechecker FAMECHECKER_LORELEI, 0
	famechecker FAMECHECKER_LORELEI, 1
	call_if_unset FLAG_IS_CHAMPION, PokemonLeague_LoreleisRoom_EventScript_Intro
	call_if_set FLAG_IS_CHAMPION, PokemonLeague_LoreleisRoom_EventScript_RematchIntro
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	call_if_unset FLAG_IS_CHAMPION, PokemonLeague_LoreleisRoom_EventScript_Battle
	call_if_set FLAG_IS_CHAMPION, PokemonLeague_LoreleisRoom_EventScript_Rematch
	clearflag FLAG_TEMP_5
	goto PokemonLeague_LoreleisRoom_EventScript_DefeatedLorelei
	end

PokemonLeague_LoreleisRoom_EventScript_Intro::
	msgbox PokemonLeague_LoreleisRoom_Text_Intro
	return

PokemonLeague_LoreleisRoom_EventScript_RematchIntro::
	msgbox PokemonLeague_LoreleisRoom_Text_RematchIntro
	return

PokemonLeague_LoreleisRoom_EventScript_Battle::
	trainerbattle_no_intro TRAINER_ELITE_FOUR_LORELEI, PokemonLeague_LoreleisRoom_Text_Defeat
	return

PokemonLeague_LoreleisRoom_EventScript_Rematch::
	trainerbattle_no_intro TRAINER_ELITE_FOUR_LORELEI_2, PokemonLeague_LoreleisRoom_Text_Defeat
	return

PokemonLeague_LoreleisRoom_EventScript_PostBattle::
	msgbox PokemonLeague_LoreleisRoom_Text_PostBattle
	release
	end

PokemonLeague_LoreleisRoom_EventScript_DefeatedLorelei::
	setflag FLAG_DEFEATED_LORELEI
	call PokemonLeague_EventScript_OpenDoor
	msgbox PokemonLeague_LoreleisRoom_Text_PostBattle
	release
	end

PokemonLeague_LoreleisRoom_Text_Intro::
	.string "Welcome to the Pokémon League.\p"
	.string "I am Lorelei of the Elite Four.\p"
	.string "No one can best me when it comes\n"
	.string "to icy Pokémon.\p"
	.string "Freezing moves are powerful.\p"
	.string "Your Pokémon will be at my mercy\n"
	.string "when they are frozen solid.\p"
	.string "Hahaha!\n"
	.string "Are you ready?{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

PokemonLeague_LoreleisRoom_Text_RematchIntro::
	.string "Welcome to the Pokémon League.\p"
	.string "I, Lorelei of the Elite Four,\n"
	.string "have returned!\p"
	.string "You know how it goes.\n"
	.string "No one can best me when it comes\l"
	.string "to icy Pokémon.\p"
	.string "Freezing moves are powerful.\p"
	.string "Your Pokémon will be at my mercy\n"
	.string "when they are frozen solid.\p"
	.string "Hahaha!\n"
	.string "Are you ready?{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

PokemonLeague_LoreleisRoom_Text_Defeat::
	.string "…Things shouldn't be this way!$"

PokemonLeague_LoreleisRoom_Text_PostBattle::
	.string "You're better than I thought.\n"
	.string "Go on ahead.\p"
	.string "You only got a taste of the\n"
	.string "Pokémon League's power.$"

