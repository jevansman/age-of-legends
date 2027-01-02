@ ---------------------------------------------------------------- the open sea off Route 128
@ the author 5:05-5:30pm (replaces the Route 128 surfacing scene and the Sky Pillar showdown; Sky Pillar is
@ kept for Deoxys later): MAGMA caught GROUDON before your 8th badge (scene still to be written), AQUA catches
@ KYOGRE in the Seafloor Cavern, and when you come up they set the two on each other out in the open sea,
@ because "rayquaza is known to come down from the skys to break up kyogre and groudon". The classic picture:
@ GROUDON on a little rock islet, KYOGRE in the water. Both Wailords are lore size ("extremely big to easily fit
@ everyone on board"), drawn into the map (sprites since test 93: src/aol_sea.c, tools/four_regions/open_sea/build_open_sea.py).
@
@ the author (test 92, this staging; test 91 had WALLACE and his WAILORD): "lets remove wallace from
@ the scene all together. lets make it so you become lost at sea against all ods on your own with team aquas
@ wailord and giovani and maxie and archie all on that wailord and groudon and kyogre between you and them and
@ brendan and steven come swooping in on a salamance to rescue you then brendan swoops down on the salamance
@ and throws his wailords pokeball and yells go wailord and summons his wailord underneath you guys and it
@ emerges from the ocean like an island beneath you rising."
@
@ My calls in test 92 (he handed the scene over; test 94 replaced the SALAMENCE and the teleport, below): ARCHIE at the head of AQUA's WAILORD, then MAXIE, then
@ GIOVANNI; ARCHIE spots you and turns KYOGRE's waves on you, which is what BRENDAN and STEVEN swoop in on;
@ the SALAMENCE is double size, BRENDAN in front, and it is STEVEN's (he calls it back); you fight MAXIE and
@ ARCHIE two-on-two on your own from the back of BRENDAN's WAILORD and BRENDAN is the one who says to stop
@ them; RAYQUAZA comes down anyway; GIOVANNI sends the armoured MEWTWO out of a MASTER BALL only then, MEWTWO
@ holds RAYQUAZA with PSYCHIC and GIOVANNI catches it with a MASTER BALL; MAXIE and ARCHIE call GROUDON and
@ KYOGRE back; GIOVANNI and MEWTWO teleport away and AQUA's WAILORD goes under with MAXIE and ARCHIE; STEVEN
@ says the LEAGUE will open again and BRENDAN's WAILORD carries you to EVER GRANDE. Every line is my draft.
@
@ VAR_ROUTE128_STATE: 1 = the scene is owed (set in the Seafloor Cavern), 2 = done. VAR_TEMP_1 2 while it runs.
@ Camera (tile it is centred on; the text box covers the bottom three rows): you surface at (10,18). Before
@ BRENDAN's WAILORD is up every shot is on row 17: the fight x 20, AQUA's WAILORD x 30, the rescue x 16, you
@ x 10. Once you stand on its back (10,16) the shots stay on row 17 (the waterline shows just above the text
@ box): us x 10, the fight x 20, AQUA's WAILORD x 30, GIOVANNI and RAYQUAZA x 28, the call-backs x 24.
@ Test 93: the Wailords are his side-on picture as sprites that bob and sway in a
@ long low swell (src/aol_sea.c), not map art; everyone on a back stands on row AOL_SEA_DECK_Y and is moved
@ onto the back and bobbed with it there. aol_camreturn before the battle and the warp.
@ Objects more than ~9 tiles from the camera are dropped and come back at their template places, so nobody is
@ left moved when the camera goes elsewhere (floats included); LATIAS's tile is (9,16) and LATIOS's (8,16) so
@ they stay in range of every shot they are in, and they are moved about with float offsets only.
@
@ Test 94: "when giovani throws mew two he should throw it infront of him. also the
@ evil bosses look like theyre hovering above wailord. make sure everyones standing on him properly. also lets
@ have giovani enter right at the last moment to summon mew two and catch the rayquaza so theres an excuse for him
@ not to fight. lets have him fly in on a normal coloured gyarados using our same gyarados sprite except not
@ shiny." and "lets have brendan and steven fly in on latios and latias instead of salamance". His picks: the
@ GYARADOS as previewed, the LATIS at the Route 118 size, and after landing they are called back into balls.
@ So: AQUA's WAILORD has only ARCHIE and MAXIE on it; BRENDAN on LATIAS and STEVEN on LATIOS do the rescue
@ (sprites: tools/four_regions/open_sea/sea_riders.py); after RAYQUAZA comes down GIOVANNI flies in from the
@ east on his GYARADOS (two objects, head and tail, moved together by float offsets), throws the MASTER BALL
@ out in front of him, MEWTWO holds RAYQUAZA with PSYCHIC from there and he catches it. My calls (flag them):
@ LATIAS uses MIST BALL and LATIOS LUSTER PURGE on KYOGRE's wave; BRENDAN calls LATIAS back, then STEVEN
@ LATIOS; GIOVANNI calls MEWTWO back and flies off west over everyone; BRENDAN shouts for him to fight and
@ he says he has what he came for; the lines are my draft.
@
@ Test 95: "giovanis gyarados should have the same serpant like movement as golds and
@ make rayquazas entrance far more long and grand. also dont stop the hectic rainy bad weather ... i want it to stay
@ rainy and stormy the whole time. also i want the magma boss to hate the ocean and be see sick and to be
@ reluctant to to submerge under the water at the end. also lets have a little cut scene at the end of the heros
@ sailing the oceans on wailord back to land." and "rayquaza is so powerful i think it would make sense to have
@ kyogre and groudon under maxie and archies command and mew two under giovanis command to all work together to
@ fight rayquaza to capture it. make the battle sequence long and awesome." His picks: the sailing is a separate
@ side-on cinematic (special AoL_SeaVoyage, src/aol_sea.c; art tools/four_regions/open_sea/voyage.py) and the
@ storm clears near land. The downpour never changes now (no drought, no stopping at RAYQUAZA's roar); during
@ the fight aol_sea_room 1 makes sprites for the attacks (no wave crests, 16 drops of rain at a time). My calls:
@ the order of the moves, MEWTWO's barrier and dodge, the HYPER BEAM, the music, ARCHIE diving in and MAXIE going
@ under last, and every new line.

@ Test 98: the Wailords ride nose to nose in front of the fight (build_open_sea.py), you
@ surface on your own out west, and BRENDAN's LATIAS carries you over by the shoulders to his WAILORD as it comes up
@ by AQUA's; everyone stands with their back to us, facing the titans. All three giants are 1.5x now.
@ Shots (tile the camera is centred on) and points (tile + pixel nudge) on the three giants, whose pictures are
@ scaled about their middle, (8, -48) from their tile.
#define CAM_US    14, 21
#define CAM_G     29, 15
#define CAM_K     33, 16
#define CAM_MID   31, 14
#define CAM_SKY   31, 12
#define CAM_GR    29, 14
#define CAM_RK    33, 14
#define CAM_RM    33, 13
#define CAM_GIO   36, 13
#define CAM_AQUA  33, 18
#define CAM_HEROES 27, 18
#define CAM_BAT   31, 18
#define CAM_RESCUE 16, 20
#define CAM_SINK  33, 20
#define PT_G_MOUTH  SEA_G, SEA_GY, 35, -66
#define PT_G_BODY   SEA_G, SEA_GY, 11, -51
#define PT_G_FEET   SEA_G, SEA_GY, 8, -16
#define PT_K_MOUTH  SEA_K, SEA_KY, -22, -36
#define PT_K_BODY   SEA_K, SEA_KY, 5, -45
#define PT_R_BODY   SEA_R, SEA_RY, 8, -48
#define PT_R_MOUTH  SEA_R, SEA_RY, 8, -66
#define PT_M2       AOL_SEA_MEWTWO_X, AOL_SEA_MEWTWO_Y, 8, 0
#define PT_GIO      AOL_SEA_GIOVANNI_X, AOL_SEA_GIOVANNI_Y, 12, -18
	.set SEA_R, AOL_SEA_RAYQUAZA_X
	.set SEA_RY, AOL_SEA_RAYQUAZA_Y
	.set SEA_G, AOL_SEA_GROUDON_X
	.set SEA_GY, AOL_SEA_GROUDON_Y
	.set SEA_K, AOL_SEA_KYOGRE_X
	.set SEA_KY, AOL_SEA_KYOGRE_Y
	.set SEA_PX, AOL_SEA_PLAYER_X
	.set SEA_PY, AOL_SEA_PLAYER_Y
	.set SEA_LAS, 22    @ LATIAS's tile (map.json, row SEA_LY); everything else about it is a float offset
	.set SEA_LOS, 23    @ LATIOS's (test 98: both in range of the camera on you and on the Wailords)
	.set SEA_LY, 19
	.set LAS_DX, (SEA_PX - 1 - SEA_LAS) * 16    @ test 98: LATIAS's and LATIOS's floats from the rescue in test 97,
	.set LOS_DX, (SEA_PX - 2 - SEA_LOS) * 16    @ when their tiles were one and two left of yours
	.set CARRY_UP, 28   @ LATIAS sits this much higher in the carrying picture than in her own
	.set GRAB_X, 11     @ the carrying picture's float, from LAS_DX, with your shoulder where yours is in the water
	.set GRAB_Y, 49
	.set DROP_X, 107    @ ... and with you just over your place on BRENDAN's WAILORD
	.set DROP_Y, 10
	.set SEA_GIO_X, -6      @ GIOVANNI's GYARADOS hovers this far from its tiles (clear of ARCHIE's head)
	.set SEA_GIO_Y, -30
	.set SEA_M2_X, -10      @ MEWTWO, out in front of him (float offset from its tile)
	.set SEA_M2_Y, -46
	.set SEA_RISE_FRAMES, 16   @ frames per 8 px stage: a tile every 32 frames, the pace of walk_slow
	.set SEA_REACH_FRAMES, 64  @ frames from the first stir until the back reaches someone floating over it

AoL_EventScript_OpenSeaSetup::
	setflag FLAG_TEMP_11   @ RAYQUAZA
	setflag FLAG_TEMP_12   @ GIOVANNI on his GYARADOS (the head half)
	setflag FLAG_TEMP_13   @ MEWTWO
	setflag FLAG_TEMP_14   @ BRENDAN on LATIAS
	setflag FLAG_TEMP_15   @ STEVEN
	setflag FLAG_TEMP_16   @ BRENDAN
	setflag FLAG_TEMP_1B   @ LATIAS with nobody on her
	setflag FLAG_TEMP_1C   @ STEVEN on LATIOS
	setflag FLAG_TEMP_1D   @ LATIOS with nobody on him
	setflag FLAG_TEMP_1E   @ the GYARADOS's tail half
	setflag FLAG_TEMP_1F   @ the serpent RAYQUAZA that flies past (both halves)
	setflag FLAG_TEMP_F    @ BRENDAN on LATIAS carrying you (test 98), boy or girl
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_AOL_LATIAS_CARRY_BOY
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, AoL_EventScript_OpenSeaSetup2
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_AOL_LATIAS_CARRY_GIRL
AoL_EventScript_OpenSeaSetup2:
	clearflag FLAG_HIDE_MAP_NAME_POPUP   @ set by the Seafloor Cavern for the warp; this map never shows its name
	goto_if_ne VAR_ROUTE128_STATE, 1, Common_EventScript_NopReturn
	setvar VAR_TEMP_1, 1
	return

AoL_EventScript_OpenSeaFacePlayer::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	end

	@ a Pokemon is knocked back a few pixels and settles (floats: aol_float_*, src/aol_float.c)
	@ bob 1 = it goes back to bobbing in the swell afterwards (KYOGRE; GROUDON stands on rock)
	.macro aol_sea_knock id:req, dx:req, bob=0
	aol_float_start \id, 0, 0, 0
	aol_float_line \id, \dx, 0, 6, 1
	aol_float_line \id, 0, 0, 14, 3
	.if \bob
	aol_float_flags \id, FLOAT_BOB
	.endif
	.endm

	@ called back into its ball: a red beam from the trainer (px nudge tox/toy from the Pokemon's tile), a
	@ flash, gone
	.macro aol_sea_recall id:req, tx:req, ty:req, x:req, y:req, ox=8, oy=-16
	aol_fx_psychic \tx, \ty, 8, -12, \x, \y, \ox, \oy, 0, 1
	delay 18
	playse SE_BALL_OPEN
	aol_fx_burst \x, \y, \ox, \oy, 4
	removeobject \id
	aol_fx_wait
	.endm

	@ the camera, by where it should be centred (tile x, y); it starts on you
	.set CAMX, AOL_SEA_PLAYER_X
	.set CAMY, AOL_SEA_PLAYER_Y
	.macro aol_cam x:req, y:req, speed=4
	.if (\x != CAMX) || (\y != CAMY)
	aol_campan (\x - CAMX), (\y - CAMY), \speed
	.endif
	.set CAMX, \x
	.set CAMY, \y
	.endm

	@ KYOGRE bobbing, RAYQUAZA hovering and MEWTWO hovering: lost whenever the camera has been away from them
	.macro aol_sea_bob_k
	aol_float_start LOCALID_AOL_SEA_KYOGRE, 0, 0, FLOAT_BOB
	.endm
	.macro aol_sea_hover_r
	aol_float_start LOCALID_AOL_SEA_RAYQUAZA, 0, 0, FLOAT_FLAP | FLOAT_BOB
	turnobject LOCALID_AOL_SEA_RAYQUAZA, DIR_SOUTH
	.endm
	.macro aol_sea_bob_m
	aol_float_start LOCALID_AOL_SEA_MEWTWO, 0, 0, FLOAT_BOB
	turnobject LOCALID_AOL_SEA_MEWTWO, DIR_WEST
	.endm

	.macro aol_sea_stage which:req, stage:req
	setvar VAR_0x8004, \which
	setvar VAR_0x8005, \stage
	special AoL_SeaWailordStage
	.endm

	@ from one stage to another, a stage every SEA_RISE_FRAMES frames; doesn't wait
	@ 1 = room for the fight against RAYQUAZA's attacks (no wave crests, the downpour at 16 drops), 0 = normal
	.macro aol_sea_room on:req
	setvar VAR_0x8004, \on
	special AoL_SeaMakeRoom
	.endm

	.macro aol_sea_move which:req, from:req, to:req
	setvar VAR_0x8004, \which
	setvar VAR_0x8005, \from
	setvar VAR_0x8006, \to
	setvar VAR_0x8007, SEA_RISE_FRAMES
	special AoL_SeaWailordMove
	.endm

AoL_EventScript_OpenSea::
	lockall
	setvar VAR_TEMP_1, 2
	special AoL_SeaResume      @ the sea's sprites (a map load wipes the ones ON_RESUME made)
	hidefollower
	delay 100
	@ ------------------------------------------------ alone, in the storm
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_SeaLookAround
	waitmovement 0
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
	aol_fx_shake 2, 12, 2
	waitmoncry
	playse SE_PIN
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	delay 20
	@ ------------------------------------------------ the titans, already at it
	@ Test 97: GROUDON, KYOGRE and RAYQUAZA are double size and far apart, so no shot holds all three: each attack
	@ is the attacker close up, the camera travelling with the attack, then the hit ( (design note)
	@ camera angle movements").
	aol_cam CAM_G, 2
	delay 16
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
	applymovement LOCALID_AOL_SEA_GROUDON, AoL_Movement_SeaStomp
	aol_fx_shake 2, 12, 2
	waitmovement 0
	waitmoncry
	delay 30
	@ FIRE BLAST across the water
	playse SE_M_FLAMETHROWER
	aol_fx_stream PT_G_MOUTH, PT_K_BODY, 0, 44
	delay 10
	aol_cam CAM_K, 8
	aol_sea_bob_k
	aol_fx_wait
	playse SE_M_FLAME_WHEEL2
	aol_fx_burst PT_K_BODY, 6
	aol_fx_burst SEA_K, SEA_KY, 24, -36, 6, 6
	aol_sea_knock LOCALID_AOL_SEA_KYOGRE, 8, 1
	aol_fx_wait
	@ KYOGRE answers with HYDRO PUMP
	applymovement LOCALID_AOL_SEA_KYOGRE, AoL_Movement_SeaSwimAngry
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	waitmovement 0
	waitmoncry
	delay 20
	playse SE_M_HYDRO_PUMP
	aol_fx_stream PT_K_MOUTH, PT_G_BODY, 1, 44
	delay 10
	aol_cam CAM_G, 8
	aol_fx_wait
	aol_fx_burst PT_G_BODY, 5
	aol_fx_burst SEA_G, SEA_GY, 24, -40, 5, 6
	aol_sea_knock LOCALID_AOL_SEA_GROUDON, -8
	playmoncry SPECIES_GROUDON, CRY_MODE_WEAK
	waitmoncry
	aol_fx_wait
	delay 20
	@ ------------------------------------------------ AQUA's WAILORD: ARCHIE and MAXIE
	aol_cam CAM_AQUA, 8
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	applymovement LOCALID_AOL_SEA_MAXIE, AoL_Movement_SeaQueasy    @
	waitmovement 0
	msgbox AoL_Text_Sea_Maxie1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SEA_ARCHIE, AoL_Movement_SeaPoint
	waitmovement 0
	msgbox AoL_Text_Sea_Archie1, MSGBOX_DEFAULT
	closemessage
	delay 20
	@ ARCHIE spots you
	playse SE_PIN
	applymovement LOCALID_AOL_SEA_ARCHIE, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_Sea_ArchieSpots, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SEA_ARCHIE, AoL_Movement_SeaPoint
	waitmovement 0
	@ ------------------------------------------------ KYOGRE's waves come for you
	@ Test 98: you are out on your own, west of the Wailords' lane; the wave rolls out past AQUA's WAILORD's nose
	@ and along the lane to you, and the camera with it
	aol_cam CAM_K, 8
	aol_sea_bob_k
	applymovement LOCALID_AOL_SEA_KYOGRE, AoL_Movement_SeaSwimAngry
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	waitmovement 0
	playse SE_M_SURF
	aol_fx_rings PT_K_MOUTH, 1, 0, 3, 8, 1, 26
	aol_fx_shake 2, 40, 2
	aol_fx_burst 31, 21, 0, -4, 5, 4
	aol_fx_burst 28, 21, 8, 0, 5, 14
	delay 34                                    @ (the GBA has 16 task slots: effects must finish before the camera can go)
	aol_fx_wait
	aol_fx_burst 24, 22, 0, -4, 5, 16
	aol_fx_burst 21, 22, 8, 0, 5, 30
	aol_fx_burst 19, 22, 8, -4, 5, 40
	aol_cam CAM_RESCUE, 8                       @ the wave rolls west, and the camera with it, to you
	delay 20
	@ ... and LATIAS and LATIOS come streaking out of the rain
	clearflag FLAG_TEMP_14
	clearflag FLAG_TEMP_1C
	addobject LOCALID_AOL_SEA_LATIAS
	addobject LOCALID_AOL_SEA_LATIOS
	aol_float_start LOCALID_AOL_SEA_LATIAS, LAS_DX - 90, -150, FLOAT_FLAP | FLOAT_HIDDEN
	aol_float_start LOCALID_AOL_SEA_LATIOS, LOS_DX - 50, -170, FLOAT_FLAP | FLOAT_HIDDEN
	playse SE_M_FLY
	aol_float_line LOCALID_AOL_SEA_LATIOS, LOS_DX + 82, -30, 34, 1, 0
	aol_float_line LOCALID_AOL_SEA_LATIAS, LAS_DX + 30, -20, 30, 1
	aol_float_wait LOCALID_AOL_SEA_LATIOS
	turnobject LOCALID_AOL_SEA_LATIAS, DIR_EAST
	turnobject LOCALID_AOL_SEA_LATIOS, DIR_EAST
	aol_float_flags LOCALID_AOL_SEA_LATIAS, FLOAT_FLAP | FLOAT_BOB
	aol_float_flags LOCALID_AOL_SEA_LATIOS, FLOAT_FLAP | FLOAT_BOB
	@ MIST BALL and LUSTER PURGE, together, into the wave
	playmoncry SPECIES_LATIAS, CRY_MODE_ENCOUNTER
	playse SE_M_PSYBEAM
	aol_fx_psychic SEA_LAS, SEA_LY, LAS_DX + 50, -20, SEA_PX + 5, SEA_PY + 1, 8, -2
	waitmoncry
	playmoncry SPECIES_LATIOS, CRY_MODE_ENCOUNTER
	playse SE_M_DRAGON_RAGE
	aol_fx_stream SEA_LOS, SEA_LY, LOS_DX + 102, -30, SEA_PX + 5, SEA_PY + 1, 8, 0, 2, 22
	aol_fx_wait
	playse SE_M_EXPLOSION
	aol_fx_burst SEA_PX + 5, SEA_PY + 1, 8, -4, 3
	aol_fx_burst SEA_PX + 4, SEA_PY + 1, 12, 2, 5, 4
	aol_fx_burst SEA_PX + 6, SEA_PY + 1, 4, 2, 5, 8
	aol_fx_shake 3, 14, 2
	waitmoncry
	aol_fx_wait
	delay 20
	@ ------------------------------------------------ the rescue
	aol_float_line LOCALID_AOL_SEA_LATIOS, LOS_DX - 56, -26, 44, 3, 0
	aol_float_line LOCALID_AOL_SEA_LATIAS, LAS_DX - 44, -6, 44, 3, 0
	aol_cam CAM_US, 2
	aol_float_wait LOCALID_AOL_SEA_LATIAS
	turnobject LOCALID_AOL_SEA_LATIAS, DIR_EAST
	turnobject LOCALID_AOL_SEA_LATIOS, DIR_EAST
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	playbgm MUS_HELP, FALSE
	msgbox AoL_Text_Sea_Rescue1, MSGBOX_DEFAULT
	closemessage
	@ Test 98: BRENDAN swoops down on LATIAS and she takes you by the
	@ shoulders (OBJ_EVENT_GFX_AOL_LATIAS_CARRY_*, tools/four_regions/open_sea/latias_carry.py, his pick: tipped
	@ slightly towards the water). Your own sprite is hidden and goes on ahead to your place on BRENDAN's WAILORD
	@ while she carries the picture of you.
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	playse SE_M_GUST2
	aol_float_line LOCALID_AOL_SEA_LATIAS, LAS_DX + GRAB_X, GRAB_Y - CARRY_UP - 14, 22, 2
	aol_float_line LOCALID_AOL_SEA_LATIAS, LAS_DX + GRAB_X, GRAB_Y - CARRY_UP, 8, 1
	call AoL_EventScript_SeaGrab
	playse SE_M_WING_ATTACK
	aol_fx_burst SEA_PX, SEA_PY, 8, 8, 5
	aol_fx_shake 1, 10, 2
	special AoL_SeaPlayerOffSurf
	setvar VAR_0x8004, 0
	special AoL_SetPlayerVisible
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_SeaToDeck     @ (unseen: the camera isn't following you)
	aol_float_line LOCALID_AOL_SEA_CARRY, LAS_DX + GRAB_X, GRAB_Y - 40, 24, 1
	aol_float_flags LOCALID_AOL_SEA_CARRY, FLOAT_FLAP | FLOAT_BOB
	msgbox AoL_Text_Sea_GotYou, MSGBOX_DEFAULT
	closemessage
	@ over to AQUA's WAILORD, with the fight going on behind
	playse SE_M_FLY
	aol_float_flags LOCALID_AOL_SEA_CARRY, FLOAT_FLAP
	aol_float_flags LOCALID_AOL_SEA_LATIOS, FLOAT_FLAP
	aol_float_line LOCALID_AOL_SEA_LATIOS, 16 * (AOL_SEA_STEVEN_X - SEA_LOS) - 20, -70, 120, 3, 0
	aol_float_line LOCALID_AOL_SEA_CARRY, DROP_X, DROP_Y - 34, 120, 3, 0
	aol_cam CAM_HEROES, 2
	aol_float_wait LOCALID_AOL_SEA_CARRY
	aol_float_flags LOCALID_AOL_SEA_CARRY, FLOAT_FLAP | FLOAT_BOB
	waitmovement OBJ_EVENT_ID_PLAYER
	aol_sea_bob_k
	@ BRENDAN throws his WAILORD's ball into the sea under you
	msgbox AoL_Text_Sea_GoWailord, MSGBOX_DEFAULT
	closemessage
	aol_fx_ball SEA_LAS, SEA_LY, DROP_X + 10, DROP_Y - 70, AOL_SEA_DECK_X - 2, 22, 8, 4, 1, AOL_BALL_POKE
	aol_fx_wait
	@ a shadow under you
	aol_sea_stage AOL_SEA_WAILORD_OURS, AOL_SEA_OURS_SHADOW
	delay 24
	aol_sea_stage AOL_SEA_WAILORD_OURS, AOL_SEA_OURS_SHADOW2
	playse SE_M_EARTHQUAKE
	aol_fx_shake 1, 30, 2
	delay 50
	@ it breaks the surface right under you, nose to nose with AQUA's, and keeps coming
	playmoncry SPECIES_WAILORD, CRY_MODE_ENCOUNTER
	playse SE_M_DIVE
	aol_sea_move AOL_SEA_WAILORD_OURS, AOL_SEA_OURS_SURFACE, AOL_SEA_OURS_FULL
	aol_fx_shake 2, 60, 2
	aol_fx_burst 29, 22, 8, -2, 5
	aol_fx_burst 27, 22, 0, -2, 5, 4
	aol_fx_burst 30, 22, 8, -2, 5, 12
	aol_fx_burst 25, 22, 0, -2, 5, 30
	aol_fx_burst 22, 22, 0, -2, 5, 44
	aol_fx_burst 20, 22, 8, -2, 5, 60
	aol_fx_burst 18, 22, 0, -2, 5, 80
	aol_fx_burst 28, 22, 0, -2, 5, 96
	delay SEA_REACH_FRAMES
	aol_fx_wait
	delay 30
	@ she sets you down on its head, right by ARCHIE and MAXIE
	aol_float_line LOCALID_AOL_SEA_CARRY, DROP_X, DROP_Y, 26, 3
	playse SE_M_WING_ATTACK
	call AoL_EventScript_SeaDrop
	setvar VAR_0x8004, 1
	special AoL_SetPlayerVisible
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_SeaLand
	waitmovement 0
	playse SE_LEDGE
	delay 16
	@ LATIAS and LATIOS set down on the back behind you
	aol_float_flags LOCALID_AOL_SEA_LATIAS, FLOAT_FLAP
	aol_float_flags LOCALID_AOL_SEA_LATIOS, FLOAT_FLAP
	aol_float_line LOCALID_AOL_SEA_LATIOS, 16 * (AOL_SEA_STEVEN_X - 1 - SEA_LOS) - 4, -4, 40, 3, 0
	aol_float_line LOCALID_AOL_SEA_LATIAS, 16 * (AOL_SEA_BRENDAN_X - 1 - SEA_LAS) - 4, -4, 36, 3, 0
	aol_float_wait LOCALID_AOL_SEA_LATIAS
	aol_float_wait LOCALID_AOL_SEA_LATIOS
	turnobject LOCALID_AOL_SEA_LATIAS, DIR_EAST
	turnobject LOCALID_AOL_SEA_LATIOS, DIR_EAST
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	delay 10
	@ BRENDAN hops forward off LATIAS onto the WAILORD (a tile; his template place is where he lands) and calls
	@ her back
	removeobject LOCALID_AOL_SEA_LATIAS
	clearflag FLAG_TEMP_1B
	addobject LOCALID_AOL_SEA_LATIAS_EMPTY
	aol_float_start LOCALID_AOL_SEA_LATIAS_EMPTY, 16 * (AOL_SEA_BRENDAN_X - 1 - SEA_LAS) - 4, -4, FLOAT_FLAP
	turnobject LOCALID_AOL_SEA_LATIAS_EMPTY, DIR_EAST
	clearflag FLAG_TEMP_16
	setobjectxyperm LOCALID_AOL_SEA_BRENDAN, AOL_SEA_BRENDAN_X - 1, AOL_SEA_BRENDAN_Y
	addobject LOCALID_AOL_SEA_BRENDAN
	turnobject LOCALID_AOL_SEA_BRENDAN, DIR_EAST
	playse SE_LEDGE
	applymovement LOCALID_AOL_SEA_BRENDAN, AoL_Movement_SeaHopOff
	waitmovement 0
	setobjectxyperm LOCALID_AOL_SEA_BRENDAN, AOL_SEA_BRENDAN_X, AOL_SEA_BRENDAN_Y
	delay 12
	applymovement LOCALID_AOL_SEA_BRENDAN, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	aol_sea_recall LOCALID_AOL_SEA_LATIAS_EMPTY, AOL_SEA_BRENDAN_X, AOL_SEA_BRENDAN_Y, SEA_LAS, SEA_LY, 16 * (AOL_SEA_BRENDAN_X - 1 - SEA_LAS) + 4, -4
	@ ... and STEVEN off LATIOS
	removeobject LOCALID_AOL_SEA_LATIOS
	clearflag FLAG_TEMP_1D
	addobject LOCALID_AOL_SEA_LATIOS_EMPTY
	aol_float_start LOCALID_AOL_SEA_LATIOS_EMPTY, 16 * (AOL_SEA_STEVEN_X - 1 - SEA_LOS) - 4, -4, FLOAT_FLAP
	turnobject LOCALID_AOL_SEA_LATIOS_EMPTY, DIR_EAST
	clearflag FLAG_TEMP_15
	setobjectxyperm LOCALID_AOL_SEA_STEVEN, AOL_SEA_STEVEN_X - 1, AOL_SEA_STEVEN_Y
	addobject LOCALID_AOL_SEA_STEVEN
	turnobject LOCALID_AOL_SEA_STEVEN, DIR_EAST
	playse SE_LEDGE
	applymovement LOCALID_AOL_SEA_STEVEN, AoL_Movement_SeaHopOff
	waitmovement 0
	setobjectxyperm LOCALID_AOL_SEA_STEVEN, AOL_SEA_STEVEN_X, AOL_SEA_STEVEN_Y
	delay 12
	applymovement LOCALID_AOL_SEA_STEVEN, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	aol_sea_recall LOCALID_AOL_SEA_LATIOS_EMPTY, AOL_SEA_STEVEN_X, AOL_SEA_STEVEN_Y, SEA_LOS, SEA_LY, 16 * (AOL_SEA_STEVEN_X - 1 - SEA_LOS) + 4, -4
	applymovement LOCALID_AOL_SEA_BRENDAN, Common_Movement_FaceRight
	applymovement LOCALID_AOL_SEA_STEVEN, Common_Movement_FaceRight
	waitmovement 0
	playbgm MUS_ABNORMAL_WEATHER, FALSE
	msgbox AoL_Text_Sea_Brendan1, MSGBOX_DEFAULT
	msgbox AoL_Text_Sea_Steven1, MSGBOX_DEFAULT
	closemessage
	@ everyone turns to the fight
	applymovement LOCALID_AOL_SEA_BRENDAN, Common_Movement_FaceUp
	applymovement LOCALID_AOL_SEA_STEVEN, Common_Movement_FaceUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	@ ------------------------------------------------ the fight goes on
	aol_cam CAM_K, 8
	aol_sea_bob_k
	@ ORIGIN PULSE: rings of water roll out from KYOGRE and over the islet
	applymovement LOCALID_AOL_SEA_KYOGRE, AoL_Movement_SeaSwimAngry
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	waitmovement 0
	playse SE_M_SURF
	aol_fx_rings PT_K_MOUTH, 1, 0, 3, 8, 1, 26
	delay 20
	aol_fx_stream PT_K_MOUTH, PT_G_BODY, 3, 40
	delay 10
	aol_cam CAM_G, 8
	aol_fx_wait
	aol_fx_burst PT_G_BODY, 5
	aol_fx_burst SEA_G, SEA_GY, 24, -28, 5, 8
	aol_sea_knock LOCALID_AOL_SEA_GROUDON, -8
	waitmoncry
	aol_fx_wait
	@ GROUDON stamps the rock and the sea erupts under KYOGRE
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
	applymovement LOCALID_AOL_SEA_GROUDON, AoL_Movement_SeaStomp
	waitmovement 0
	playse SE_M_EARTHQUAKE
	aol_fx_shake 3, 30, 2
	aol_fx_tint 4, 5, 10, 30, 20
	aol_cam CAM_K, 8
	aol_sea_bob_k
	aol_fx_burst SEA_K, SEA_KY, -16, -24, 2
	aol_fx_burst SEA_K, SEA_KY, 28, -20, 6, 6
	aol_fx_burst PT_K_BODY, 3, 12
	aol_fx_burst SEA_K, SEA_KY, 8, -36, 7, 18
	aol_sea_knock LOCALID_AOL_SEA_KYOGRE, 8, 1
	waitmoncry
	playmoncry SPECIES_KYOGRE, CRY_MODE_WEAK
	waitmoncry
	aol_fx_wait
	@ ------------------------------------------------ what it's for
	aol_cam CAM_HEROES, 8
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_Sea_Brendan2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SEA_STEVEN, Common_Movement_FaceUp
	waitmovement 0
	delay 30
	msgbox AoL_Text_Sea_Steven2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SEA_STEVEN, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_Sea_Brendan2b, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	@ ------------------------------------------------ MAXIE and ARCHIE: two on one, face to face (test 98)
	aol_cam CAM_AQUA, 8
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	applymovement LOCALID_AOL_SEA_ARCHIE, Common_Movement_FaceLeft
	applymovement LOCALID_AOL_SEA_MAXIE, Common_Movement_FaceLeft
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_AOL_SEA_ARCHIE, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_Sea_ArchieChallenge, MSGBOX_DEFAULT
	closemessage
	@ Test 99: "just make it a double battle with steven and the player. against both archie and
	@ maxie". Test 100: "make steve tell brendan to give his pokemon a break (latias and latios
	@ flew them there and theyre using wailord to stand at the moment). thats his reason for jumping in to battle with
	@ the player instead." BRENDAN offering to fight first and the exact lines are my calls.
	aol_cam CAM_BAT, 8                          @ both WAILORDS in shot: the three of you, and the two of them
	applymovement LOCALID_AOL_SEA_BRENDAN, Common_Movement_FaceRight
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_AOL_SEA_BRENDAN, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_Sea_BrendanJoin, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SEA_STEVEN, Common_Movement_FaceRight
	waitmovement 0
	applymovement LOCALID_AOL_SEA_BRENDAN, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_Sea_StevenRest, MSGBOX_DEFAULT
	closemessage
	msgbox AoL_Text_Sea_BrendanRest, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SEA_BRENDAN, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_Sea_StevenTag, MSGBOX_DEFAULT
	closemessage
	aol_camreturn 4
	cleartrainerflag TRAINER_JOHTO_AOL_H_MAXIE_SKY_PILLAR
	cleartrainerflag TRAINER_JOHTO_AOL_H_ARCHIE_SKY_PILLAR
	@ Test 100: "make it a 12 on 12 duo battle meaing everyone is using 6 pokemon each". The engine
	@ keeps four full parties in a multi battle (gParties), so you bring all six and switch between them freely, and
	@ STEVEN, MAXIE and ARCHIE have six each. Started by hand rather than with multi_2_vs_2: that macro saves your
	@ party first and loads it back afterwards (through a pick-three list that isn't used now), which would undo
	@ the battle's damage, experience and levels.
	@ AoL_StartSeaMultiBattle (src/battle_setup.c) also says where the battle goes back to: losing whites you out
	@ there and then, as any trainer battle does.
	setmultitrainerbattle TRAINER_JOHTO_AOL_H_MAXIE_SKY_PILLAR, AoL_Text_Sea_MaxieDefeat, TRAINER_JOHTO_AOL_H_ARCHIE_SKY_PILLAR, AoL_Text_Sea_ArchieDefeat, PARTNER_AOL_STEVEN_SEA
	callnative AoL_StartSeaMultiBattle
	waitstate
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, AoL_EventScript_OpenSeaWhiteOut
AoL_EventScript_OpenSeaAfterBattle:
	hidefollower
	.set CAMX, AOL_SEA_DECK_X      @ the battle gave the camera back to you
	.set CAMY, AOL_SEA_DECK_Y
	aol_cam CAM_AQUA, 8
	aol_sea_bob_k
	delay 20
	@ Test 99: "after archie and maxie lose they argue over their poor synergy between their sun
	@ reliant and rain reliant teams" (their teams for this battle are sun and rain teams now; the lines are my draft)
	applymovement LOCALID_AOL_SEA_ARCHIE, Common_Movement_FaceRight
	applymovement LOCALID_AOL_SEA_MAXIE, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_Sea_Bicker, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SEA_ARCHIE, Common_Movement_FaceLeft
	waitmovement 0
	delay 10
	msgbox AoL_Text_Sea_TooLate, MSGBOX_DEFAULT
	closemessage
	@ ------------------------------------------------ the sky answers
	fadeoutbgm 1
	aol_cam CAM_MID, 8                          @ GROUDON at one side of the shot, KYOGRE at the other, the sky between
	aol_sea_bob_k
	delay 30
	playse SE_THUNDER
	aol_fx_tint 5, 10, 2, 4, 12
	aol_fx_bolt 28, 18, 8, 0
	aol_fx_shake 2, 12, 2
	delay 50
	playse SE_THUNDER2
	aol_fx_tint 5, 12, 2, 6, 14
	aol_fx_bolt 34, 18, 8, 0
	aol_fx_shake 2, 16, 2
	delay 40
	@ a roar from somewhere above the clouds, and the camera looks up
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	aol_fx_shake 1, 60, 3
	aol_cam CAM_SKY, 1
	waitmoncry
	delay 20
	@ RAYQUAZA streaks past through the storm, a long serpent (the author 8:38-8:55am: the flying sprite made from
	@ his picture, tools/four_regions/open_sea/rayquaza_serpent.py), and is gone
	clearflag FLAG_TEMP_1F
	addobject LOCALID_AOL_SEA_RAYFLY_HEAD       @ the two halves together, so their waves stay in step
	addobject LOCALID_AOL_SEA_RAYFLY_TAIL
	aol_float_start LOCALID_AOL_SEA_RAYFLY_HEAD, -270, 14, FLOAT_HIDDEN     @ (test 98: 1.5x, so further out)
	aol_float_start LOCALID_AOL_SEA_RAYFLY_TAIL, -270, 14, FLOAT_HIDDEN
	playse SE_M_RAZOR_WIND
	aol_float_line LOCALID_AOL_SEA_RAYFLY_TAIL, 280, -14, 130, 0, 0
	aol_float_line LOCALID_AOL_SEA_RAYFLY_HEAD, 280, -14, 130, 0
	removeobject LOCALID_AOL_SEA_RAYFLY_HEAD
	removeobject LOCALID_AOL_SEA_RAYFLY_TAIL
	setflag FLAG_TEMP_1F
	delay 20
	@ ------------------------------------------------ on BRENDAN's WAILORD
	aol_cam CAM_HEROES, 8
	playse SE_PIN
	applymovement LOCALID_AOL_SEA_BRENDAN, Common_Movement_ExclamationMark
	applymovement LOCALID_AOL_SEA_STEVEN, Common_Movement_ExclamationMark
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_Sea_Shape, MSGBOX_DEFAULT
	closemessage
	@ ------------------------------------------------ RAYQUAZA comes down
	aol_sea_room 1
	aol_cam CAM_SKY, 8
	playse SE_THUNDER
	aol_fx_tint 5, 14, 2, 8, 20
	aol_fx_shake 3, 20, 2
	delay 20
	playbgm MUS_RAYQUAZA_APPEARS, FALSE
	@ the clouds part and a shaft of light comes down where it will hover
	playse SE_M_MORNING_SUN
	aol_fx_beam SEA_R, 19, 8, 0, 2, 170
	aol_fx_sparkles SEA_R, 13, 8, 0, 2, 1, 44, 170, 3
	delay 50
	@ out of the light, circling down
	clearflag FLAG_TEMP_11
	addobject LOCALID_AOL_SEA_RAYQUAZA
	aol_float_start LOCALID_AOL_SEA_RAYQUAZA, 0, -250, FLOAT_FLAP | FLOAT_HIDDEN | FLOAT_FACE
	aol_float_line LOCALID_AOL_SEA_RAYQUAZA, 0, -50, 90, 1
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	aol_float_loop LOCALID_AOL_SEA_RAYQUAZA, 0, -26, 84, 26, 256, 130
	waitmoncry
	aol_float_line LOCALID_AOL_SEA_RAYQUAZA, 0, 0, 40, 1
	aol_sea_hover_r
	aol_fx_wait
	delay 20
	@ the roar, and the lightning answers it
	aol_cam CAM_MID, 2
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	aol_fx_rings PT_R_BODY, 2, 0, 3, 6, 1, 30
	aol_fx_shake 3, 30, 2
	playse SE_THUNDER
	aol_fx_bolt 27, 18, 8, 0
	aol_fx_bolt 35, 18, 8, 0
	aol_fx_tint 2, 8, 4, 16, 16
	waitmoncry
	aol_fx_wait
	@ GROUDON and KYOGRE roar back at it
	aol_cam CAM_GR, 4
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
	applymovement LOCALID_AOL_SEA_GROUDON, AoL_Movement_SeaStomp
	aol_fx_shake 2, 12, 2
	waitmovement 0
	waitmoncry
	aol_cam CAM_RK, 4
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	applymovement LOCALID_AOL_SEA_KYOGRE, AoL_Movement_SeaSwimAngry
	waitmovement 0
	waitmoncry
	@ DRAGON PULSE into the sea between them, and both are thrown back
	aol_cam CAM_MID, 4
	playse SE_M_DRAGON_RAGE
	aol_fx_stream PT_R_MOUTH, SEA_R, 19, 8, -6, 2, 30
	aol_fx_wait
	playse SE_M_EXPLOSION
	aol_fx_burst SEA_R, 19, 8, -8, 3
	aol_fx_burst 29, 19, 8, -6, 5, 6
	aol_fx_burst 33, 19, 8, -6, 5, 10
	aol_fx_shake 3, 16, 2
	aol_sea_knock LOCALID_AOL_SEA_GROUDON, -10
	aol_sea_knock LOCALID_AOL_SEA_KYOGRE, 10, 1
	playmoncry SPECIES_GROUDON, CRY_MODE_WEAK
	waitmoncry
	playmoncry SPECIES_KYOGRE, CRY_MODE_WEAK
	waitmoncry
	aol_fx_wait
	delay 30
	@ ------------------------------------------------ "Together!"
	aol_cam CAM_AQUA, 8
	msgbox AoL_Text_Sea_Together, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SEA_MAXIE, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_AOL_SEA_ARCHIE, AoL_Movement_SeaPoint
	waitmovement 0
	@ ------------------------------------------------ GROUDON and KYOGRE against RAYQUAZA
	aol_cam CAM_G, 8
	aol_sea_hover_r
	playbgm MUS_VS_RAYQUAZA, FALSE
	@ FIRE BLAST: the camera follows it up to RAYQUAZA, which rises clear of it
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
	applymovement LOCALID_AOL_SEA_GROUDON, AoL_Movement_SeaStomp
	waitmovement 0
	playse SE_M_FLAMETHROWER
	aol_fx_stream PT_G_MOUTH, PT_R_BODY, 0, 34
	delay 8
	aol_cam CAM_SKY, 8
	playse SE_M_SKY_UPPERCUT
	aol_float_line LOCALID_AOL_SEA_RAYQUAZA, 24, -44, 12, 1
	aol_fx_wait
	waitmoncry
	@ HYDRO PUMP catches it as it climbs
	aol_sea_bob_k
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	playse SE_M_HYDRO_PUMP
	aol_fx_stream PT_K_MOUTH, SEA_R, SEA_RY, 32, -92, 1, 34
	aol_fx_wait
	aol_fx_burst SEA_R, SEA_RY, 32, -92, 5
	aol_fx_burst SEA_R, SEA_RY, 20, -76, 0, 4
	aol_float_line LOCALID_AOL_SEA_RAYQUAZA, 8, -30, 8, 1
	waitmoncry
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	aol_fx_shake 2, 16, 2
	waitmoncry
	aol_fx_wait
	@ DRAGON PULSE, straight back at KYOGRE: the camera follows it down
	playse SE_M_DRAGON_RAGE
	aol_fx_stream SEA_R, SEA_RY, 16, -100, PT_K_BODY, 2, 34
	delay 8
	aol_cam CAM_K, 8
	aol_fx_wait
	playse SE_M_EXPLOSION
	aol_fx_burst PT_K_BODY, 2
	aol_fx_burst SEA_K, SEA_KY, 24, -30, 5, 6
	aol_fx_shake 3, 12, 2
	aol_sea_knock LOCALID_AOL_SEA_KYOGRE, 10, 1
	playmoncry SPECIES_KYOGRE, CRY_MODE_WEAK
	waitmoncry
	aol_fx_wait
	@ EXTREME SPEED: it streaks down at GROUDON and strikes
	aol_cam CAM_GR, 8
	playse SE_M_RAZOR_WIND
	aol_float_line LOCALID_AOL_SEA_RAYQUAZA, -64, 22, 10, 2
	playse SE_M_MEGA_KICK
	aol_fx_slash PT_G_BODY, 3
	aol_fx_burst SEA_G, SEA_GY, 20, -60, 0
	aol_fx_shake 3, 12, 2
	aol_sea_knock LOCALID_AOL_SEA_GROUDON, -12
	aol_float_line LOCALID_AOL_SEA_RAYQUAZA, 0, 0, 24, 1
	playmoncry SPECIES_GROUDON, CRY_MODE_WEAK
	waitmoncry
	aol_fx_wait
	delay 10
	@ GROUDON's EARTH POWER and KYOGRE's ORIGIN PULSE, together
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
	applymovement LOCALID_AOL_SEA_GROUDON, AoL_Movement_SeaStomp
	waitmovement 0
	playse SE_M_EARTHQUAKE
	aol_fx_shake 2, 40, 2
	aol_fx_earthpower PT_G_FEET, SEA_R, 19, 8, 0, PT_R_BODY
	waitmoncry
	aol_cam CAM_RK, 8
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	playse SE_M_SURF
	aol_fx_rings PT_K_MOUTH, 1, 0, 3, 8, 1, 26
	aol_fx_stream PT_K_MOUTH, PT_R_BODY, 1, 30
	aol_fx_wait
	playse SE_M_EXPLOSION
	aol_fx_burst PT_R_BODY, 3
	aol_fx_burst SEA_R, SEA_RY, -8, -32, 2, 6
	aol_fx_burst SEA_R, SEA_RY, 24, -64, 2, 10
	aol_fx_shake 4, 20, 2
	aol_fx_tint 5, 10, 2, 6, 12
	aol_float_line LOCALID_AOL_SEA_RAYQUAZA, 22, -10, 10, 1
	waitmoncry
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	waitmoncry
	aol_fx_wait
	delay 20
	@ RAYQUAZA climbs up into the storm...
	aol_cam CAM_SKY, 4
	aol_float_flags LOCALID_AOL_SEA_RAYQUAZA, FLOAT_FLAP | FLOAT_FACE
	playse SE_M_FLY
	aol_float_line LOCALID_AOL_SEA_RAYQUAZA, 0, -260, 30, 2
	delay 30
	aol_cam CAM_MID, 4
	playse SE_THUNDER2
	aol_fx_tint 5, 12, 2, 6, 12
	aol_fx_bolt SEA_R, 18, 8, 0
	delay 40
	@ ... and comes down between them like a falling star (DRAGON ASCENT)
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	playse SE_M_SKY_UPPERCUT
	aol_fx_beam SEA_R, 19, 8, 0, 2, 30
	aol_float_line LOCALID_AOL_SEA_RAYQUAZA, 0, 40, 16, 2
	playse SE_M_SELF_DESTRUCT
	aol_fx_burst SEA_R, 19, 8, -8, 3
	aol_fx_burst 28, 19, 8, -6, 3, 6
	aol_fx_burst 34, 19, 0, -6, 3, 10
	aol_fx_burst SEA_R, 19, 8, -2, 5, 14
	aol_fx_rings SEA_R, 18, 8, 0, 5, 0, 2, 8, 1, 30
	aol_fx_shake 4, 40, 2
	aol_fx_tint 5, 16, 2, 10, 24
	aol_sea_knock LOCALID_AOL_SEA_GROUDON, -14
	aol_sea_knock LOCALID_AOL_SEA_KYOGRE, 14, 1
	waitmoncry
	playmoncry SPECIES_GROUDON, CRY_MODE_WEAK
	waitmoncry
	playmoncry SPECIES_KYOGRE, CRY_MODE_WEAK
	waitmoncry
	aol_fx_wait
	aol_float_line LOCALID_AOL_SEA_RAYQUAZA, 0, 0, 30, 1
	aol_sea_hover_r
	@ it roars over them
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	aol_fx_rings PT_R_BODY, 2, 0, 2, 8, 1, 24
	aol_fx_shake 2, 20, 2
	waitmoncry
	aol_fx_wait
	delay 20
	aol_cam CAM_AQUA, 8
	msgbox AoL_Text_Sea_TooStrong, MSGBOX_DEFAULT
	closemessage
	@ ------------------------------------------------ GIOVANNI, at the last moment, on his GYARADOS
	@ It hovers up in the corner of the shot, its tail off the edge ( (design note)
	@ to be fully in frame all the time"); its tiles are where it hovers, so it needs no float once it has arrived.
	playmoncry SPECIES_GYARADOS, CRY_MODE_ENCOUNTER
	aol_cam CAM_GIO, 8
	aol_sea_hover_r
	aol_sea_bob_k
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	clearflag FLAG_TEMP_12
	clearflag FLAG_TEMP_1E
	addobject LOCALID_AOL_SEA_GIOVANNI          @ the two halves together, so their waves stay in step
	addobject LOCALID_AOL_SEA_GYARADOS_TAIL
	aol_float_start LOCALID_AOL_SEA_GIOVANNI, 200, -90, FLOAT_HIDDEN
	aol_float_start LOCALID_AOL_SEA_GYARADOS_TAIL, 200, -90, FLOAT_HIDDEN
	playse SE_M_FLY
	aol_float_line LOCALID_AOL_SEA_GYARADOS_TAIL, 0, 0, 80, 1, 0
	aol_float_line LOCALID_AOL_SEA_GIOVANNI, 0, 0, 80, 1
	waitmoncry
	msgbox AoL_Text_Sea_Giovanni1, MSGBOX_DEFAULT
	closemessage
	@ the MASTER BALL, out in front of him
	aol_fx_ball PT_GIO, PT_M2, 1, AOL_BALL_MASTER
	aol_fx_wait
	clearflag FLAG_TEMP_13
	addobject LOCALID_AOL_SEA_MEWTWO
	aol_sea_bob_m
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	waitmoncry
	msgbox AoL_Text_Sea_Giovanni1b, MSGBOX_DEFAULT
	closemessage
	@ ------------------------------------------------ three against one
	@ one slow look along the line: GROUDON, RAYQUAZA above, KYOGRE and MEWTWO
	playbgm MUS_RG_VS_MEWTWO, FALSE
	aol_cam CAM_G, 8
	delay 20
	aol_cam CAM_RK, 2
	aol_sea_bob_k
	aol_sea_bob_m
	delay 10
	@ RAYQUAZA turns on MEWTWO first: DRAGON PULSE, and MEWTWO's barrier holds
	aol_cam CAM_RM, 4
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	playse SE_M_DRAGON_RAGE
	aol_fx_stream PT_R_MOUTH, PT_M2, 2, 30
	delay 16
	playse SE_M_BARRIER
	aol_fx_rings PT_M2, 1, 0, 3, 6
	aol_fx_wait
	waitmoncry
	@ FIRE BLAST from GROUDON (the camera follows it in), SHADOW BALL from MEWTWO and HYDRO PUMP from KYOGRE, at once
	aol_cam CAM_G, 8
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
	applymovement LOCALID_AOL_SEA_GROUDON, AoL_Movement_SeaStomp
	waitmovement 0
	playse SE_M_FLAMETHROWER
	aol_fx_stream PT_G_MOUTH, SEA_R, SEA_RY, -6, -40, 0, 40
	delay 8
	aol_cam CAM_SKY, 8
	aol_sea_bob_m
	aol_sea_bob_k
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	aol_fx_shadowball AOL_SEA_MEWTWO_X, AOL_SEA_MEWTWO_Y, 2, 0, PT_R_BODY, 14, 16
	playse SE_M_HYDRO_PUMP
	aol_fx_stream PT_K_MOUTH, SEA_R, SEA_RY, 20, -30, 1, 30
	aol_fx_wait
	waitmoncry
	playse SE_M_EXPLOSION
	aol_fx_burst PT_R_BODY, 3
	aol_fx_burst SEA_R, SEA_RY, -10, -34, 2, 6
	aol_fx_burst SEA_R, SEA_RY, 26, -62, 6, 10
	aol_fx_shake 4, 24, 2
	aol_fx_tint 5, 10, 2, 6, 14
	aol_float_line LOCALID_AOL_SEA_RAYQUAZA, -6, 8, 8, 1
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	waitmoncry
	aol_fx_wait
	@ its last stand: it gathers the storm into one HYPER BEAM
	aol_cam CAM_RM, 4
	aol_float_line LOCALID_AOL_SEA_RAYQUAZA, 0, 0, 16, 1
	playse SE_M_CHARGE
	aol_fx_charge PT_R_MOUTH, 70, 2
	aol_fx_converge PT_R_MOUTH, 2, 10, 44, 30
	delay 20
	playse SE_THUNDER
	aol_fx_bolt SEA_R, SEA_RY, 8, -80
	aol_fx_tint 5, 10, 2, 4, 10
	delay 50
	aol_fx_wait
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	playse SE_M_HYPER_BEAM
	aol_fx_stream PT_R_MOUTH, PT_M2, 2, 40
	delay 8
	@ MEWTWO vanishes out of its path and back
	playse SE_M_TELEPORT
	aol_float_line LOCALID_AOL_SEA_MEWTWO, 0, -38, 6, 1
	aol_fx_wait
	playse SE_M_EXPLOSION
	aol_fx_burst AOL_SEA_MEWTWO_X, AOL_SEA_MEWTWO_Y, 14, 6, 3
	aol_fx_shake 3, 16, 2
	waitmoncry
	aol_fx_wait
	aol_float_line LOCALID_AOL_SEA_MEWTWO, 0, 0, 16, 1
	msgbox AoL_Text_Sea_Giovanni1c, MSGBOX_DEFAULT
	closemessage
	@ MEWTWO holds it with PSYCHIC
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	playse SE_M_PSYBEAM
	aol_fx_psychic AOL_SEA_MEWTWO_X, AOL_SEA_MEWTWO_Y, 2, 0, PT_R_BODY
	delay 20
	aol_fx_tint 0, 7, 8, 60, 16
	aol_fx_shake 2, 24, 2
	applymovement LOCALID_AOL_SEA_RAYQUAZA, AoL_Movement_SeaPinned
	waitmovement 0
	waitmoncry
	aol_fx_wait
	@ GROUDON and KYOGRE finish it together: EARTH POWER and ORIGIN PULSE
	aol_cam CAM_GR, 8
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
	applymovement LOCALID_AOL_SEA_GROUDON, AoL_Movement_SeaStomp
	waitmovement 0
	playse SE_M_EARTHQUAKE
	aol_fx_shake 2, 40, 2
	aol_fx_earthpower PT_G_FEET, SEA_R, 19, 8, 0, PT_R_BODY
	waitmoncry
	aol_cam CAM_RK, 8
	aol_sea_bob_k
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	playse SE_M_SURF
	aol_fx_rings PT_K_MOUTH, 1, 0, 3, 8, 1, 26
	aol_fx_stream PT_K_MOUTH, PT_R_BODY, 1, 30
	aol_fx_wait
	playse SE_M_SELF_DESTRUCT
	aol_fx_burst PT_R_BODY, 3
	aol_fx_burst SEA_R, SEA_RY, -12, -30, 2, 6
	aol_fx_burst SEA_R, SEA_RY, 28, -66, 2, 12
	aol_fx_shake 4, 30, 2
	aol_fx_tint 5, 14, 2, 8, 18
	waitmoncry
	aol_fx_wait
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_FAINT
	aol_float_line LOCALID_AOL_SEA_RAYQUAZA, 0, 26, 40, 1
	waitmoncry
	@ the MASTER BALL
	aol_cam CAM_GIO, 4
	aol_fx_ball PT_GIO, SEA_R, SEA_RY, 8, -22, 0, AOL_BALL_MASTER
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_SEA_RAYQUAZA
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_ballcatch 1
	aol_fx_wait
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	msgbox AoL_Text_Sea_Giovanni2, MSGBOX_DEFAULT
	closemessage
	@ ------------------------------------------------ GROUDON and KYOGRE are called back
	aol_cam CAM_AQUA, 8
	applymovement LOCALID_AOL_SEA_MAXIE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	aol_cam CAM_G, 8
	aol_sea_recall LOCALID_AOL_SEA_GROUDON, AOL_SEA_MAXIE_X, AOL_SEA_MAXIE_Y, PT_G_BODY
	aol_cam CAM_K, 8
	aol_sea_recall LOCALID_AOL_SEA_KYOGRE, AOL_SEA_ARCHIE_X, AOL_SEA_ARCHIE_Y, PT_K_BODY
	delay 20
	aol_cam CAM_GIO, 8
	msgbox AoL_Text_Sea_Giovanni3, MSGBOX_DEFAULT
	closemessage
	@ MEWTWO back in its ball, and GIOVANNI flies off west, over everyone and away
	aol_fx_psychic PT_GIO, PT_M2, 0, 1
	delay 18
	playse SE_BALL_OPEN
	aol_fx_burst PT_M2, 4
	removeobject LOCALID_AOL_SEA_MEWTWO
	aol_fx_wait
	delay 20
	playmoncry SPECIES_GYARADOS, CRY_MODE_ENCOUNTER
	playse SE_M_FLY
	aol_float_start LOCALID_AOL_SEA_GIOVANNI, 0, 0, 0
	aol_float_start LOCALID_AOL_SEA_GYARADOS_TAIL, 0, 0, 0
	aol_float_line LOCALID_AOL_SEA_GYARADOS_TAIL, -330, -110, 90, 2, 0
	aol_float_line LOCALID_AOL_SEA_GIOVANNI, -330, -110, 90, 2
	waitmoncry
	removeobject LOCALID_AOL_SEA_GIOVANNI
	removeobject LOCALID_AOL_SEA_GYARADOS_TAIL
	aol_sea_room 0
	aol_cam CAM_SINK, 8                         @ (test 98: lower, so they stay clear of the text box as they go down)
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	msgbox AoL_Text_Sea_AdminsLeave, MSGBOX_DEFAULT
	closemessage
	@
	playse SE_PIN
	applymovement LOCALID_AOL_SEA_MAXIE, AoL_Movement_SeaPanic
	waitmovement 0
	msgbox AoL_Text_Sea_MaxieRefuses, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SEA_ARCHIE, Common_Movement_FaceLeft
	waitmovement 0
	@ AQUA's WAILORD goes under with them on it (src/aol_sea.c keeps them on its back); MAXIE hopping about
	playmoncry SPECIES_WAILORD, CRY_MODE_ENCOUNTER
	playse SE_M_DIVE
	aol_sea_move AOL_SEA_WAILORD_THEIRS, AOL_SEA_THEIRS_FULL, AOL_SEA_THEIRS_FULL - 3
	aol_fx_shake 1, 60, 2
	aol_fx_burst 33, 22, 0, -2, 5, 10
	aol_fx_burst 38, 22, 0, -2, 5, 30
	aol_fx_burst 43, 22, 0, -2, 5, 50
	aol_fx_burst 36, 22, 0, -2, 5, 80
	applymovement LOCALID_AOL_SEA_MAXIE, AoL_Movement_SeaPanicHop
	delay 48
	waitmovement LOCALID_AOL_SEA_MAXIE
	@ only the top of its back is above the water: ARCHIE dives in
	msgbox AoL_Text_Sea_ArchieDives, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SEA_ARCHIE, AoL_Movement_SeaDiveIn
	waitmovement 0
	playse SE_M_DIVE
	aol_fx_burst AOL_SEA_ARCHIE_X, AOL_SEA_ARCHIE_Y, 8, 8, 5
	removeobject LOCALID_AOL_SEA_ARCHIE
	aol_fx_wait
	@ ... and MAXIE is left on the last of it
	playse SE_PIN
	applymovement LOCALID_AOL_SEA_MAXIE, AoL_Movement_SeaPanic
	waitmovement 0
	msgbox AoL_Text_Sea_MaxieLast, MSGBOX_DEFAULT
	closemessage
	aol_sea_move AOL_SEA_WAILORD_THEIRS, AOL_SEA_THEIRS_FULL - 3, AOL_SEA_THEIRS_SURFACE
	delay 24
	playse SE_M_DIVE
	aol_fx_burst AOL_SEA_MAXIE_X, AOL_SEA_MAXIE_Y, 8, 8, 5
	aol_fx_burst AOL_SEA_MAXIE_X, AOL_SEA_MAXIE_Y, 2, 4, 5, 6
	removeobject LOCALID_AOL_SEA_MAXIE
	delay 20
	aol_fx_burst 39, 22, 8, -4, 5
	aol_sea_stage AOL_SEA_WAILORD_THEIRS, AOL_SEA_THEIRS_NONE
	aol_fx_wait
	delay 50
	@ ------------------------------------------------ the three of you
	aol_cam CAM_HEROES, 8
	playbgm MUS_SAILING, FALSE   @ not fadedefaultbgm after a fadeoutbgm: the warp then waits forever for the music to stop
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_Sea_Steven3, MSGBOX_DEFAULT
	msgbox AoL_Text_Sea_Brendan3, MSGBOX_DEFAULT
	msgbox AoL_Text_Sea_Steven4, MSGBOX_DEFAULT
	msgbox AoL_Text_Sea_Brendan4, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_DEFEATED_RAYQUAZA
	setflag FLAG_DEFEATED_GROUDON
	setflag FLAG_DEFEATED_KYOGRE
	setflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA
	setflag FLAG_AOL_HIDE_SKY_PILLAR_ADMINS
	setvar VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE, 1   @ the LEAGUE opens (EverGrandeCity_PokemonLeague_1F)
	setvar VAR_ROUTE128_STATE, 2
	@ ------------------------------------------------ home across the sea ( (design note)
	@ of the heros sailing the oceans on wailord back to land"; his picks: side-on, and the storm clears near land)
	@ Test 100 ( (design note)
	@ all weird and light"): a plain fadescreen copies the colours on screen over the stored ones, and on screen they
	@ were already storm-darkened, or caught mid lightning flash. The voyage faded back in on the same screen and put
	@ the storm on top again, so the WAILORD and the three of you came out double-dark, or stuck bleached and pale
	@ when a flash had been caught. The hardware fade leaves the stored colours alone (the voyage fades back in the
	@ same way).
	fadescreenswapbuffers FADE_TO_BLACK
	special AoL_SeaVoyage
	waitstate
	setweather WEATHER_NONE
	aol_camreturn 16
	warpsilent MAP_EVER_GRANDE_CITY, 27, 49
	waitstate
	releaseall
	end

@ Saves from before test 91 that finished the old Route 128 scene but not Sky Pillar (VAR_ROUTE128_STATE 2,
@ the League still closed) owe this scene too: Route 128 sends them out to it.
@ lost the two-on-two: back to the last POKeMON CENTER; Route 128 sends you out to sea again (the scene is still owed)
AoL_EventScript_OpenSeaWhiteOut:
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate
	end

AoL_EventScript_OpenSeaOwed::
	goto_if_ne VAR_ROUTE128_STATE, 2, Common_EventScript_NopReturn
	goto_if_ne VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE, 0, Common_EventScript_NopReturn
	setvar VAR_ROUTE128_STATE, 1
	return

@ Route 128 with the scene still owed (you whited out against MAXIE and ARCHIE): straight back out to sea,
@ where it starts again from the top (the map is as you first found it).
AoL_EventScript_OpenSeaAgain::
	lockall
	msgbox AoL_Text_Sea_Again, MSGBOX_DEFAULT
	closemessage
	warp MAP_AOL_OPEN_SEA, AOL_SEA_PLAYER_X, AOL_SEA_PLAYER_Y
	waitstate
	releaseall
	end

AoL_Movement_SeaStomp:
	jump_in_place_right
	walk_in_place_fast_right
	step_end

AoL_Movement_SeaSwimAngry:
	walk_in_place_fast_left
	walk_in_place_fast_left
	walk_in_place_fast_left
	step_end

AoL_Movement_SeaPoint:
	walk_in_place_faster_left
	walk_in_place_faster_left
	step_end

AoL_Movement_SeaPinned:
	walk_in_place_faster_down
	walk_in_place_faster_down
	walk_in_place_faster_down
	walk_in_place_faster_down
	step_end

AoL_Movement_SeaLookAround:
	delay_16
	face_left
	delay_16
	delay_16
	delay_16
	face_down
	delay_16
	delay_16
	face_up
	delay_16
	delay_16
	delay_16
	face_right
	delay_16
	delay_16
	step_end

@ lifted by the WAILORD's back: AOL_SEA_RISE_TILES tiles up at its pace, standing still
AoL_Movement_SeaHopOff:
	jump_right
	step_end

@ test 98: while LATIAS carries the picture of you, your own (hidden) sprite goes on ahead from where you surfaced
@ to your place on BRENDAN's WAILORD
AoL_Movement_SeaToDeck:
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_up
	walk_faster_up
	face_right
	step_end

@ set down on the back
AoL_Movement_SeaLand:
	face_right
	delay_4
	step_end

@ LATIAS takes you by the shoulders: her own picture swapped for the one carrying you, LATIAS in the same place
AoL_EventScript_SeaGrab:
	removeobject LOCALID_AOL_SEA_LATIAS
	clearflag FLAG_TEMP_F
	addobject LOCALID_AOL_SEA_CARRY
	aol_float_start LOCALID_AOL_SEA_CARRY, LAS_DX + GRAB_X, GRAB_Y, FLOAT_FLAP
	turnobject LOCALID_AOL_SEA_CARRY, DIR_EAST
	return

@ ... and lets go of you
AoL_EventScript_SeaDrop:
	removeobject LOCALID_AOL_SEA_CARRY
	clearflag FLAG_TEMP_14
	addobject LOCALID_AOL_SEA_LATIAS
	aol_float_start LOCALID_AOL_SEA_LATIAS, DROP_X, DROP_Y - CARRY_UP, FLOAT_FLAP
	turnobject LOCALID_AOL_SEA_LATIAS, DIR_EAST
	return

@ MAXIE, queasy on the swell: he sways and hangs his head
AoL_Movement_SeaQueasy:
	face_down
	delay_16
	walk_in_place_slow_down
	face_left
	delay_8
	walk_in_place_slow_left
	face_down
	delay_16
	face_left
	step_end

AoL_Movement_SeaPanic:
	emote_double_exclamation_mark
	walk_in_place_faster_left
	walk_in_place_faster_right
	walk_in_place_faster_left
	walk_in_place_faster_right
	face_left
	step_end

@ hopping about as the back goes down under him
AoL_Movement_SeaPanicHop:
	jump_in_place_right
	jump_in_place_left
	jump_in_place_right
	face_left
	step_end

AoL_Movement_SeaDiveIn:
	jump_in_place_left
	step_end

@ ---------------------------------------------------------------- text (all of it my draft)
AoL_Text_Sea_Maxie1:
	.string "Maxie: Urgh… This wretched sea.\p"
	.string "It heaves, it rolls… it never\n"
	.string "once holds still…\p"
	.string "Archie: Fufufu! Gone a bit green,\n"
	.string "Maxie? Not much land out here!\p"
	.string "Maxie: Just… keep them at it.\p"
	.string "The harder they fight, the\n"
	.string "sooner it comes.\p"
	.string "Giovanni wants it down here by\n"
	.string "the time he arrives.$"

AoL_Text_Sea_Archie1:
	.string "Archie: Fufufu! Don't need telling!\p"
	.string "You heard the man, Kyogre!\n"
	.string "Hit him again!$"

AoL_Text_Sea_ArchieSpots:
	.string "Archie: Hm? There's somebody in\n"
	.string "the water!\p"
	.string "The kid from the cavern! Out here\n"
	.string "all on your own?\p"
	.string "Fufufu… Kyogre! Wash that brat\n"
	.string "off my ocean!$"

AoL_Text_Sea_Rescue1:
	.string "Brendan: {PLAYER}! Hang on!\p"
	.string "You came up in the middle of\n"
	.string "THAT, on your own?!\p"
	.string "Steven: We followed Aqua's sub as\n"
	.string "fast as Latias and Latios\l"
	.string "could fly.\p"
	.string "Brendan: Out of the water, now!\n"
	.string "Latias, grab {PLAYER}!$"

AoL_Text_Sea_GotYou:
	.string "Brendan: Got you! Hold on tight!\p"
	.string "You need something to stand on…\n"
	.string "and I know just the spot!$"

AoL_Text_Sea_GoWailord:
	.string "Brendan: Go, Wailord!$"

AoL_Text_Sea_Brendan1:
	.string "Brendan: Made it! You all right,\n"
	.string "{PLAYER}?\p"
	.string "This is my Wailord. Nothing out\n"
	.string "here is knocking us off him!$"

AoL_Text_Sea_Steven1:
	.string "Steven: Groudon and Kyogre,\n"
	.string "loosed together in open water.\p"
	.string "They weren't caught to be kept.\n"
	.string "They were caught to be set on\l"
	.string "each other.$"

AoL_Text_Sea_Brendan2:
	.string "Brendan: They'll tear each other\n"
	.string "apart! What does Giovanni get out\l"
	.string "of that?!$"

AoL_Text_Sea_Steven2:
	.string "Steven: …Look at the sky.\p"
	.string "Whenever Groudon and Kyogre\n"
	.string "clash, Rayquaza comes down from\l"
	.string "the heavens to stop them.\l"
	.string "It always has.$"

AoL_Text_Sea_Brendan2b:
	.string "Brendan: Then the fight is bait!\n"
	.string "It's Rayquaza he's after!\p"
	.string "{PLAYER}, Maxie and Archie are the\n"
	.string "ones giving the orders.\p"
	.string "Stop them, and this stops!$"

AoL_Text_Sea_ArchieChallenge:
	.string "Archie: Stop us? Fufufu… You've\n"
	.string "got some nerve, dropping in right\l"
	.string "under my nose, kid!\p"
	.string "Maxie: We only have to hold out\n"
	.string "a little longer. Two on one.\p"
	.string "…And then I am getting off\n"
	.string "this fish.$"

AoL_Text_Sea_BrendanJoin:
	.string "Brendan: Two on one? Not a\n"
	.string "chance! Count me in!$"

AoL_Text_Sea_StevenRest:
	.string "Steven: Not this time, Brendan.\p"
	.string "Latias and Latios flew us all the\n"
	.string "way out here, and your Wailord is\l"
	.string "what we're all standing on.\p"
	.string "Your Pokémon need a break.\n"
	.string "I'll fight alongside {PLAYER}.$"

AoL_Text_Sea_BrendanRest:
	.string "Brendan: …You're right. They've\n"
	.string "earned a rest.\p"
	.string "Go get them, you two!$"

AoL_Text_Sea_StevenTag:
	.string "Steven: Two on two, then.\p"
	.string "{PLAYER}, send out everything\n"
	.string "you've got. Six each!$"

AoL_Text_Sea_Bicker:
	.string "Maxie: Archie! Your wretched rain\n"
	.string "put out my sun every single turn!\p"
	.string "Archie: YOUR sun?! Your Torkoal\n"
	.string "dried up my sea before my Kingdra\l"
	.string "could even get going!\p"
	.string "Maxie: A Torkoal needs sunlight,\n"
	.string "you buffoon! That is the entire\l"
	.string "point of a Torkoal!\p"
	.string "Archie: And my lot need rain!\n"
	.string "Fufufu… Never could see past the\l"
	.string "end of your own volcano, eh?\p"
	.string "Maxie: Land and sea. We were\n"
	.string "never meant to fight together.\p"
	.string "Archie: First thing you've said\n"
	.string "all day that I agree with!$"

AoL_Text_Sea_MaxieDefeat:
	.string "Again… beaten by a child.$"

AoL_Text_Sea_ArchieDefeat:
	.string "Bwah! Not bad, kid!$"

AoL_Text_Sea_TooLate:
	.string "Maxie: …Hmph. Well fought.\n"
	.string "But you're too late.\p"
	.string "Archie: Look up, kid!$"

AoL_Text_Sea_Shape:
	.string "Brendan: Wh-what was that?!\p"
	.string "Something huge just went through\n"
	.string "the clouds!\p"
	.string "Steven: The fighting has called it\n"
	.string "down.\p"
	.string "It's coming.$"

AoL_Text_Sea_Together:
	.string "Archie: There it is! The master of\n"
	.string "the sky!\p"
	.string "Maxie: Now, Archie! Together,\n"
	.string "before it drives them apart!\p"
	.string "Groudon! Bring it down!\p"
	.string "Archie: Kyogre! Drag that snake\n"
	.string "into the sea!$"

AoL_Text_Sea_TooStrong:
	.string "Archie: Bwah?! It's taking on both\n"
	.string "of them at once… and winning!\p"
	.string "Maxie: Impossible… Not even Groudon\n"
	.string "and Kyogre together…$"

AoL_Text_Sea_Giovanni1:
	.string "Giovanni: Pathetic.\p"
	.string "Two legends between you, and you\n"
	.string "still need me.\p"
	.string "Go, Mewtwo.$"

AoL_Text_Sea_Giovanni1b:
	.string "Giovanni: Maxie. Archie.\n"
	.string "Don't let up.\p"
	.string "All three at once. Bring it down.\p"
	.string "Maxie: You heard him, Groudon!\p"
	.string "Archie: Give it everything you've\n"
	.string "got, Kyogre!$"

AoL_Text_Sea_Giovanni1c:
	.string "Giovanni: Mewtwo. Hold it.$"

AoL_Text_Sea_Giovanni2:
	.string "Giovanni: The master of the sky.\n"
	.string "Land, sea and sky, all in my\l"
	.string "hands.\p"
	.string "Maxie. Archie. Call them back.$"

AoL_Text_Sea_Giovanni3:
	.string "Giovanni: Magma keeps Groudon and\n"
	.string "Aqua keeps Kyogre, until I call\l"
	.string "for them.\p"
	.string "Archie: And when's that?\p"
	.string "Giovanni: When I say so.\p"
	.string "Brendan: Giovanni! Get down here\n"
	.string "and fight!\p"
	.string "Giovanni: Fight? I have what I\n"
	.string "came for.\p"
	.string "Steven. Brendan. And the child,\n"
	.string "again.\p"
	.string "Enjoy your little League while it\n"
	.string "lasts.$"

AoL_Text_Sea_AdminsLeave:
	.string "Archie: Tch. Like being a dog on\n"
	.string "a leash.\p"
	.string "Maxie: Then stay out of my way and\n"
	.string "follow orders, Archie.\p"
	.string "Archie: Bite me, Maxie.\p"
	.string "Wailord! Take us down!$"

AoL_Text_Sea_ArchieDives:
	.string "Archie: Fufufu! See you down there,\n"
	.string "Maxie!$"

AoL_Text_Sea_MaxieLast:
	.string "Maxie: Archie?! Don't you dare leave\n"
	.string "me out here on this… this…\p"
	.string "Glub-$"

AoL_Text_Sea_MaxieRefuses:
	.string "Maxie: …Down?\p"
	.string "Archie, you can't mean… under\n"
	.string "the water?!\p"
	.string "Archie: How d'you think we got out\n"
	.string "here? Fufufu! Hold your breath!\p"
	.string "Maxie: No! Wait! I demand to be\n"
	.string "taken back to dry la-$"

AoL_Text_Sea_Steven3:
	.string "Steven: Groudon, Kyogre, and now\n"
	.string "Rayquaza.\p"
	.string "Giovanni holds all three.$"

AoL_Text_Sea_Brendan3:
	.string "Brendan: Whatever he wants them\n"
	.string "for, it's bigger than Hoenn.$"

AoL_Text_Sea_Steven4:
	.string "Steven: {PLAYER}, you fought well\n"
	.string "today.\p"
	.string "The League closed its doors while\n"
	.string "Magma and Aqua ran loose. They'll\l"
	.string "open again now.\p"
	.string "Go and take it on. You've earned\n"
	.string "your place there.$"

AoL_Text_Sea_Brendan4:
	.string "Brendan: Next stop, Ever Grande!\p"
	.string "Hold on tight. Wailord's quicker\n"
	.string "than he looks!$"

AoL_Text_Sea_Again:
	.string "Out on the open sea, Groudon and\n"
	.string "Kyogre are still fighting…$"

