@ Age of Legends: legendaries that only start roaming after an event.
@ Latias and Latios swoop down on you in Mossdeep after the 7th Hoenn badge, then roam Hoenn.
@ Gold catches Lugia with Red's three birds at Shamouti Island (age_of_legends_shamouti.inc); another Lugia
@ roams Johto and only comes to you while you carry Articuno, Zapdos and Moltres. Both events are my design; dialogue is a draft.
@ The roaming itself is sAoLRoamers in src/four_regions.c (level = your level cap in that region).
@ Uses the effect macros from age_of_legends_war.inc, which is included before this file.

@ ---------------------------------------------------------------- shared

AoL_EventScript_SightingsBeep::
	goto_if_unset FLAG_AOL_SIGHTINGS, Common_EventScript_NopReturn
	playse SE_PIN
	msgbox AoL_Text_SightingsBeep, MSGBOX_DEFAULT
	waitse
	return

AoL_Movement_LegendLevitate:
	levitate
	step_end

AoL_Movement_LegendFlyUp:
	fly_up
	step_end

@ A levitating Pokemon has to stop bobbing first, or fly_up never finishes.
AoL_Movement_LegendHop:
	jump_in_place_down
	jump_in_place_down
	step_end

AoL_Movement_LegendSpin:
	face_left
	delay_4
	face_up
	delay_4
	face_right
	delay_4
	face_down
	delay_4
	face_left
	delay_4
	face_up
	delay_4
	face_right
	delay_4
	face_down
	step_end

@ ---------------------------------------------------------------- Latias and Latios, Route 118

