SkyPillar_Top_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, SkyPillar_Top_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, SkyPillar_Top_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SkyPillar_Top_OnWarp
	.byte 0

SkyPillar_Top_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, SkyPillar_Top_EventScript_TryRemoveRayquaza
	special AoL_HurricaneStart   @ test 171: the wind, if the storm's on
	end

SkyPillar_Top_EventScript_TryRemoveRayquaza::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

SkyPillar_Top_OnTransition:
	setvar VAR_TEMP_7, 1   @ test 171: the storm scene's triggers, off unless Rayquaza is waiting
	call AoL_EventScript_SkyPillarAdminsCheck
	call_if_lt VAR_SKY_PILLAR_STATE, 2, SkyPillar_Top_EventScript_SetCleanLayout
	call_if_ge VAR_SKY_PILLAR_STATE, 2, SkyPillar_Top_EventScript_TryShowRayquaza
	@ Weekend playtest fix (22 Dec): this game never plays Emerald's Sootopolis scene, so VAR_SKY_PILLAR_STATE stays 0
	@ and the post-tournament Rayquaza never showed. TryShowRayquaza checks World Champion, Groudon and Kyogre itself.
	call_if_lt VAR_SKY_PILLAR_STATE, 2, SkyPillar_Top_EventScript_TryShowRayquaza
	end

SkyPillar_Top_EventScript_SetCleanLayout::
	setmaplayoutindex LAYOUT_SKY_PILLAR_TOP_CLEAN
	setobjectmovementtype LOCALID_RAYQUAZA_SLEEPING, MOVEMENT_TYPE_FACE_DOWN
	return

SkyPillar_Top_EventScript_TryShowRayquaza::
	@ Age of Legends test 116 ( (design note)
	@ and bringing doexys to sky pillar", after the WORLD TOURNAMENT). GIOVANNI caught it on the open sea before.
	goto_if_unset FLAG_AOL_WORLD_CHAMPION, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_PWT_RAYQUAZA_DONE, Common_EventScript_NopReturn
	getcaughtmon SPECIES_GROUDON
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	getcaughtmon SPECIES_KYOGRE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	@ test 165: Deoxys now comes after Rayquaza, so Rayquaza only needs Groudon and Kyogre
	goto SkyPillar_Top_EventScript_ShowRayquaza
	return

SkyPillar_Top_EventScript_ShowRayquaza::
	@ test 171: it isn't sitting here now. The summit is in a hurricane, and Rayquaza
	@ comes out of it when you reach the top (AoL_EventScript_PWTRayquazaStorm, age_of_legends_t171.inc)
	setflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL
	setweather WEATHER_DOWNPOUR
	setvar VAR_TEMP_7, 0
	return

SkyPillar_Top_OnWarp:
	map_script_2 VAR_SKY_PILLAR_STATE, 0, SkyPillar_Top_EventScript_RayquazaFaceDown
	.2byte 0

SkyPillar_Top_EventScript_RayquazaFaceDown::
	turnobject LOCALID_RAYQUAZA_SLEEPING, DIR_SOUTH
	end

SkyPillar_Top_EventScript_Rayquaza::
	lockall
	call_if_set FLAG_AOL_WORLD_CHAMPION, AoL_EventScript_PWTRayquazaIntro
SkyPillar_Top_EventScript_RayquazaBattle::
	waitse
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_RAYQUAZA, 67
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SkyPillar_Top_EventScript_RayquazaJoins   @ test 138: beaten, it joins you (was SkyPillar_Top_EventScript_DefeatedRayquaza)
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SkyPillar_Top_EventScript_RanFromRayquaza
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, SkyPillar_Top_EventScript_RanFromRayquaza
	setflag FLAG_DEFEATED_RAYQUAZA
	setflag FLAG_AOL_PWT_RAYQUAZA_DONE
	releaseall
	end

SkyPillar_Top_EventScript_DefeatedRayquaza::
	setflag FLAG_DEFEATED_RAYQUAZA
	setflag FLAG_AOL_PWT_RAYQUAZA_DONE
	goto SkyPillar_Top_EventScript_DefeatedRayquaza2
	end

SkyPillar_Top_EventScript_RanFromRayquaza::
	setvar VAR_0x8004, SPECIES_RAYQUAZA
	goto SkyPillar_Top_EventScript_RanFromRayquaza2
	end

SkyPillar_Top_EventScript_DefeatedRayquaza2::
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

SkyPillar_Top_EventScript_RanFromRayquaza2::
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	call AoL_EventScript_PWTRayquazaHide   @ test 171
	fadescreenswapbuffers FADE_FROM_BLACK
	bufferspeciesname STR_VAR_1, VAR_0x8004
	msgbox gText_LegendaryFlewAway, MSGBOX_DEFAULT
	releaseall
	end

@ Rayquaza has unusual movement frames
@ See comments, or sAnimTable_Rayquaza
