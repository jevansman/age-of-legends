@ Age of Legends test 167: Celestic's ruins while Dialga's rift is open.
@ "make it so the tunnel starts out as its normal temple like tunnel and then becomes more cave like with bones starting
@ to appear in the wall and all and by the time you get to the portal its a full on prehistoric looking cave. as you get
@ close enough to the portal a rampardos comes in from off screen and charges at you and an explamation mark appears
@ above your head and you dash into the portal to escape it."
@ The tunnel itself is LAYOUT_CELESTIC_TOWN_RUINS_AOL_RIFT (tools/aol167/ruins_rift.py, swapped in by AoL_RemapLayoutId).

@ fx helpers: who 0 = the legend (VAR_LAST_TALKED), 1 = you
	.macro aol_j_pt who:req, nudge=0
	.if \who == 0
	copyvar VAR_0x8004, VAR_LAST_TALKED
	.else
	setvar VAR_0x8004, LOCALID_PLAYER
	.endif
	setvar VAR_0x8005, \nudge
	special AoL_FxObjectPoint
	.endm
	.macro aol_j_sparkles who:req, nudge:req, color:req, mode:req, radius:req, frames:req, every=4
	aol_j_pt \who, \nudge
	setvar VAR_0x8006, \color
	setvar VAR_0x8007, \mode
	setvar VAR_0x8008, \radius
	setvar VAR_0x8009, \frames
	setvar VAR_0x800A, \every
	special AoL_FxSparkles
	.endm
	.macro aol_j_rings who:req, nudge:req, color:req, shrink:req, count:req, every:req, big=0, frames=0
	aol_j_pt \who, \nudge
	setvar VAR_0x8006, \color
	setvar VAR_0x8007, \shrink
	setvar VAR_0x8008, \count
	setvar VAR_0x8009, \every
	setvar VAR_0x800A, \big
	setvar VAR_0x800B, \frames
	special AoL_FxRings
	.endm
	.macro aol_j_burst who:req, nudge:req, kind:req, delay=0
	aol_j_pt \who, \nudge
	setvar VAR_0x8006, \kind
	setvar VAR_0x8007, \delay
	special AoL_FxBurst
	.endm
	.macro aol_j_beam who:req, nudge:req, color:req, hold:req, height=0
	aol_j_pt \who, \nudge
	setvar VAR_0x8006, \color
	setvar VAR_0x8007, \hold
	setvar VAR_0x8008, \height
	special AoL_FxBeam
	.endm
	.macro aol_j_blaze who:req, nudge:req, hw:req, hh:req, frames:req, every=0
	aol_j_pt \who, \nudge
	setvar VAR_0x8006, \hw
	setvar VAR_0x8007, \hh
	setvar VAR_0x8008, \frames
	setvar VAR_0x8009, \every
	special AoL_FxBlaze
	.endm
	.macro aol_j_converge who:req, nudge:req, what:req, count:req, radius:req, frames:req, stagger=0
	aol_j_pt \who, \nudge
	setvar VAR_0x8006, \what
	setvar VAR_0x8007, \count
	setvar VAR_0x8008, \radius
	setvar VAR_0x8009, \frames
	setvar VAR_0x800A, \stagger
	special AoL_FxConverge
	.endm
	.macro aol_j_scatter who:req, nudge:req, what:req, count:req, speed=0, frames=0
	aol_j_pt \who, \nudge
	setvar VAR_0x8006, \what
	setvar VAR_0x8007, \count
	setvar VAR_0x8008, \speed
	setvar VAR_0x8009, \frames
	special AoL_FxScatter
	.endm
	@ from the legend to you
	.macro aol_j_stream kind:req, frames=40
	aol_j_pt 1, -8
	copyvar VAR_0x8006, VAR_0x8004
	copyvar VAR_0x8007, VAR_0x8005
	aol_j_pt 0, -16
	setvar VAR_0x8008, \kind
	setvar VAR_0x8009, \frames
	setvar VAR_0x800A, 0
	special AoL_FxStream
	.endm
	.macro aol_j_ball ball:req, item:req
	setvar VAR_0x8002, \ball
	setvar VAR_0x8003, \item
	.endm


@ CelesticTown_Ruins' ON_TRANSITION calls this
AoL_EventScript_RuinsRiftSetup::
	setvar VAR_0x8004, 1                   @ AOL_RIFT_DIALGA
	specialvar VAR_RESULT, AoL_IsRiftOpen
	goto_if_eq VAR_RESULT, TRUE, AoL_EventScript_RuinsRiftSetupOpen
	setflag FLAG_TEMP_11                   @ no RAMPARDOS in the ordinary ruins
	setvar VAR_TEMP_8, 1                   @ and no rip to open
	return
AoL_EventScript_RuinsRiftSetupOpen:
	setflag FLAG_TEMP_11                   @ test 169: the RAMPARDOS only comes in the opening scene, from behind you
	setobjectxyperm 1, 9, 18               @ the elder, at the entrance (she stands by the painting otherwise)
	setobjectmovementtype 1, MOVEMENT_TYPE_FACE_RIGHT
	call_if_set FLAG_AOL_RIFT_DIALGA_OPENED, AoL_EventScript_RuinsRiftNoScene
	return
