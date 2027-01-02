LakeValor_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LakeValor_OnTransition
	.byte 0

LakeValor_OnTransition:
	call AoL_EventScript_LakeValorSetup
	end
