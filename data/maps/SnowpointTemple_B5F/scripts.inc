SnowpointTemple_B5F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SnowpointTemple_B5F_OnTransitionSN
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SnowpointTemple_B5F_OnFrameAoL
	.byte 0

SnowpointTemple_B5F_OnFrameAoL:
	map_script_2 VAR_AOL_REGIGIGAS, 1, AoL_EventScript_TempleGigas
	.2byte 0

SnowpointTemple_B5F_OnTransitionSN:
	call SnowpointTemple_B5F_EventScript_AoLRegigigasVis   @ test 138: home after the war (was after the Sinnoh League)
	call AoL_EventScript_TempleB5FOnTransition
	end

SnowpointTemple_B5F_EventScript_SNREGIGIGAS::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_REGIGIGAS, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_REGIGIGAS, 70   @ test 138: was Platinum's level 1
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SnowpointTemple_B5F_EventScript_RegigigasJoins   @ test 138: beaten, it joins you
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SnowpointTemple_B5F_EventScript_SNREGIGIGAS_Ran
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, SnowpointTemple_B5F_EventScript_SNREGIGIGAS_Ran
	setflag FLAG_SN_DONE_REGIGIGAS
	setflag FLAG_SN_HIDE_REGIGIGAS
	goto Common_EventScript_RemoveStaticPokemon
	end

SnowpointTemple_B5F_EventScript_SNREGIGIGAS_Ran:
	setvar VAR_0x8004, SPECIES_REGIGIGAS
	goto Common_EventScript_LegendaryFlewAway
	end