AoL_EventScript_RuinsRiftNoScene:
	setvar VAR_TEMP_8, 1
	return

AoL_EventScript_RuinsRampardosCry::
	lock
	playmoncry SPECIES_RAMPARDOS, CRY_MODE_ENCOUNTER
	waitmoncry
	release
	end

AoL_EventScript_RuinsRiftPainting::
	msgbox AoL_Text_RuinsRiftPainting, MSGBOX_SIGN
	end

AoL_Text_RuinsRiftPainting:
	.string "{PLAYER} examined the cave painting.\p"
	.string "It isn't the painting from before.\n"
	.string "It's red clay, and it looks new.\p"
	.string "A great beast stands under a shining\n"
	.string "diamond, with hand prints all round.\p"
	.string "The clay is still wet.$"

@ test 168: "lake trio should come before dialga palkia and giratina ... so we can get the crystals
@ which will open up the rips once we're in the spot ... have wild rampardos overworld sprite close to the rip. Once you
@ get to the spot that triggers the rip opening scene close it chases you and you run into the top"
@ Stepping up into the end cave (14-16,5, facing north): Azelf's ADAMANT CRYSTAL shines and flies to the old painting's
@ spot, the rip tears open, the RAMPARDOS by the far wall charges, you run for it. Once only (then the portal stays
@ open and the RAMPARDOS just stands guard).
AoL_EventScript_RuinsRampardos::
	lockall
	specialvar VAR_RESULT, GetPlayerFacingDirection
	goto_if_ne VAR_RESULT, DIR_NORTH, AoL_EventScript_RuinsRampardosNo
	setvar VAR_TEMP_8, 1
	getplayerxy VAR_TEMP_9, VAR_TEMP_A
	delay 8
	playse SE_M_COSMIC_POWER
	aol_j_sparkles 1, -8, 1, 4, 24, 50, 3
	aol_fx_wait
	msgbox AoL_Text_RuinsCrystalShines, MSGBOX_DEFAULT
	closemessage
	aol_j_pt 1, -8
	aol_fxpt VAR_0x8006, VAR_0x8007, 10, 3, 8, 0
	setvar VAR_0x8008, 0
	setvar VAR_0x8009, 40
	setvar VAR_0x800A, 1
	special AoL_FxRelic
	aol_fx_wait
	setflag FLAG_AOL_RIFT_DIALGA_OPENED
	playse SE_M_DETECT
	aol_fx_shake 2, 24, 2
	aol_fx_rings 10, 3, 8, 0, 1, 0, 3, 8, 1, 24
	aol_fx_portal 10, 3, 8, 0, 0xFFFF, 1
	aol_fx_sparkles 10, 3, 8, 0, 1, 3, 32, 30, 2
	delay 30
	@ test 169:
	@ heavy footsteps, you turn round, it comes running up the tunnel the way you came, stops, roars, then charges
	playse SE_M_STRENGTH
	aol_fx_shake 1, 8, 2
	delay 24
	playse SE_M_STRENGTH
	aol_fx_shake 2, 8, 2
	delay 20
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	clearflag FLAG_TEMP_11
	setobjectxyperm LOCALID_AOL_RUINS_RAMPARDOS, 5, 8
	addobject LOCALID_AOL_RUINS_RAMPARDOS
	applymovement LOCALID_AOL_RUINS_RAMPARDOS, AoL_Movement_RuinsRampardosRunUp
	playse SE_M_STRENGTH
	waitmovement LOCALID_AOL_RUINS_RAMPARDOS
	applymovement LOCALID_PLAYER, AoL_Movement_RuinsPlayerShock
	playse SE_PIN
	waitmovement 0
	playmoncry SPECIES_RAMPARDOS, CRY_MODE_ROAR_1
	aol_fx_shake 3, 30, 2
	aol_fx_burst 15, 7, 8, 0, 7
	aol_fx_burst 14, 8, 8, 0, 7, 6
	aol_fx_burst 16, 8, 8, 0, 7, 12
	aol_fx_rings 15, 7, 8, -8, 4, 0, 2, 10, 1
	waitmoncry
	delay 12                               @ (no aol_fx_wait: the rip's portal is held open the whole time)
	playse SE_M_STRENGTH
	aol_fx_shake 2, 8, 2
	applymovement LOCALID_AOL_RUINS_RAMPARDOS, AoL_Movement_RuinsRampardosChase
	call_if_eq VAR_TEMP_9, 14, AoL_EventScript_RuinsDash14
	call_if_eq VAR_TEMP_9, 15, AoL_EventScript_RuinsDash15
	call_if_eq VAR_TEMP_9, 16, AoL_EventScript_RuinsDash16
	waitmovement LOCALID_PLAYER
	playmoncry SPECIES_RAMPARDOS, CRY_MODE_ROAR_1
	playse SE_M_TAKE_DOWN
	aol_fx_shake 2, 10, 2
	goto AoL_EventScript_EnterTimeRift

AoL_EventScript_RuinsRampardosNo:
	releaseall
	end

AoL_Text_RuinsCrystalShines:
	.string "Azelf's Adamant Crystal is shining!$"

AoL_EventScript_RuinsDash14:
	applymovement LOCALID_PLAYER, AoL_Movement_RuinsDash14
	return
AoL_EventScript_RuinsDash15:
	applymovement LOCALID_PLAYER, AoL_Movement_RuinsDash15
	return
AoL_EventScript_RuinsDash16:
	applymovement LOCALID_PLAYER, AoL_Movement_RuinsDash16
	return

@ test 169: up the tunnel behind you, the way you came (from off screen at (5,8) to (15,7))
AoL_Movement_RuinsRampardosRunUp:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	step_end

@ then after you: up the shaft and along the top of the cave
AoL_Movement_RuinsRampardosChase:
	delay_8
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	face_left
	step_end

AoL_Movement_RuinsPlayerShock:
	emote_exclamation_mark
	delay_16
	step_end

AoL_Movement_RuinsDash14:
	player_run_up
	player_run_left
	player_run_left
	player_run_left
	player_run_left
	player_run_up
	step_end

AoL_Movement_RuinsDash15:
	player_run_up
	player_run_left
	player_run_left
	player_run_left
	player_run_left
	player_run_left
	player_run_up
	step_end

AoL_Movement_RuinsDash16:
	player_run_up
	player_run_left
	player_run_left
	player_run_left
	player_run_left
	player_run_left
	player_run_left
	player_run_up
	step_end

@ ---------------------------------------------------------------- the ancient plains (test 167): who lives there
AoL_EventScript_TimeRiftCranidos::
	lock
	faceplayer
	playmoncry SPECIES_CRANIDOS, CRY_MODE_NORMAL
	waitmoncry
	release
	end

AoL_EventScript_TimeRiftShieldon::
	lock
	faceplayer
	playmoncry SPECIES_SHIELDON, CRY_MODE_NORMAL
	waitmoncry
	release
	end

AoL_EventScript_TimeRiftAnorith::
	lock
	faceplayer
	playmoncry SPECIES_ANORITH, CRY_MODE_NORMAL
	waitmoncry
	release
	end

AoL_EventScript_TimeRiftArmaldo::
	lock
	faceplayer
	playmoncry SPECIES_ARMALDO, CRY_MODE_NORMAL
	waitmoncry
	release
	end

AoL_EventScript_TimeRiftLileep::
	lock
	faceplayer
	playmoncry SPECIES_LILEEP, CRY_MODE_NORMAL
	waitmoncry
	release
	end

AoL_EventScript_TimeRiftCradily::
	lock
	faceplayer
	playmoncry SPECIES_CRADILY, CRY_MODE_NORMAL
	waitmoncry
	release
	end

AoL_EventScript_TimeRiftOmanyte::
	lock
	faceplayer
	playmoncry SPECIES_OMANYTE, CRY_MODE_NORMAL
	waitmoncry
	release
	end

AoL_EventScript_TimeRiftOmastar::
	lock
	faceplayer
	playmoncry SPECIES_OMASTAR, CRY_MODE_NORMAL
	waitmoncry
	release
	end

AoL_EventScript_TimeRiftKabuto::
	lock
	faceplayer
	playmoncry SPECIES_KABUTO, CRY_MODE_NORMAL
	waitmoncry
	release
	end

AoL_EventScript_TimeRiftKabutops::
	lock
	faceplayer
	playmoncry SPECIES_KABUTOPS, CRY_MODE_NORMAL
	waitmoncry
	release
	end

@ the old marks (drafts)
AoL_EventScript_TimeRiftTablet1::
	msgbox AoL_Text_TimeRiftTablet1, MSGBOX_SIGN
	end

AoL_EventScript_TimeRiftTablet2::
	msgbox AoL_Text_TimeRiftTablet2, MSGBOX_SIGN
	end

AoL_EventScript_TimeRiftStatue::
	msgbox AoL_Text_TimeRiftStatue, MSGBOX_SIGN
	end

AoL_EventScript_TimeRiftBones::
	msgbox AoL_Text_TimeRiftBones, MSGBOX_SIGN
	end

AoL_Text_TimeRiftTablet1:
	.string "Marks are cut deep into the stone.\n"
	.string "Somehow, {PLAYER} can read them.\p"
	.string "“When the great wing's shadow\n"
	.string "crosses the sun, hide in the ferns.”$"

AoL_Text_TimeRiftTablet2:
	.string "Marks are cut deep into the stone.\p"
	.string "“The people of the mountain walked\n"
	.string "this road to give thanks to the one\l"
	.string "who keeps time.\p"
	.string "It sees what was, and what will be.\n"
	.string "Walk softly. It is watching.”$"

AoL_Text_TimeRiftStatue:
	.string "A statue of Dialga.\p"
	.string "The chisel marks are still sharp.\n"
	.string "Stone dust lies on the plinth.\p"
	.string "Someone finished it this morning.$"

AoL_Text_TimeRiftBones:
	.string "Bones of an enormous beast, half\n"
	.string "sunk in the dry mud.\p"
	.string "Even here, in an age long before\n"
	.string "people, they look impossibly old.$"

@ ================================================================ every legend joins in its own way
@ (design note)
@ legendary is a bit basic, lets say and do something cool and unique for each legendary pokemon."
@ AoL_EventScript_LegendAccepts (t138) calls AoL_EventScript_LegendMoment with the species in VAR_0x8001. Each moment
@ ends with the legend gone from the map (test 168, the author "dont pick a different ball for each legendary": all
@ Poke Balls again; VAR_0x8002 ball and VAR_0x8003 its item stay as the hook, for the
@ "went into your ___ BALL" line). Every line is a draft.

AoL_EventScript_LegendMoment::
	switch VAR_0x8001
	case SPECIES_HO_OH, AoL_EventScript_JoinHoOh
	case SPECIES_GROUDON, AoL_EventScript_JoinGroudon
	case SPECIES_KYOGRE, AoL_EventScript_JoinKyogre
	case SPECIES_RAYQUAZA, AoL_EventScript_JoinRayquaza
	case SPECIES_JIRACHI, AoL_EventScript_JoinJirachi
	case SPECIES_DIALGA, AoL_EventScript_JoinDialga
	case SPECIES_PALKIA, AoL_EventScript_JoinPalkia
	case SPECIES_GIRATINA, AoL_EventScript_JoinGiratina
	case SPECIES_REGIGIGAS, AoL_EventScript_JoinRegigigas
	case SPECIES_UXIE, AoL_EventScript_JoinUxie
	case SPECIES_MESPRIT, AoL_EventScript_JoinMesprit
	case SPECIES_AZELF, AoL_EventScript_JoinAzelf
	goto AoL_EventScript_JoinDefault

@ anyone else: the test 138 way (it looks at you, your Poke Ball)
AoL_EventScript_JoinDefault:
	bufferspeciesname STR_VAR_1, VAR_0x8001
	playmoncry VAR_0x8001, CRY_MODE_NORMAL
	waitmoncry
	msgbox AoL_Text_LegendAccepts, MSGBOX_DEFAULT
	closemessage
	copyvar VAR_0x8004, VAR_LAST_TALKED
	setvar VAR_0x8005, -16
	special AoL_FxObjectPoint
	copyvar VAR_0x8006, VAR_0x8004
	copyvar VAR_0x8007, VAR_0x8005
	setvar VAR_0x8004, LOCALID_PLAYER
	setvar VAR_0x8005, -8
	special AoL_FxObjectPoint
	setvar VAR_0x8008, 0
	setvar VAR_0x8009, AOL_BALL_POKE
	special AoL_FxBallThrow
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_ballcatch 12
	aol_fx_wait
	return

@ ---------------------------------------------------------------- HO-OH: sacred fire and a rainbow
AoL_EventScript_JoinHoOh:
	playmoncry SPECIES_HO_OH, CRY_MODE_ENCOUNTER
	playse SE_M_SACRED_FIRE
	aol_j_blaze 0, -8, 22, 14, 90, 3
	aol_fx_tint 2, 6, 20, 80, 30
	aol_j_sparkles 0, -16, 2, 2, 40, 100, 3
	waitmoncry
	msgbox AoL_Text_JoinHoOh1, MSGBOX_DEFAULT
	closemessage
	playse SE_M_HEAL_BELL
	aol_j_sparkles 1, -8, 0, 1, 48, 80, 2
	aol_j_sparkles 1, -8, 2, 1, 48, 80, 3
	aol_j_sparkles 1, -8, 1, 1, 48, 80, 4
	delay 60
	msgbox AoL_Text_JoinHoOh2, MSGBOX_DEFAULT
	closemessage
	playse SE_M_SACRED_FIRE
	aol_j_beam 0, 0, 2, 40
	delay 24
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_j_sparkles 1, -8, 2, 1, 24, 50, 3
	aol_fx_wait
	return

AoL_Text_JoinHoOh1:
	.string "Ho-Oh spreads its wings over the\n"
	.string "roof.\p"
	.string "Sacred fire rolls off its feathers.\n"
	.string "It's warm. It doesn't burn.$"

AoL_Text_JoinHoOh2:
	.string "A rainbow arcs over Ecruteak, all\n"
	.string "seven colours, end to end.\p"
	.string "The old stories said Ho-Oh would\n"
	.string "choose someone, someday.\p"
	.string "Someday is today.$"

@ ---------------------------------------------------------------- GROUDON: the ground splits to your feet and stops
AoL_EventScript_JoinGroudon:
	playmoncry SPECIES_GROUDON, CRY_MODE_ROAR_1
	playse SE_M_EARTHQUAKE
	aol_fx_shake 3, 16, 2
	aol_j_burst 0, 8, 7, 0
	aol_j_burst 0, 24, 7, 6
	aol_j_burst 1, -16, 7, 12
	aol_j_burst 1, 0, 7, 18
	waitmoncry
	aol_fx_wait
	playse SE_M_HEAT_WAVE
	aol_fx_tint 4, 7, 16, 40, 24
	aol_j_blaze 1, -8, 12, 6, 50, 4
	delay 60
	@ test 169: it lowers its head to you (a dip), then one short line
	aol_float_start LOCALID_MAGMA_HIDEOUT_4F_GROUDON, 0, 0, 0     @ Groudon only joins at Magma Hideout 4F
	playmoncry SPECIES_GROUDON, CRY_MODE_NORMAL
	aol_float_line LOCALID_MAGMA_HIDEOUT_4F_GROUDON, 0, 6, 30, 3
	aol_j_sparkles 0, -16, 4, 1, 32, 60, 3
	waitmoncry
	aol_fx_wait
	msgbox AoL_Text_JoinGroudon2, MSGBOX_DEFAULT
	closemessage
	playse SE_M_EARTHQUAKE
	aol_fx_shake 2, 10, 3
	aol_j_burst 0, 0, 6, 0
	aol_j_burst 0, -16, 6, 6
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_j_burst 1, 0, 4, 0
	aol_fx_wait
	return

AoL_Text_JoinGroudon2:
	.string "The one who raised the land out of\n"
	.string "the sea has chosen {PLAYER}.$"

@ ---------------------------------------------------------------- KYOGRE: its song, and the sea goes still
AoL_EventScript_JoinKyogre:
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	playse SE_M_SURF
	aol_j_burst 0, 0, 5, 0
	aol_j_burst 0, -16, 5, 8
	aol_j_rings 0, -8, 1, 0, 4, 14, 0, 24
	aol_fx_tint 1, 6, 20, 90, 30
	waitmoncry
	aol_fx_wait
	@ test 169: its song is shown (a long cry with rings), not told
	playmoncry SPECIES_KYOGRE, CRY_MODE_ECHO_END
	aol_j_rings 0, -8, 1, 0, 3, 24, 1, 40
	waitmoncry
	playse SE_M_RAIN_DANCE
	aol_j_sparkles 1, -8, 1, 1, 56, 90, 2
	delay 70
	msgbox AoL_Text_JoinKyogre2, MSGBOX_DEFAULT
	closemessage
	@ test 171: no more water shot at you as it goes into the ball; it just shimmers and goes
	playse SE_M_HEAL_BELL
	aol_j_sparkles 0, -8, 2, 1, 32, 50, 3
	delay 40
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_j_burst 1, 0, 4, 0
	aol_fx_wait
	return

AoL_Text_JoinKyogre2:
	.string "Far above, out on the open sea,\n"
	.string "every wave goes still.$"

@ ---------------------------------------------------------------- RAYQUAZA: up into the sky, then a dive at you
AoL_EventScript_JoinRayquaza:
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ROAR_1
	playse SE_M_TWISTER
	aol_fx_shake 2, 12, 2
	aol_j_rings 0, -16, 2, 0, 3, 10, 1, 28
	applymovement VAR_LAST_TALKED, AoL_Movement_JoinRayquazaUp
	waitmovement 0
	waitmoncry
	delay 40
	playse SE_M_HYPER_BEAM
	applymovement VAR_LAST_TALKED, AoL_Movement_JoinRayquazaDive
	waitmovement 0
	aol_fx_shake 3, 8, 2
	aol_j_burst 1, -16, 3, 0
	aol_fx_wait
	msgbox AoL_Text_JoinRayquaza1, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_NORMAL
	waitmoncry
	playse SE_M_DRAGON_RAGE
	aol_j_stream 2, 40
	delay 34
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_j_rings 1, -8, 2, 0, 2, 8, 0, 20
	aol_fx_wait
	return

AoL_Movement_JoinRayquazaUp:
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	step_end

AoL_Movement_JoinRayquazaDive:
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	step_end

AoL_Text_JoinRayquaza1:
	.string "It stopped nose to nose with\n"
	.string "{PLAYER}.\p"
	.string "{PLAYER} didn't flinch.\p"
	.string "Rayquaza's eyes say it plainly:\n"
	.string "keep up.$"

@ ---------------------------------------------------------------- JIRACHI: a wish, heard without a word
AoL_EventScript_JoinJirachi:
	playse SE_M_COSMIC_POWER
	aol_j_beam 0, 0, 2, 70
	aol_j_sparkles 0, -16, 2, 1, 56, 140, 3
	aol_fx_tint 2, 5, 20, 100, 30
	playmoncry SPECIES_JIRACHI, CRY_MODE_NORMAL
	waitmoncry
	msgbox AoL_Text_JoinJirachi1, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_M_MOONLIGHT
	aol_j_converge 1, -8, 2, 10, 44, 24, 3
	aol_fx_wait
	msgbox AoL_Text_JoinJirachi2, MSGBOX_DEFAULT
	closemessage
	playse SE_SHINY
	aol_j_scatter 0, -8, 2, 12, 20, 30
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_j_sparkles 1, -8, 2, 0, 16, 50, 4
	aol_fx_wait
	return

AoL_Text_JoinJirachi1:
	.string "Jirachi's third eye opens.\p"
	.string "It's listening. For a wish.$"

AoL_Text_JoinJirachi2:
	.string "{PLAYER} didn't say a word.\n"
	.string "Jirachi heard it anyway.\p"
	.string "It smiles, tucks the wish away to\n"
	.string "keep, and curls up to sleep.$"

@ ---------------------------------------------------------------- DIALGA: time stops, and it's beside you
AoL_EventScript_JoinDialga:
	playmoncry SPECIES_DIALGA, CRY_MODE_ENCOUNTER
	playse SE_M_DETECT
	aol_j_rings 0, -16, 1, 1, 4, 10, 0, 30
	waitmoncry
	aol_fx_wait
	playse SE_M_REFLECT
	aol_fx_tint 1, 10, 10, 100, 20
	delay 30
	msgbox AoL_Text_JoinDialga1, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_WHITE
	getplayerxy VAR_0x8008, VAR_0x8009
	addvar VAR_0x8008, 2
	setobjectxy VAR_LAST_TALKED, VAR_0x8008, VAR_0x8009
	turnobject VAR_LAST_TALKED, DIR_WEST
	fadescreenswapbuffers FADE_FROM_WHITE
	playse SE_M_HEAL_BELL
	aol_j_rings 0, -16, 1, 0, 2, 8, 0, 20
	aol_fx_wait
	msgbox AoL_Text_JoinDialga2, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_DIALGA, CRY_MODE_NORMAL
	aol_j_beam 0, 0, 1, 30
	delay 20
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_WHITE
	waitmoncry
	aol_fx_wait
	return

AoL_Text_JoinDialga1:
	.string "Dialga's chest gem flares.\p"
	.string "Time stops. The wind stops.\n"
	.string "{PLAYER}'s own breath hangs in\l"
	.string "the air.$"

AoL_Text_JoinDialga2:
	.string "Then time starts again…\p"
	.string "…and Dialga is standing right next\n"
	.string "to {PLAYER}, as if it always had been.\p"
	.string "It has bent time to walk at\n"
	.string "{PLAYER}'s side.$"

@ ---------------------------------------------------------------- PALKIA: space folds, and the distance is gone
AoL_EventScript_JoinPalkia:
	playmoncry SPECIES_PALKIA, CRY_MODE_ENCOUNTER
	playse SE_M_PSYBEAM
	aol_j_sparkles 0, -16, 0, 4, 48, 60, 2
	aol_fx_tint 0, 8, 16, 60, 20
	waitmoncry
	aol_fx_wait
	msgbox AoL_Text_JoinPalkia1, MSGBOX_DEFAULT
	closemessage
	aol_j_pt 0, -16
	setvar VAR_0x8006, 50
	setvar VAR_0x8007, 0
	special AoL_FxPortal
	delay 24
	playse SE_M_TELEPORT
	fadescreenswapbuffers FADE_TO_WHITE
	getplayerxy VAR_0x8008, VAR_0x8009
	addvar VAR_0x8008, 2
	setobjectxy VAR_LAST_TALKED, VAR_0x8008, VAR_0x8009
	turnobject VAR_LAST_TALKED, DIR_WEST
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_j_pt 0, -16
	setvar VAR_0x8006, 30
	setvar VAR_0x8007, 0
	special AoL_FxPortal
	aol_fx_wait
	msgbox AoL_Text_JoinPalkia2, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_PALKIA, CRY_MODE_NORMAL
	aol_j_sparkles 0, -16, 0, 3, 32, 30, 2
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_WHITE
	waitmoncry
	aol_fx_wait
	return

AoL_Text_JoinPalkia1:
	.string "Palkia raises its arms.\n"
	.string "Space folds in half.\p"
	.string "For a moment {PLAYER} can see the\n"
	.string "stars of the void through the\l"
	.string "ground.$"

AoL_Text_JoinPalkia2:
	.string "Palkia never took a step.\p"
	.string "It just made the space between\n"
	.string "them nothing at all.$"

@ ---------------------------------------------------------------- GIRATINA: it lives in your shadow now
AoL_EventScript_JoinGiratina:
	playmoncry SPECIES_GIRATINA, CRY_MODE_ENCOUNTER
	playse SE_M_FAINT_ATTACK
	aol_fx_tint 3, 11, 30, 120, 30
	aol_j_converge 1, 0, 3, 12, 56, 30, 4
	waitmoncry
	aol_fx_wait
	msgbox AoL_Text_JoinGiratina1, MSGBOX_DEFAULT
	closemessage
	playse SE_M_HAZE
	aol_fx_shake 1, 20, 3
	aol_j_stream 4, 50
	delay 44
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	delay 30
	fadescreenswapbuffers FADE_FROM_BLACK
	aol_j_sparkles 1, 4, 3, 0, 12, 60, 6
	aol_fx_wait
	msgbox AoL_Text_JoinGiratina2, MSGBOX_DEFAULT
	closemessage
	return

AoL_Text_JoinGiratina1:
	.string "Giratina's shadow spreads across\n"
	.string "the ground… and swallows\l"
	.string "{PLAYER}'s.\p"
	.string "For a moment {PLAYER} is standing\n"
	.string "upside down, on the underside of\l"
	.string "the world.$"

AoL_Text_JoinGiratina2:
	.string "Then the world turns the right way\n"
	.string "up again.\p"
	.string "{PLAYER}'s shadow is darker than\n"
	.string "it used to be. Giratina is in it.$"

@ ---------------------------------------------------------------- REGIGIGAS: a careful touch from a giant
AoL_EventScript_JoinRegigigas:
	playmoncry SPECIES_REGIGIGAS, CRY_MODE_NORMAL
	playse SE_M_THUNDER_WAVE
	aol_j_sparkles 0, -16, 4, 0, 24, 90, 5
	waitmoncry
	msgbox AoL_Text_JoinRegigigas1, MSGBOX_DEFAULT
	closemessage
	aol_fx_wait
	playse SE_M_STRENGTH
	aol_fx_shake 2, 6, 3
	applymovement VAR_LAST_TALKED, AoL_Movement_JoinRegigigasStep
	waitmovement 0
	playse SE_M_STRENGTH
	aol_fx_shake 2, 6, 3
	delay 30
	msgbox AoL_Text_JoinRegigigas2, MSGBOX_DEFAULT
	closemessage
	playse SE_M_REFLECT
	aol_j_rings 0, -16, 5, 0, 3, 10, 0, 24
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_WHITE
	return

AoL_Movement_JoinRegigigasStep:
	walk_in_place_slow_down
	face_player
	step_end

AoL_Text_JoinRegigigas1:
	.string "Regigigas's lights flicker: a slow\n"
	.string "pattern, over and over.\p"
	.string "The carvings on the walls light up\n"
	.string "in the same pattern.$"

AoL_Text_JoinRegigigas2:
	.string "It reaches out one enormous hand…\p"
	.string "…and very carefully taps\n"
	.string "{PLAYER} on the shoulder.\p"
	.string "Its lights settle into a steady,\n"
	.string "even glow.$"

@ ---------------------------------------------------------------- UXIE: it opens its eyes, just for you
AoL_EventScript_JoinUxie:
	playmoncry SPECIES_UXIE, CRY_MODE_NORMAL
	waitmoncry
	msgbox AoL_Text_JoinUxie1, MSGBOX_DEFAULT
	closemessage
	playse SE_M_PSYBEAM
	aol_fx_tint 5, 12, 6, 20, 30
	aol_j_rings 0, -16, 2, 0, 3, 8, 1, 24
	aol_j_converge 1, -8, 2, 10, 48, 26, 3
	aol_fx_wait
	msgbox AoL_Text_JoinUxie2, MSGBOX_DEFAULT
	closemessage
	aol_j_sparkles 0, -16, 2, 4, 24, 30, 3
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_wait
	return

AoL_Text_JoinUxie1:
	.string "Uxie's eyes are closed. They always\n"
	.string "are. Anyone who sees them forgets.\p"
	.string "Then, slowly… it opens them.$"

AoL_Text_JoinUxie2:
	.string "{PLAYER} doesn't forget anything.\p"
	.string "Every town, every battle, every\n"
	.string "friend lines up at once, clear as\l"
	.string "ice.\p"
	.string "Uxie closes its eyes again. It\n"
	.string "trusts {PLAYER} to remember.$"

@ ---------------------------------------------------------------- MESPRIT: everything you've felt, all at once
AoL_EventScript_JoinMesprit:
	playmoncry SPECIES_MESPRIT, CRY_MODE_NORMAL
	applymovement VAR_LAST_TALKED, AoL_Movement_JoinMespritDance
	aol_j_sparkles 1, -8, 0, 0, 40, 90, 3
	waitmovement 0
	waitmoncry
	msgbox AoL_Text_JoinMesprit1, MSGBOX_DEFAULT
	closemessage
	playse SE_M_CHARM
	aol_j_rings 1, -8, 0, 0, 4, 10, 0, 26
	aol_fx_tint 0, 6, 16, 50, 30
	aol_fx_wait
	msgbox AoL_Text_JoinMesprit2, MSGBOX_DEFAULT
	closemessage
	aol_j_scatter 0, -8, 0, 10, 24, 26
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_wait
	return

AoL_Movement_JoinMespritDance:
	jump_in_place_down
	face_left
	jump_in_place_left
	face_up
	jump_in_place_up
	face_right
	jump_in_place_right
	face_down
	step_end

AoL_Text_JoinMesprit1:
	.string "Mesprit spins round {PLAYER},\n"
	.string "laughing.$"

AoL_Text_JoinMesprit2:
	.string "Suddenly {PLAYER} feels it all at\n"
	.string "once. The first catch. Every badge.\l"
	.string "The day at Steven's grave.\p"
	.string "Mesprit feels all of it too.\p"
	.string "It doesn't want to be apart from\n"
	.string "that.$"

@ ---------------------------------------------------------------- AZELF: a staring contest
AoL_EventScript_JoinAzelf:
	playmoncry SPECIES_AZELF, CRY_MODE_NORMAL
	applymovement VAR_LAST_TALKED, AoL_Movement_JoinAzelfClose
	waitmovement 0
	waitmoncry
	msgbox AoL_Text_JoinAzelf1, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox AoL_Text_JoinAzelf2, MSGBOX_DEFAULT
	closemessage
	playse SE_M_SWAGGER
	aol_fx_shake 2, 8, 2
	aol_j_rings 0, -16, 1, 0, 1, 1, 1, 30
	aol_j_sparkles 0, -16, 1, 3, 32, 30, 2
	aol_fx_wait
	msgbox AoL_Text_JoinAzelf3, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_WHITE
	return

AoL_Movement_JoinAzelfClose:
	face_player
	walk_in_place_faster_down
	step_end

AoL_Text_JoinAzelf1:
	.string "Azelf floats right up to {PLAYER}'s\n"
	.string "face, fearless.\p"
	.string "It holds {PLAYER}'s gaze, daring\n"
	.string "{PLAYER} to look away.$"

AoL_Text_JoinAzelf2:
	.string "…\p"
	.string "… …\p"
	.string "{PLAYER} doesn't look away.$"

AoL_Text_JoinAzelf3:
	.string "Azelf grins. That was all the will\n"
	.string "it needed to see.$"

@ ---------------------------------------------------------------- test 168: the other two rips open with their relics
@ Flower Paradise (coord events at row 13 as you come up into the clearing): Mesprit's LUSTROUS GLOBE
AoL_EventScript_PalkiaRipOpens::
	setvar VAR_TEMP_6, 1
	aol_ifriftshut AOL_RIFT_PALKIA, AoL_EventScript_RiftNop
	goto_if_set FLAG_AOL_RIFT_PALKIA_OPENED, AoL_EventScript_RiftNop
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	playse SE_M_COSMIC_POWER
	aol_j_sparkles 1, -8, 0, 4, 24, 50, 3
	aol_fx_wait
	msgbox AoL_Text_PalkiaGlobeShines, MSGBOX_DEFAULT
	closemessage
	aol_j_pt 1, -8
	aol_fxpt VAR_0x8006, VAR_0x8007, 15, 8, 8, 0
	setvar VAR_0x8008, 1
	setvar VAR_0x8009, 50
	setvar VAR_0x800A, 1
	special AoL_FxRelic
	aol_fx_wait
	setflag FLAG_AOL_RIFT_PALKIA_OPENED
	playse SE_M_PSYBEAM
	aol_fx_shake 2, 24, 2
	aol_fx_rings 15, 8, 8, 0, 0, 0, 3, 8, 1, 24
	aol_fx_portal 15, 8, 8, 0, 0xFFFF, 0
	aol_fx_sparkles 15, 8, 8, 0, 0, 3, 40, 40, 2
	aol_fx_wait
	playmoncry SPECIES_PALKIA, CRY_MODE_ENCOUNTER
	waitmoncry
	releaseall
	end

AoL_Text_PalkiaGlobeShines:
	.string "Mesprit's Lustrous Globe is shining!$"

@ Turnback Cave's altar room (coord events at 11-13,17, the way into the altar): Uxie's GRISEOUS ORB
AoL_EventScript_TurnbackRipOpens::
	setvar VAR_TEMP_6, 1
	aol_ifriftshut AOL_RIFT_GIRATINA, AoL_EventScript_RiftNop
	goto_if_set FLAG_AOL_RIFT_GIRATINA_OPENED, AoL_EventScript_RiftNop
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	playse SE_M_FAINT_ATTACK
	aol_j_sparkles 1, -8, 3, 4, 24, 50, 3
	aol_fx_wait
	msgbox AoL_Text_TurnbackOrbShines, MSGBOX_DEFAULT
	closemessage
	aol_j_pt 1, -8
	aol_fxpt VAR_0x8006, VAR_0x8007, 12, 15, 8, 0
	setvar VAR_0x8008, 2
	setvar VAR_0x8009, 40
	setvar VAR_0x800A, 1
	special AoL_FxRelic
	aol_fx_wait
	setflag FLAG_AOL_RIFT_GIRATINA_OPENED
	playse SE_M_HAZE
	aol_fx_shake 3, 30, 2
	setmetatile 12, 15, 0x201, FALSE
	special DrawWholeMapView
	aol_fx_rings 12, 15, 8, 0, 3, 0, 3, 8, 1, 24
	aol_fx_portal 12, 15, 8, 0, 0xFFFF, 3
	aol_fx_sparkles 12, 15, 8, 0, 3, 3, 32, 40, 2
	aol_fx_wait
	playmoncry SPECIES_GIRATINA, CRY_MODE_ENCOUNTER
	waitmoncry
	releaseall
	end

AoL_Text_TurnbackOrbShines:
	.string "Uxie's Griseous Orb is shining!$"

@ ---------------------------------------------------------------- test 168: up the young mountain to Spear Pillar
@ (design note)
@ columns". (test 173: no longer used; Spear Pillar long ago is the top of MAP_AOL_TIME_RIFT, tools/aol173/dialga_one_map.py, one stairway, no warp) the plains' great
@ stair climbs the mountain to it (coord events at its top, y 5) and its landing's bottom row takes you back down.
AoL_EventScript_ToAncientSP::
	lockall
	setvar VAR_TEMP_7, 1
	warp MAP_AOL_ANCIENT_SPEAR_PILLAR, 22, 37   @ test 169: the bottom of its stair
	waitstate
	releaseall
	end

AoL_EventScript_AncientSPDown::
	lockall
	setvar VAR_TEMP_5, 1
	warp MAP_AOL_TIME_RIFT, 24, 1   @ test 169: the top of the plains' stair
	waitstate
	releaseall
	end
