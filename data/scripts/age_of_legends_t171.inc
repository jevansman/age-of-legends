@ ================================================================ test 171: the hurricane over Sky Pillar
@ (design note)
@ you're going there to investigate it". 12:20pm: "Also have rayquaza fly across the screen left and then right before
@ landing before you".
@ While Rayquaza is waiting for you (after the World Tournament, Groudon and Kyogre caught, not done yet) Sky Pillar,
@ outside and at the top, is in a downpour with the wind tearing across (src/aol_hurricane.c). Rayquaza isn't sitting
@ there any more: as you come up the last gap onto the summit (11,13)/(12,13), a gust stops you, you push on up to the
@ shrine (14,7), it roars somewhere in the storm, sweeps across the sky right to left, back left to right, then drops
@ out of the clouds and lands in front of you. Then the battle. Once it's yours, the storm breaks.

@ VAR_RESULT = TRUE while Rayquaza is waiting at the top (the same test SkyPillar_Top_EventScript_TryShowRayquaza made)
AoL_EventScript_RayquazaStormCheck::
	setvar VAR_RESULT, FALSE
	goto_if_unset FLAG_AOL_WORLD_CHAMPION, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_PWT_RAYQUAZA_DONE, Common_EventScript_NopReturn
	getcaughtmon SPECIES_GROUDON
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	getcaughtmon SPECIES_KYOGRE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setvar VAR_RESULT, TRUE
	return

AoL_EventScript_SkyPillarOutsideStorm::
	call AoL_EventScript_RayquazaStormCheck
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setweather WEATHER_DOWNPOUR
	return

AoL_EventScript_SkyPillarStormResume::
	special AoL_HurricaneStart
	end

AoL_EventScript_PWTRayquazaStorm::
	lockall
	setvar VAR_TEMP_7, 1
	@ a gust stops you dead on the last step up
	playse SE_M_GUST2
	aol_fx_shake 2, 24, 2
	applymovement LOCALID_PLAYER, AoL_Movement_PWTRayquazaBraced
	waitmovement 0
	delay 30
	@ you push on up to the shrine
	getplayerxy VAR_0x8008, VAR_0x8009
	call_if_eq VAR_0x8008, 11, AoL_EventScript_PWTRayquazaStepRight
	applymovement LOCALID_PLAYER, AoL_Movement_PWTRayquazaClimb
	waitmovement 0
	delay 30
	@ lightning, and something roars inside the storm
	playse SE_THUNDER
	aol_fx_tint 5, 10, 2, 6, 14
	delay 40
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ROAR_1
	aol_fx_shake 2, 40, 2
	waitmoncry
	delay 20
	@ it tears across the sky, right to left ...
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 34
	special AoL_RayquazaFlyBy
	delay 70
	playse SE_THUNDER
	aol_fx_tint 5, 9, 2, 4, 12
	delay 50
	@ ... and back, left to right, lower
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 56
	special AoL_RayquazaFlyBy
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	delay 70
	waitmoncry
	delay 30
	@ then it drops out of the clouds in front of you
	clearflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL
	addobject LOCALID_SKY_PILLAR_AOL_RAYQUAZA
	aol_float_start LOCALID_SKY_PILLAR_AOL_RAYQUAZA, 0, -150, 0
	playse SE_M_FLY
	aol_float_line LOCALID_SKY_PILLAR_AOL_RAYQUAZA, 0, 0, 46, 1
	playse SE_M_STRENGTH
	aol_fx_shake 4, 24, 2
	aol_fx_burst 13, 7, 8, 0, 7
	aol_fx_burst 15, 7, 8, 0, 7, 4
	aol_fx_rings 14, 6, 8, -16, 0, 0, 3, 10, 1
	delay 20
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ROAR_1
	playse SE_THUNDER
	aol_fx_tint 5, 10, 2, 6, 14
	aol_fx_shake 3, 40, 2
	waitmoncry
	aol_fx_wait
	delay 20
	setvar VAR_LAST_TALKED, LOCALID_SKY_PILLAR_AOL_RAYQUAZA
	goto SkyPillar_Top_EventScript_RayquazaBattle