@ the author: a scene of BRENDAN having fun riding his LATIAS with a flock of LATIAS and
@ LATIOS, near the point ORAS gives you the Eon Pokemon (STEVEN on ROUTE 118's east bank, after
@ NORMAN's badge). It plays the first time you're on dry land on the east side of ROUTE 118 with the
@ 5th HOENN badge (FourRegions_GetPendingStoryScript), and the Latis roam HOENN after it. Everything is
@ placed from where you stand: the flock streaks across the sky in front of you, BRENDAN rides in and
@ stops two tiles to your right, then they all go. Flying objects use elevation 13 (drawn above trees).
@ Replaces the Mossdeep swoop from test 58.

	@ put an object dx, dy from the player (VAR_0x8004 / VAR_0x8005 hold the player's tile)
	.macro aol_place_from_player id:req, dx:req, dy:req
	copyvar VAR_0x8006, VAR_0x8004
	addvar VAR_0x8006, \dx
	copyvar VAR_0x8007, VAR_0x8005
	addvar VAR_0x8007, \dy
	setobjectxyperm \id, VAR_0x8006, VAR_0x8007
	.endm

AoL_EventScript_BrendanLatias::
	lockall
	setflag FLAG_AOL_BRENDAN_LATIAS_SEEN
	getplayerxy VAR_0x8004, VAR_0x8005
	delay 20
	@ a flock streaks across the sky in front of you, right to left
	playse SE_M_FLY
	aol_place_from_player LOCALID_AOL_R118_LATIOS1, 9, -3
	aol_place_from_player LOCALID_AOL_R118_LATIAS1, 9, -1
	aol_place_from_player LOCALID_AOL_R118_LATIOS2, 9, -2
	aol_place_from_player LOCALID_AOL_R118_LATIAS2, 9, 1
	addobject LOCALID_AOL_R118_LATIOS1
	applymovement LOCALID_AOL_R118_LATIOS1, AoL_Movement_FlockLeft
	delay 10
	addobject LOCALID_AOL_R118_LATIAS1
	applymovement LOCALID_AOL_R118_LATIAS1, AoL_Movement_FlockLeft
	playmoncry SPECIES_LATIOS, CRY_MODE_NORMAL
	delay 8
	addobject LOCALID_AOL_R118_LATIOS2
	applymovement LOCALID_AOL_R118_LATIOS2, AoL_Movement_FlockLeft
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	delay 12
	addobject LOCALID_AOL_R118_LATIAS2
	applymovement LOCALID_AOL_R118_LATIAS2, AoL_Movement_FlockLeft
	playmoncry SPECIES_LATIAS, CRY_MODE_NORMAL
	waitmovement LOCALID_AOL_R118_LATIAS2
	waitmoncry
	removeobject LOCALID_AOL_R118_LATIOS1
	removeobject LOCALID_AOL_R118_LATIAS1
	removeobject LOCALID_AOL_R118_LATIOS2
	removeobject LOCALID_AOL_R118_LATIAS2
	@ and BRENDAN rides in on his LATIAS
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	aol_place_from_player LOCALID_AOL_R118_BRENDAN, 9, 0
	addobject LOCALID_AOL_R118_BRENDAN
	playse SE_M_FLY
	applymovement LOCALID_AOL_R118_BRENDAN, AoL_Movement_BrendanRideIn
	waitmovement LOCALID_AOL_R118_BRENDAN
	setvar VAR_0x8004, LOCALID_AOL_R118_BRENDAN
	setvar VAR_0x8005, -8
	special AoL_FxObjectPoint
	setvar VAR_0x8006, 0
	setvar VAR_0x8007, 3
	setvar VAR_0x8008, 20
	setvar VAR_0x8009, 24
	setvar VAR_0x800A, 3
	special AoL_FxSparkles
	playmoncry SPECIES_LATIAS, CRY_MODE_NORMAL
	waitmoncry
	textcolor NPC_TEXT_COLOR_MALE
	goto_if_ge VAR_AOL_JOHTO_STORY, 1, AoL_EventScript_BrendanLatiasMetBefore
	msgbox AoL_Text_BrendanLatiasFirst, MSGBOX_DEFAULT
	goto AoL_EventScript_BrendanLatiasTalk

AoL_EventScript_BrendanLatiasMetBefore::
	msgbox AoL_Text_BrendanLatiasAgain, MSGBOX_DEFAULT
AoL_EventScript_BrendanLatiasTalk::
	msgbox AoL_Text_BrendanLatias1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_R118_BRENDAN, AoL_Movement_LegendHop
	waitmovement LOCALID_AOL_R118_BRENDAN
	@ test 229: he gives you the SOUL DEW (no shop sells it now). With a full Bag it waits on the ground here.
	msgbox AoL_Text_BrendanSoulDew, MSGBOX_DEFAULT
	giveitem ITEM_SOUL_DEW
	call_if_eq VAR_RESULT, TRUE, AoL_EventScript_GotSoulDew
	textcolor NPC_TEXT_COLOR_MALE
	msgbox AoL_Text_BrendanLatias2, MSGBOX_DEFAULT
	closemessage
	@ the flock comes back round, left to right, and BRENDAN takes off after them
	getplayerxy VAR_0x8004, VAR_0x8005
	aol_place_from_player LOCALID_AOL_R118_LATIAS1, -9, -3
	aol_place_from_player LOCALID_AOL_R118_LATIOS1, -9, -2
	addobject LOCALID_AOL_R118_LATIAS1
	applymovement LOCALID_AOL_R118_LATIAS1, AoL_Movement_FlockRight
	delay 8
	addobject LOCALID_AOL_R118_LATIOS1
	applymovement LOCALID_AOL_R118_LATIOS1, AoL_Movement_FlockRight
	playmoncry SPECIES_LATIAS, CRY_MODE_NORMAL
	delay 30
	playse SE_M_FLY
	applymovement LOCALID_AOL_R118_BRENDAN, AoL_Movement_LegendFlyUp
	waitmovement LOCALID_AOL_R118_BRENDAN
	removeobject LOCALID_AOL_R118_BRENDAN
	waitmovement LOCALID_AOL_R118_LATIOS1
	removeobject LOCALID_AOL_R118_LATIAS1
	removeobject LOCALID_AOL_R118_LATIOS1
	waitmoncry
	@ one LATIAS and one LATIOS peel off and stay behind
	aol_place_from_player LOCALID_AOL_R118_LATIAS2, -9, 2
	aol_place_from_player LOCALID_AOL_R118_LATIOS2, 9, -1
	addobject LOCALID_AOL_R118_LATIAS2
	addobject LOCALID_AOL_R118_LATIOS2
	applymovement LOCALID_AOL_R118_LATIAS2, AoL_Movement_LatiPeelRight
	applymovement LOCALID_AOL_R118_LATIOS2, AoL_Movement_LatiPeelLeft
	playmoncry SPECIES_LATIOS, CRY_MODE_NORMAL
	waitmovement LOCALID_AOL_R118_LATIOS2
	waitmovement LOCALID_AOL_R118_LATIAS2
	removeobject LOCALID_AOL_R118_LATIAS2
	removeobject LOCALID_AOL_R118_LATIOS2
	waitmoncry
	aol_fx_wait
	setflag FLAG_AOL_LATIS_ROAMING
	setseenmon SPECIES_LATIAS
	setseenmon SPECIES_LATIOS
	delay 20
	bufferstring STR_VAR_1, AoL_Text_LatiNames
	bufferstring STR_VAR_2, AoL_Text_Hoenn
	call AoL_EventScript_SightingsBeep
	releaseall
	end

AoL_EventScript_GotSoulDew::
	setflag FLAG_AOL_GOT_SOUL_DEW
	return

@ the SOUL DEW lying on Route 118's east bank: for a full Bag, or a save from before he gave it
AoL_EventScript_R118SoulDew::
	finditem ITEM_SOUL_DEW
	call_if_eq VAR_0x8007, TRUE, AoL_EventScript_GotSoulDew
	releaseall
	end

AoL_Movement_FlockLeft:
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	step_end

AoL_Movement_FlockRight:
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
	walk_faster_right
	walk_faster_right
	walk_faster_right
	step_end

AoL_Movement_BrendanRideIn:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_left
	face_left
	step_end

@ low across the bottom of the screen and away to the right
AoL_Movement_LatiPeelRight:
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_up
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
	step_end

@ high across the top and away to the left
AoL_Movement_LatiPeelLeft:
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_up
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	step_end

@ ---------------------------------------------------------------- Lugia, Whirl Islands

@ the author: GOLD now catches LUGIA with RED's birds at SHAMOUTI ISLAND at the end of Kanto
@ (age_of_legends_shamouti.inc), and LUGIA roams JOHTO from the start. The chamber keeps its inscription.
AoL_EventScript_LugiaChamberSetup::
	setflag FLAG_AOL_HIDE_LUGIA_EVENT
	return

AoL_EventScript_LugiaInscription::
	msgbox AoL_Text_LugiaInscription, MSGBOX_SIGN
	end

@ A bird comes out of a Poke Ball thrown from (fx, fy) and lands on (tx, ty).
	.macro aol_lc_bird id:req, species:req, fx:req, fy:req, tx:req, ty:req
	aol_fx_ball \fx, \fy, 8, 0, \tx, \ty, 8, -8, 1
	aol_fx_wait
	addobject \id
	setvar VAR_0x8004, \id
	special AoL_ObjectAbove
	aol_fx_burst \tx, \ty, 8, -8, 0
	playmoncry \species, CRY_MODE_NORMAL
	.endm

@ Flight paths for scene objects (src/aol_float.c). Offsets are pixels from the object's tile, up negative.
	.set FLOAT_FLAP, 1
	.set FLOAT_BOB, 2
	.set FLOAT_FACE, 4
	.set FLOAT_HIDDEN, 8
	.set FLOAT_DARK, 16

	.macro aol_float_start id:req, x:req, y:req, flags=7
	setvar VAR_0x8004, \id
	setvar VAR_0x8005, \x
	setvar VAR_0x8006, \y
	setvar VAR_0x8007, \flags
	special AoL_FloatStart
	.endm

	@ ease 0 linear, 1 out, 2 in, 3 in-out
	.macro aol_float_line id:req, x:req, y:req, frames:req, ease=1, wait=1
	setvar VAR_0x8004, \id
	setvar VAR_0x8005, \x
	setvar VAR_0x8006, \y
	setvar VAR_0x8007, \frames
	setvar VAR_0x8008, \ease
	setvar VAR_0x8009, \wait
	special AoL_FloatLine
	.if \wait
	waitstate
	.endif
	.endm

	@ round a centre (cx, cy) with radii rx, ry; sweep 256 = one turn, negative = anticlockwise
	.macro aol_float_loop id:req, cx:req, cy:req, rx:req, ry:req, sweep:req, frames:req, wait=1
	setvar VAR_0x8004, \id
	setvar VAR_0x8005, \cx
	setvar VAR_0x8006, \cy
	setvar VAR_0x8007, \rx
	setvar VAR_0x8008, \ry
	setvar VAR_0x8009, \sweep
	setvar VAR_0x800A, \frames
	setvar VAR_0x800B, \wait
	special AoL_FloatLoop
	.if \wait
	waitstate
	.endif
	.endm

	.macro aol_float_flags id:req, flags:req
	setvar VAR_0x8004, \id
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, \flags
	special AoL_FloatSet
	.endm

	@ tint 0 (none) to 16 (all dark), over frames
	.macro aol_float_tint id:req, level:req, frames=0
	setvar VAR_0x8004, \id
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, \level
	setvar VAR_0x8007, \frames
	special AoL_FloatSet
	.endm

	.macro aol_float_wait id:req
	setvar VAR_0x8004, \id
	special AoL_FloatWait
	waitstate
	.endm

@ Shamouti: RED's ball opens just off the beach, the bird climbs, loops round the sea and
@ settles at its spot, hovering over the open water. sx/sy: the ball's spot from the bird's; cx/cy the loop's
@ centre from the bird's spot.
	.macro aol_lc_bird_fly id:req, species:req, sx:req, sy:req, cx:req, cy:req, rx:req, ry:req, sweep:req, frames:req
	aol_fx_ball 14, 17, 8, 0, 12, 16, 8, -8, 1
	aol_fx_wait
	addobject \id
	setvar VAR_0x8004, \id
	special AoL_ObjectAbove
	aol_float_start \id, \sx, \sy, FLOAT_FLAP | FLOAT_FACE
	aol_fx_burst 12, 16, 8, -8, 0
	playmoncry \species, CRY_MODE_NORMAL
	aol_float_line \id, (\sx) - 24, (\sy) - 44, 24, 1
	aol_float_loop \id, \cx, \cy, \rx, \ry, \sweep, \frames
	aol_float_line \id, 0, -12, 34, 3
	aol_float_flags \id, FLOAT_FLAP | FLOAT_BOB
	turnobject \id, DIR_EAST
	.endm

@ Back into its ball.
	.macro aol_lc_return id:req, x:req, y:req
	playse SE_BALL_OPEN
	aol_fx_burst \x, \y, 8, -8, 4
	removeobject \id
	delay 8
	.endm

@ ---------------------------------------------------------------- text

AoL_Text_SightingsBeep::
	.string "The Sightings Reporter beeped!\p"
	.string "{STR_VAR_1}: sighted in {STR_VAR_2}.$"

AoL_Text_LatiNames::
	.string "Latias and Latios$"

AoL_Text_LugiaName::
	.string "Lugia$"

AoL_Text_Hoenn::
	.string "Hoenn$"

AoL_Text_Johto::
	.string "Johto$"

AoL_Text_BrendanLatiasFirst::
	.string "Brendan: Whoa! Sorry, didn't see\n"
	.string "you down there!\p"
	.string "You must be the Trainer Prof. Oak\n"
	.string "told us about. I'm Brendan.\p"
	.string "Dad's been acting weird all week.\n"
	.string "Something about a Zigzagoon?\l"
	.string "He won't say.$"

AoL_Text_BrendanLatiasAgain::
	@ test 163 (pacing fix 5C): you've met him in Petalburg by now
	.string "Brendan: {PLAYER}! Told you I'd see\n"
	.string "you around!\p"
	.string "Five Badges already? Not bad at all.$"

AoL_Text_BrendanLatias1::
	.string "This is my Latias. We grew up together.\p"
	.string "The rest of the flock lives on an island\n"
	.string "south of here. Every year they come up\l"
	.string "to the mainland, and we go flying with\l"
	.string "them.\p"
	.string "Steven came along once.\n"
	.string "He spent the whole flight looking down\l"
	.string "at the rocks.\p"
	.string "That's Steven for you.\n"
	.string "I took over from Steven as Champion,\l"
	.string "and Wallace took over from me.\p"
	.string "Being Champion never left much time for\n"
	.string "flying.$"

AoL_Text_BrendanSoulDew::
	.string "Oh, here! The flock left this behind.\p"
	.string "It only works for a Latias or Latios.$"

AoL_Text_BrendanLatias2::
	.string "A pair of them always stays behind\n"
	.string "when the flock goes home.\p"
	.string "If one comes your way, it's yours\n"
	.string "to try for. Good luck catching it!\p"
	.string "See you around, {PLAYER}!$"

AoL_Text_LugiaInscription::
	.string "Words are carved around the hollow.\p"
	.string "“When ice, lightning and fire call,\n"
	.string "the guardian of the sea answers.”$"

AoL_Text_LugiaRed2::
	.string "Red: …Keep all three with you.$"

@ the author: every roaming Pokemon shows itself on the map before its battle (src/aol_roamer_scene.c):
@ it flies down to you, or runs, stomps or swims in, and cries; then the battle.
@ (design note)
@ his pokeball ... 'mew two senses something familiar' ... then mew approaches and the battle commences".
@ MY CALL: Mewtwo shows in a picture window (no overworld object), then Mew flies in with the roamer scene.
AoL_EventScript_MewtwoSensesMew::
	lockall
	playse SE_BALL_OPEN
	showmonpic SPECIES_MEWTWO, 10, 3
	playmoncry SPECIES_MEWTWO, CRY_MODE_NORMAL
	waitmoncry
	msgbox AoL_Text_MewtwoSensesMew, MSGBOX_DEFAULT
	hidemonpic
	playse SE_BALL
	closemessage
	delay 20
	special AoL_PrepareMewBattle
	special AoL_RoamerAppear
	waitstate
	special AoL_RoamerBattle
	end

AoL_Text_MewtwoSensesMew:
	.string "Mewtwo came out of its Poké Ball!\p"
	.string "Mewtwo is staring into the distance…\p"
	.string "Mewtwo senses something familiar!$"

AoL_EventScript_RoamerAppear::
	lockall
	special AoL_RoamerAppear
	waitstate
	special AoL_RoamerBattle
	end

@ Age of Legends test 112: MtPyre_Summit's truce scene. GIOVANNI's armoured MEWTWO (23..24,9) glares at MAXIE
@ and ARCHIE: its eyes glow and the summit shakes.
AoL_EventScript_PyreMewtwoGlare::
	aol_fx_charge 24, 9, 8, -4, 50, 0
	aol_fx_shake 2, 10, 2
	aol_fx_wait
	return

@ test 125: MAXIE (24,6) and ARCHIE (22,6) trade ORBS. The RED ORB goes to MAXIE, the
@ BLUE ORB to ARCHIE.
AoL_EventScript_PyreOrbSwap::
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, Common_Movement_FaceRight
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, Common_Movement_FaceLeft
	waitmovement 0
	delay 20
	playse SE_ORB
	aol_fx_psychic 22, 6, 8, -14, 24, 6, 8, -14, 0, 1
	aol_fx_rings 22, 6, 8, -14, 1, 1, 2, 10, 0
	delay 30
	aol_fx_rings 24, 6, 8, -14, 4, 1, 2, 10, 0
	aol_fx_wait
	delay 20
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, Common_Movement_FaceDown
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, Common_Movement_FaceDown
	waitmovement 0
	return
