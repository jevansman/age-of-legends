@ Age of Legends test 115: the legendaries the villains catch.
@ Included after the war/legends files so the fx and float macros exist.
@
@ MAGMA HIDEOUT 4F (pick a): "Maxie raises the orb, Groudon rises out of the lava, Mewtwo pins it and Maxie
@ throws the Master Ball. Tabitha holds you back." MEWTWO is GIOVANNI's, lent to MAGMA after the MT. PYRE truce.
@ You talk to MAXIE from (17,21) (east, the way in from 3F) or (15,21) (west); TABITHA runs in behind you.

AoL_EventScript_MagmaGroudon::
	lockall
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	aol_float_start LOCALID_AOL_MH_MEWTWO, 0, -6, FLOAT_BOB
	msgbox AoL_Text_MH_Maxie1, MSGBOX_DEFAULT
	closemessage
	@ ------------------------------------------------ TABITHA runs in behind you and grabs your arm
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_lt VAR_0x8008, 16, AoL_EventScript_MH_TabithaWest
	@ test 127: she comes in the way you did, down from 3F (the warp at (20,21) is the only way in on this side)
	setobjectxyperm LOCALID_AOL_MH_TABITHA, 20, 21
	clearflag FLAG_AOL_HIDE_MH_TABITHA
	addobject LOCALID_AOL_MH_TABITHA
	playse SE_EXIT
	applymovement LOCALID_AOL_MH_TABITHA, AoL_Movement_MH_RunLeft2
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	goto AoL_EventScript_MH_Grabbed
AoL_EventScript_MH_TabithaWest:
	clearflag FLAG_AOL_HIDE_MH_TABITHA
	aol_walk_in LOCALID_AOL_MH_TABITHA, 14, 21, DIR_EAST, 4  @ test 127: runs in from off screen
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
AoL_EventScript_MH_Grabbed:
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_MH_Tabitha1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox AoL_Text_MH_Maxie2, MSGBOX_DEFAULT
	closemessage
	@ ------------------------------------------------ the RED ORB (test 125, the author's Chapter 3 notes 16, pick 2: GROUDON
	@ is already awake, hiding down in the magma; the RED ORB calls it up, then MEWTWO and GROUDON have it out)
	delay 20
	playse SE_M_DETECT
	dofieldeffectsparkle 18, 42, 0
	waitfieldeffect FLDEFF_SPARKLE
	getplayerxy VAR_0x8008, VAR_0x8009
	setvar VAR_RESULT, 0          @ red, MAXIE just left of you
	goto_if_ge VAR_0x8008, 16, AoL_EventScript_MH_OrbSide
	setvar VAR_RESULT, 2          @ red, centred (you're west of him)
AoL_EventScript_MH_OrbSide:
	playfanfare MUS_AWAKEN_LEGEND
	playse SE_ORB
	special DoOrbEffect
	delay 50
	@ ------------------------------------------------ the magma answers
	playse SE_M_EARTHQUAKE
	aol_fx_shake 1, 30, 3
	aol_fx_burst 13, 18, 8, 0, 6
	aol_fx_burst 19, 18, 8, 0, 6, 14
	aol_fx_burst 15, 17, 8, 0, 6, 26
	aol_fx_burst 17, 17, 8, 0, 6, 38
	delay 50
	@ ------------------------------------------------ GROUDON bursts up out of the magma, wide awake
	addobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	aol_float_start LOCALID_MAGMA_HIDEOUT_4F_GROUDON, 0, 30, FLOAT_HIDDEN
	aol_fx_tint 4, 6, 8, 40, 20                @ red
	aol_fx_burst 16, 17, 8, -8, 3
	aol_fx_burst 14, 17, 8, 0, 6, 4
	aol_fx_burst 18, 17, 8, 0, 6, 8
	aol_float_line LOCALID_MAGMA_HIDEOUT_4F_GROUDON, 0, 0, 34, 1, 0
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
	aol_fx_shake 3, 20, 2
	aol_fx_burst 15, 17, 8, -16, 6, 12
	aol_fx_burst 17, 17, 8, -16, 6, 20
	aol_float_wait LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	waitmoncry
	special FadeOutOrbEffect
	delay 20
	applymovement LOCALID_MAGMA_HIDEOUT_4F_GROUDON, MagmaHideout_4F_Movement_GroudonApproach
	waitmovement 0
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	aol_campan 0, -2, 2                        @ room for the fight above GROUDON
	msgbox AoL_Text_MH_Maxie3, MSGBOX_DEFAULT
	closemessage
	@ ------------------------------------------------ GROUDON strikes first: EARTH POWER, and MEWTWO isn't there
	playmoncry SPECIES_GROUDON, CRY_MODE_NORMAL
	aol_fx_earthpower 16, 19, 8, 0, 14, 20, 8, 0, 14, 20, 8, -18
	delay 22
	aol_float_line LOCALID_AOL_MH_MEWTWO, -22, -30, 8, 1
	aol_fx_wait
	waitmoncry
	aol_float_line LOCALID_AOL_MH_MEWTWO, 0, -6, 14, 3
	@ ------------------------------------------------ fire, and a barrier that swallows it
	playmoncry SPECIES_GROUDON, CRY_MODE_NORMAL
	playse SE_M_FLAMETHROWER
	aol_fx_stream 16, 19, 4, -36, 14, 20, 12, -18, 0, 50
	delay 8
	playse SE_M_REFLECT
	aol_fx_rings 14, 20, 8, -18, 0, 0, 4, 10, 0
	aol_fx_burst 14, 20, 14, -20, 6, 20
	aol_fx_burst 14, 20, 12, -10, 6, 32
	aol_fx_burst 14, 20, 14, -28, 6, 44
	aol_fx_wait
	waitmoncry
	@ ------------------------------------------------ PSYSTRIKE
	playmoncry SPECIES_MEWTWO, CRY_MODE_NORMAL
	aol_fx_charge 14, 20, 8, -12, 30, 0
	aol_fx_wait
	aol_fx_psychic 14, 20, 8, -18, 16, 19, 8, -24
	aol_fx_psychic 14, 20, 8, -18, 16, 19, 8, -24, 12
	aol_fx_wait
	waitmoncry
	aol_float_start LOCALID_MAGMA_HIDEOUT_4F_GROUDON, 0, 0, 0
	aol_fx_burst 16, 19, 8, -24, 0
	aol_fx_burst 16, 19, 2, -32, 0, 6
	aol_float_line LOCALID_MAGMA_HIDEOUT_4F_GROUDON, 0, -6, 6, 1
	aol_fx_shake 2, 12, 2
	playmoncry SPECIES_GROUDON, CRY_MODE_NORMAL
	aol_float_line LOCALID_MAGMA_HIDEOUT_4F_GROUDON, 0, 0, 10, 3
	waitmoncry
	@ ------------------------------------------------ GROUDON loses its temper: the whole chamber erupts
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
	playse SE_M_EARTHQUAKE
	aol_fx_tint 4, 8, 6, 50, 20
	aol_fx_shake 3, 36, 2
	aol_fx_burst 13, 20, 8, -8, 3
	aol_fx_burst 15, 20, 8, -8, 3, 8
	aol_fx_burst 14, 19, 8, -8, 6, 14
	aol_fx_burst 12, 20, 8, -8, 6, 20
	aol_fx_burst 14, 20, 8, -16, 2, 26
	delay 18
	@ MEWTWO teleports out of the blast and appears right beside GROUDON
	playse SE_M_TELEPORT
	aol_fx_sparkles 14, 20, 8, -12, 0, 3, 20, 24
	delay 6
	aol_float_start LOCALID_AOL_MH_MEWTWO, 56, -44, FLOAT_HIDDEN
	aol_fx_wait
	waitmoncry
	delay 10
	aol_float_line LOCALID_AOL_MH_MEWTWO, 56, -46, 2, 0, 1
	aol_fx_sparkles 17, 17, 8, -12, 0, 4, 20, 20
	playse SE_M_TELEPORT
	delay 20
	@ ------------------------------------------------ it lifts GROUDON clean off its feet and slams it down
	playmoncry SPECIES_MEWTWO, CRY_MODE_NORMAL
	playse SE_M_PSYBEAM2
	aol_fx_rings 16, 19, 8, -24, 0, 1, 4, 8, 1
	aol_float_line LOCALID_MAGMA_HIDEOUT_4F_GROUDON, 0, -26, 40, 3
	waitmoncry
	playmoncry SPECIES_GROUDON, CRY_MODE_NORMAL
	delay 16
	aol_float_line LOCALID_MAGMA_HIDEOUT_4F_GROUDON, 0, 2, 6, 2
	playse SE_M_EARTHQUAKE
	aol_fx_shake 4, 24, 2
	aol_fx_burst 16, 19, 8, 0, 7
	aol_fx_burst 14, 19, 8, 0, 7, 4
	aol_fx_burst 18, 19, 8, 0, 7, 8
	aol_fx_burst 16, 19, 8, -8, 2, 2
	aol_float_line LOCALID_MAGMA_HIDEOUT_4F_GROUDON, 0, 0, 4, 1
	waitmoncry
	@ ------------------------------------------------ and holds it there
	aol_fx_rings 16, 19, 8, -24, 0, 1, 1, 8, 1
	aol_fx_sparkles 16, 19, 8, -24, 0, 4, 32, 90
	playmoncry SPECIES_GROUDON, CRY_MODE_WEAK
	aol_fx_shake 1, 30, 2
	aol_fx_wait
	waitmoncry
	@ MEWTWO back to its spot, still holding it
	playse SE_M_TELEPORT
	aol_fx_sparkles 17, 17, 8, -12, 0, 3, 20, 20
	delay 6
	aol_float_start LOCALID_AOL_MH_MEWTWO, 0, -6, FLOAT_HIDDEN | FLOAT_BOB
	aol_fx_wait
	aol_float_line LOCALID_AOL_MH_MEWTWO, 0, -6, 2, 0, 1
	aol_fx_sparkles 14, 20, 8, -12, 0, 4, 20, 20
	aol_fx_rings 16, 19, 8, -24, 0, 1, 2, 10, 1
	aol_fx_wait
	msgbox AoL_Text_MH_Pinned, MSGBOX_DEFAULT
	closemessage
	@ ------------------------------------------------ the MASTER BALL
	msgbox AoL_Text_MH_Maxie4, MSGBOX_DEFAULT
	closemessage
	aol_fx_ball 16, 21, 8, -16, 16, 19, 8, -20, 0, AOL_BALL_MASTER
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_ballcatch 30
	aol_fx_wait
	delay 30
	msgbox AoL_Text_MH_Maxie5, MSGBOX_DEFAULT
	closemessage
	aol_camreturn 2
	@ ------------------------------------------------ MAXIE turns; TABITHA lets go
	applymovement LOCALID_MAGMA_HIDEOUT_4F_MAXIE, Common_Movement_FacePlayer
	waitmovement 0
	call AoL_EventScript_MH_FaceMaxie
	msgbox AoL_Text_MH_Maxie6, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_HOENN_MAXIE_MAGMA_HIDEOUT, MagmaHideout_4F_Text_MaxieDefeat
	msgbox AoL_Text_MH_Maxie7, MSGBOX_DEFAULT
	closemessage
	@ MEWTWO goes back to its master
	playse SE_M_TELEPORT
	aol_fx_sparkles 14, 20, 8, -12, 0, 3, 20, 30
	delay 10
	removeobject LOCALID_AOL_MH_MEWTWO
	aol_fx_wait
	clearflag FLAG_HIDE_SLATEPORT_CITY_CAPTAIN_STERN
	clearflag FLAG_HIDE_SLATEPORT_CITY_GABBY_AND_TY
	setvar VAR_SLATEPORT_CITY_STATE, 1
	setflag FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT
	setvar VAR_SLATEPORT_HARBOR_STATE, 1
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MAGMA_HIDEOUT_4F_MAXIE
	removeobject LOCALID_AOL_MH_TABITHA
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_1
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_2
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_3
	removeobject LOCALID_MAGMA_HIDEOUT_4F_TABITHA
	setflag FLAG_HIDE_MAGMA_HIDEOUT_GRUNTS
	setflag FLAG_AOL_HIDE_MH_TABITHA
	fadescreen FADE_FROM_BLACK
	releaseall
	end

@ you face MAXIE again (you were watching GROUDON) and TABITHA steps back
AoL_EventScript_MH_FaceMaxie:
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_lt VAR_0x8008, 16, AoL_EventScript_MH_FaceMaxieWest
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	applymovement LOCALID_AOL_MH_TABITHA, AoL_Movement_MH_StepBackRight
	waitmovement 0
	return
AoL_EventScript_MH_FaceMaxieWest:
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	applymovement LOCALID_AOL_MH_TABITHA, AoL_Movement_MH_StepBackLeft
	waitmovement 0
	return

AoL_Movement_MH_RunLeft2:
	walk_fast_left
	walk_fast_left
	step_end

AoL_Movement_MH_StepBackRight:
	lock_facing_direction
	walk_right
	unlock_facing_direction
	step_end

AoL_Movement_MH_StepBackLeft:
	lock_facing_direction
	walk_left
	unlock_facing_direction
	step_end

AoL_Text_MH_Maxie1:
	.string "Maxie: So. You've followed us all the\n"
	.string "way down here.\p"
	.string "Then you can watch. It's the least I\n"
	.string "can do.$"

AoL_Text_MH_Tabitha1:
	.string "Tabitha: Hold it! Not one more step!\p"
	.string "You've given the boss enough trouble\n"
	.string "for one lifetime!\p"
	.string "Tabitha grabbed you by the arm!$"

AoL_Text_MH_Maxie2:
	.string "Maxie: Let them watch, Tabitha.\p"
	.string "Giovanni has been generous. He lent us\n"
	.string "his Mewtwo for this very moment.\p"
	.string "Groudon isn't sleeping. It hasn't been\n"
	.string "for weeks. Every tremor in Hoenn is\l"
	.string "Groudon, prowling the magma below us.\p"
	.string "It hides down there. But it cannot\n"
	.string "ignore the Red Orb.\p"
	.string "Rise, Groudon!$"

AoL_Text_MH_Maxie3:
	.string "Maxie: Magnificent...\p"
	.string "Now, Mewtwo! Bring it to heel!$"

AoL_Text_MH_Pinned:
	.string "Mewtwo's psychic power has Groudon\n"
	.string "pinned to the ground!$"

AoL_Text_MH_Maxie4:
	.string "Maxie: Giovanni gave us one task, and\n"
	.string "the ball to finish it with.$"

AoL_Text_MH_Maxie5:
	.string "Maxie: ...Groudon is ours.\p"
	.string "Now let Archie's lot do their part, if\n"
	.string "those fools can manage it.$"

AoL_Text_MH_Maxie6:
	.string "Maxie: Tabitha. Let go of the child.\p"
	.string "You've been a thorn in our side since\n"
	.string "Mt. Chimney.\p"
	.string "You're too late. But since you've come\n"
	.string "all this way, I'll deal with you myself.$"

AoL_Text_MH_Maxie7:
	.string "Maxie: Beat me if you like. It changes\n"
	.string "nothing.\p"
	.string "Groudon is in my hands, and Giovanni\n"
	.string "has his Mewtwo back.\p"
	.string "Team Magma, we're leaving!$"

@ ===================================================================== MT. CHIMNEY (test 125)
@ (design note)
@ plate. Team magma could be trying to get it perhaps." His pick: MAGMA gets away with it. Their drill breaks
@ into the crater, the FLAME PLATE comes up out of the fire, and MAXIE escapes with it for GIOVANNI. You've
@ beaten TABITHA and the grunts on the way up; there's no MAXIE battle here (you fight him at the hideout).
AoL_EventScript_ChimneyPlate::
	lockall
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	@ the drill grinds on
	playse SE_M_DIG
	aol_fx_shake 1, 24, 3
	aol_fx_burst 15, 6, 8, -4, 7
	aol_fx_burst 16, 5, 8, -4, 7, 12
	msgbox AoL_Text_CP_Maxie1, MSGBOX_DEFAULT
	closemessage
	aol_fx_wait
	applymovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_Delay48
	waitmovement 0
	msgbox AoL_Text_CP_Maxie2, MSGBOX_DEFAULT
	closemessage
	@ ------------------------------------------------ the drill breaks through
	applymovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_FaceRight
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	playse SE_M_EARTHQUAKE
	aol_fx_shake 3, 34, 2
	aol_fx_tint 4, 6, 8, 40, 20
	aol_fx_burst 15, 6, 8, -8, 7
	aol_fx_burst 17, 5, 8, -8, 3, 10
	aol_fx_burst 16, 4, 8, 0, 6, 18
	aol_fx_burst 18, 6, 8, 0, 6, 24
	aol_fx_burst 17, 4, 8, -8, 6, 32
	aol_fx_wait
	@ ------------------------------------------------ the FLAME PLATE rises out of the fire
	@
	playse SE_M_MORNING_SUN
	aol_plate_show AOL_PLATE_ID_FLAME, 17, 5, AOL_PLATE_GLOW | AOL_PLATE_BOB
	aol_fx_beam 17, 5, 8, 0, 2, 50
	aol_fx_sparkles 17, 5, 8, -20, 2, 2, 14, 50
	aol_plate_move 17, 5, 50, 30
	delay 50
	playse SE_SHINY
	aol_plate_move 13, 6, 24, 8
	aol_fx_psychic 17, 5, 8, -28, 13, 6, 8, 2, 0, 2
	delay 26
	aol_plate_pocket
	aol_fx_sparkles 13, 6, 8, -18, 2, 4, 14, 30
	aol_fx_wait
	msgbox AoL_Text_CP_Plate, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AoL_Text_CP_Maxie3, MSGBOX_DEFAULT
	closemessage
	call AoL_EventScript_ChimneyGroudon  @ test 163 (pacing fixes 1A, 5A): GROUDON is caught here now
	@ ------------------------------------------------ smoke, and he's gone
	playse SE_M_HAZE
	aol_fx_burst 13, 6, 8, -8, 4
	aol_fx_burst 13, 6, 2, -16, 4, 4
	aol_fx_burst 13, 6, 14, -16, 4, 8
	aol_fx_burst 13, 6, 8, -24, 4, 12
	delay 16
	removeobject LOCALID_MT_CHIMNEY_MAXIE
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_MT_CHIMNEY_MAGMA_GRUNT_1
	removeobject LOCALID_MT_CHIMNEY_TABITHA
	removeobject LOCALID_MT_CHIMNEY_MAGMA_GRUNT_2
	setflag FLAG_HIDE_MT_CHIMNEY_TEAM_MAGMA
	setflag FLAG_HIDE_MT_CHIMNEY_TEAM_AQUA
	fadescreenswapbuffers FADE_FROM_BLACK
	fadedefaultbgm
	msgbox AoL_Text_CP_Gone, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY
	clearflag FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO
	setflag FLAG_HIDE_METEOR_FALLS_1F_1R_COZMO
	clearflag FLAG_HIDE_MT_CHIMNEY_LAVA_COOKIE_LADY
	call AoL_EventScript_ChimneyScouts  @ test 128: JESSIE and JAMES have been tailing MAGMA
	releaseall
	end

AoL_Text_CP_Maxie1:
	.string "Maxie: Deeper… It's right below us.\p"
	.string "Keep that drill turning!$"

AoL_Text_CP_Maxie2:
	.string "Maxie: Hm? You're the Trainer who's\n"
	.string "been poking around Granite Cave with\l"
	.string "Steven Stone.\p"
	.string "And you got past Tabitha. Impressive.\p"
	.string "But you're too late.\p"
	.string "There is a Plate buried in this\n"
	.string "crater. An ancient tablet, forged in\l"
	.string "the same fire as Hoenn itself.\p"
	.string "Giovanni is paying handsomely for\n"
	.string "every one of them.$"

AoL_Text_CP_Plate:
	.string "The Flame Plate flew up out of the\n"
	.string "crater…\p"
	.string "Maxie caught it!$"

AoL_Text_CP_Maxie3:
	.string "Maxie: The Flame Plate.\n"
	.string "Giovanni will be most pleased.\p"
	.string "But that was only Giovanni's errand.\p"
	.string "THIS is mine.$"

AoL_Text_CP_Gone:
	.string "Maxie got away with the Flame Plate…\n"
	.string "…and with Groudon.$"

@ ===================================================================== SEAFLOOR CAVERN (test 125)
@ the author's Chapter 3 notes, 20: no ARCHIE battle back to back with the open-sea double, and "there should be an
@ epic little scene of mew two helping him get kyogre". His picks: grunts and SHELLY on the way in, then you watch;
@ the scene is all three ideas at once. KYOGRE is awake, hiding in the deep, and ARCHIE's BLUE ORB calls it up. It
@ floods the cavern and MEWTWO holds the sea back with a barrier, then drags KYOGRE out of the water; ORIGIN PULSE
@ meets PSYSTRIKE head on; KYOGRE bolts for the trench and MEWTWO teleports in front of it every way it turns until
@ it's cornered; then ARCHIE's MASTER BALL.
	.set SF_MX, 18          @ MEWTWO's tile
	.set SF_MY, 41
	.set SF_KX, 17          @ KYOGRE's tile
	.set SF_KY, 38

AoL_EventScript_SeafloorKyogre::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	applymovement LOCALID_PLAYER, SeafloorCavern_Room9_Movement_Delay32
	waitmovement 0
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	msgbox SeafloorCavern_Room9_Text_ArchieHoldItRightThere, MSGBOX_DEFAULT
	closemessage
	addobject LOCALID_SEAFLOOR_CAVERN_ARCHIE
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	applymovement LOCALID_SEAFLOOR_CAVERN_ARCHIE, SeafloorCavern_Room9_Movement_ArchieApproachPlayer
	waitmovement 0
	msgbox AoL_Text_SF_Archie1, MSGBOX_DEFAULT
	closemessage
	@ ------------------------------------------------ GIOVANNI's MEWTWO appears beside you
	playse SE_M_TELEPORT
	aol_fx_sparkles SF_MX, SF_MY, 8, -12, 0, 4, 20, 24
	delay 14
	addobject LOCALID_AOL_SF_MEWTWO
	aol_float_start LOCALID_AOL_SF_MEWTWO, 0, -6, FLOAT_BOB
	playmoncry SPECIES_MEWTWO, CRY_MODE_NORMAL
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	aol_fx_wait
	waitmoncry
	applymovement LOCALID_SEAFLOOR_CAVERN_ARCHIE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AoL_Text_SF_Archie2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	@ ------------------------------------------------ the BLUE ORB
	setweather WEATHER_NONE
	doweather
	special Script_FadeOutMapMusic
	playse SE_M_DETECT
	dofieldeffectsparkle 16, 42, 0
	waitfieldeffect FLDEFF_SPARKLE
	setvar VAR_RESULT, 3          @ blue, centred
	playfanfare MUS_AWAKEN_LEGEND
	playse SE_ORB
	special DoOrbEffect
	delay 60
	aol_campan 0, -4, 2
	@ ------------------------------------------------ the deep answers
	playse SE_M_SURF
	aol_fx_shake 1, 30, 3
	aol_fx_tint 1, 5, 10, 40, 20             @ blue
	aol_fx_burst 14, 37, 8, 0, 5
	aol_fx_burst 20, 36, 8, 0, 5, 12
	aol_fx_burst 16, 35, 8, 0, 5, 22
	aol_fx_burst 18, 38, 8, 0, 5, 30
	delay 40
	@ ------------------------------------------------ KYOGRE bursts up out of the water, wide awake
	addobject LOCALID_SEAFLOOR_CAVERN_KYOGRE
	aol_float_start LOCALID_SEAFLOOR_CAVERN_KYOGRE, 0, 26, FLOAT_HIDDEN | FLOAT_DARK
	aol_float_tint LOCALID_SEAFLOOR_CAVERN_KYOGRE, 0, 30
	aol_fx_burst SF_KX, SF_KY, 8, -8, 3
	aol_fx_burst 15, SF_KY, 8, 0, 5, 4
	aol_fx_burst 19, SF_KY, 8, 0, 5, 8
	aol_float_line LOCALID_SEAFLOOR_CAVERN_KYOGRE, 0, 0, 30, 1, 0
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	aol_fx_shake 3, 20, 2
	aol_fx_burst 15, SF_KY, 8, -16, 5, 12
	aol_fx_burst 19, SF_KY, 8, -16, 5, 20
	aol_float_wait LOCALID_SEAFLOOR_CAVERN_KYOGRE
	waitmoncry
	special FadeOutOrbEffect
	delay 20
	@ ------------------------------------------------ the sea floods in, and MEWTWO holds it back
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	playse SE_M_HYDRO_PUMP
	aol_fx_tint 1, 8, 8, 70, 24
	aol_fx_stream 15, 38, 8, -4, 14, 41, 8, 0, 1, 50
	aol_fx_stream SF_KX, SF_KY, 8, -4, 17, 41, 8, 0, 1, 50, 6
	aol_fx_stream 19, 38, 8, -4, 20, 41, 8, 0, 1, 50, 12
	aol_fx_shake 2, 30, 2
	delay 16
	msgbox AoL_Text_SF_Flood, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MEWTWO, CRY_MODE_NORMAL
	playse SE_M_BARRIER
	aol_fx_charge SF_MX, SF_MY, 8, -12, 20, 0
	aol_fx_rings 17, 40, 8, 0, 0, 0, 3, 10, 1
	aol_fx_burst 14, 40, 8, -8, 5, 6
	aol_fx_burst 16, 40, 8, -8, 5, 14
	aol_fx_burst 18, 40, 8, -8, 5, 22
	aol_fx_burst 20, 40, 8, -8, 5, 30
	aol_fx_burst 15, 40, 8, -8, 5, 38
	aol_fx_burst 19, 40, 8, -8, 5, 46
	aol_fx_wait
	waitmoncry
	msgbox AoL_Text_SF_Barrier, MSGBOX_DEFAULT
	closemessage
	@ ------------------------------------------------ and drags KYOGRE out of the water
	playmoncry SPECIES_MEWTWO, CRY_MODE_NORMAL
	playse SE_M_PSYBEAM2
	aol_fx_psychic SF_MX, SF_MY, 8, -18, SF_KX, SF_KY, 8, -20
	aol_fx_rings SF_KX, SF_KY, 8, -20, 0, 1, 3, 8, 1
	delay 20
	aol_float_line LOCALID_SEAFLOOR_CAVERN_KYOGRE, 0, 12, 40, 3, 0
	playmoncry SPECIES_KYOGRE, CRY_MODE_NORMAL
	aol_fx_burst 15, 39, 8, 0, 5, 10
	aol_fx_burst 19, 39, 8, 0, 5, 24
	aol_float_wait LOCALID_SEAFLOOR_CAVERN_KYOGRE
	aol_fx_wait
	waitmoncry
	@ ------------------------------------------------ ORIGIN PULSE meets PSYSTRIKE
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	aol_fx_charge SF_KX, SF_KY, 8, -8, 24, 1
	aol_fx_charge SF_MX, SF_MY, 8, -12, 24, 0
	aol_fx_wait
	waitmoncry
	playse SE_M_HYDRO_PUMP
	aol_fx_stream SF_KX, SF_KY, 8, -4, SF_MX, SF_MY, 8, -18, 1, 76
	aol_fx_psychic SF_MX, SF_MY, 8, -18, SF_KX, SF_KY, 8, -4
	aol_fx_psychic SF_MX, SF_MY, 8, -18, SF_KX, SF_KY, 8, -4, 14
	aol_fx_psychic SF_MX, SF_MY, 8, -18, SF_KX, SF_KY, 8, -4, 28
	aol_fx_psychic SF_MX, SF_MY, 8, -18, SF_KX, SF_KY, 8, -4, 42
	aol_fx_psychic SF_MX, SF_MY, 8, -18, SF_KX, SF_KY, 8, -4, 56
	aol_fx_burst 17, 39, 12, 2, 2, 12
	aol_fx_burst 17, 39, 12, 2, 2, 26
	aol_fx_burst 17, 39, 12, 2, 2, 40
	aol_fx_burst 17, 39, 12, 2, 2, 54
	aol_fx_shake 2, 40, 2
	delay 60
	playse SE_M_EXPLOSION
	aol_fx_tint 5, 12, 4, 10, 20             @ white flash
	aol_fx_burst 17, 39, 12, 2, 3
	aol_fx_shake 4, 20, 2
	aol_float_line LOCALID_AOL_SF_MEWTWO, 14, -14, 8, 1, 0
	aol_float_line LOCALID_SEAFLOOR_CAVERN_KYOGRE, 0, 2, 8, 1
	aol_fx_wait
	aol_float_line LOCALID_AOL_SF_MEWTWO, 0, -6, 14, 3
	@ ------------------------------------------------ KYOGRE bolts for the trench; MEWTWO is always there first
	msgbox AoL_Text_SF_Bolt, MSGBOX_DEFAULT
	closemessage
	@ left
	playse SE_M_SURF
	aol_float_line LOCALID_SEAFLOOR_CAVERN_KYOGRE, -40, -8, 16, 1, 0
	aol_fx_burst 15, 38, 8, 0, 5, 4
	delay 6
	playse SE_M_TELEPORT
	aol_fx_sparkles SF_MX, SF_MY, 8, -12, 0, 3, 16, 14
	aol_float_start LOCALID_AOL_SF_MEWTWO, -112, -70, FLOAT_HIDDEN
	aol_float_wait LOCALID_SEAFLOOR_CAVERN_KYOGRE
	aol_float_line LOCALID_AOL_SF_MEWTWO, -112, -72, 2, 0, 1
	aol_fx_sparkles 11, 37, 8, -12, 0, 4, 16, 14
	playmoncry SPECIES_KYOGRE, CRY_MODE_NORMAL
	aol_float_line LOCALID_SEAFLOOR_CAVERN_KYOGRE, -32, -8, 6, 1
	waitmoncry
	@ right
	playse SE_M_SURF
	aol_float_line LOCALID_SEAFLOOR_CAVERN_KYOGRE, 40, -8, 22, 1, 0
	aol_fx_burst 19, 38, 8, 0, 5, 8
	delay 6
	playse SE_M_TELEPORT
	aol_fx_sparkles 11, 37, 8, -12, 0, 3, 16, 14
	aol_float_start LOCALID_AOL_SF_MEWTWO, 80, -70, FLOAT_HIDDEN
	aol_float_wait LOCALID_SEAFLOOR_CAVERN_KYOGRE
	aol_float_line LOCALID_AOL_SF_MEWTWO, 80, -72, 2, 0, 1
	aol_fx_sparkles 23, 37, 8, -12, 0, 4, 16, 14
	playmoncry SPECIES_KYOGRE, CRY_MODE_NORMAL
	aol_float_line LOCALID_SEAFLOOR_CAVERN_KYOGRE, 32, -8, 6, 1
	waitmoncry
	@ down into the trench
	aol_campan 0, -1, 2
	playse SE_M_DIVE
	aol_float_tint LOCALID_SEAFLOOR_CAVERN_KYOGRE, 9, 18
	aol_float_line LOCALID_SEAFLOOR_CAVERN_KYOGRE, 0, -24, 20, 1, 0
	aol_fx_burst SF_KX, 36, 8, 0, 5, 4
	delay 6
	playse SE_M_TELEPORT
	aol_fx_sparkles 23, 37, 8, -12, 0, 3, 16, 14
	aol_float_start LOCALID_AOL_SF_MEWTWO, -16, -118, FLOAT_HIDDEN
	aol_float_wait LOCALID_SEAFLOOR_CAVERN_KYOGRE
	aol_float_line LOCALID_AOL_SF_MEWTWO, -16, -120, 2, 0, 1
	aol_fx_sparkles 17, 34, 8, -12, 0, 4, 16, 14
	aol_float_tint LOCALID_SEAFLOOR_CAVERN_KYOGRE, 0, 10
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	aol_float_line LOCALID_SEAFLOOR_CAVERN_KYOGRE, 0, -16, 8, 1
	aol_fx_burst SF_KX, 37, 8, -8, 5
	waitmoncry
	@ ------------------------------------------------ cornered
	playmoncry SPECIES_MEWTWO, CRY_MODE_NORMAL
	playse SE_M_PSYBEAM2
	aol_fx_rings SF_KX, SF_KY, 8, -36, 0, 1, 4, 8, 1
	aol_fx_sparkles SF_KX, SF_KY, 8, -36, 0, 4, 32, 90
	aol_fx_shake 1, 30, 2
	delay 30
	playmoncry SPECIES_KYOGRE, CRY_MODE_WEAK
	aol_fx_wait
	waitmoncry
	msgbox AoL_Text_SF_Cornered, MSGBOX_DEFAULT
	closemessage
	@ ------------------------------------------------ ARCHIE's MASTER BALL
	msgbox SeafloorCavern_Room9_Text_ArchieWhereDidKyogreGo, MSGBOX_DEFAULT
	closemessage
	aol_fx_ball 16, 42, 8, -16, SF_KX, SF_KY, 8, -40, 0, AOL_BALL_MASTER
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_SEAFLOOR_CAVERN_KYOGRE
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_ballcatch 30
	aol_fx_wait
	delay 30
	@ MEWTWO goes back to its master
	playse SE_M_TELEPORT
	aol_fx_sparkles 17, 34, 8, -12, 0, 3, 20, 30
	delay 10
	removeobject LOCALID_AOL_SF_MEWTWO
	aol_fx_wait
	aol_camreturn 2
	applymovement LOCALID_SEAFLOOR_CAVERN_ARCHIE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_ArchieWhyDidKyogreDisappear, MSGBOX_DEFAULT
	closemessage
	@ ------------------------------------------------ MAXIE arrives (as before)
	addobject LOCALID_SEAFLOOR_CAVERN_MAXIE
	addobject LOCALID_SEAFLOOR_CAVERN_GRUNT_1
	addobject LOCALID_SEAFLOOR_CAVERN_GRUNT_2
	applymovement LOCALID_SEAFLOOR_CAVERN_GRUNT_2, SeafloorCavern_Room9_Movement_MagmaGruntArrive
	applymovement LOCALID_SEAFLOOR_CAVERN_GRUNT_1, SeafloorCavern_Room9_Movement_MagmaGruntArrive
	applymovement LOCALID_SEAFLOOR_CAVERN_MAXIE, SeafloorCavern_Room9_Movement_MaxieArrive
	waitmovement 0
	applymovement LOCALID_SEAFLOOR_CAVERN_ARCHIE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_MaxieWhatHaveYouWrought, MSGBOX_DEFAULT
	playse SE_PIN
	applymovement LOCALID_SEAFLOOR_CAVERN_ARCHIE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_SEAFLOOR_CAVERN_ARCHIE, Common_Movement_Delay48
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_ArchieDontGetAllHighAndMighty, MSGBOX_DEFAULT
	msgbox SeafloorCavern_Room9_Text_MaxieWeDontHaveTimeToArgue, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SEAFLOOR_CAVERN_MAXIE, SeafloorCavern_Room9_Movement_MaxieExit
	applymovement LOCALID_SEAFLOOR_CAVERN_ARCHIE, SeafloorCavern_Room9_Movement_ArchieExit
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_MaxieComeOnPlayer, MSGBOX_DEFAULT
	setvar VAR_ROUTE128_STATE, 1
	setflag FLAG_HIDE_MOSSDEEP_CITY_STEVENS_HOUSE_STEVEN
	setvar VAR_STEVENS_HOUSE_STATE, 2
	setvar VAR_SEAFLOOR_CAVERN_STATE, 1
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_ARCHIE
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_MAXIE
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_MAGMA_GRUNTS
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_AQUA_GRUNTS
	setflag FLAG_HIDE_MAP_NAME_POPUP
	warp MAP_AOL_OPEN_SEA, AOL_SEA_PLAYER_X, AOL_SEA_PLAYER_Y
	waitstate
	releaseall
	end

AoL_Text_SF_Archie1:
	.string "Archie: Fufufu…\n"
	.string "So it was you, after all.\p"
	.string "Shelly couldn't stop you either?\n"
	.string "Doesn't matter. You're just in time\l"
	.string "for the show.\p"
	.string "And don't get any ideas. Giovanni\n"
	.string "lent us a friend.$"

AoL_Text_SF_Archie2:
	.string "Archie: Kyogre's been awake for\n"
	.string "weeks, you know.\p"
	.string "It's hiding down in the deepest\n"
	.string "trench of this cavern.\p"
	.string "But it can't hide from the Blue Orb!$"

AoL_Text_SF_Flood:
	.string "Archie: Wh-whoa! The whole sea's\n"
	.string "coming in after us!$"

AoL_Text_SF_Barrier:
	.string "Mewtwo's barrier is holding back\n"
	.string "the sea!$"

AoL_Text_SF_Bolt:
	.string "Kyogre is making a break for the\n"
	.string "trench!$"

AoL_Text_SF_Cornered:
	.string "Every way it turned, Mewtwo was\n"
	.string "already there.\p"
	.string "Kyogre is cornered!$"

@ ===================================================================== the lake trio
@ "Giovanni lends Galactic his armoured Mewtwo. At each lake you get there just as Mewtwo drags the legendary
@ out of the water and a commander throws the ball. You battle the commander, too late every time."
@ LAKE VALOR (SATURN, AZELF) once the CANALAVE library shakes (story 31), then LAKE VERITY (MARS, MESPRIT),
@ then LAKE ACUITY (JUPITER, UXIE), which starts VEILSTONE's GALACTIC KEY chain. Master Balls from GIOVANNI's
@ batch.
@ Chapter 4 replay: the scenes happen inside the caverns now, which have Platinum's pools
@ (tools/four_regions/lake_caverns). No fog at the cavern doors. the author's picks: the legend is awake and darts for
@ the way out when you come in; MEWTWO cuts it off and pins it (aggressive); it starts as you reach the top of the
@ entrance passage (row 25). Ids: LOCALID_AOL_LV_* (VALOR cavern, + LVS_* JESSIE and JAMES), LOCALID_AOL_LVE_*
@ (VERITY cavern), LOCALID_AOL_LA_* (ACUITY cavern, + LUCAS). The lake shores only give a hint (MY CALL).

@ VAR_RESULT = 1 if this lake's scene is due
@ test 163: the lakes are spread across Sinnoh now. LAKE VERITY (MARS,
@ MESPRIT) once you have Roark's badge, before Gardenia's; LAKE VALOR (SATURN, AZELF) after Wake's; LAKE ACUITY
@ (JUPITER, UXIE) after the Canalave library shakes (story 31), as before. Each needs the one before it.
AoL_EventScript_LakeVerityDue:
	setvar VAR_RESULT, 0
	goto_if_unset FLAG_BADGE01_GET, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_LAKE_VERITY_DONE, Common_EventScript_NopReturn
	setvar VAR_RESULT, 1
	return

AoL_EventScript_LakeValorDue:
	setvar VAR_RESULT, 0
	goto_if_unset FLAG_BADGE05_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_AOL_LAKE_VERITY_DONE, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_LAKE_VALOR_DONE, Common_EventScript_NopReturn
	setvar VAR_RESULT, 1
	return

AoL_EventScript_LakeAcuityDue:
	setvar VAR_RESULT, 0
	goto_if_ne VAR_SINNOH_STORY, 31, Common_EventScript_NopReturn
	goto_if_unset FLAG_AOL_LAKE_VALOR_DONE, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_LAKE_ACUITY_DONE, Common_EventScript_NopReturn
	setvar VAR_RESULT, 1
	return

@ ------------------------------------------------------------------ the shores (each lake's ON_TRANSITION)
@ the shore trigger is live (VAR_TEMP_F 0) while the scene is due
AoL_EventScript_LakeShoreSet:
	setvar VAR_TEMP_F, 1
	goto_if_eq VAR_RESULT, 0, Common_EventScript_NopReturn
	setvar VAR_TEMP_F, 0
	return

AoL_EventScript_LakeValorSetup::
	call AoL_EventScript_LakeValorDue
	goto AoL_EventScript_LakeShoreSet

AoL_EventScript_LakeVeritySetup::
	@ the old MARS, grunts and ROWAN scene are gone
	setflag FLAG_SN_HIDE_VERITY_MARS
	setflag FLAG_SN_HIDE_VERITY_GRUNT1
	setflag FLAG_SN_HIDE_VERITY_GRUNT2
	setflag FLAG_SN_HIDE_VERITY_GRUNT3
	setflag FLAG_SN_HIDE_VERITY_GRUNT4
	setflag FLAG_SN_HIDE_VERITY_ROWAN
	call AoL_EventScript_LakeVerityDue
	goto AoL_EventScript_LakeShoreSet

AoL_EventScript_LakeAcuitySetup::
	@ the old JUPITER-beats-ASH scene is gone
	setflag FLAG_SN_HIDE_ACUITY_JUPITER
	call AoL_EventScript_LakeAcuityDue
	goto AoL_EventScript_LakeShoreSet

@ MY CALL (Chapter 4 replay): with nobody at the shore any more, a flash of light from the island's cave shows you
@ where to go. Once per visit while the scene is due. (cx, cy) the cave door; (px, py) the pan there from the trigger.
	.macro aol_lake_hint cx:req, cy:req, px:req, py:req
	lockall
	setvar VAR_TEMP_F, 1
	aol_campan \px, \py, 6
	playse SE_M_PSYBEAM2
	aol_fx_sparkles \cx, \cy, 8, 0, 0, 3, 24, 30
	aol_fx_rings \cx, \cy, 8, 0, 0, 0, 2, 10
	aol_fx_shake 1, 24, 2
	delay 16
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	aol_fx_wait
	waitmoncry
	msgbox AoL_Text_LakeHint, MSGBOX_DEFAULT
	closemessage
	aol_camreturn 6
	releaseall
	end
	.endm

AoL_EventScript_LakeValorHint::
	aol_lake_hint 23, 25, -8, 20

AoL_EventScript_LakeVerityHint::
	aol_lake_hint 23, 19, -15, -20

AoL_EventScript_LakeAcuityHint::
	aol_lake_hint 23, 29, 13, -18

AoL_Text_LakeHint:
	.string "A flash of strange light burst out of\n"
	.string "the cave on the island!$"

@ ------------------------------------------------------------------ the caverns (each cavern's ON_TRANSITION)
AoL_EventScript_LakeCaveSet:
	setflag FLAG_AOL_HIDE_LAKE_SCENE
	setflag FLAG_AOL_HIDE_LAKE_LEGEND
	setflag FLAG_AOL_HIDE_LAKE_LUCAS
	setvar VAR_TEMP_F, 1
	goto_if_eq VAR_RESULT, 0, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_LAKE_SCENE
	clearflag FLAG_AOL_HIDE_LAKE_LEGEND
	setvar VAR_TEMP_F, 0
	return

AoL_EventScript_LakeValorCaveSetup::
	call AoL_EventScript_LakeValorDue
	goto AoL_EventScript_LakeCaveSet

AoL_EventScript_LakeVerityCaveSetup::
	call AoL_EventScript_LakeVerityDue
	goto AoL_EventScript_LakeCaveSet

AoL_EventScript_LakeAcuityCaveSetup::
	call AoL_EventScript_LakeAcuityDue
	goto AoL_EventScript_LakeCaveSet

AoL_EventScript_LakeNone:
	end

@ ------------------------------------------------------------------ shared moves
@ Everything that moves in these scenes is a floater (src/aol_float.c): MEWTWO and the legend never leave their
@ tiles, so nobody bumps into them. Points for effects are a tile plus a pixel nudge; a 32x32 Pokemon's middle is
@ (x, y, 8, 0) plus its float offset. The camera sits 5 rows up from the passage, so rows 16 to 25 are on screen.

	@ (the floaters start once the camera is up there: objects that far from you aren't on the map until then)
	.macro aol_cave_start mew:req, legend:req
	lockall
	setvar VAR_TEMP_F, 1
	playbgm MUS_DPP_ENCOUNTER_GALACTIC, FALSE
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	aol_campan 0, -5, 2
	aol_float_start \mew, 0, -8, FLOAT_BOB
	aol_float_start \legend, 0, -10, FLOAT_BOB
	.endm

@ MEWTWO (its tile mx, my) vanishes from float offset (fdx, fdy) and is there at (ndx, ndy) in the same instant
	.macro aol_mew_blink id:req, mx:req, my:req, fdx:req, fdy:req, ndx:req, ndy:req
	playse SE_M_TELEPORT
	aol_fx_sparkles \mx, \my, (8 + (\fdx)), \fdy, 0, 3, 16, 14
	aol_float_start \id, \ndx, \ndy, FLOAT_HIDDEN | FLOAT_BOB
	aol_float_line \id, \ndx, (\ndy) - 2, 2, 0, 1
	aol_fx_sparkles \mx, \my, (8 + (\ndx)), \ndy, 0, 4, 16, 14
	.endm

@ the commander throws one of GIOVANNI's MASTER BALLs (from cx, cy) at the legend (fx point x, y, ox, oy)
	.macro aol_cave_ball legend:req, cx:req, cy:req, x:req, y:req, ox:req, oy:req, tball:req, tcaught:req
	msgbox \tball, MSGBOX_DEFAULT
	closemessage
	aol_fx_ball \cx, \cy, 8, -16, \x, \y, \ox, \oy, 0, AOL_BALL_MASTER
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject \legend
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_ballcatch 20
	aol_fx_wait
	delay 30
	msgbox \tcaught, MSGBOX_DEFAULT
	closemessage
	.endm

@ the commander comes over to you, battles you, and leaves; MEWTWO (tile mx, my, back at its spot) teleports off first
	.macro aol_lake_battle cmd:req, mew:req, trainer:req, mx:req, my:req, tintro:req, tdefeat:req, tpost:req
	sn_walktoplayer \cmd, SN_SPEED_NORMAL, 0, 0
	waitmovement \cmd
	sn_playerface \cmd, 1
	waitmovement OBJ_EVENT_ID_PLAYER
	msgbox \tintro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro \trainer, \tdefeat
	msgbox \tpost, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	aol_fx_sparkles \mx, \my, 8, -8, 0, 3, 20, 30
	delay 10
	removeobject \mew
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject \cmd
	setflag FLAG_AOL_HIDE_LAKE_SCENE
	.endm

	.macro aol_lake_end
	fadescreenswapbuffers FADE_FROM_BLACK
	savebgm MUS_DUMMY
	fadedefaultbgm
	.endm

@ Chapter 4 replay: Rowan's helpers got to the lake first and
@ Mewtwo flattened them. They're lying hurt by the passage as you come up it (MY CALL: there are no lying-down
@ sprites for them, so they stand still facing the pool), and they get back up once the commander's gone.
@ who turns to you, the text, and (optional) a Pokemon whose weak cry plays
	.macro aol_ally_down who:req, text:req, mon=0
	delay 20
	applymovement \who, Common_Movement_FaceDown
	waitmovement 0
	.if \mon
	playmoncry \mon, CRY_MODE_WEAK
	.endif
	msgbox \text, MSGBOX_DEFAULT
	closemessage
	.if \mon
	waitmoncry
	.endif
	applymovement \who, Common_Movement_FaceUp
	waitmovement 0
	.endm

@ they get up (a hop), turn to you, talk, and walk out through the cavern's door
	.macro aol_ally_up a:req, b:req, text:req, mon=0
	delay 20
	applymovement \a, AoL_Movement_AllyGetUp
	applymovement \b, AoL_Movement_AllyGetUp
	waitmovement 0
	.if \mon
	playmoncry \mon, CRY_MODE_NORMAL
	.endif
	applymovement \a, Common_Movement_FacePlayer
	applymovement \b, Common_Movement_FacePlayer
	waitmovement 0
	sn_playerface \a, 1
	waitmovement OBJ_EVENT_ID_PLAYER
	.if \mon
	waitmoncry
	.endif
	msgbox \text, MSGBOX_DEFAULT
	closemessage
	aol_crew_out \a, \b, flags=8   @ out through the cavern's door
	.endm

AoL_Movement_AllyGetUp:
	jump_in_place_up
	step_end

@ ------------------------------------------------------------------ VALOR CAVERN: SATURN and AZELF
@ Azelf has been holding Mewtwo off with its barrier. It goes for the way out past you; Mewtwo is in front of you
@ before it gets there and throws it back into the pool. It comes up fighting (willpower), hits Mewtwo's armour
@ for nothing, and Mewtwo crushes it. Then Mewtwo turns on you until Saturn calls it off.
	.set LV_LX, 16   @ AZELF
	.set LV_LY, 18
	.set LV_MX, 12   @ MEWTWO
	.set LV_MY, 18
	.set LV_CX, 19   @ SATURN
	.set LV_CY, 19

AoL_EventScript_LakeValorScene::
	goto_if_set FLAG_AOL_HIDE_LAKE_SCENE, AoL_EventScript_LakeNone
	aol_cave_start LOCALID_AOL_LV_MEWTWO, LOCALID_AOL_LV_LEGEND
	@ (design note): BROCK and DAWN got here first and Mewtwo flattened them
	aol_ally_down LOCALID_AOL_LV_DAWN, AoL_Text_LV_Down
	@ Mewtwo hammers at it; Azelf's barrier holds
	playse SE_M_PSYBEAM2
	aol_fx_psychic LV_MX, LV_MY, 8, -8, LV_LX, LV_LY, 8, -10
	delay 14
	playse SE_M_BARRIER
	aol_fx_rings LV_LX, LV_LY, 8, -10, 0, 0, 2, 6
	aol_fx_burst LV_LX, LV_LY, 0, -10, 0
	aol_fx_shake 1, 16, 2
	aol_fx_wait
	delay 10
	playse SE_M_PSYBEAM2
	aol_fx_psychic LV_MX, LV_MY, 8, -8, LV_LX, LV_LY, 8, -10
	delay 14
	playse SE_M_BARRIER
	aol_fx_rings LV_LX, LV_LY, 8, -10, 0, 0, 2, 6
	aol_fx_burst LV_LX, LV_LY, 14, -12, 0
	aol_fx_shake 1, 16, 2
	aol_fx_wait
	msgbox AoL_Text_LV_Saturn1, MSGBOX_DEFAULT
	closemessage
	@ it sees the way out behind you and goes for it
	applymovement LOCALID_AOL_LV_LEGEND, Common_Movement_FaceDown
	waitmovement 0
	playmoncry SPECIES_AZELF, CRY_MODE_ENCOUNTER
	waitmoncry
	playse SE_M_DOUBLE_TEAM
	aol_float_line LOCALID_AOL_LV_LEGEND, -16, 38, 14, 2, 0
	delay 5
	aol_mew_blink LOCALID_AOL_LV_MEWTWO, LV_MX, LV_MY, 0, -8, 48, 72
	aol_float_wait LOCALID_AOL_LV_LEGEND
	@ point blank
	applymovement LOCALID_AOL_LV_MEWTWO, Common_Movement_FaceUp
	waitmovement 0
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	aol_fx_charge 15, 23, 8, -8, 10, 0
	aol_fx_wait
	playse SE_M_PSYBEAM2
	aol_fx_psychic 15, 23, 8, -8, 15, 21, 8, -10
	aol_fx_burst 15, 21, 8, -10, 0, 6
	aol_fx_shake 3, 16, 2
	delay 6
	aol_float_line LOCALID_AOL_LV_LEGEND, 16, 0, 16, 1, 0
	playmoncry SPECIES_AZELF, CRY_MODE_WEAK
	aol_float_wait LOCALID_AOL_LV_LEGEND
	playse SE_M_SURF
	aol_fx_burst 17, 18, 8, 2, 5
	aol_fx_burst 16, 18, 8, 6, 5, 4
	aol_fx_burst 18, 18, 0, 6, 5, 8
	aol_fx_shake 2, 20, 2
	waitmoncry
	aol_fx_wait
	msgbox AoL_Text_LV_CutOff, MSGBOX_DEFAULT
	closemessage
	@ willpower: it comes back up out of the water and fights
	playse SE_M_SURF
	aol_float_line LOCALID_AOL_LV_LEGEND, 16, -12, 20, 3, 0
	aol_fx_burst 17, 18, 8, 2, 5
	aol_float_wait LOCALID_AOL_LV_LEGEND
	playmoncry SPECIES_AZELF, CRY_MODE_ENCOUNTER
	aol_fx_charge 17, 18, 8, -12, 20, 0
	aol_fx_wait
	waitmoncry
	playse SE_M_PSYBEAM
	aol_fx_psychic 17, 18, 8, -12, 15, 23, 8, -8
	delay 12
	playse SE_M_BARRIER
	aol_fx_rings 15, 23, 8, -8, 1, 0, 3, 6
	aol_fx_sparkles 15, 23, 8, -12, 2, 0, 12, 30
	aol_fx_wait
	msgbox AoL_Text_LV_Fights, MSGBOX_DEFAULT
	closemessage
	@ Mewtwo's had enough of it
	aol_fx_tint 3, 8, 10, 80, 16
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	aol_fx_charge 15, 23, 8, -8, 24, 0
	aol_fx_wait
	waitmoncry
	playse SE_M_PSYBEAM2
	aol_fx_psychic 15, 23, 8, -8, 17, 18, 8, -12
	aol_fx_psychic 15, 23, 8, -8, 17, 18, 8, -12, 12
	aol_fx_psychic 15, 23, 8, -8, 17, 18, 8, -12, 24
	aol_fx_burst 17, 18, 8, -12, 1, 10
	aol_fx_burst 17, 18, 8, -12, 1, 22
	aol_fx_burst 17, 18, 8, -12, 1, 34
	aol_fx_rings 17, 18, 8, -12, 0, 1, 4, 8, 1
	aol_fx_sparkles 17, 18, 8, -12, 0, 4, 28, 90
	aol_fx_shake 2, 40, 2
	delay 30
	playmoncry SPECIES_AZELF, CRY_MODE_WEAK
	aol_fx_wait
	waitmoncry
	msgbox AoL_Text_LV_Pinned, MSGBOX_DEFAULT
	closemessage
	@ and then it turns on you
	applymovement LOCALID_AOL_LV_MEWTWO, Common_Movement_FaceDown
	waitmovement 0
	playse SE_M_CHARGE
	aol_fx_charge 15, 23, 8, -2, 0, 3
	delay 50
	msgbox AoL_Text_LV_Stop, MSGBOX_DEFAULT
	closemessage
	aol_fx_stop
	applymovement LOCALID_AOL_LV_MEWTWO, Common_Movement_FaceRight
	waitmovement 0
	aol_mew_blink LOCALID_AOL_LV_MEWTWO, LV_MX, LV_MY, 48, 72, 0, -8
	aol_cave_ball LOCALID_AOL_LV_LEGEND, LV_CX, LV_CY, 17, 18, 8, -12, AoL_Text_LV_Saturn2, AoL_Text_LV_Saturn3
	call AoL_EventScript_ValorTakeInsect  @ test 163 (Plates plan): MEWTWO lifts the Insect Plate out of your Bag
	aol_camreturn 2
	aol_lake_battle LOCALID_AOL_LV_COMMANDER, LOCALID_AOL_LV_MEWTWO, TRAINER_BENJAMIN_3, LV_MX, LV_MY, AoL_Text_LV_SaturnIntro, AoL_Text_LV_SaturnDefeat, AoL_Text_LV_SaturnPost
	setflag FLAG_AOL_LAKE_VALOR_DONE
	aol_lake_end
	@ ...and they're back on their feet
	aol_ally_up LOCALID_AOL_LV_DAWN, LOCALID_AOL_LV_BROCK, AoL_Text_LV_Up
	call AoL_EventScript_ValorScouts  @ test 128: JESSIE and JAMES, reporting to GIOVANNI
	releaseall
	end

@ ------------------------------------------------------------------ VERITY CAVERN: MARS and MESPRIT
@ Mesprit is too quick for Mewtwo's beams. It weaves for the way out; Mewtwo cuts it off; it dives into the pool.
@ Mewtwo tears the pool apart and drags it out.
	.set LVE_LX, 14   @ MESPRIT
	.set LVE_LY, 18
	.set LVE_MX, 21   @ MEWTWO
	.set LVE_MY, 18
	.set LVE_CX, 19   @ MARS
	.set LVE_CY, 20

AoL_EventScript_LakeVerityScene::
	goto_if_set FLAG_AOL_HIDE_LAKE_SCENE, AoL_EventScript_LakeNone
	aol_cave_start LOCALID_AOL_LVE_MEWTWO, LOCALID_AOL_LVE_LEGEND
	@ (design note): ASH got here first
	aol_ally_down LOCALID_AOL_LVE_ASH, AoL_Text_LVe_Down, SPECIES_PIKACHU
	@ it won't hold still
	aol_float_flags LOCALID_AOL_LVE_LEGEND, FLOAT_BOB | FLOAT_FACE
	aol_float_loop LOCALID_AOL_LVE_LEGEND, 0, -10, 32, 5, 256, 64, 0
	playse SE_M_PSYBEAM
	aol_fx_psychic LVE_MX, LVE_MY, 8, -8, 12, 18, 8, 4
	aol_fx_burst 12, 18, 8, 4, 5, 12
	delay 22
	playse SE_M_PSYBEAM
	aol_fx_psychic LVE_MX, LVE_MY, 8, -8, 15, 18, 8, 4
	aol_fx_burst 15, 18, 8, 4, 5, 12
	delay 22
	playse SE_M_PSYBEAM
	aol_fx_psychic LVE_MX, LVE_MY, 8, -8, 13, 18, 0, 6
	aol_fx_burst 13, 18, 0, 6, 5, 12
	aol_float_wait LOCALID_AOL_LVE_LEGEND
	aol_fx_wait
	playmoncry SPECIES_MESPRIT, CRY_MODE_NORMAL
	waitmoncry
	msgbox AoL_Text_LVe_Mars1, MSGBOX_DEFAULT
	closemessage
	@ the way out
	aol_float_flags LOCALID_AOL_LVE_LEGEND, FLOAT_BOB
	applymovement LOCALID_AOL_LVE_LEGEND, Common_Movement_FaceDown
	waitmovement 0
	playmoncry SPECIES_MESPRIT, CRY_MODE_ENCOUNTER
	waitmoncry
	playse SE_M_DOUBLE_TEAM
	aol_float_line LOCALID_AOL_LVE_LEGEND, -16, 22, 9, 0
	aol_float_line LOCALID_AOL_LVE_LEGEND, 16, 44, 9, 2, 0
	delay 3
	aol_mew_blink LOCALID_AOL_LVE_MEWTWO, LVE_MX, LVE_MY, 0, -8, -96, 72
	aol_float_wait LOCALID_AOL_LVE_LEGEND
	applymovement LOCALID_AOL_LVE_MEWTWO, Common_Movement_FaceUp
	waitmovement 0
	@ it swerves and dives into the pool
	playmoncry SPECIES_MESPRIT, CRY_MODE_ENCOUNTER
	aol_float_line LOCALID_AOL_LVE_LEGEND, 0, 2, 14, 1
	playse SE_M_DIVE
	aol_float_tint LOCALID_AOL_LVE_LEGEND, 13, 8
	aol_fx_burst LVE_LX, LVE_LY, 8, 2, 5
	aol_fx_rings LVE_LX, LVE_LY, 8, 4, 1, 0, 2, 8
	waitmoncry
	aol_fx_wait
	msgbox AoL_Text_LVe_Dive, MSGBOX_DEFAULT
	closemessage
	@ Mewtwo tears the pool apart
	aol_fx_tint 3, 8, 10, 90, 16
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	aol_fx_charge 15, 23, 8, -8, 24, 0
	aol_fx_wait
	waitmoncry
	playse SE_M_WHIRLPOOL
	aol_fx_psychic 15, 23, 8, -8, LVE_LX, LVE_LY, 8, 2
	aol_fx_rings LVE_LX, LVE_LY, 8, 4, 0, 0, 3, 8
	aol_fx_shake 2, 60, 2
	aol_fx_burst 12, 18, 8, 4, 5, 6
	aol_fx_burst 16, 18, 8, 4, 5, 12
	aol_fx_burst 9, 17, 8, 8, 5, 18
	aol_fx_burst 20, 18, 8, 4, 5, 24
	aol_fx_burst 12, 21, 8, 4, 5, 30
	aol_fx_burst 23, 18, 8, 4, 5, 36
	aol_fx_burst 7, 17, 8, 8, 5, 42
	aol_fx_burst 18, 18, 8, 4, 5, 48
	delay 50
	@ ...and drags it up out of the water
	playse SE_M_SURF
	aol_float_tint LOCALID_AOL_LVE_LEGEND, 0, 16
	aol_float_line LOCALID_AOL_LVE_LEGEND, 0, -12, 30, 1, 0
	aol_fx_burst LVE_LX, LVE_LY, 8, 4, 5
	aol_fx_burst LVE_LX, LVE_LY, 8, 0, 5, 8
	playmoncry SPECIES_MESPRIT, CRY_MODE_ENCOUNTER
	aol_float_wait LOCALID_AOL_LVE_LEGEND
	aol_fx_rings LVE_LX, LVE_LY, 8, -12, 0, 1, 4, 8, 1
	aol_fx_sparkles LVE_LX, LVE_LY, 8, -12, 0, 4, 28, 90
	aol_fx_shake 1, 30, 2
	delay 30
	playmoncry SPECIES_MESPRIT, CRY_MODE_WEAK
	aol_fx_wait
	waitmoncry
	msgbox AoL_Text_LVe_Pinned, MSGBOX_DEFAULT
	closemessage
	aol_mew_blink LOCALID_AOL_LVE_MEWTWO, LVE_MX, LVE_MY, -96, 72, 0, -8
	applymovement LOCALID_AOL_LVE_MEWTWO, Common_Movement_FaceLeft
	waitmovement 0
	aol_cave_ball LOCALID_AOL_LVE_LEGEND, LVE_CX, LVE_CY, LVE_LX, LVE_LY, 8, -12, AoL_Text_LVe_Mars2, AoL_Text_LVe_Mars3
	aol_camreturn 2
	aol_lake_battle LOCALID_AOL_LVE_COMMANDER, LOCALID_AOL_LVE_MEWTWO, TRAINER_BENJAMIN_4, LVE_MX, LVE_MY, AoL_Text_LVe_MarsIntro, AoL_Text_LVe_MarsDefeat, AoL_Text_LVe_MarsPost
	setflag FLAG_AOL_LAKE_VERITY_DONE
	aol_lake_end
	aol_ally_up LOCALID_AOL_LVE_ASH, LOCALID_AOL_LVE_PIKACHU, AoL_Text_LVe_Up, SPECIES_PIKACHU
	releaseall
	end

@ ------------------------------------------------------------------ ACUITY CAVERN: JUPITER and UXIE, then LUCAS
@ Uxie goes for the way out; Mewtwo cuts it off; Uxie opens its eyes (one look wipes your memory) and the light
@ glances off Mewtwo's armour. Mewtwo slams it into the water and drags it out. Then it stares at you.
@ LUCAS's "gear up, I'm taking the ferry"; he runs in through
@ the cavern's door.
	.set LA_LX, 15   @ UXIE
	.set LA_LY, 18
	.set LA_MX, 21   @ MEWTWO
	.set LA_MY, 18
	.set LA_CX, 9    @ JUPITER
	.set LA_CY, 20

AoL_EventScript_LakeAcuityScene::
	goto_if_set FLAG_AOL_HIDE_LAKE_SCENE, AoL_EventScript_LakeNone
	aol_cave_start LOCALID_AOL_LA_MEWTWO, LOCALID_AOL_LA_LEGEND
	msgbox AoL_Text_LA_Jupiter1, MSGBOX_DEFAULT
	closemessage
	@ the way out
	applymovement LOCALID_AOL_LA_LEGEND, Common_Movement_FaceDown
	waitmovement 0
	playmoncry SPECIES_UXIE, CRY_MODE_ENCOUNTER
	waitmoncry
	playse SE_M_DOUBLE_TEAM
	aol_float_line LOCALID_AOL_LA_LEGEND, 0, 38, 14, 2, 0
	delay 5
	aol_mew_blink LOCALID_AOL_LA_MEWTWO, LA_MX, LA_MY, 0, -8, -96, 72
	aol_float_wait LOCALID_AOL_LA_LEGEND
	applymovement LOCALID_AOL_LA_MEWTWO, Common_Movement_FaceUp
	waitmovement 0
	@ Uxie opens its eyes
	msgbox AoL_Text_LA_Eyes, MSGBOX_DEFAULT
	closemessage
	playse SE_M_REFLECT
	aol_fx_tint 5, 12, 4, 16, 20
	aol_fx_psychic 15, 21, 8, -10, 15, 23, 8, -8, 0, 2
	aol_fx_sparkles 15, 23, 8, -12, 2, 0, 12, 50
	aol_fx_wait
	msgbox AoL_Text_LA_Armour, MSGBOX_DEFAULT
	closemessage
	@ Mewtwo slams it into the water
	aol_fx_tint 3, 8, 10, 80, 16
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	aol_fx_charge 15, 23, 8, -8, 16, 0
	aol_fx_wait
	waitmoncry
	playse SE_M_PSYBEAM2
	aol_fx_psychic 15, 23, 8, -8, 15, 21, 8, -10
	aol_fx_rings 15, 21, 8, -10, 0, 1, 2, 6
	aol_float_line LOCALID_AOL_LA_LEGEND, 0, -6, 16, 1
	playmoncry SPECIES_UXIE, CRY_MODE_WEAK
	aol_float_line LOCALID_AOL_LA_LEGEND, 0, 32, 5, 2
	playse SE_M_MEGA_KICK
	aol_fx_burst 15, 20, 8, 0, 5
	aol_fx_burst 15, 20, 8, -4, 2
	aol_fx_burst 14, 20, 8, 4, 5, 4
	aol_fx_burst 16, 20, 8, 4, 5, 6
	aol_fx_shake 4, 24, 2
	waitmoncry
	aol_fx_wait
	@ ...and drags it back up
	playse SE_M_SURF
	aol_float_line LOCALID_AOL_LA_LEGEND, 0, 8, 26, 3, 0
	aol_fx_burst 15, 20, 8, 0, 5
	aol_float_wait LOCALID_AOL_LA_LEGEND
	aol_fx_rings LA_LX, LA_LY, 8, 8, 0, 1, 4, 8, 1
	aol_fx_sparkles LA_LX, LA_LY, 8, 8, 0, 4, 28, 90
	aol_fx_shake 1, 30, 2
	delay 30
	playmoncry SPECIES_UXIE, CRY_MODE_WEAK
	aol_fx_wait
	waitmoncry
	msgbox AoL_Text_LA_Pinned, MSGBOX_DEFAULT
	closemessage
	@ and it stares at you
	applymovement LOCALID_AOL_LA_MEWTWO, Common_Movement_FaceDown
	waitmovement 0
	aol_fx_sparkles 15, 23, 8, -8, 3, 0, 14, 70
	delay 50
	msgbox AoL_Text_LA_Glare, MSGBOX_DEFAULT
	closemessage
	aol_fx_wait
	aol_mew_blink LOCALID_AOL_LA_MEWTWO, LA_MX, LA_MY, -96, 72, 0, -8
	applymovement LOCALID_AOL_LA_MEWTWO, Common_Movement_FaceLeft
	waitmovement 0
	aol_cave_ball LOCALID_AOL_LA_LEGEND, LA_CX, LA_CY, LA_LX, LA_LY, 8, 8, AoL_Text_LA_Jupiter2, AoL_Text_LA_Jupiter3
	aol_camreturn 2
	aol_lake_battle LOCALID_AOL_LA_COMMANDER, LOCALID_AOL_LA_MEWTWO, TRAINER_PAXTON, LA_MX, LA_MY, AoL_Text_LA_JupiterIntro, AoL_Text_LA_JupiterDefeat, AoL_Text_LA_JupiterPost
	setflag FLAG_AOL_LAKE_ACUITY_DONE
	setflag FLAG_SN_RECEIVED_GALACTIC_KEY
	setflag FLAG_SN_HIDE_ACUITY_BARRY
	aol_lake_end
	delay 30
	@ LUCAS runs in through the cavern's door
	clearflag FLAG_AOL_HIDE_LAKE_LUCAS
	aol_crew_in LOCALID_AOL_LA_LUCAS, flags=13
	msgbox AoL_Text_LA_Lucas1, MSGBOX_DEFAULT
	goto_if_set FLAG_AOL_GBASE_DRILL_OFF, AoL_EventScript_LA_LucasDrillOff
	msgbox AoL_Text_LA_Lucas2, MSGBOX_DEFAULT
	goto AoL_EventScript_LA_LucasGoes
AoL_EventScript_LA_LucasDrillOff:
	msgbox AoL_Text_LA_Lucas2b, MSGBOX_DEFAULT
AoL_EventScript_LA_LucasGoes:
	closemessage
	aol_crew_out LOCALID_AOL_LA_LUCAS
	setflag FLAG_AOL_HIDE_LAKE_LUCAS
	releaseall
	end

@ ------------------------------------------------------------------ texts
AoL_Text_LV_Down:
	.string "Brock and Dawn are down!\p"
	.string "Dawn: {PLAYER}...! Stay back...\p"
	.string "Mewtwo took out all our Pokémon\n"
	.string "at once...\p"
	.string "Brock: Azelf's barrier is the only\n"
	.string "thing still holding it off...$"

AoL_Text_LV_Up:
	.string "Dawn: {PLAYER}! You beat Saturn!\p"
	.string "Brock: But they still got Azelf...\p"
	.string "And Saturn said Lake Acuity's\n"
	.string "next. That's the last of the three.\p"
	.string "Dawn: Uxie... We can't let them\n"
	.string "have it too!\p"
	.string "Brock: Professor Rowan's at the\n"
	.string "library in Canalave City. He'll know\l"
	.string "what Galactic are really after.\p"
	.string "Dawn: Go and win your Badge there,\n"
	.string "then find the Professor!\p"
	.string "Brock: Our Pokémon need a Pokémon\n"
	.string "Center. We'll catch up.\p"
	.string "Dawn: We're OK. No need to worry!$"

AoL_Text_LVe_Down:
	.string "Ash is down!\p"
	.string "Ash: {PLAYER}...? Watch out...\p"
	.string "Mewtwo beat Pikachu in one hit...\n"
	.string "I've never seen anything like it...\p"
	.string "Pikachu: Pi... ka...$"

AoL_Text_LVe_Up:
	.string "Ash: Pikachu! You OK, buddy?\p"
	.string "Pikachu: Pika...\p"
	.string "Ash: They took Mesprit, and we\n"
	.string "couldn't do a thing...\p"
	.string "Next time we see that Mewtwo, we're\n"
	.string "not going down like that. Right,\l"
	.string "Pikachu?\p"
	.string "Pikachu: Pika pi!\p"
	.string "Ash: Mars said there are two more\n"
	.string "lakes. Valor and Acuity.\p"
	.string "Pikachu needs a Pokémon Center.\n"
	.string "{PLAYER}, go on! We'll catch up!$"

AoL_Text_LV_Saturn1:
	.string "Saturn: Still holding out, Azelf?\p"
	.string "The Being of Willpower. I'll give you\n"
	.string "that much.\p"
	.string "Mewtwo. Stop playing with it.$"

AoL_Text_LV_CutOff:
	.string "Mewtwo cut Azelf off and threw it\n"
	.string "back into the water!$"

AoL_Text_LV_Fights:
	.string "Azelf is fighting back!\p"
	.string "...It didn't even scratch Mewtwo's\n"
	.string "armour.$"

AoL_Text_LV_Pinned:
	.string "Mewtwo has Azelf locked in its\n"
	.string "psychic grip!$"

AoL_Text_LV_Stop:
	.string "Saturn: Mewtwo! Not that one.\p"
	.string "The Boss wants that Trainer left\n"
	.string "alone. For now.$"

AoL_Text_LV_Saturn2:
	.string "Saturn: One of Giovanni's Master\n"
	.string "Balls. His Mewtwo makes this easy.$"

AoL_Text_LV_Saturn3:
	.string "Saturn: Azelf, the Being of Willpower.\n"
	.string "Two down.$"

@ Chapter 4 notes: no ages anywhere in the game.
AoL_Text_LV_SaturnIntro:
	.string "Saturn: You. Mars told me about you.\p"
	.string "You're too late. Azelf belongs to Team\n"
	.string "Galactic now.\p"
	.string "Still... I could use the practice.$"

AoL_Text_LV_SaturnDefeat:
	.string "Saturn: ...Hmm. Fine.$"

AoL_Text_LV_SaturnPost:
	.string "Saturn: Win all you like. It changes\n"
	.string "nothing.\p"
	.string "Mewtwo goes to Lake Acuity next.\n"
	.string "Jupiter will be waiting there.\p"
	.string "By the time you arrive, it'll be over.$"

AoL_Text_LVe_Mars1:
	.string "Mars: Hold still, you little...!\p"
	.string "Mewtwo! You keep missing!$"

AoL_Text_LVe_Dive:
	.string "Mesprit dived into the water!\p"
	.string "Mars: Oh, come on!\n"
	.string "Get it out of there!$"

AoL_Text_LVe_Pinned:
	.string "Mewtwo has Mesprit locked in its\n"
	.string "psychic grip!$"

AoL_Text_LVe_Mars2:
	.string "Mars: Ooh, it's so pretty. Sorry,\n"
	.string "Mesprit! Boss's orders!$"

AoL_Text_LVe_Mars3:
	.string "Mars: Mesprit, the Being of Emotion!\n"
	.string "That's one down!$"

@ Chapter 4 notes: no ages anywhere in the game.
AoL_Text_LVe_MarsIntro:
	.string "Mars: Oh! It's you again! From the\n"
	.string "Oreburgh Gate!\p"
	.string "Sorry, you're too late. Mesprit's ours\n"
	.string "now. First of three!\p"
	.string "Let's see if you can at least battle.$"

AoL_Text_LVe_MarsDefeat:
	.string "Mars: Ugh! I lost!\n"
	.string "But I got what I came for!$"

AoL_Text_LVe_MarsPost:
	.string "Mars: There are two more lakes. Azelf\n"
	.string "at Lake Valor, Uxie at Lake Acuity.\p"
	.string "When the Boss gives the word, we'll\n"
	.string "have those too. You'll never make it\l"
	.string "in time!$"

AoL_Text_LA_Jupiter1:
	.string "Jupiter: Brr. Uxie, the Being of\n"
	.string "Knowledge.\p"
	.string "One look into its eyes and you forget\n"
	.string "everything. Or so they say.\p"
	.string "Good thing Mewtwo wears a helmet.$"

AoL_Text_LA_Eyes:
	.string "Uxie opened its eyes!$"

AoL_Text_LA_Armour:
	.string "The light glanced off Mewtwo's\n"
	.string "armour!$"

AoL_Text_LA_Pinned:
	.string "Mewtwo has Uxie locked in its psychic\n"
	.string "grip!$"

AoL_Text_LA_Glare:
	.string "Mewtwo is staring straight at you...\p"
	.string "Jupiter: Don't look so worried.\n"
	.string "It only does what the Boss tells it.$"

AoL_Text_LA_Jupiter2:
	.string "Jupiter: The last one. The Boss will\n"
	.string "be pleased.$"

AoL_Text_LA_Jupiter3:
	.string "Jupiter: Uxie, the Being of Knowledge.\n"
	.string "That makes three.$"

@ Chapter 4 notes: no ages anywhere in the game.
AoL_Text_LA_JupiterIntro:
	.string "Jupiter: So you're the one who keeps\n"
	.string "showing up late.\p"
	.string "Three lakes, three times too slow.\p"
	.string "I'll make this quick. It's freezing in\n"
	.string "here.$"

AoL_Text_LA_JupiterDefeat:
	.string "Jupiter: Hmph. Not bad...\n"
	.string "for a latecomer.$"

AoL_Text_LA_JupiterPost:
	.string "Jupiter: It doesn't matter. We have all\n"
	.string "three.\p"
	.string "They're going back to our HQ in\n"
	.string "Veilstone.\p"
	.string "Not that you'll ever get inside.$"

@ Chapter 4 notes: Lucas introduces himself the first time he meets you. Test 163 (fix 4D):
@ that's in Twinleaf now, so this is a reunion.
AoL_Text_LA_Lucas1:
	.string "Lucas: {PLAYER}! It's me, Lucas!\p"
	.string "I saw that armoured Mewtwo fly over\n"
	.string "Snowpoint and ran all the way here...\p"
	.string "They got Uxie too? That's all three.\p"
	.string "Remember what I said in Twinleaf?\n"
	.string "I knew Galactic were up to something.$"

@ Chapter 4 replay (design note): LUCAS used to say he'd shut the drill down himself,
@ then never turned up at the base. Now he asks you to, because STEVEN and BRENDAN need him at SNOWPOINT TEMPLE,
@ which is where you meet him next.
AoL_Text_LA_Lucas2:
	.string "Lucas: Galactic's got a base in the\n"
	.string "Battle Zone. They're drilling into\l"
	.string "Stark Mountain.\p"
	.string "I'd shut it down myself, but Steven\n"
	.string "and Brendan need me at Snowpoint\l"
	.string "Temple. They've found something.\p"
	.string "Can you take care of that drill?\n"
	.string "The ferry from Snowpoint goes there!$"

AoL_Text_LA_Lucas2b:
	.string "Lucas: You already shut their drill\n"
	.string "down in the Battle Zone?\p"
	.string "Then their HQ in Veilstone is all\n"
	.string "that's left.\p"
	.string "Gear up and get over there!$"

@ ===================================================================== after the WORLD TOURNAMENT (test 116)
@ (design note)
@ Island by ferry." Then RAYQUAZA at SKY PILLAR once all three are caught and DEOXYS is in your party
@ (SkyPillar_Top_EventScript_TryShowRayquaza). All level 70, like GIRATINA and the lake trio.

AoL_EventScript_PWTGroudonSetup::
	@ test 125: never shown asleep; it comes up out of the magma awake
	setflag FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON_ASLEEP
	setflag FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON
	@ test 169: Magma's people and the story's
	@ Mewtwo are gone after the World Tournament
	setflag FLAG_HIDE_MAGMA_HIDEOUT_GRUNTS
	setflag FLAG_AOL_HIDE_MH_TABITHA
	setflag FLAG_AOL_HIDE_MH_MAXIE
	return

AoL_EventScript_PWTGroudon::
	goto_if_unset FLAG_AOL_WORLD_CHAMPION, AoL_EventScript_LakeNone
	goto_if_unset FLAG_AOL_HOENN_TITANS_TOLD, AoL_EventScript_LakeNone   @ test 165: after Brendan's call
	goto_if_set FLAG_AOL_PWT_GROUDON_DONE, AoL_EventScript_LakeNone
	lockall
	setvar VAR_TEMP_1, 1
	@ test 171: you're walked to (16,21), dead centre in front of Groudon, and stay there
	getplayerxy VAR_0x8008, VAR_0x8009
	call_if_lt VAR_0x8008, 16, AoL_EventScript_PWTGroudonStepInWest
	call_if_gt VAR_0x8008, 16, AoL_EventScript_PWTGroudonStepInEast
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	call AoL_EventScript_PWTGroudonScene   @ test 169: the land wakes (age_of_legends_t169.inc)
	setwildbattle SPECIES_GROUDON, 67
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, AoL_EventScript_PWTGroudonJoins   @ test 138: beaten, it joins you
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	setflag FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, AoL_EventScript_PWTGroudonRan
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, AoL_EventScript_PWTGroudonRan
	setflag FLAG_AOL_PWT_GROUDON_DONE
	releaseall
	end
AoL_EventScript_PWTGroudonStepInWest:
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_PWTGroudonStepInFromWest
	waitmovement 0
	return
AoL_EventScript_PWTGroudonStepInEast:
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_PWTGroudonStepInFromEast
	waitmovement 0
	return
AoL_EventScript_PWTGroudonRan:
	setweather WEATHER_NONE
	doweather
	msgbox AoL_Text_PWT_GroudonSank, MSGBOX_DEFAULT
	releaseall
	end

AoL_EventScript_PWTKyogreSetup::
	@ test 125: never shown asleep; it comes up out of the deep awake
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE_ASLEEP
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE
	@ test 169: nobody else in the room after the World Tournament (the story's Aqua, Magma and Mewtwo)
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_ARCHIE
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_MAXIE
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_MAGMA_GRUNTS
	setflag FLAG_AOL_HIDE_ASH_SCENE
	return

AoL_EventScript_PWTKyogre::
	goto_if_unset FLAG_AOL_WORLD_CHAMPION, AoL_EventScript_LakeNone
	goto_if_unset FLAG_AOL_HOENN_TITANS_TOLD, AoL_EventScript_LakeNone   @ test 165: after Brendan's call
	goto_if_set FLAG_AOL_PWT_KYOGRE_DONE, AoL_EventScript_LakeNone
	lockall
	setvar VAR_TEMP_1, 1
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	call AoL_EventScript_PWTKyogreScene   @ test 169: the storm returns (age_of_legends_t169.inc)
	setwildbattle SPECIES_KYOGRE, 67
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, AoL_EventScript_PWTKyogreJoins   @ test 138: beaten, it joins you
	removeobject LOCALID_SEAFLOOR_CAVERN_KYOGRE
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, AoL_EventScript_PWTKyogreRan
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, AoL_EventScript_PWTKyogreRan
	setflag FLAG_AOL_PWT_KYOGRE_DONE
	releaseall
	end
AoL_EventScript_PWTKyogreRan:
	setweather WEATHER_FOG_HORIZONTAL
	doweather
	msgbox AoL_Text_PWT_KyogreSank, MSGBOX_DEFAULT
	releaseall
	end

AoL_Movement_PWTKyogreApproach:
	delay_16
	walk_slow_down
	delay_16
	delay_16
	walk_slow_down
	delay_16
	step_end

@ LILYCOVE's ferry also sails to BIRTH ISLAND after the WORLD TOURNAMENT (no ticket needed)
AoL_EventScript_PWT_LilycoveBirthIsland::
	special AoL_NextYesNoStartsOnNo @ test 193: mashing A used to sail you to Birth Island
	msgbox AoL_Text_PWT_BirthIsland, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, LilycoveCity_Harbor_EventScript_GoToBirthIsland
	goto AoL_EventScript_WT_LilycoveFerry

AoL_EventScript_PWTRayquazaIntro::
	msgbox AoL_Text_PWT_Rayquaza, MSGBOX_DEFAULT
	closemessage
	return

AoL_Text_PWT_Groudon:
	.string "The magma is churning...\p"
	.string "Something huge is stirring beneath\n"
	.string "it!$"

AoL_Text_PWT_GroudonSank:
	.string "Groudon sank back into the magma...$"

AoL_Text_PWT_Kyogre:
	.string "The water is swirling...\p"
	.string "Something huge is rising from the\n"
	.string "deep!$"

AoL_Text_PWT_KyogreSank:
	.string "Kyogre sank back into the deep...$"

AoL_Text_PWT_BirthIsland:
	.string "A ship is sailing to Birth Island,\n"
	.string "far out to the south.\p"
	.string "Sailors say a strange Pokémon from\n"
	.string "space has been seen there.\p"
	.string "Would you like to board it?$"

AoL_Text_PWT_Rayquaza:
	.string "The wind drops. Every cloud over the\n"
	.string "tower is turning…\p"
	.string "Rayquaza is looking straight at you.\n"
	.string "It knows what you're carrying.$"
