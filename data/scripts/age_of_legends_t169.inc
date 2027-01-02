@ Age of Legends test 169: "make the groudon and kyogre scenes way better. theyre so dull".
@ His picks (form): Kyogre "The storm returns"; the joins bigger too ("Groudon walks over the cooling magma to you,
@ Kyogre rises and bows its head"). For Groudon he said no Mewtwo and no grunt ("I don't want them there at all");
@ the scene itself is MY CALL, matching the Kyogre one: the land wakes (heat, sun, magma bursting closer, it rises
@ and roars, stamps over, Earth Power splits the rock to your feet). No words before either battle: it's all shown.
@ These are the post-game (after the World Tournament) battles at Magma Hideout 4F and Seafloor Cavern Room 9.

@ ================================================================ GROUDON: the land wakes
@ You stand at (15,21) or (17,21) facing up. GROUDON rises at (16,17) and stamps down to (16,19).
AoL_EventScript_PWTGroudonScene::
	playse SE_M_EARTHQUAKE
	aol_fx_shake 1, 24, 3
	delay 40
	aol_fx_burst 12, 16, 8, 0, 6
	aol_fx_burst 20, 15, 8, 0, 6, 18
	delay 40
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	aol_campan 0, -3, 2
	@ the heat comes up out of the rock
	setweather WEATHER_DROUGHT
	doweather
	playse SE_M_HEAT_WAVE
	aol_fx_tint 4, 5, 40, 90, 40
	aol_fx_blaze 16, 15, 8, 0, 60, 18, 120, 3
	delay 30
	playse SE_M_EARTHQUAKE
	aol_fx_shake 2, 40, 2
	aol_fx_burst 12, 14, 8, 0, 6, 0
	aol_fx_burst 20, 14, 8, 0, 6, 10
	aol_fx_burst 13, 16, 8, 0, 6, 22
	aol_fx_burst 19, 16, 8, 0, 6, 34
	aol_fx_burst 14, 17, 8, 0, 6, 46
	aol_fx_burst 18, 17, 8, 0, 6, 58
	delay 70
	@ it rises
	clearflag FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON
	addobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	aol_float_start LOCALID_MAGMA_HIDEOUT_4F_GROUDON, 0, 34, FLOAT_HIDDEN
	aol_fx_burst 16, 17, 8, -8, 3
	aol_fx_burst 14, 17, 8, 0, 6, 6
	aol_fx_burst 18, 17, 8, 0, 6, 12
	playse SE_M_EARTHQUAKE
	aol_fx_shake 3, 50, 2
	aol_float_line LOCALID_MAGMA_HIDEOUT_4F_GROUDON, 0, 0, 70, 1, 0
	aol_fx_burst 15, 17, 8, -16, 6, 16
	aol_fx_burst 17, 17, 8, -16, 6, 30
	aol_fx_burst 16, 17, 8, -28, 6, 44
	aol_fx_burst 14, 17, 8, -8, 6, 58
	aol_float_wait LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	aol_fx_wait
	delay 20
	@ the roar: fire straight up, the room erupts
	playmoncry SPECIES_GROUDON, CRY_MODE_ROAR_1
	playse SE_M_EXPLOSION
	aol_fx_tint 4, 10, 6, 40, 30
	aol_fx_shake 4, 40, 2
	aol_fx_rings 16, 17, 8, -24, 4, 0, 3, 10, 1
	aol_fx_stream 16, 17, 8, -40, 16, 12, 8, 0, 0, 60
	aol_fx_burst 12, 15, 8, 0, 3, 8
	aol_fx_burst 20, 15, 8, 0, 3, 16
	aol_fx_burst 13, 13, 8, 0, 3, 24
	aol_fx_burst 19, 13, 8, 0, 3, 32
	aol_fx_burst 16, 13, 8, 0, 3, 40
	waitmoncry
	aol_fx_wait
	delay 10
	@ it comes for you, a step at a time
	applymovement LOCALID_MAGMA_HIDEOUT_4F_GROUDON, AoL_Movement_PWTGroudonStomp
	waitmovement 0
	playse SE_M_STRENGTH
	aol_fx_shake 3, 10, 2
	aol_fx_burst 15, 18, 8, 0, 7
	aol_fx_burst 17, 18, 8, 0, 7, 4
	delay 16
	applymovement LOCALID_MAGMA_HIDEOUT_4F_GROUDON, AoL_Movement_PWTGroudonStomp
	waitmovement 0
	playse SE_M_STRENGTH
	aol_fx_shake 3, 10, 2
	aol_fx_burst 15, 19, 8, 0, 7
	aol_fx_burst 17, 19, 8, 0, 7, 4
	delay 20
	@ Earth Power: the rock splits from its feet to yours. Test 171: it no longer knocks you
	@ back (that pushed you into the wall); you flinch and hold your ground, right in front of it
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
	aol_fx_earthpower 16, 19, 8, 0, 16, 20, 8, 0, 16, 20, 8, -6
	delay 30
	applymovement LOCALID_PLAYER, AoL_Movement_PWTFlinch
	waitmovement 0
	aol_fx_wait
	waitmoncry
	aol_camreturn 2
	return

AoL_Movement_PWTGroudonStomp:
	walk_slow_down
	step_end

AoL_Movement_PWTStagger:
	lock_facing_direction
	walk_fast_down
	unlock_facing_direction
	walk_in_place_faster_up
	step_end

AoL_Movement_PWTFlinch:
	jump_in_place_up
	face_up
	step_end

@ test 171: from either trigger tile you walk to the middle of the ledge, right in front of where Groudon rises
AoL_Movement_PWTGroudonStepInFromWest:
	walk_right
	face_up
	step_end

AoL_Movement_PWTGroudonStepInFromEast:
	walk_left
	face_up
	step_end

@ beaten: the sun goes, the magma cools to black rock, and it walks over it to you
AoL_EventScript_PWTGroudonCalms::
	setweather WEATHER_NONE
	doweather
	delay 30
	playse SE_M_MIST
	aol_fx_burst 13, 15, 8, 0, 4
	aol_fx_burst 19, 15, 8, 0, 4, 10
	aol_fx_burst 14, 17, 8, 0, 4, 20
	aol_fx_burst 18, 17, 8, 0, 4, 30
	aol_fx_burst 12, 18, 8, 0, 4, 40
	aol_fx_burst 20, 18, 8, 0, 4, 50
	aol_fx_tint 3, 4, 40, 70, 40
	delay 60
	playmoncry SPECIES_GROUDON, CRY_MODE_NORMAL
	applymovement LOCALID_MAGMA_HIDEOUT_4F_GROUDON, AoL_Movement_PWTGroudonStomp
	aol_fx_burst 15, 20, 8, 0, 4, 6
	aol_fx_burst 17, 20, 8, 0, 4, 12
	waitmovement 0
	playse SE_M_STRENGTH
	aol_fx_shake 1, 8, 2
	waitmoncry
	aol_fx_wait
	delay 20
	return

@ ================================================================ KYOGRE: the storm returns
@ Rain (the game's own thunder weathers flash the cave's palettes red and yellow, so the lightning is our own
@ white flash + SE_THUNDER). You stand at (17,42) facing up. The pool is x 13-22, y 33-40; KYOGRE's tile is (17,38), it comes to (17,40).
AoL_EventScript_PWTKyogreScene::
	setweather WEATHER_RAIN
	doweather
	delay 90
	aol_campan 0, -3, 2
	@ the water starts to churn
	playse SE_M_WATERFALL
	aol_fx_burst 14, 36, 8, 0, 5
	aol_fx_burst 20, 35, 8, 0, 5, 14
	aol_fx_burst 16, 34, 8, 0, 5, 28
	aol_fx_burst 21, 38, 8, 0, 5, 42
	aol_fx_burst 13, 38, 8, 0, 5, 56
	delay 50
	@ a huge shadow circles under the surface, twice round, as the storm breaks
	clearflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE
	addobject LOCALID_SEAFLOOR_CAVERN_KYOGRE
	aol_float_start LOCALID_SEAFLOOR_CAVERN_KYOGRE, -36, -16, FLOAT_HIDDEN | FLOAT_DARK
	aol_float_loop LOCALID_SEAFLOOR_CAVERN_KYOGRE, 8, -16, 44, 10, 512, 230, 0
	delay 30
	aol_fx_burst 15, 35, 8, 0, 5, 0
	aol_fx_burst 19, 37, 8, 0, 5, 30
	aol_fx_stream 17, 39, 8, 0, 17, 34, 8, 0, 3, 90, 40
	delay 60
	playse SE_THUNDER
	aol_fx_tint 5, 8, 2, 4, 10
	aol_fx_shake 1, 20, 2
	delay 60
	playse SE_THUNDER
	aol_fx_tint 5, 9, 2, 4, 12
	aol_float_wait LOCALID_SEAFLOOR_CAVERN_KYOGRE
	@ it dives under its own tile ... and bursts up
	aol_float_line LOCALID_SEAFLOOR_CAVERN_KYOGRE, 0, 10, 24, 3
	delay 20
	playse SE_THUNDER
	aol_fx_tint 5, 10, 2, 6, 14
	aol_float_tint LOCALID_SEAFLOOR_CAVERN_KYOGRE, 0, 8
	playse SE_M_HYDRO_PUMP
	aol_fx_burst 17, 38, 8, -8, 5
	aol_fx_burst 15, 38, 8, 0, 5, 4
	aol_fx_burst 19, 38, 8, 0, 5, 8
	aol_float_line LOCALID_SEAFLOOR_CAVERN_KYOGRE, 0, -14, 12, 1
	playmoncry SPECIES_KYOGRE, CRY_MODE_ROAR_1
	aol_fx_shake 4, 36, 2
	aol_fx_tint 1, 9, 6, 40, 30
	aol_fx_rings 17, 38, 8, -16, 1, 0, 3, 10, 1
	aol_fx_burst 14, 37, 8, -8, 5, 10
	aol_fx_burst 20, 37, 8, -8, 5, 16
	aol_fx_burst 16, 36, 8, -16, 5, 22
	aol_fx_burst 18, 36, 8, -16, 5, 28
	aol_float_line LOCALID_SEAFLOOR_CAVERN_KYOGRE, 0, 0, 20, 3
	waitmoncry
	aol_fx_wait
	delay 20
	@ the tidal wave
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	playse SE_M_SURF
	aol_fx_stream 17, 38, 8, -8, 17, 42, 8, -8, 1, 50
	delay 30
	aol_fx_burst 17, 41, 8, 0, 5
	aol_fx_burst 16, 42, 8, -8, 5, 4
	aol_fx_burst 18, 42, 8, -8, 5, 8
	aol_fx_tint 5, 10, 2, 10, 24
	applymovement LOCALID_PLAYER, AoL_Movement_PWTStagger
	waitmovement 0
	aol_fx_wait
	waitmoncry
	@ it comes to the edge
	applymovement LOCALID_SEAFLOOR_CAVERN_KYOGRE, AoL_Movement_PWTGroudonStomp
	aol_fx_burst 17, 39, 8, 0, 5, 4
	waitmovement 0
	applymovement LOCALID_SEAFLOOR_CAVERN_KYOGRE, AoL_Movement_PWTGroudonStomp
	aol_fx_burst 17, 40, 8, 0, 5, 4
	waitmovement 0
	aol_fx_wait
	aol_camreturn 2
	return

@ beaten: the downpour eases off, the fog comes back, and it rises up and bows its head
AoL_EventScript_PWTKyogreCalms::
	setweather WEATHER_RAIN
	doweather
	delay 60
	setweather WEATHER_FOG_HORIZONTAL
	doweather
	delay 40
	aol_float_start LOCALID_SEAFLOOR_CAVERN_KYOGRE, 0, 0, 0
	playse SE_M_WATERFALL
	aol_float_line LOCALID_SEAFLOOR_CAVERN_KYOGRE, 0, -14, 50, 3
	aol_fx_burst 16, 40, 8, -4, 5
	aol_fx_burst 18, 40, 8, -4, 5, 12
	aol_fx_wait
	delay 20
	playmoncry SPECIES_KYOGRE, CRY_MODE_NORMAL
	aol_float_line LOCALID_SEAFLOOR_CAVERN_KYOGRE, 0, 4, 30, 3
	aol_fx_burst 17, 40, 8, 0, 5
	aol_fx_sparkles 17, 40, 8, -8, 1, 1, 40, 60, 3
	waitmoncry
	aol_fx_wait
	aol_float_line LOCALID_SEAFLOOR_CAVERN_KYOGRE, 0, 0, 20, 3
	delay 10
	return

@ ================================================================ the portals, test 170
@ (design note)
@ portals perfectly too". Now, both ways: you step onto the portal, spin, vanish into it in a burst of sparkles and the
@ screen goes white; on the other side the portal is already there as the screen fades in (ON_RESUME, so it's back after
@ every battle and menu too), you're standing in it, and you walk out of it. Coming home once the legend is yours, the
@ rip on our side is there as you arrive and closes behind you (AoL_FxPortalClose). Palkia's way home is always Flower
@ Paradise now (it was Route 224 once Palkia was caught; MY CALL, so its rip can close behind you like the others).
AoL_EventScript_PortalPullIn::
	lockall
	setflag FLAG_HIDE_MAP_NAME_POPUP   @ no place-name sign over the portal you come out of (cleared on arrival)
	playse SE_M_TELEPORT
	applymovement LOCALID_PLAYER, AoL_Movement_PortalSpin
	waitmovement 0
	playse SE_WARP_IN
	applymovement LOCALID_PLAYER, AoL_Movement_PortalVanish
	waitmovement 0
	delay 12
	return

AoL_Movement_PortalSpin:
	face_left
	delay_4
	face_down
	delay_4
	face_right
	delay_4
	face_up
	delay_2
	face_left
	delay_2
	face_down
	delay_2
	face_right
	delay_2
	face_up
	delay_1
	face_left
	delay_1
	face_down
	delay_1
	face_right
	delay_1
	face_up
	step_end

AoL_Movement_PortalVanish:
	set_invisible
	step_end

AoL_Movement_PortalOutUp:
	walk_up
	walk_up
	step_end

AoL_Movement_PortalOutDown:
	walk_down
	step_end

@ ---------------------------------------------------------------- Space: our side (MAP_FLOWER_PARADISE 15,8) <-> (MAP_AOL_SPACE_RIFT 15,35)
AoL_EventScript_SpacePortalOurResume::
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_ne VAR_0x8008, 15, AoL_EventScript_SpacePortalOurResumeOpen
	goto_if_eq VAR_0x8009, 8, AoL_EventScript_SpacePortalOurShow
AoL_EventScript_SpacePortalOurResumeOpen:
	aol_ifriftshut AOL_RIFT_PALKIA, AoL_EventScript_RiftNop
	goto_if_unset FLAG_AOL_RIFT_PALKIA_OPENED, AoL_EventScript_RiftNop
AoL_EventScript_SpacePortalOurShow:
	aol_fx_portal 15, 8, 8, 0, 0xFFFF, 128
	end

AoL_EventScript_SpacePortalOurArrive::
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_ne VAR_0x8008, 15, AoL_EventScript_RiftNop
	goto_if_ne VAR_0x8009, 8, AoL_EventScript_RiftNop
	lockall
	aol_fx_sparkles 15, 8, 8, 0, 0, 3, 24, 24, 2
	applymovement LOCALID_PLAYER, AoL_Movement_PortalOutDown
	waitmovement 0
	aol_ifriftshut AOL_RIFT_PALKIA, AoL_EventScript_SpacePortalCloses
	releaseall
	end
AoL_EventScript_SpacePortalCloses:
	delay 16
	special AoL_FxPortalClose
	aol_fx_sparkles 15, 8, 8, 0, 0, 3, 20, 30, 2
	delay 40
	releaseall
	end

AoL_EventScript_SpacePortalWorldResume::
	aol_fx_portal 15, 35, 8, 8, 0xFFFF, 128
	end

AoL_EventScript_SpacePortalWorldArrive::
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_ne VAR_0x8008, 15, AoL_EventScript_RiftNop
	goto_if_ne VAR_0x8009, 35, AoL_EventScript_RiftNop
	lockall
	aol_fx_sparkles 15, 35, 8, 8, 0, 3, 24, 24, 2
	applymovement LOCALID_PLAYER, AoL_Movement_PortalOutUp
	waitmovement 0
	releaseall
	end

@ ---------------------------------------------------------------- Time: our side (MAP_CELESTIC_TOWN_RUINS 10,3) <-> (MAP_AOL_TIME_RIFT 25,104)
AoL_EventScript_TimePortalOurResume::
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_ne VAR_0x8008, 10, AoL_EventScript_TimePortalOurResumeOpen
	goto_if_eq VAR_0x8009, 3, AoL_EventScript_TimePortalOurShow
AoL_EventScript_TimePortalOurResumeOpen:
	aol_ifriftshut AOL_RIFT_DIALGA, AoL_EventScript_RiftNop
	goto_if_unset FLAG_AOL_RIFT_DIALGA_OPENED, AoL_EventScript_RiftNop
AoL_EventScript_TimePortalOurShow:
	aol_fx_portal 10, 3, 8, 0, 0xFFFF, 129
	end

AoL_EventScript_TimePortalOurArrive::
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_ne VAR_0x8008, 10, AoL_EventScript_RiftNop
	goto_if_ne VAR_0x8009, 3, AoL_EventScript_RiftNop
	lockall
	aol_fx_sparkles 10, 3, 8, 0, 1, 3, 24, 24, 2
	applymovement LOCALID_PLAYER, AoL_Movement_PortalOutDown
	waitmovement 0
	aol_ifriftshut AOL_RIFT_DIALGA, AoL_EventScript_TimePortalCloses
	releaseall
	end
AoL_EventScript_TimePortalCloses:
	delay 16
	special AoL_FxPortalClose
	aol_fx_sparkles 10, 3, 8, 0, 1, 3, 20, 30, 2
	delay 40
	releaseall
	end

AoL_EventScript_TimePortalWorldResume::
	aol_fx_portal 25, 104, 8, 8, 0xFFFF, 129
	end

AoL_EventScript_TimePortalWorldArrive::
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_ne VAR_0x8008, 25, AoL_EventScript_RiftNop
	goto_if_ne VAR_0x8009, 104, AoL_EventScript_RiftNop
	lockall
	aol_fx_sparkles 25, 104, 8, 8, 1, 3, 24, 24, 2
	applymovement LOCALID_PLAYER, AoL_Movement_PortalOutUp
	waitmovement 0
	releaseall
	end

@ ---------------------------------------------------------------- Distortion: our side (MAP_TURNBACK_CAVE_GIRATINA_ROOM 12,15) <-> (MAP_AOL_DISTORTION_WORLD 17,39)
AoL_EventScript_DistortionPortalOurResume::
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_ne VAR_0x8008, 12, AoL_EventScript_DistortionPortalOurResumeOpen
	goto_if_eq VAR_0x8009, 15, AoL_EventScript_DistortionPortalOurShow
AoL_EventScript_DistortionPortalOurResumeOpen:
	aol_ifriftshut AOL_RIFT_GIRATINA, AoL_EventScript_RiftNop
	goto_if_unset FLAG_AOL_RIFT_GIRATINA_OPENED, AoL_EventScript_RiftNop
AoL_EventScript_DistortionPortalOurShow:
	aol_fx_portal 12, 15, 8, 0, 0xFFFF, 131
	end

AoL_EventScript_DistortionPortalOurArrive::
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_ne VAR_0x8008, 12, AoL_EventScript_RiftNop
	goto_if_ne VAR_0x8009, 15, AoL_EventScript_RiftNop
	lockall
	aol_fx_sparkles 12, 15, 8, 0, 3, 3, 24, 24, 2
	applymovement LOCALID_PLAYER, AoL_Movement_PortalOutDown
	waitmovement 0
	aol_ifriftshut AOL_RIFT_GIRATINA, AoL_EventScript_DistortionPortalCloses
	releaseall
	end
AoL_EventScript_DistortionPortalCloses:
	delay 16
	special AoL_FxPortalClose
	aol_fx_sparkles 12, 15, 8, 0, 3, 3, 20, 30, 2
	delay 40
	releaseall
	end

AoL_EventScript_DistortionPortalWorldResume::
	aol_fx_portal 17, 39, 8, 8, 0xFFFF, 131
	end

AoL_EventScript_DistortionPortalWorldArrive::
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_ne VAR_0x8008, 17, AoL_EventScript_RiftNop
	goto_if_ne VAR_0x8009, 39, AoL_EventScript_RiftNop
	lockall
	aol_fx_sparkles 17, 39, 8, 8, 3, 3, 24, 24, 2
	applymovement LOCALID_PLAYER, AoL_Movement_PortalOutUp
	waitmovement 0
	releaseall
	end