AoL_EventScript_PWTRayquazaStepRight:
	applymovement LOCALID_PLAYER, AoL_Movement_PWTRayquazaStepRight
	waitmovement 0
	return

@ once Rayquaza is yours: the storm breaks
AoL_EventScript_PWTRayquazaClears::
	delay 20
	setweather WEATHER_NONE
	doweather
	delay 60
	playse SE_M_MORNING_SUN
	aol_fx_tint 3, 4, 30, 60, 40
	delay 150
	return

@ if it flew off (you ran, said no or had no room) it's gone back up into the storm: the scene plays again next time
AoL_EventScript_PWTRayquazaHide::
	goto_if_unset FLAG_AOL_WORLD_CHAMPION, Common_EventScript_NopReturn
	setflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL
	return

AoL_Movement_PWTRayquazaBraced:
	face_up
	lock_facing_direction
	walk_in_place_slow_down
	unlock_facing_direction
	face_up
	step_end

AoL_Movement_PWTRayquazaStepRight:
	walk_right
	step_end

@ from (12,13): up to (12,11), across to (14,11), then straight up the middle to the shrine at (14,7)
AoL_Movement_PWTRayquazaClimb:
	walk_up
	walk_up
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	face_up
	step_end

@ test harness only (nothing in the game calls it): a wild Deoxys at once, as on Birth Island
AoL_EventScript_TestDeoxysBattle::
	lockall
	seteventmon SPECIES_DEOXYS_NORMAL, 70
	special BattleSetup_StartLegendaryBattle
	waitstate
	releaseall
	end

