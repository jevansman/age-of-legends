LakeAcuity_Cavern_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LakeAcuity_Cavern_OnTransitionSN
	.byte 0

LakeAcuity_Cavern_OnTransitionSN:
	call LakeAcuity_Cavern_EventScript_SNVis_UXIE
	call AoL_EventScript_LakeAcuityCaveSetup  @ Chapter 4 replay: JUPITER, MEWTWO and UXIE's scene is in here now
	end

LakeAcuity_Cavern_EventScript_SNVis_UXIE:
	setflag FLAG_SN_HIDE_UXIE
	@ Age of Legends test 108: the cavern is empty until the war is over (the lake trio are
	@ at SPEAR PILLAR in MEWTWO's grip). Capture scenes for each lake are to come.
	@ Age of Legends test 115: only after the WORLD TOURNAMENT, holding its relic
	goto_if_unset FLAG_AOL_WORLD_CHAMPION, LakeAcuity_Cavern_EventScript_SNVis_UXIE_End
	goto_if_unset FLAG_AOL_LAKES_TOLD, LakeAcuity_Cavern_EventScript_SNVis_UXIE_End   @ test 165: after Rowan's call
	goto_if_set FLAG_SN_DONE_UXIE, LakeAcuity_Cavern_EventScript_SNVis_UXIE_End
	clearflag FLAG_SN_HIDE_UXIE
LakeAcuity_Cavern_EventScript_SNVis_UXIE_End:
	return

LakeAcuity_Cavern_EventScript_SNUXIE::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_UXIE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_UXIE, 70, ITEM_GRISEOUS_ORB
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, LakeAcuity_Cavern_EventScript_UxieJoins   @ test 139: beaten, it joins you
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, LakeAcuity_Cavern_EventScript_SNUXIE_Ran
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, LakeAcuity_Cavern_EventScript_SNUXIE_Ran
	setflag FLAG_SN_DONE_UXIE
	setflag FLAG_SN_HIDE_UXIE
	goto Common_EventScript_RemoveStaticPokemon
	end

LakeAcuity_Cavern_EventScript_SNUXIE_Ran:
	setvar VAR_0x8004, SPECIES_UXIE
	goto Common_EventScript_LegendaryFlewAway
	end
