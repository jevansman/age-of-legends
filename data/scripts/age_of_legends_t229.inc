@ Age of Legends: the Hallowed Tower on Route 209. Put the ODD KEYSTONE (top of the Lost Tower) back in its gap,
@ the heap stands whole again, and SPIRITOMB gets out and roams SINNOH.
	.set LOCALID_HT_SPIRITOMB, LOCALID_ROUTE209_SPIRITOMB

AoL_EventScript_HallowedTower::
	lockall
	goto_if_set FLAG_AOL_SPIRITOMB_ROAMING, AoL_EventScript_HallowedTower_Quiet
	goto_if_set FLAG_AOL_CAUGHT_ROAMER_SPIRITOMB, AoL_EventScript_HallowedTower_Quiet
	goto_if_set FLAG_SN_DONE_SPIRITOMB, AoL_EventScript_HallowedTower_Quiet
	checkitem ITEM_ODD_KEYSTONE
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_HallowedTower_NoKeystone
	msgbox AoL_Text_HT_PutKeystone, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_HallowedTower_End
	closemessage
	hidefollower 0
	removeitem ITEM_ODD_KEYSTONE
	playse SE_SWITCH
	waitse
	delay 30
	@ it fits: the stones settle round it
	playse SE_M_ROCK_THROW
	aol_fx_shake 1, 6, 2
	delay 8
	call AoL_EventScript_HallowedTowerWhole
	special DrawWholeMapView
	aol_fx_wait
	delay 20
	@ and the stone starts to shake
	fadeoutbgm 1
	playse SE_M_STRENGTH
	aol_fx_shake 1, 10, 2
	aol_fx_wait
	delay 10
	msgbox AoL_Text_HT_Crying, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	@ shadow gathers on it, and the shaking gets worse
	aol_fx_tint 3, 7, 40, 270, 50
	aol_fx_charge 59, 50, 0, -3, 0, 3
	aol_fx_converge 59, 50, 0, -3, 3, 12, 46, 30, 4
	playse SE_M_STRENGTH
	aol_fx_shake 2, 16, 2
	delay 44
	aol_fx_converge 59, 50, 0, -3, 3, 12, 46, 24, 2
	playse SE_M_STRENGTH
	aol_fx_shake 3, 16, 2
	delay 40
	@ out it comes
	aol_fx_stop
	playse SE_M_NIGHTMARE
	aol_fx_burst 59, 50, 0, -3, 1
	aol_fx_scatter 59, 50, 0, -3, 3, 14, 0, 40
	clearflag FLAG_TEMP_4
	addobject LOCALID_HT_SPIRITOMB
	setvar VAR_0x8004, LOCALID_HT_SPIRITOMB
	special AoL_ObjectAbove
	aol_float_start LOCALID_HT_SPIRITOMB, 8, 10, FLOAT_FLAP | FLOAT_BOB | FLOAT_HIDDEN
	aol_float_line LOCALID_HT_SPIRITOMB, 8, -18, 44, 1
	aol_fx_sparkles 59, 50, 0, -9, 3, 2, 22, 70, 5
	playmoncry SPECIES_SPIRITOMB, CRY_MODE_ENCOUNTER
	aol_fx_shake 2, 10, 2
	waitmoncry
	msgbox AoL_Text_HT_Cry, MSGBOX_DEFAULT
	closemessage
	@ round you, then away
	playse SE_M_FAINT_ATTACK
	getplayerxy VAR_TEMP_5, VAR_TEMP_6
	call_if_ge VAR_TEMP_6, 51, AoL_EventScript_HallowedTower_LoopFront
	call_if_lt VAR_TEMP_6, 51, AoL_EventScript_HallowedTower_LoopTower
	aol_float_flags LOCALID_HT_SPIRITOMB, FLOAT_FLAP | FLOAT_FACE
	playse SE_M_FAINT_ATTACK
	aol_float_line LOCALID_HT_SPIRITOMB, -200, -110, 52, 2
	aol_fx_wait
	setflag FLAG_TEMP_4
	removeobject LOCALID_HT_SPIRITOMB
	delay 20
	setseenmon SPECIES_SPIRITOMB
	setflag FLAG_AOL_SPIRITOMB_ROAMING
	msgbox AoL_Text_HT_Gone, MSGBOX_DEFAULT
	closemessage
	fadedefaultbgm
	bufferspeciesname STR_VAR_1, SPECIES_SPIRITOMB
	bufferstring STR_VAR_2, AoL_Text_Sinnoh
	call AoL_EventScript_SightingsBeep
	releaseall
	end

@ the keystone sits in the gap (also from Route 209's ON_LOAD once it's in).
AoL_EventScript_HallowedTowerWhole::
	setmetatile 58, 49, METATILE_Celestic_HallowedTower_KeystoneLeft, TRUE
	setmetatile 59, 49, METATILE_Celestic_HallowedTower_KeystoneRight, TRUE
	return

AoL_EventScript_HallowedTower_LoopFront:
	aol_float_loop LOCALID_HT_SPIRITOMB, 0, 26, 38, 16, 512, 120
	return

AoL_EventScript_HallowedTower_LoopTower:
	aol_float_loop LOCALID_HT_SPIRITOMB, 8, 4, 46, 18, 512, 120
	return

AoL_EventScript_HallowedTower_NoKeystone:
	msgbox AoL_Text_HT_NoKeystone, MSGBOX_DEFAULT
	goto AoL_EventScript_HallowedTower_End

AoL_EventScript_HallowedTower_Quiet:
	msgbox AoL_Text_HT_Quiet, MSGBOX_DEFAULT
AoL_EventScript_HallowedTower_End:
	closemessage
	releaseall
	end

AoL_Text_HT_NoKeystone:
	.string "It's the Hallowed Tower.\p"
	.string "There's a gap in the old stone, as if\n"
	.string "a piece is missing.\p"
	.string "...Is that crying coming from inside?$"

AoL_Text_HT_PutKeystone:
	.string "It's the Hallowed Tower.\p"
	.string "The Odd Keystone looks like it fits\n"
	.string "the gap in the stone.\p"
	.string "Put it in?$"

AoL_Text_HT_Crying:
	.string "The Odd Keystone clicked into place!\p"
	.string "...Something inside is crying.$"

AoL_Text_HT_Cry:
	.string "Spiritomb: Ooooh... ooooooh...!$"

AoL_Text_HT_Gone:
	.string "Spiritomb got out, and it's gone!$"

AoL_Text_HT_Quiet:
	.string "It's the Hallowed Tower.\p"
	.string "The crying has stopped.$"