@ ================================================================ test 171: Deoxys and your Rayquaza
@ (design note)
@ rayquaza which breaks out of its ball to battle deoxys. After a bit of awesome overworld flying around and battling
@ deoxys comes down to you and commences a battle. Rayquaza must be in your party for the triangle event with deoxys
@ to trigger on the island otherwise the triangle can't be there and it'll just be an empty island. Remember to have
@ rayquazas flying sprite for this overworld sky battle between them. The camera can even pan up into the clouds for
@ it. I want it to be long and epic." (The triangle only shows with Rayquaza in your party since test 165.)
@ You've just solved the triangle, standing at (15,11) facing up; the triangle at (15,10) shatters. Deoxys comes down
@ out of the sky, your Rayquaza's ball shakes and bursts open on its own, they face off over the island and go up,
@ the camera climbs after them into the clouds (special AoL_DeoxysSkyBattle, src/aol_deoxys.c), and when they come
@ back down Rayquaza lands beside you and goes back into its ball, and Deoxys comes down in front of you to fight.
AoL_EventScript_DeoxysSkyBattle::
	waitse
	setfieldeffectargument 0, LOCALID_BIRTH_ISLAND_EXTERIOR_ROCK
	setfieldeffectargument 1, MAP_NUM(MAP_BIRTH_ISLAND_EXTERIOR)
	setfieldeffectargument 2, MAP_GROUP(MAP_BIRTH_ISLAND_EXTERIOR)
	dofieldeffect FLDEFF_DESTROY_DEOXYS_ROCK
	playbgm MUS_RG_ENCOUNTER_DEOXYS, FALSE
	waitfieldeffect FLDEFF_DESTROY_DEOXYS_ROCK
	delay 20
	aol_campan 0, -2, 2   @ look up a little: the fight is over your head
	delay 10
	@ Deoxys comes down out of the sky over the island
	setobjectxyperm LOCALID_BIRTH_ISLAND_DEOXYS, 17, 7
	addobject LOCALID_BIRTH_ISLAND_DEOXYS
	aol_float_start LOCALID_BIRTH_ISLAND_DEOXYS, 0, -160, FLOAT_BOB | FLOAT_FACE
	playse SE_M_TELEPORT
	aol_float_line LOCALID_BIRTH_ISLAND_DEOXYS, 0, -12, 70, 1
	aol_fx_rings 17, 7, 8, -20, 0, 0, 2, 10
	playmoncry SPECIES_DEOXYS_NORMAL, CRY_MODE_ENCOUNTER
	waitmoncry
	delay 20
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	@ the ball on your belt starts to shake ... and Rayquaza bursts out of it on its own
	playse SE_BALL
	aol_fx_ball 15, 11, 8, -6, 14, 10, 8, 0, 0, AOL_BALL_POKE
	delay 34
	setvar VAR_0x8004, 6
	setvar VAR_0x8005, 3
	special AoL_FxBallBreak
	aol_fx_wait
	playse SE_BALL_OPEN
	aol_fx_tint 5, 12, 2, 6, 16
	clearflag FLAG_AOL_HIDE_BI_RAYQUAZA
	setobjectxyperm LOCALID_BIRTH_ISLAND_AOL_RAYQUAZA, 13, 10
	addobject LOCALID_BIRTH_ISLAND_AOL_RAYQUAZA
	aol_float_start LOCALID_BIRTH_ISLAND_AOL_RAYQUAZA, 0, -8, FLOAT_BOB
	aol_fx_rings 13, 10, 8, -24, 2, 0, 1, 0, 1
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ROAR_1
	aol_fx_shake 3, 40, 2
	aol_float_line LOCALID_BIRTH_ISLAND_AOL_RAYQUAZA, 0, -40, 40, 1
	waitmoncry
	aol_fx_wait
	delay 20
	@ the first blows: Psycho Boost, and Dragon Pulse back
	aol_fx_charge 17, 7, 8, -12, 40, 0
	delay 40
	setvar VAR_0x8008, 0
	setvar VAR_0x8009, 0
	aol_fxpt VAR_0x8004, VAR_0x8005, 17, 7, 8, -12
	aol_fxpt VAR_0x8006, VAR_0x8007, 13, 10, 8, -56
	special AoL_FxPsychic
	delay 40
	aol_fx_burst 13, 10, 8, -56, 2
	aol_fx_shake 3, 24, 2
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ROAR_2
	delay 40
	aol_fx_stream 13, 10, 14, -60, 17, 7, 8, -12, 2, 40
	delay 20
	@ Deoxys is gone before it lands: straight up, and Rayquaza after it
	playse SE_M_TELEPORT
	aol_float_line LOCALID_BIRTH_ISLAND_DEOXYS, 0, -200, 20, 2
	delay 10
	playse SE_M_FLY
	aol_float_line LOCALID_BIRTH_ISLAND_AOL_RAYQUAZA, 0, -220, 30, 2
	aol_fx_wait
	@ the camera goes up after them, into the clouds
	playbgm MUS_RG_VS_DEOXYS, FALSE
	aol_campan 0, -5, 2
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_BIRTH_ISLAND_DEOXYS
	removeobject LOCALID_BIRTH_ISLAND_AOL_RAYQUAZA
	special AoL_DeoxysSkyBattle
	waitstate
	aol_camreturn 8
	@ back on the island: Rayquaza drops down beside you, Deoxys in front of you
	clearflag FLAG_AOL_HIDE_BI_RAYQUAZA
	setobjectxyperm LOCALID_BIRTH_ISLAND_AOL_RAYQUAZA, 13, 11
	addobject LOCALID_BIRTH_ISLAND_AOL_RAYQUAZA
	aol_float_start LOCALID_BIRTH_ISLAND_AOL_RAYQUAZA, 0, -170, FLOAT_BOB
	clearflag FLAG_HIDE_DEOXYS
	setobjectxyperm LOCALID_BIRTH_ISLAND_DEOXYS, 15, 9
	addobject LOCALID_BIRTH_ISLAND_DEOXYS
	aol_float_start LOCALID_BIRTH_ISLAND_DEOXYS, 0, -170, FLOAT_BOB | FLOAT_FACE
	fadescreen FADE_FROM_WHITE
	playse SE_M_FLY
	aol_float_line LOCALID_BIRTH_ISLAND_AOL_RAYQUAZA, 0, -6, 50, 1
	aol_fx_shake 2, 16, 2
	delay 30
	playse SE_M_TELEPORT
	aol_float_line LOCALID_BIRTH_ISLAND_DEOXYS, 0, -10, 70, 1
	aol_fx_rings 15, 9, 8, -16, 0, 0, 2, 10
	delay 30
	@ Rayquaza looks at you, and goes back into its ball
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_NORMAL
	waitmoncry
	aol_fx_tint 4, 8, 6, 10, 10
	playse SE_BALL_TRADE
	aol_fx_converge 13, 11, 8, -16, 2, 10, 32, 16
	delay 20
	removeobject LOCALID_BIRTH_ISLAND_AOL_RAYQUAZA
	setflag FLAG_AOL_HIDE_BI_RAYQUAZA
	aol_fx_wait
	delay 30
	@ and Deoxys comes for you
	playmoncry SPECIES_DEOXYS_NORMAL, CRY_MODE_ROAR_1
	aol_fx_rings 15, 9, 8, -10, 0, 0, 3, 8, 1
	aol_fx_shake 3, 30, 2
	waitmoncry
	aol_fx_wait
	delay 20
	setvar VAR_LAST_TALKED, LOCALID_BIRTH_ISLAND_DEOXYS
	seteventmon SPECIES_DEOXYS_NORMAL, 70
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, BirthIsland_Exterior_EventScript_DefeatedDeoxys
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, BirthIsland_Exterior_EventScript_RanFromDeoxys
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, BirthIsland_Exterior_EventScript_RanFromDeoxys
	setflag FLAG_BATTLED_DEOXYS
	release
	end

