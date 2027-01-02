LakeValor_Cavern_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LakeValor_Cavern_OnTransitionSN
	.byte 0

LakeValor_Cavern_OnTransitionSN:
	call LakeValor_Cavern_EventScript_SNExitWarp
	call LakeValor_Cavern_EventScript_SNVis_AZELF
	call AoL_EventScript_LakeValorCaveSetup  @ Chapter 4 replay: SATURN, MEWTWO and AZELF's scene is in here now
	end

LakeValor_Cavern_EventScript_SNVis_AZELF:
	setflag FLAG_SN_HIDE_AZELF
	@ Age of Legends test 108: the cavern is empty until the war is over (the lake trio are
	@ at SPEAR PILLAR in MEWTWO's grip). Capture scenes for each lake are to come.
	@ Age of Legends test 115: only after the WORLD TOURNAMENT, holding its relic
	goto_if_unset FLAG_AOL_WORLD_CHAMPION, LakeValor_Cavern_EventScript_SNVis_AZELF_End
	goto_if_unset FLAG_AOL_LAKES_TOLD, LakeValor_Cavern_EventScript_SNVis_AZELF_End   @ test 165: after Rowan's call
	goto_if_set FLAG_SN_DONE_AZELF, LakeValor_Cavern_EventScript_SNVis_AZELF_End
	clearflag FLAG_SN_HIDE_AZELF
LakeValor_Cavern_EventScript_SNVis_AZELF_End:
	return

LakeValor_Cavern_EventScript_SNAZELF::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_AZELF, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_AZELF, 70, ITEM_ADAMANT_CRYSTAL
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, LakeValor_Cavern_EventScript_AzelfJoins   @ test 139: beaten, it joins you
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, LakeValor_Cavern_EventScript_SNAZELF_Ran
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, LakeValor_Cavern_EventScript_SNAZELF_Ran
	setflag FLAG_SN_DONE_AZELF
	setflag FLAG_SN_HIDE_AZELF
	goto Common_EventScript_RemoveStaticPokemon
	end

LakeValor_Cavern_EventScript_SNAZELF_Ran:
	setvar VAR_0x8004, SPECIES_AZELF
	goto Common_EventScript_LegendaryFlewAway
	end

LakeValor_Cavern_EventScript_SNExitWarp:
	goto LakeValor_Cavern_EventScript_SNExitNormal
	goto_if_eq VAR_SINNOH_STORY, 31, LakeValor_Cavern_EventScript_SNExitDrained
LakeValor_Cavern_EventScript_SNExitNormal:
	setdynamicwarp MAP_LAKE_VALOR, 2
	return
LakeValor_Cavern_EventScript_SNExitDrained:
	setdynamicwarp MAP_LAKE_VALOR_DRAINED, 1
	return
