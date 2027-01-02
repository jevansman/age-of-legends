LakeVerity_Cavern_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LakeVerity_Cavern_OnTransitionSN
	.byte 0

LakeVerity_Cavern_OnTransitionSN:
	call LakeVerity_Cavern_EventScript_SNVis_MESPRIT
	call AoL_EventScript_LakeVerityCaveSetup  @ Chapter 4 replay: MARS, MEWTWO and MESPRIT's scene is in here now
	end

LakeVerity_Cavern_EventScript_SNVis_MESPRIT:
	setflag FLAG_SN_HIDE_MESPRIT
	@ Age of Legends test 108: the cavern is empty until the war is over (the lake trio are
	@ at SPEAR PILLAR in MEWTWO's grip). Capture scenes for each lake are to come.
	@ Age of Legends test 115: only after the WORLD TOURNAMENT, holding its relic
	goto_if_unset FLAG_AOL_WORLD_CHAMPION, LakeVerity_Cavern_EventScript_SNVis_MESPRIT_End
	goto_if_unset FLAG_AOL_LAKES_TOLD, LakeVerity_Cavern_EventScript_SNVis_MESPRIT_End   @ test 165: after Rowan's call
	goto_if_set FLAG_SN_DONE_MESPRIT, LakeVerity_Cavern_EventScript_SNVis_MESPRIT_End
	clearflag FLAG_SN_HIDE_MESPRIT
LakeVerity_Cavern_EventScript_SNVis_MESPRIT_End:
	return

LakeVerity_Cavern_EventScript_SNMESPRIT::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MESPRIT, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_MESPRIT, 70, ITEM_LUSTROUS_GLOBE
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, LakeVerity_Cavern_EventScript_MespritJoins   @ test 139: beaten, it joins you
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, LakeVerity_Cavern_EventScript_AoLMespritRan
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, LakeVerity_Cavern_EventScript_AoLMespritRan
	setflag FLAG_SN_DONE_MESPRIT
	setflag FLAG_SN_HIDE_MESPRIT
	goto Common_EventScript_RemoveStaticPokemon
	end
LakeVerity_Cavern_EventScript_AoLMespritRan:
	setvar VAR_0x8004, SPECIES_MESPRIT
	goto Common_EventScript_LegendaryFlewAway
	end