@ test harness only: your Deoxys holding the Meteorite, with an Arceus behind it
AoL_EventScript_TestDeoxysTeam::
	special ZeroPlayerPartyMons
	givemon SPECIES_DEOXYS_NORMAL, 100, ITEM_METEORITE, ITEM_POKE_BALL, NATURE_TIMID, hpEv=4, spAtkEv=252, speedEv=252, move1=MOVE_PSYCHO_BOOST, move2=MOVE_ICE_BEAM, move3=MOVE_RECOVER, move4=MOVE_TAUNT
	givemon SPECIES_ARCEUS, 100, ITEM_LEGEND_PLATE, ITEM_POKE_BALL, NATURE_TIMID, hpEv=4, spAtkEv=252, speedEv=252, move1=MOVE_TAUNT, move2=MOVE_JUDGMENT, move3=MOVE_CALM_MIND, move4=MOVE_RECOVER
	special HealPlayerParty
	end

@ ---------------------------------------------------------------- test 176: the Distortion World's ceiling (the author
@ 3:07pm, pick B). Giratina's island hangs upside down; the path up to it stops at a column of light (19-20, 11-14).
@ Step into the light from the path (row 15) and it lifts you onto the island's underside, turning you over as you
@ arrive (src/aol_ceiling.c flips anyone on a ceiling tile); step into it from the island (row 10) and it sets you down.
AoL_EventScript_DWLightUp::
	lockall
	playse SE_M_MORNING_SUN
	aol_fx_sparkles 20, 13, 0, 0, 3, 1, 30, 90, 2
	applymovement LOCALID_PLAYER, AoL_Movement_DWLightUp
	waitmovement 0
	releaseall
	end

AoL_EventScript_DWLightDown::
	lockall
	playse SE_M_MORNING_SUN
	aol_fx_sparkles 20, 13, 0, 0, 3, 1, 30, 90, 2
	applymovement LOCALID_PLAYER, AoL_Movement_DWLightDown
	waitmovement 0
	releaseall
	end

AoL_Movement_DWLightUp:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

AoL_Movement_DWLightDown:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	step_end
