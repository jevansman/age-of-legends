@ Age of Legends: the final war (master script section 08), all of it on the summit of Spear Pillar,
@ after the Sinnoh League. Rebuilt 28 Nov:
@   Steven, Brendan and Lucas are there first; you arrive; Cyrus calls Dialga, Palkia and Origin
@   Giratina; the bosses set Groudon, Kyogre and Rayquaza on them; the trio nearly wins and Maxie and
@   Archie panic; Giovanni sends the armoured Mewtwo round the back for a Psychic on the whole trio;
@   Steven and Metagross get in the way and Steven dies; Cyrus takes the trio with Master Balls; the
@   other heroes arrive and take on the grunts across the plaza; you and Brendan beat Maxie and Archie;
@   you beat Cyrus; Cyrus calls Arceus anyway and Giovanni's signal pylons lock onto it; you and Red beat
@   Giovanni and Archer; Mew (Red's friend since Cinnabar) breaks Mewtwo's armour; Arceus takes the Zap
@   Plate and sends Judgment back down the signal, which blows the top off the Goldenrod Radio Tower;
@   the Master Balls crack and every legendary goes home; Mewtwo refuses Giovanni; Arceus banishes
@   Cyrus, Giovanni, Maxie and Archie to the Distortion World with Giratina, thanks the heroes and
@   speaks with Mewtwo; Mewtwo goes with Red; Brendan asks you to the funeral.
@ No battle with Arceus here. The Hall of Origin behind the carved door is postgame (World Champion with
@ every other Pokemon caught; see SpearPillar's ON_LOAD and HallOfOrigin).
@
@ VAR_AOL_WAR: 1 Oak called, 2 opening done (Steven fallen, heroes here), 3 Maxie and Archie beaten,
@ 4 Cyrus beaten and Arceus here, 5 Giovanni beaten and Mewtwo free, 6 signal broken (back from the
@ Goldenrod cutaway), 7 over (FLAG_AOL_WAR_OVER).
@ VAR_AOL_WAR_SCENE: crowd 6 in src/data/aol_crowds.h: 1 villains hold the plaza, 2 the heroes are
@ fighting them, 3 nobody; 9 = the Goldenrod cutaway is playing.
@
@ Built around 16 object events (player included), 16 sprite palettes and 1024 sprite tiles. The six
@ legendaries and Metagross are uncompressed war sprites sharing three palettes
@ (tools/four_regions/war_sprites.py). The camera pans with AoL_CamPan (no camera object). Anyone who
@ only stands and fights is a crowd sprite. Objects that leave the area around the camera are deleted
@ and come back at their template position, so anyone who has moved is pinned with setobjectxyperm
@ before the camera goes anywhere, and the summoned legendaries never leave that area.

@ test 113: where the relics sit on the altar, and (moved up from the finale) where the trio stand in the finale
	@ the author: the RED CHAIN is a triangle over the altar "with 1 of the precious stones on each corner":
	@ the GRISEOUS ORB at the top (under GIRATINA), the ADAMANT CRYSTAL bottom left (DIALGA's side), the LUSTROUS GLOBE
	@ bottom right (PALKIA's side). The chain's middle is AOL_CHAIN_*.
	.set AOL_RELIC_CRYSTAL_X, 21
	.set AOL_RELIC_CRYSTAL_OX, 0
	.set AOL_RELIC_CRYSTAL_Y, 9
	.set AOL_RELIC_CRYSTAL_OY, 10
	.set AOL_RELIC_ORB_X, 22
	.set AOL_RELIC_ORB_OX, 8
	.set AOL_RELIC_ORB_Y, 6
	.set AOL_RELIC_ORB_OY, 14
	.set AOL_RELIC_GLOBE_X, 24
	.set AOL_RELIC_GLOBE_OX, 0
	.set AOL_RELIC_GLOBE_Y, 9
	.set AOL_RELIC_GLOBE_OY, 10
	.set AOL_CHAIN_X, 22
	.set AOL_CHAIN_OX, 8
	.set AOL_CHAIN_Y, 8
	.set AOL_CHAIN_OY, 6
	.set AOL_FIN_DIALGA_X, 16
	.set AOL_FIN_DIALGA_Y, 10
	.set AOL_FIN_PALKIA_X, 28
	.set AOL_FIN_PALKIA_Y, 10
	.set AOL_FIN_GIRATINA_X, 22
	.set AOL_FIN_GIRATINA_Y, 14

	.macro aol_campan dx:req, dy:req, speed=4
	setvar VAR_0x8004, \dx
	setvar VAR_0x8005, \dy
	setvar VAR_0x8006, \speed
	special AoL_CamPan
	waitstate
	.endm

	.macro aol_campanto x:req, y:req, speed=4
	setvar VAR_0x8004, \x
	setvar VAR_0x8005, \y
	setvar VAR_0x8006, \speed
	special AoL_CamPanTo
	waitstate
	.endm

	.macro aol_camreturn speed=4
	setvar VAR_0x8006, \speed
	special AoL_CamReturn
	waitstate
	.endm

	.macro aol_smoke x:req, y:req, delay=0
	setvar VAR_0x8004, \x
	setvar VAR_0x8005, \y
	setvar VAR_0x8006, \delay
	special AoL_SmokePuff
	.endm

	.macro aol_move id:req, mov:req
	applymovement \id, \mov
	waitmovement \id
	.endm

	@ test 101: flight paths (src/aol_float.c) for RED's CHARIZARD and MEW; age_of_legends_legends.inc has the same
	@ macros but is included after this file. Flags: 1 flap, 2 bob, 4 face the way it moves, 8 hidden until it moves.
	.macro aol_wfloat_start id:req, x:req, y:req, flags=7
	setvar VAR_0x8004, \id
	setvar VAR_0x8005, \x
	setvar VAR_0x8006, \y
	setvar VAR_0x8007, \flags
	special AoL_FloatStart
	.endm

	.macro aol_wfloat_line id:req, x:req, y:req, frames:req, ease=1, wait=1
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

	@ test 101: a tag battle that comes back to the scene like any trainer battle (src/battle_setup.c); a loss
	@ whites you out from the battle itself
	.macro aol_war_tag type:req, a:req, atext:req, b:req, btext:req, partner:req
	setmultitrainerbattle \a, \atext, \b, \btext, \partner
	setvar VAR_0x8005, \type
	callnative AoL_StartMultiTrainerBattle
	waitstate
	.endm

	@ test 105: called back into its ball: a red beam from the trainer (tx, ty) to the Pokemon's tile + nudge, a flash, gone
	.macro aol_war_recall id:req, tx:req, ty:req, x:req, y:req, ox=8, oy=-16
	aol_fx_psychic \tx, \ty, 8, -12, \x, \y, \ox, \oy, 0, 1
	delay 18
	playse SE_BALL_OPEN
	aol_fx_burst \x, \y, \ox, \oy, 4
	removeobject \id
	aol_fx_wait
	.endm

	.macro aol_pin id:req, x:req, y:req, mtype:req
	setobjectxyperm \id, \x, \y
	setobjectmovementtype \id, \mtype
	.endm

@ ---------------------------------------------------------------- move effects (src/aol_fx.c)
@ Points are a tile plus a pixel nudge: (x, y, ox, oy) is pixel (x * 16 + ox, y * 16 + oy) of the map,
@ so ox = oy = 8 is the middle of the tile. On a 64x64 legendary standing on (x, y) the body is
@ about (x, y, 8, -16) and the head (x, y, 8, -28); on a person or a 32x32 Pokemon, (x, y, 8, 0).
@ Colours: 0 pink, 1 blue, 2 gold, 3 dark, 4 red, 5 white, 6 black.
@ Every effect starts and returns at once (several can run together); aol_fx_wait waits for them all.

	.macro aol_fxpt va:req, vb:req, x:req, y:req, ox:req, oy:req
	setvar \va, ((\x) * 16 + (\ox))
	setvar \vb, ((\y) * 16 + (\oy))
	.endm

	.macro aol_fx_wait
	special AoL_FxWait
	waitstate
	.endm

	@ stars round a dazed Pokemon's head until it's gone (a loop effect; aol_fx_wait doesn't wait for it)
	.macro aol_fx_dizzy x:req, y:req, ox:req, oy:req, id:req
	aol_fxpt VAR_0x8004, VAR_0x8005, \x, \y, \ox, \oy
	setvar VAR_0x8006, \id
	special AoL_FxDizzy
	.endm

	@ test 113: a relic (0 ADAMANT CRYSTAL, 1 LUSTROUS GLOBE, 2 GRISEOUS ORB) moves from one point to another over
	@ `frames`; end: 0 it stays there, 1 it's taken (a burst and gone), 2 it drops there and stays. frames 0 = just put it
	@ at the first point.
	.macro aol_fx_relic fx:req, fy:req, fox:req, foy:req, tx:req, ty:req, tox:req, toy:req, which:req, frames:req, end=0
	aol_fxpt VAR_0x8004, VAR_0x8005, \fx, \fy, \fox, \foy
	aol_fxpt VAR_0x8006, VAR_0x8007, \tx, \ty, \tox, \toy
	setvar VAR_0x8008, \which
	setvar VAR_0x8009, \frames
	setvar VAR_0x800A, \end
	special AoL_FxRelic
	.endm

	@ test 113: a war Pokemon changes sprite where it stands (DIALGA, PALKIA and GIRATINA going Origin and back)
	.macro aol_setgfx id:req, gfx:req
	setvar VAR_0x8004, \id
	setvar VAR_0x8005, \gfx
	special AoL_WarSetObjectGfx
	.endm

	.macro aol_fx_stop clear=0
	setvar VAR_0x8004, \clear
	special AoL_FxStop
	.endm

	.macro aol_fx_shadowball fx:req, fy:req, fox:req, foy:req, tx:req, ty:req, tox:req, toy:req, charge=0, travel=0, notint=0, miss=0
	aol_fxpt VAR_0x8004, VAR_0x8005, \fx, \fy, \fox, \foy
	aol_fxpt VAR_0x8006, VAR_0x8007, \tx, \ty, \tox, \toy
	setvar VAR_0x8008, \charge
	setvar VAR_0x8009, \travel
	setvar VAR_0x800A, \notint
	setvar VAR_0x800B, \miss
	special AoL_FxShadowBall
	.endm

	@ frames 0 = keep charging until aol_fx_stop
	.macro aol_fx_charge x:req, y:req, ox:req, oy:req, frames=0, color=0
	aol_fxpt VAR_0x8004, VAR_0x8005, \x, \y, \ox, \oy
	setvar VAR_0x8006, \frames
	setvar VAR_0x8007, \color
	special AoL_FxCharge
	.endm

	@ kind 0 Psychic, 1 the pylons' red signal, 2 golden light
	.macro aol_fx_psychic fx:req, fy:req, fox:req, foy:req, tx:req, ty:req, tox:req, toy:req, delay=0, kind=0
	aol_fxpt VAR_0x8004, VAR_0x8005, \fx, \fy, \fox, \foy
	aol_fxpt VAR_0x8006, VAR_0x8007, \tx, \ty, \tox, \toy
	setvar VAR_0x8008, \delay
	setvar VAR_0x8009, \kind
	special AoL_FxPsychic
	.endm

	@ up 0 = from the sky down onto the point, 1 = up out of it
	.macro aol_fx_bolt x:req, y:req, ox:req, oy:req, up=0, length=0
	aol_fxpt VAR_0x8004, VAR_0x8005, \x, \y, \ox, \oy
	setvar VAR_0x8006, \up
	setvar VAR_0x8007, \length
	special AoL_FxBolt
	.endm

	.macro aol_fx_beam x:req, y:req, ox:req, oy:req, color=2, hold=40, height=0
	aol_fxpt VAR_0x8004, VAR_0x8005, \x, \y, \ox, \oy
	setvar VAR_0x8006, \color
	setvar VAR_0x8007, \hold
	setvar VAR_0x8008, \height
	special AoL_FxBeam
	.endm

	@ shrink 0 = rings grow out, 1 = close in; big 1 = the large shockwave
@ one Plate as a sprite in a story scene (src/aol_plates.c; ids in constants/aol_plates.h)
	.set AOL_PLATE_HANDS, -8  @ below the middle of a person's sprite: their hands
	.macro aol_plate_show plate:req, x:req, y:req, flags=0
	setvar VAR_0x8004, \plate
	setvar VAR_0x8005, \x
	setvar VAR_0x8006, \y
	setvar VAR_0x8007, \flags
	special AoL_ScenePlateShow
	.endm

@ held up over someone's head (lift: pixels above the middle of their sprite)
	.macro aol_plate_hold plate:req, localid:req, lift=22
	setvar VAR_0x8004, \plate
	setvar VAR_0x8005, \localid
	setvar VAR_0x8006, \lift
	special AoL_ScenePlateHold
	.endm

@ glides to a tile over some frames (up: pixels above the plate's resting spot); doesn't wait
	.macro aol_plate_move x:req, y:req, frames:req, up=0
	setvar VAR_0x8004, \x
	setvar VAR_0x8005, \y
	setvar VAR_0x8006, \frames
	setvar VAR_0x8007, \up
	special AoL_ScenePlateMove
	.endm

	.macro aol_plate_hide
	special AoL_ScenePlateHide
	.endm

@ test 218: grabbed and gone, into a bag or a pocket. No Plate is ever carried over anyone's head.
	.macro aol_plate_pocket
	playse SE_RG_BAG_POCKET
	special AoL_ScenePlateHide
	.endm

@ test 218: held in front of someone who's standing still (pocket it before they move)
	.macro aol_plate_inhands plate:req, localid:req, lift=AOL_PLATE_HANDS
	aol_plate_hold \plate, \localid, \lift
	.endm

@ (10 Dec) a plate out of ARCEUS's circle, glowing, ready to aol_plate_move 0xFF, 0, frames, 26 into it
	.macro aol_plate_take plate:req
	setvar VAR_0x8004, \plate
	special AoL_PlatesTake
	.endm

@ the story-scene plate glides back into its place in the circle
	.macro aol_plate_rejoin
	special AoL_PlatesRejoin
	.endm

	.macro aol_fx_rings x:req, y:req, ox:req, oy:req, color=0, shrink=0, count=1, every=8, big=0, frames=0
	aol_fxpt VAR_0x8004, VAR_0x8005, \x, \y, \ox, \oy
	setvar VAR_0x8006, \color
	setvar VAR_0x8007, \shrink
	setvar VAR_0x8008, \count
	setvar VAR_0x8009, \every
	setvar VAR_0x800A, \big
	setvar VAR_0x800B, \frames
	special AoL_FxRings
	.endm

	@ mode 0 twinkle, 1 fall, 2 rise, 3 burst, 4 gather; colour 3 = shadow wisps, 4 = electric sparks;
	@ frames 0 = until aol_fx_stop
	.macro aol_fx_sparkles x:req, y:req, ox:req, oy:req, color=2, mode=0, radius=16, frames=0, every=4
	aol_fxpt VAR_0x8004, VAR_0x8005, \x, \y, \ox, \oy
	setvar VAR_0x8006, \color
	setvar VAR_0x8007, \mode
	setvar VAR_0x8008, \radius
	setvar VAR_0x8009, \frames
	setvar VAR_0x800A, \every
	special AoL_FxSparkles
	.endm

	@ kind 0 hit, 1 dark hit, 2 explosion, 3 big explosion, 4 smoke, 5 splash, 6 flames, 7 dust
	.macro aol_fx_burst x:req, y:req, ox:req, oy:req, kind=0, delay=0
	aol_fxpt VAR_0x8004, VAR_0x8005, \x, \y, \ox, \oy
	setvar VAR_0x8006, \kind
	setvar VAR_0x8007, \delay
	special AoL_FxBurst
	.endm

	@ a building on fire: flames at random spots over a box (half width hw, half height hh, px) round (x, y), smoke
	@ rising off them; frames 0 = until aol_fx_stop
	.macro aol_fx_blaze x:req, y:req, ox:req, oy:req, hw:req, hh:req, frames=0, every=0
	aol_fxpt VAR_0x8004, VAR_0x8005, \x, \y, \ox, \oy
	setvar VAR_0x8006, \hw
	setvar VAR_0x8007, \hh
	setvar VAR_0x8008, \frames
	setvar VAR_0x8009, \every
	special AoL_FxBlaze
	.endm

	@ Earth Power: a crack runs from the user's feet (f) to the target's feet (t), then plumes of earth and
	@ magma erupt under the target and hit its body (b)
	.macro aol_fx_earthpower fx:req, fy:req, fox:req, foy:req, tx:req, ty:req, tox:req, toy:req, bx:req, by:req, box:req, boy:req, delay=0
	aol_fxpt VAR_0x8004, VAR_0x8005, \fx, \fy, \fox, \foy
	aol_fxpt VAR_0x8006, VAR_0x8007, \tx, \ty, \tox, \toy
	aol_fxpt VAR_0x8008, VAR_0x8009, \bx, \by, \box, \boy
	setvar VAR_0x800A, \delay
	special AoL_FxEarthPower
	.endm

	@ kind 0 flames, 1 water, 2 Dragon Pulse, 3 bubbles, 4 shadow, 5 Ice Beam
	.macro aol_fx_stream fx:req, fy:req, fox:req, foy:req, tx:req, ty:req, tox:req, toy:req, kind=0, frames=0, delay=0
	aol_fxpt VAR_0x8004, VAR_0x8005, \fx, \fy, \fox, \foy
	aol_fxpt VAR_0x8006, VAR_0x8007, \tx, \ty, \tox, \toy
	setvar VAR_0x8008, \kind
	setvar VAR_0x8009, \frames
	setvar VAR_0x800A, \delay
	special AoL_FxStream
	.endm

	.macro aol_fx_slash x:req, y:req, ox:req, oy:req, count=3, delay=0
	aol_fxpt VAR_0x8004, VAR_0x8005, \x, \y, \ox, \oy
	setvar VAR_0x8006, \count
	setvar VAR_0x8007, \delay
	special AoL_FxSlash
	.endm

	.macro aol_fx_portal x:req, y:req, ox:req, oy:req, hold=40, color=0
	aol_fxpt VAR_0x8004, VAR_0x8005, \x, \y, \ox, \oy
	setvar VAR_0x8006, \hold
	setvar VAR_0x8007, \color
	special AoL_FxPortal
	.endm

	@ summon 1 = a Pokemon comes out; 0 = a catch (follow with aol_fx_ballcatch). Lands 31 frames later.
	.set AOL_BALL_MASTER, 0
	.set AOL_BALL_POKE, 1
	.set AOL_BALL_ULTRA, 2
	@ ball: AOL_BALL_MASTER, AOL_BALL_POKE, AOL_BALL_ULTRA
	.macro aol_fx_ball fx:req, fy:req, fox:req, foy:req, tx:req, ty:req, tox:req, toy:req, summon=0, ball=AOL_BALL_POKE
	aol_fxpt VAR_0x8004, VAR_0x8005, \fx, \fy, \fox, \foy
	aol_fxpt VAR_0x8006, VAR_0x8007, \tx, \ty, \tox, \toy
	setvar VAR_0x8008, \summon
	setvar VAR_0x8009, \ball
	special AoL_FxBallThrow
	.endm

	.macro aol_fx_ballcatch drop=0
	setvar VAR_0x8004, \drop
	special AoL_FxBallCatch
	.endm

	@ what 0 pink sparkles, 1 blue diamonds, 2 gold sparkles, 3 shadow wisps, 4 sparks (5 smoke: scatter only)
	.macro aol_fx_converge x:req, y:req, ox:req, oy:req, what=0, count=8, radius=40, frames=18, stagger=0
	aol_fxpt VAR_0x8004, VAR_0x8005, \x, \y, \ox, \oy
	setvar VAR_0x8006, \what
	setvar VAR_0x8007, \count
	setvar VAR_0x8008, \radius
	setvar VAR_0x8009, \frames
	setvar VAR_0x800A, \stagger
	special AoL_FxConverge
	.endm

	.macro aol_fx_scatter x:req, y:req, ox:req, oy:req, what=0, count=8, speed=0, frames=0
	aol_fxpt VAR_0x8004, VAR_0x8005, \x, \y, \ox, \oy
	setvar VAR_0x8006, \what
	setvar VAR_0x8007, \count
	setvar VAR_0x8008, \speed
	setvar VAR_0x8009, \frames
	special AoL_FxScatter
	.endm

	.macro aol_fx_tint color:req, strength=8, in=12, hold=30, out=16
	setvar VAR_0x8004, \color
	setvar VAR_0x8005, \strength
	setvar VAR_0x8006, \in
	setvar VAR_0x8007, \hold
	setvar VAR_0x8008, \out
	special AoL_FxTint
	.endm

	.macro aol_fx_shake amp=2, count=8, every=2
	setvar VAR_0x8004, \amp
	setvar VAR_0x8005, \count
	setvar VAR_0x8006, \every
	special AoL_FxShake
	.endm

	@ a legendary bursts out of its cracked Master Ball, cries, and goes home up a beam of light
	@ (beam: 1 blue, 2 gold). It's added before any effect, so its palette is loaded first.
	.macro aol_release id:req, species:req, x:req, y:req, color:req, beam:req
	playse SE_BALL_OPEN
	fadescreenswapbuffers FADE_TO_WHITE
	addobject \id
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_burst \x, \y, 8, -16, 0
	aol_fx_rings \x, \y, 8, -16, \color, 0, 1, 8, 1, 22
	waitse
	playmoncry \species, CRY_MODE_NORMAL
	waitmoncry
	aol_fx_wait
	playse SE_M_MORNING_SUN
	aol_fx_beam \x, \y, 8, 8, \beam, 24, 144
	aol_fx_sparkles \x, \y, 8, -16, \beam, 2, 24, 40, 3
	delay 30
	playse SE_M_TELEPORT
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject \id
	fadescreenswapbuffers FADE_FROM_WHITE
	waitse
	aol_fx_wait
	.endm

	@ drawn into the Distortion World at the tear (27, 10)
	.macro aol_banish id:req
	aol_fx_converge 27, 10, 8, 0, 3, 10, 30, 16, 1
	aol_fx_rings 27, 10, 8, 0, 3, 1, 2, 8, 0, 16
	aol_fx_sparkles 27, 10, 8, 0, 3, 2, 10, 24, 2
	playse SE_M_FAINT_ATTACK
	delay 26
	playse SE_M_TELEPORT
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject \id
	fadescreenswapbuffers FADE_FROM_BLACK
	waitse
	aol_fx_wait
	.endm

	.macro aol_banish2 id1:req, id2:req
	aol_fx_converge 27, 10, 0, 0, 3, 12, 34, 16, 1
	aol_fx_rings 27, 10, 0, 0, 3, 1, 2, 8, 0, 16
	aol_fx_sparkles 27, 10, 0, 0, 3, 2, 14, 24, 2
	playse SE_M_FAINT_ATTACK
	delay 26
	playse SE_M_TELEPORT
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject \id1
	removeobject \id2
	fadescreenswapbuffers FADE_FROM_BLACK
	waitse
	aol_fx_wait
	.endm

AoL_EventScript_OakCallWar::
	lockall
	delay 30
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_OakCallWar
	call AoL_EventScript_PhoneHangUp
	setvar VAR_AOL_WAR, 1
	releaseall
	end

@ ================================================================ test 103: the war restaged
@ the author and 5:13pm (all in one test). The plaza is held in lines of defence: two ranks of ROCKET,
@ MAGMA, AQUA and GALACTIC grunts across it (crowd sprites, src/data/aol_crowds.h), the six admins behind them,
@ MAXIE and ARCHIE behind those, CYRUS, and GIOVANNI at the top by the altar. ASH, DAWN and BROCK take the
@ grunts; you, GOLD, BRENDAN and LUCAS take the admins; then MAXIE and ARCHIE, CYRUS, and GIOVANNI.
@ Where people stand (my calls):
@   stairs   you (22,24), STEVEN (22,23), BRENDAN (20,24), LUCAS (24,24)
@   lines    GIOVANNI (21,10) and MEWTWO (20,10) at the top, CYRUS (22,12), MAXIE (20,14), ARCHIE (24,14),
@            admins on row 16, grunts on rows 20-21
@   STEVEN falls at (12,11), on the west side, with METAGROSS at (11,10); nobody can reach him until the end
@   the 18 PLATES ring the altar (data/scripts/aol_war_plates.inc); the pylons stand at (19,8) and (25,8)

@ ================================================================ map setup
@ SpearPillar ON_TRANSITION. Everyone is hidden, then shown and placed for the stage reached.
AoL_EventScript_WarSPSetup::
	setflag FLAG_AOL_HIDE_WAR_SP
	setflag FLAG_AOL_HIDE_WAR_SP_GIOVANNI
	setflag FLAG_AOL_HIDE_WAR_SP_ASH
	setflag FLAG_AOL_HIDE_WAR_SP_LEDGES
	setflag FLAG_AOL_HIDE_WAR_SP_BRENDAN
	setflag FLAG_AOL_HIDE_WAR_TRIO
	setflag FLAG_AOL_HIDE_WAR_TITANS
	setflag FLAG_AOL_HIDE_WAR_RIFT
	setflag FLAG_AOL_HIDE_WAR_FALLEN
	setflag FLAG_AOL_HIDE_WAR_DYING
	setflag FLAG_AOL_HIDE_WAR_METAGROSS
	setflag FLAG_AOL_HIDE_WAR_HEROES
	setflag FLAG_AOL_HIDE_WAR_RED
	setflag FLAG_AOL_HIDE_WAR_ARCHER
	setflag FLAG_AOL_HIDE_WAR_PYLONS
	setflag FLAG_AOL_HIDE_WAR_ARCEUS
	setflag FLAG_AOL_HIDE_WAR_ARCEUS_E
	setflag FLAG_AOL_HIDE_WAR_ARCEUS_P
	setflag FLAG_AOL_HIDE_WAR_MEW
	setflag FLAG_AOL_HIDE_WAR_MEWTWO_FREE
	setflag FLAG_AOL_HIDE_WAR_GAUNTLET
	setflag FLAG_AOL_HIDE_WAR_TR_TRIO
	setflag FLAG_AOL_HIDE_WAR_RED_FLY
	setflag FLAG_AOL_HIDE_WAR_GOLD
	setflag FLAG_AOL_HIDE_WAR_HOOH
	setflag FLAG_AOL_HIDE_WAR_LAKE_TRIO
	setflag FLAG_AOL_HIDE_WAR_REGIGIGAS
	clearflag FLAG_DONT_TRANSITION_MUSIC
	special AoL_CrowdStop
	setvar VAR_0x8004, 0
	special AoL_WarAmbient
	setvar VAR_AOL_WAR_SCENE, 0
	goto_if_eq VAR_AOL_WAR, 0, Common_EventScript_NopReturn
	goto_if_ge VAR_AOL_WAR, 7, Common_EventScript_NopReturn
	call_if_eq VAR_AOL_WAR, 1, AoL_EventScript_WarSetupOpening
	call_if_eq VAR_AOL_WAR, 2, AoL_EventScript_WarSetupAdmins
	call_if_eq VAR_AOL_WAR, 3, AoL_EventScript_WarSetupCyrus
	call_if_eq VAR_AOL_WAR, 4, AoL_EventScript_WarSetupRed
	call_if_eq VAR_AOL_WAR, 5, AoL_EventScript_WarSetupMewtwoFree
	call_if_eq VAR_AOL_WAR, 6, AoL_EventScript_WarSetupFinale
	setvar VAR_0x8004, 6
	special AoL_CrowdStart
	return

@ SpearPillar ON_LOAD (before the map is drawn): the PLATES are round the altar from the moment CYRUS lays them out
@ until ARCEUS scatters them. At stage 6 ARCEUS is still holding the ZAP PLATE.
AoL_EventScript_WarPlatesOnLoad::
	goto_if_lt VAR_AOL_WAR, 4, Common_EventScript_NopReturn
	goto_if_ge VAR_AOL_WAR, 7, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_PLATES_CIRCLING, AoL_EventScript_WarPlatesNone
	call AoL_EventScript_WarPlatesAll
	goto_if_ne VAR_AOL_WAR, 6, Common_EventScript_NopReturn
	setmetatile AOL_PLATE_ZAP_X, AOL_PLATE_ZAP_Y, METATILE_SpearPillar_PlateZapFloor, FALSE
	return

AoL_EventScript_WarSetupOpening::
	setvar VAR_AOL_WAR_SCENE, 1
	@ test 107: the scene starts the moment you arrive (SpearPillar's ON_FRAME)
	setvar VAR_TEMP_6, 1
	clearflag FLAG_AOL_HIDE_WAR_SP
	clearflag FLAG_AOL_HIDE_WAR_SP_GIOVANNI
	clearflag FLAG_AOL_HIDE_WAR_SP_ASH
	clearflag FLAG_AOL_HIDE_WAR_SP_LEDGES
	clearflag FLAG_AOL_HIDE_WAR_SP_BRENDAN
	@ test 105: LUCAS's REGIGIGAS between BRENDAN and LUCAS, at the top of the stairs; STEVEN in front of BRENDAN
	@ (GOLD flies in on HO-OH). STEVEN at (20,23): one tile left and he's behind the pillar's top.
	clearflag FLAG_AOL_HIDE_WAR_REGIGIGAS
	aol_pin LOCALID_AOL_WSP_REGIGIGAS, 22, 25, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_STEVEN, 20, 23, MOVEMENT_TYPE_FACE_UP
	@ (the admins and JESSIE, JAMES and MEOWTH stay hidden: the crowd's stand-ins hold their places)
	@ (design note)
	clearflag FLAG_AOL_HIDE_WAR_PYLONS
	return

@ after the opening: STEVEN lies where he fell with METAGROSS beside him; the bosses hold their lines
AoL_EventScript_WarSetupLines::
	clearflag FLAG_AOL_HIDE_WAR_SP
	clearflag FLAG_AOL_HIDE_WAR_FALLEN
	clearflag FLAG_AOL_HIDE_WAR_METAGROSS
	clearflag FLAG_AOL_HIDE_WAR_SP_BRENDAN
	call AoL_EventScript_WarPinLines
	return

AoL_EventScript_WarPinLines::
	aol_pin LOCALID_AOL_WSP_GIOVANNI, 21, 10, MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_MEWTWO, 20, 10, MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_CYRUS, 22, 12, MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_MAXIE, 20, 14, MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_ARCHIE, 24, 14, MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_STEVEN_FALLEN, 12, 11, MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_METAGROSS, 11, 10, MOVEMENT_TYPE_FACE_DOWN
	return

@ VAR 2: the front line is broken (test 105: while the trio and the titans are still fighting up top). Before the
@ gauntlet: STEVEN alive at the bottom, you, GOLD, BRENDAN, LUCAS and REGIGIGAS by the admins' lane, CYRUS off by the
@ east wall. After it: the old VAR 2 state (STEVEN fallen, the trio taken), BRENDAN waiting to take on MAXIE and ARCHIE.
AoL_EventScript_WarSetupAdmins::
	goto_if_set FLAG_AOL_WAR_GAUNTLET_DONE, AoL_EventScript_WarSetupMaxieArchie
	clearflag FLAG_AOL_HIDE_WAR_SP
	clearflag FLAG_AOL_HIDE_WAR_SP_GIOVANNI
	clearflag FLAG_AOL_HIDE_WAR_SP_ASH
	clearflag FLAG_AOL_HIDE_WAR_SP_LEDGES
	clearflag FLAG_AOL_HIDE_WAR_SP_BRENDAN
	clearflag FLAG_AOL_HIDE_WAR_GOLD
	clearflag FLAG_AOL_HIDE_WAR_REGIGIGAS
	clearflag FLAG_AOL_HIDE_WAR_TRIO
	clearflag FLAG_AOL_HIDE_WAR_TITANS
	clearflag FLAG_AOL_HIDE_WAR_PYLONS
	setflag FLAG_AOL_WAR_HOOH_SKY
	setvar VAR_AOL_WAR_SCENE, 2
	@ test 107: STEVEN at the top of the stairs, GOLD waiting with you, BRENDAN fighting on the west side, LUCAS and
	@ REGIGIGAS on the east (HO-OH's up in the sky)
	aol_pin LOCALID_AOL_WSP_STEVEN, 20, 23, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_GOLD, 23, 22, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_BRENDAN, 18, 22, MOVEMENT_TYPE_FACE_LEFT
	aol_pin LOCALID_AOL_WSP_LUCAS, 24, 21, MOVEMENT_TYPE_FACE_RIGHT
	aol_pin LOCALID_AOL_WSP_REGIGIGAS, 27, 21, MOVEMENT_TYPE_FACE_RIGHT
	aol_pin LOCALID_AOL_WSP_CYRUS, 31, 12, MOVEMENT_TYPE_FACE_LEFT
	aol_pin LOCALID_AOL_WSP_GIOVANNI, 21, 10, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_MEWTWO, 20, 10, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_MAXIE, 20, 14, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_ARCHIE, 24, 14, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_DIALGA, 17, 9, MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_PALKIA, 27, 9, MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_GIRATINA, 22, 8, MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_GROUDON, 17, 12, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_RAYQUAZA, 22, 12, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_KYOGRE, 27, 12, MOVEMENT_TYPE_FACE_UP
	return

AoL_EventScript_WarSetupMaxieArchie::
	call AoL_EventScript_WarSetupLines
	clearflag FLAG_AOL_HIDE_WAR_PYLONS
	clearflag FLAG_AOL_HIDE_WAR_SP_GIOVANNI
	clearflag FLAG_AOL_HIDE_WAR_SP_LEDGES
	clearflag FLAG_AOL_HIDE_WAR_REGIGIGAS
	setvar VAR_AOL_WAR_SCENE, 3
	aol_pin LOCALID_AOL_WSP_BRENDAN, 21, 16, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_LUCAS, 24, 17, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_REGIGIGAS, 27, 21, MOVEMENT_TYPE_FACE_RIGHT
	return

@ VAR 3: MAXIE and ARCHIE beaten (back in their places); BRENDAN keeps watch on them; LUCAS waits for you below CYRUS
AoL_EventScript_WarSetupCyrus::
	call AoL_EventScript_WarSetupLines
	clearflag FLAG_AOL_HIDE_WAR_PYLONS
	clearflag FLAG_AOL_HIDE_WAR_SP_GIOVANNI
	clearflag FLAG_AOL_HIDE_WAR_SP_LEDGES
	setvar VAR_AOL_WAR_SCENE, 3
	aol_pin LOCALID_AOL_WSP_BRENDAN, 21, 16, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_LUCAS, 21, 13, MOVEMENT_TYPE_FACE_UP
	clearflag FLAG_AOL_HIDE_WAR_REGIGIGAS
	aol_pin LOCALID_AOL_WSP_REGIGIGAS, 17, 13, MOVEMENT_TYPE_FACE_UP
	return

@ VAR 4: ARCEUS has been called down into the ring of PLATES and the pylons hold it; ARCHER guards them; RED (flew in
@ on CHARIZARD) waits for you below GIOVANNI, MEW hovering by him. LUCAS is fighting on the west flank.
AoL_EventScript_WarSetupRed::
	call AoL_EventScript_WarSetupLines
	clearflag FLAG_AOL_HIDE_WAR_SP_GIOVANNI
	clearflag FLAG_AOL_HIDE_WAR_ARCHER
	clearflag FLAG_AOL_HIDE_WAR_PYLONS
	clearflag FLAG_AOL_HIDE_WAR_ARCEUS
	clearflag FLAG_AOL_HIDE_WAR_RED
	clearflag FLAG_AOL_HIDE_WAR_MEW
	setvar VAR_AOL_WAR_SCENE, 4
	call AoL_EventScript_WarPinTop
	savebgm MUS_AOL_ARCEUS
	return

AoL_EventScript_WarPinTop::
	aol_pin LOCALID_AOL_WSP_CYRUS, 22, 10, MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_ARCEUS, 22, 7, MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_ARCHER, 24, 11, MOVEMENT_TYPE_FACE_LEFT
	aol_pin LOCALID_AOL_WSP_RED, 22, 12, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_MEW, 21, 13, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_BRENDAN, 21, 16, MOVEMENT_TYPE_FACE_UP
	return

@ VAR 5: GIOVANNI beaten and MEWTWO free (only seen if the game was reset in the middle of the next scenes)
AoL_EventScript_WarSetupMewtwoFree::
	call AoL_EventScript_WarSetupRed
	setflag FLAG_AOL_HIDE_WAR_SP_GIOVANNI
	clearflag FLAG_AOL_HIDE_WAR_MEW
	aol_pin LOCALID_AOL_WSP_MEW, 18, 10, MOVEMENT_TYPE_FACE_RIGHT
	clearflag FLAG_AOL_HIDE_WAR_MEWTWO_FREE
	aol_pin LOCALID_AOL_WSP_MEWTWO_FREE, 20, 10, MOVEMENT_TYPE_FACE_DOWN
	return

@ VAR 6: back from GOLDENROD. Judgment's blast threw everyone back down the plaza; ARCEUS (Electric) holds the ZAP
@ PLATE; MEWTWO's PSYCHIC already tore the pylons down and ARCHER ran.
AoL_EventScript_WarSetupFinale::
	call AoL_EventScript_WarSetupLines
	clearflag FLAG_AOL_HIDE_WAR_MEWTWO_FREE
	clearflag FLAG_AOL_HIDE_WAR_ARCEUS_E
	clearflag FLAG_AOL_HIDE_WAR_RED
	clearflag FLAG_AOL_HIDE_WAR_MEW
	setvar VAR_AOL_WAR_SCENE, 4
	call AoL_EventScript_WarPinBlown
	savebgm MUS_AOL_ARCEUS
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8005, 21, Common_EventScript_NopReturn
	setvar VAR_TEMP_5, 7
	return

AoL_EventScript_WarPinBlown::
	aol_pin LOCALID_AOL_WSP_ARCEUS_E, 22, 7, MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_GIOVANNI, 21, 16, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_CYRUS, 23, 16, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_MEWTWO_FREE, 19, 15, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_MAXIE, 17, 17, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_ARCHIE, 27, 17, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_BRENDAN, 21, 20, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_RED, 22, 20, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_MEW, 23, 20, MOVEMENT_TYPE_FACE_UP
	return

@ ================================================================ coming back after a whiteout
@ Coord events at the top of the stairs (row 25, x21-23), one set per stage.
AoL_EventScript_WarResumeBrendan::
	lockall
	call AoL_EventScript_WarBreakEnd
	setvar VAR_AOL_WAR_SCENE, 2
	goto_if_set FLAG_AOL_WAR_GAUNTLET_DONE, AoL_EventScript_WarResumeMaxieArchie
	sn_walkto OBJ_EVENT_ID_PLAYER, 21, 20, SN_SPEED_FAST, DIR_NORTH
	sn_walkto LOCALID_AOL_WSP_GOLD, 23, 20, SN_SPEED_FAST, DIR_NORTH, 0, 1
	waitmovement OBJ_EVENT_ID_PLAYER
	waitmovement LOCALID_AOL_WSP_GOLD
	aol_pin LOCALID_AOL_WSP_GOLD, 23, 20, MOVEMENT_TYPE_FACE_UP
	applymovement LOCALID_AOL_WSP_GOLD, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox AoL_Text_WarGoldCallsAgain, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_GOLD, Common_Movement_FaceUp
	waitmovement 0
	goto AoL_EventScript_WarGauntletAdmins

AoL_EventScript_WarResumeMaxieArchie::
	setvar VAR_AOL_WAR_SCENE, 3
	sn_walkto OBJ_EVENT_ID_PLAYER, 23, 16, SN_SPEED_FAST, DIR_NORTH
	waitmovement OBJ_EVENT_ID_PLAYER
	goto AoL_EventScript_WarBrendanTag

AoL_EventScript_WarResumeCyrus::
	lockall
	call AoL_EventScript_WarBreakEnd
	sn_walkto OBJ_EVENT_ID_PLAYER, 23, 13, SN_SPEED_FAST, DIR_NORTH
	waitmovement OBJ_EVENT_ID_PLAYER
	goto AoL_EventScript_WarCyrusBattle

AoL_EventScript_WarResumeRed::
	lockall
	call AoL_EventScript_WarBreakEnd
	sn_walkto OBJ_EVENT_ID_PLAYER, 23, 12, SN_SPEED_FAST, DIR_NORTH
	waitmovement OBJ_EVENT_ID_PLAYER
	goto AoL_EventScript_WarRedTagParty

AoL_EventScript_WarResumeMew::
	lockall
	call AoL_EventScript_WarBreakEnd
	sn_walkto OBJ_EVENT_ID_PLAYER, 23, 12, SN_SPEED_FAST, DIR_NORTH
	waitmovement OBJ_EVENT_ID_PLAYER
	goto AoL_EventScript_WarMewtwoFreesArceus

AoL_EventScript_WarResumeFinale::
	lockall
	call AoL_EventScript_WarBreakEnd
	sn_walkto OBJ_EVENT_ID_PLAYER, 22, 21, SN_SPEED_FAST, DIR_NORTH
	waitmovement OBJ_EVENT_ID_PLAYER
	goto AoL_EventScript_WarFinale

@ ================================================================ 1. the opening
@ camera positions are noted as "cam (x,y)": the tile at the middle of the screen (15 x 10 tiles)
AoL_EventScript_WarSPOpening::
	lockall
	setvar VAR_TEMP_6, 0
	@ Chapter 4 notes s8: "ive decided to have gold fly in on his own. I think its better we do the full
	@ walk up to spear pillar on our own." (It was test 107: you and GOLD landing on HO-OH together.) You come up from
	@ MT. CORONET on foot, round REGIGIGAS at the top of the stairs, and HO-OH swoops in with just GOLD on its back.
	delay 16
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_WarWalkUpAlone
	waitmovement OBJ_EVENT_ID_PLAYER
	@ the camera onto (22,22), where the old opening had it, so every pan after this lands where it did (the palette
	@ limit on the way up the plaza depends on it)
	aol_campan 2, 0, 2
	playmoncry SPECIES_HO_OH, CRY_MODE_ENCOUNTER
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement OBJ_EVENT_ID_PLAYER
	waitmoncry
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_AOL_HOOH_GOLD
	clearflag FLAG_AOL_HIDE_WAR_HOOH
	@ (design note)
	@ middle": it comes down at (26,22), and GOLD jumps off to its left, beside you
	aol_pin LOCALID_AOL_WSP_HOOH, 26, 22, MOVEMENT_TYPE_FACE_DOWN
	addobject LOCALID_AOL_WSP_HOOH
	turnobject LOCALID_AOL_WSP_HOOH, DIR_EAST
	@ (drawn above the pillars' tops while it flies)
	setvar VAR_0x8004, LOCALID_AOL_WSP_HOOH
	special AoL_ObjectAbove
	aol_wfloat_start LOCALID_AOL_WSP_HOOH, -180, -124, 1 | 8
	delay 8
	playse SE_M_FLY
	aol_wfloat_line LOCALID_AOL_WSP_HOOH, -44, -46, 70, 1
	playmoncry SPECIES_HO_OH, CRY_MODE_ENCOUNTER
	applymovement LOCALID_AOL_WSP_STEVEN, Common_Movement_ExclamationMark
	applymovement LOCALID_AOL_WSP_BRENDAN, Common_Movement_ExclamationMark
	applymovement LOCALID_AOL_WSP_LUCAS, Common_Movement_ExclamationMark
	aol_wfloat_line LOCALID_AOL_WSP_HOOH, 0, -14, 44, 1
	aol_wfloat_line LOCALID_AOL_WSP_HOOH, 0, 0, 20, 1
	playse SE_M_WING_ATTACK
	aol_fx_burst 25, 22, 8, 8, 7
	aol_fx_burst 27, 22, 8, 8, 7, 4
	waitmoncry
	aol_fx_wait
	aol_campan 0, 1, 4
	@ cam (22,23): the grunts' lines at the top, all of you in the middle
	delay 10
	@ GOLD jumps down on its left and HO-OH stays where it landed, looking over at you. Test 107: "never put ho oh back in a
	@ pokeball. this isnt golds officially captured pokemon, but it will be on his team for this fight."
	removeobject LOCALID_AOL_WSP_HOOH
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_AOL_HOOH_EMPTY
	addobject LOCALID_AOL_WSP_HOOH
	turnobject LOCALID_AOL_WSP_HOOH, DIR_WEST
	clearflag FLAG_AOL_HIDE_WAR_GOLD
	aol_pin LOCALID_AOL_WSP_GOLD, 26, 22, MOVEMENT_TYPE_FACE_DOWN
	addobject LOCALID_AOL_WSP_GOLD
	applymovement LOCALID_AOL_WSP_GOLD, AoL_Movement_WarJumpLeft
	waitmovement LOCALID_AOL_WSP_GOLD
	aol_pin LOCALID_AOL_WSP_GOLD, 24, 22, MOVEMENT_TYPE_FACE_LEFT
	msgbox AoL_Text_WarGoldThanksHoOh, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_HO_OH, CRY_MODE_NORMAL
	waitmoncry
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	applymovement LOCALID_AOL_WSP_GOLD, Common_Movement_FaceDown
	applymovement LOCALID_AOL_WSP_BRENDAN, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_AOL_WSP_LUCAS, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AoL_Text_WarBrendanHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_STEVEN, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AoL_Text_WarStevenHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_BRENDAN, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_AOL_WSP_LUCAS, Common_Movement_WalkInPlaceFasterUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	applymovement LOCALID_AOL_WSP_GOLD, Common_Movement_FaceUp
	waitmovement 0
	aol_pin LOCALID_AOL_WSP_GOLD, 24, 22, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_HOOH, 26, 22, MOVEMENT_TYPE_FACE_LEFT
	@ the look up the plaza, line by line: the grunts, the admins, MAXIE and ARCHIE, and GIOVANNI's lot at the altar.
	@ test 105: straight up the middle,
	@ the screen passes a spot where all of you, both grunt lines, JAMES and MEOWTH and all six admins are in view at
	@ once; that's 17 different sprite palettes and the GBA has 16. So the camera goes along the bottom to the east end
	@ first, up the east side (the GALACTIC admins, ARCHIE), and across the top to GIOVANNI (my call). Nobody moves on
	@ the way, so the characters are kept off the screen until they're on it (AoL_TightObjectView).
	setvar VAR_0x8004, 1
	special AoL_TightObjectView
	aol_campan 6, 0, 2
	@ cam (28,23)
	delay 16
	aol_campan 0, -3, 1
	@ cam (28,20): both grunt lines, the admins' line at the top
	delay 40
	aol_campan 0, -6, 1
	@ cam (28,14): the GALACTIC admins, ARCHIE, CYRUS at the altar
	delay 24
	aol_campan -6, 0, 1
	@ cam (22,14): the ROCKET admins, MEWTWO, GIOVANNI and MAXIE. STEVEN, BRENDAN and LUCAS are out of range down
	@ here; they come back where they stand
	setvar VAR_0x8004, 0
	special AoL_TightObjectView
	delay 20
	msgbox AoL_Text_WarGiovanniStandoff, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_ARCHIE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox AoL_Text_WarArchieStandoff, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_MAXIE, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox AoL_Text_WarMaxieStandoff, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_ARCHIE, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_AOL_WSP_MAXIE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	@ GIOVANNI gives the word and CYRUS starts the ritual
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AoL_Text_WarGiovanniBegin, MSGBOX_DEFAULT
	closemessage
	call AoL_EventScript_WarQuake
	applymovement LOCALID_AOL_WSP_MEWTWO, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_AOL_WSP_MAXIE, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_AOL_WSP_ARCHIE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	aol_campan 0, -6, 2
	@ cam (22,8)
	delay 20
	@ test 105: "make it so mespirit azelf and uxie are used to summon them similar to the original games.
	@ mew two can be bullying them and controlling them like a gaurd to make sure they stay in line" (his pick: held in
	@ MEWTWO's psychic grip, floating in a triangle round the altar). CYRUS lets them out; they try to get away; MEWTWO
	@ grips them, slams the one that fights it, and their power is wrung out into the RED CHAIN that calls the trio.
	@ (Their capture is a scene for later.) The admins on row 16 are out of view from here, so their colours are free.
	@ test 113: the three relics GALACTIC dug up (IRON ISLAND, STARK MOUNTAIN, TURNBACK CAVE) go on the
	@ altar first. The RED CHAIN's light wakes them, and they call their masters down.
	msgbox AoL_Text_WarCyrusRelics, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_CYRUS, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playse SE_M_REFLECT
	aol_fx_relic 22, 12, 8, -12, AOL_RELIC_CRYSTAL_X, AOL_RELIC_CRYSTAL_Y, AOL_RELIC_CRYSTAL_OX, AOL_RELIC_CRYSTAL_OY, 0, 34
	delay 10
	aol_fx_relic 22, 12, 8, -12, AOL_RELIC_GLOBE_X, AOL_RELIC_GLOBE_Y, AOL_RELIC_GLOBE_OX, AOL_RELIC_GLOBE_OY, 1, 34
	delay 10
	aol_fx_relic 22, 12, 8, -12, AOL_RELIC_ORB_X, AOL_RELIC_ORB_Y, AOL_RELIC_ORB_OX, AOL_RELIC_ORB_OY, 2, 34
	aol_fx_wait
	delay 20
	msgbox AoL_Text_WarCyrusLakeTrio, MSGBOX_DEFAULT
	closemessage
	@ test 137: "Giovanni should be the one to release them from his balls". His Master Balls
	@ caught them at the lakes and Galactic handed them over (Galactic HQ: "handed to our allies").
	applymovement LOCALID_AOL_WSP_CYRUS, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox AoL_Text_WarGiovanniLakeTrio, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	aol_fx_ball 21, 10, 8, -8, 19, 8, 8, -16, 1, AOL_BALL_MASTER
	delay 6
	aol_fx_ball 21, 10, 8, -8, 22, 6, 8, -16, 1, AOL_BALL_MASTER
	delay 6
	aol_fx_ball 21, 10, 8, -8, 25, 8, 8, -16, 1, AOL_BALL_MASTER
	aol_fx_wait
	clearflag FLAG_AOL_HIDE_WAR_LAKE_TRIO
	aol_pin LOCALID_AOL_WSP_UXIE, 19, 8, MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_MESPRIT, 22, 6, MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_AZELF, 25, 8, MOVEMENT_TYPE_FACE_DOWN
	addobject LOCALID_AOL_WSP_UXIE
	addobject LOCALID_AOL_WSP_MESPRIT
	addobject LOCALID_AOL_WSP_AZELF
	aol_wfloat_start LOCALID_AOL_WSP_UXIE, 0, -10, 2
	aol_wfloat_start LOCALID_AOL_WSP_MESPRIT, 0, -10, 2
	aol_wfloat_start LOCALID_AOL_WSP_AZELF, 0, -10, 2
	playmoncry SPECIES_UXIE, CRY_MODE_NORMAL
	waitmoncry
	playmoncry SPECIES_MESPRIT, CRY_MODE_NORMAL
	@ AZELF makes a break for it, then all three scatter
	aol_wfloat_line LOCALID_AOL_WSP_AZELF, 34, -30, 18, 1, 0
	aol_wfloat_line LOCALID_AOL_WSP_UXIE, -26, -24, 22, 1, 0
	aol_wfloat_line LOCALID_AOL_WSP_MESPRIT, 0, -40, 22, 1
	waitmoncry
	@ MEWTWO: one look, and its grip drags all three back into place
	applymovement LOCALID_AOL_WSP_MEWTWO, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playmoncry SPECIES_MEWTWO, CRY_MODE_ROAR_1
	aol_fx_tint 0, 8, 12, 40, 20
	aol_fx_psychic 20, 10, 8, -16, 19, 8, -18, -40, 0, 0
	aol_fx_psychic 20, 10, 8, -16, 22, 6, 8, -56, 4, 0
	aol_fx_psychic 20, 10, 8, -16, 25, 8, 42, -46, 8, 0
	delay 20
	aol_wfloat_line LOCALID_AOL_WSP_AZELF, 0, -10, 18, 1, 0
	aol_wfloat_line LOCALID_AOL_WSP_UXIE, 0, -10, 18, 1, 0
	aol_wfloat_line LOCALID_AOL_WSP_MESPRIT, 0, -10, 18, 1
	waitmoncry
	aol_fx_wait
	@ the grip: a pink glow round each of them for as long as MEWTWO holds them
	aol_fx_sparkles 19, 8, 8, -22, 0, 0, 14, 0, 6
	aol_fx_sparkles 22, 6, 8, -22, 0, 0, 14, 0, 6
	aol_fx_sparkles 25, 8, 8, -22, 0, 0, 14, 0, 6
	msgbox AoL_Text_WarGiovanniGuard, MSGBOX_DEFAULT
	closemessage
	@ AZELF fights the grip again, and MEWTWO slams it down
	aol_wfloat_line LOCALID_AOL_WSP_AZELF, 10, -18, 6, 0
	aol_wfloat_line LOCALID_AOL_WSP_AZELF, -4, -12, 6, 0
	aol_wfloat_line LOCALID_AOL_WSP_AZELF, 8, -16, 6, 0
	playmoncry SPECIES_AZELF, CRY_MODE_ENCOUNTER
	applymovement LOCALID_AOL_WSP_MEWTWO, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	aol_fx_psychic 20, 10, 16, -16, 25, 8, 8, -20, 0, 0
	delay 14
	playse SE_M_PSYBEAM2
	aol_fx_burst 25, 8, 8, -18, 0
	aol_fx_shake 2, 8, 2
	aol_wfloat_line LOCALID_AOL_WSP_AZELF, 0, 2, 10, 2
	waitmoncry
	playmoncry SPECIES_AZELF, CRY_MODE_WEAK
	waitmoncry
	aol_fx_wait
	aol_wfloat_line LOCALID_AOL_WSP_AZELF, 0, -8, 24, 1
	applymovement LOCALID_AOL_WSP_MEWTWO, Common_Movement_FaceUp
	waitmovement 0
	@ CYRUS: the RED CHAIN. Their light is drawn out of them in red, down into the altar.
	msgbox AoL_Text_WarCyrusRitual, MSGBOX_DEFAULT
	closemessage
	aol_fx_tint 4, 8, 20, 90, 30
	playse SE_M_COSMIC_POWER
	aol_fx_psychic 19, 8, 8, -18, 22, 9, 8, -8, 0, 1
	aol_fx_psychic 22, 6, 8, -18, 22, 9, 8, -8, 6, 1
	aol_fx_psychic 25, 8, 8, -18, 22, 9, 8, -8, 12, 1
	delay 30
	aol_fx_rings 22, 9, 8, -8, 4, 1, 3, 8, 0, 20
	aol_fx_converge 22, 9, 8, -8, 4, 12, 40, 22, 2
	call AoL_EventScript_WarQuake
	aol_fx_wait
	@ (design note) It
	@ forms out of their light, a triangle round the three relics, and stays until all three of the trio are out.
	playse SE_M_REFLECT
	aol_fx_relic AOL_CHAIN_X, AOL_CHAIN_Y, AOL_CHAIN_OX, AOL_CHAIN_OY, AOL_CHAIN_X, AOL_CHAIN_Y, AOL_CHAIN_OX, AOL_CHAIN_OY, 3, 0
	aol_fx_rings AOL_CHAIN_X, AOL_CHAIN_Y, AOL_CHAIN_OX, AOL_CHAIN_OY, 4, 0, 2, 8, 1, 20
	aol_fx_sparkles AOL_CHAIN_X, AOL_CHAIN_Y, AOL_CHAIN_OX, AOL_CHAIN_OY, 4, 0, 24, 40, 4
	aol_fx_wait
	@ test 113: the relics wake, each in its own colour
	playse SE_M_MORNING_SUN
	aol_fx_rings AOL_RELIC_CRYSTAL_X, AOL_RELIC_CRYSTAL_Y, AOL_RELIC_CRYSTAL_OX, AOL_RELIC_CRYSTAL_OY, 1, 0, 2, 8, 0, 20
	aol_fx_rings AOL_RELIC_GLOBE_X, AOL_RELIC_GLOBE_Y, AOL_RELIC_GLOBE_OX, AOL_RELIC_GLOBE_OY, 0, 0, 2, 8, 0, 20
	aol_fx_rings AOL_RELIC_ORB_X, AOL_RELIC_ORB_Y, AOL_RELIC_ORB_OX, AOL_RELIC_ORB_OY, 2, 0, 2, 8, 0, 20
	aol_fx_wait
	playmoncry SPECIES_UXIE, CRY_MODE_WEAK
	aol_wfloat_line LOCALID_AOL_WSP_UXIE, 0, -2, 24, 1, 0
	aol_wfloat_line LOCALID_AOL_WSP_MESPRIT, 0, -2, 24, 1, 0
	aol_wfloat_line LOCALID_AOL_WSP_AZELF, 0, -2, 24, 1
	waitmoncry
	@ spent: CYRUS takes them back (my call, so the trio has the altar to itself)
	aol_fx_stop
	playse SE_BALL_OPEN
	aol_fx_psychic 22, 12, 8, -12, 19, 8, 8, -10, 0, 1
	aol_fx_psychic 22, 12, 8, -12, 22, 6, 8, -10, 2, 1
	aol_fx_psychic 22, 12, 8, -12, 25, 8, 8, -10, 4, 1
	delay 18
	aol_fx_burst 19, 8, 8, -10, 4
	aol_fx_burst 22, 6, 8, -10, 4
	aol_fx_burst 25, 8, 8, -10, 4
	removeobject LOCALID_AOL_WSP_UXIE
	removeobject LOCALID_AOL_WSP_MESPRIT
	removeobject LOCALID_AOL_WSP_AZELF
	setflag FLAG_AOL_HIDE_WAR_LAKE_TRIO
	aol_fx_wait
	msgbox AoL_Text_WarCyrusChainDone, MSGBOX_DEFAULT
	closemessage
	@ DIALGA: the air turns blue, diamonds of light gather, and a column of light brings it down. (From here the
	@ camera stays between x 18 and 25: DIALGA at 17 and PALKIA at 27 must stay inside the area the game keeps loaded.)
	aol_campan -4, -3, 2
	@ cam (18,5)
	aol_fx_tint 1, 7, 24, 70, 30
	playse SE_M_COSMIC_POWER
	aol_fx_converge 17, 9, 8, -64, 1, 12, 56, 24, 2
	delay 34
	playse SE_M_MORNING_SUN
	aol_fx_beam 17, 9, 8, -28, 1, 40, 144
	delay 30
	fadescreenswapbuffers FADE_TO_WHITE
	addobject LOCALID_AOL_WSP_DIALGA
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_rings 17, 9, 8, -64, 1, 0, 2, 10, 1, 24
	aol_fx_scatter 17, 9, 8, -64, 1, 10, 36, 24
	playmoncry SPECIES_DIALGA, CRY_MODE_ENCOUNTER
	aol_fx_shake 2, 12, 3
	waitmoncry
	aol_fx_wait
	@ PALKIA: space tears open in pink and it steps through
	aol_campan 7, 0, 2
	@ cam (25,5)
	aol_fx_tint 0, 7, 20, 70, 30
	aol_fx_slash 27, 9, 8, -64, 2
	delay 14
	aol_fx_portal 27, 9, 8, -64, 46, 0
	delay 18
	aol_pin LOCALID_AOL_WSP_PALKIA, 27, 8, MOVEMENT_TYPE_FACE_DOWN
	addobject LOCALID_AOL_WSP_PALKIA
	aol_move LOCALID_AOL_WSP_PALKIA, AoL_Movement_WarStepDownSlow
	aol_pin LOCALID_AOL_WSP_PALKIA, 27, 9, MOVEMENT_TYPE_FACE_DOWN
	aol_fx_rings 27, 9, 8, -64, 0, 0, 2, 10, 1, 24
	aol_fx_scatter 27, 9, 8, -64, 0, 10, 36, 24
	playmoncry SPECIES_PALKIA, CRY_MODE_ENCOUNTER
	aol_fx_shake 2, 12, 3
	waitmoncry
	aol_fx_wait
	@ the carved door tears open and Origin Giratina comes through from the Distortion World
	aol_campan -3, 0, 2
	@ cam (22,5)
	call AoL_EventScript_WarQuake
	aol_fx_tint 3, 9, 16, 110, 30
	playse SE_M_SELF_DESTRUCT
	@ the author: the rift grows and fades in out of a point, as if it's being made
	clearflag FLAG_AOL_HIDE_WAR_RIFT
	aol_pin LOCALID_AOL_WSP_RIFT, 22, 6, MOVEMENT_TYPE_FACE_DOWN
	addobject LOCALID_AOL_WSP_RIFT
	setvar VAR_0x8004, LOCALID_AOL_WSP_RIFT
	setvar VAR_0x8005, 40
	setvar VAR_0x8006, 0
	special AoL_ObjGrow
	waitstate
	waitse
	aol_fx_sparkles 22, 6, 8, -64, 3, 2, 26, 70, 3
	aol_fx_rings 22, 6, 8, -64, 3, 0, 1, 8, 1, 26
	delay 30
	clearflag FLAG_AOL_HIDE_WAR_TRIO
	aol_pin LOCALID_AOL_WSP_GIRATINA, 22, 6, MOVEMENT_TYPE_FACE_DOWN
	addobject LOCALID_AOL_WSP_GIRATINA
	playse SE_M_FAINT_ATTACK
	aol_move LOCALID_AOL_WSP_GIRATINA, AoL_Movement_WarGiratinaEmerges
	aol_pin LOCALID_AOL_WSP_GIRATINA, 22, 8, MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_DIALGA, 17, 9, MOVEMENT_TYPE_FACE_DOWN
	aol_fx_rings 22, 8, 8, -64, 3, 0, 2, 10, 1, 24
	aol_fx_scatter 22, 8, 8, -64, 3, 10, 30, 22
	playmoncry SPECIES_GIRATINA, CRY_MODE_ENCOUNTER
	aol_fx_shake 2, 12, 3
	waitmoncry
	aol_fx_wait
	@ the tear seals behind it, back down into a point
	playse SE_M_TELEPORT
	setvar VAR_0x8004, LOCALID_AOL_WSP_RIFT
	setvar VAR_0x8005, 24
	setvar VAR_0x8006, 1
	special AoL_ObjGrow
	waitstate
	removeobject LOCALID_AOL_WSP_RIFT
	setflag FLAG_AOL_HIDE_WAR_RIFT
	waitse
	@ all three are here: the RED CHAIN has done its work and breaks apart in red sparks
	playse SE_M_ROCK_THROW
	aol_fx_relic AOL_CHAIN_X, AOL_CHAIN_Y, AOL_CHAIN_OX, AOL_CHAIN_OY, AOL_CHAIN_X, AOL_CHAIN_Y, AOL_CHAIN_OX, AOL_CHAIN_OY, 3, 12, 1
	aol_fx_scatter AOL_CHAIN_X, AOL_CHAIN_Y, AOL_CHAIN_OX, AOL_CHAIN_OY, 4, 12, 40, 24
	aol_fx_wait
	delay 10
	@ test 113:
	@ each pulls its relic off the altar into itself, a flash in its colour, and it's Origin Forme from here on
	call AoL_EventScript_WarTrioTakeRelics
	@ the trio will not be bound
	playmoncry SPECIES_DIALGA, CRY_MODE_ROAR_1
	aol_fx_rings 17, 9, 8, -64, 1, 0, 1, 8, 1, 24
	aol_fx_rings 27, 9, 8, -64, 0, 0, 1, 8, 1, 24
	call AoL_EventScript_WarQuake
	waitmoncry
	aol_fx_wait
	msgbox AoL_Text_WarCyrusTrio, MSGBOX_DEFAULT
	closemessage
	msgbox AoL_Text_WarGiovanniAside, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_CYRUS, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox AoL_Text_WarCyrusYesSir, MSGBOX_DEFAULT
	closemessage
	@ CYRUS steps right out of the way, off to the east wall (test 105 (design note)
	@ palkia giratina battle and hes standing right under kyogre and raydquaza. move him right out the way")
	aol_campan 0, 5, 2
	@ cam (22,10)
	sn_walkto LOCALID_AOL_WSP_CYRUS, 31, 12, SN_SPEED_NORMAL, DIR_WEST, 0, 1
	aol_campan 0, 1, 2
	@ cam (22,11)
	waitmovement LOCALID_AOL_WSP_CYRUS
	aol_pin LOCALID_AOL_WSP_CYRUS, 31, 12, MOVEMENT_TYPE_FACE_LEFT
	@ test 105: from here the admins' heads are along the bottom of the screen, under the trio, the bosses and the balls'
	@ effects: one palette too many, and PROTON's stand-in kept blinking out. CYRUS, just off the right edge, gives his
	@ back until the camera's gone up (nobody moves meanwhile).
	setvar VAR_0x8004, 1
	special AoL_TightObjectView
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox AoL_Text_WarGiovanniTitans, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	@ out come GROUDON (MAXIE), KYOGRE (ARCHIE) and RAYQUAZA (GIOVANNI himself)
	aol_fx_ball 17, 13, 8, 0, 17, 12, 8, -32, 1, AOL_BALL_MASTER
	aol_fx_ball 27, 13, 8, -8, 27, 12, 8, -32, 1, AOL_BALL_MASTER
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_WHITE
	clearflag FLAG_AOL_HIDE_WAR_TITANS
	addobject LOCALID_AOL_WSP_GROUDON
	addobject LOCALID_AOL_WSP_KYOGRE
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_burst 17, 12, 8, -2, 7
	aol_fx_burst 27, 12, 8, -2, 5
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
	waitmoncry
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	waitmoncry
	aol_fx_ball 21, 13, 8, 0, 22, 12, 8, -32, 1, AOL_BALL_MASTER
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_WHITE
	addobject LOCALID_AOL_WSP_RAYQUAZA
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_rings 22, 12, 8, -32, 1, 0, 1, 8, 1, 22
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	waitmoncry
	aol_fx_wait
	call AoL_EventScript_WarClash
	@ test 105: "while palkia dialga giratia fight kyogre groudon and rayquaza, i need the rest of the war to
	@ begin" (his pick: GIOVANNI sends the grunts in and ASH, DAWN and BROCK charge up the stairs). The titans and the
	@ trio fight on up here while the war below, and your and GOLD's fight with the admins, happen.
	@ (the same as above: CYRUS's palette back while the admins' heads are in view, and on the way down only who's on
	@ the screen is loaded)
	setvar VAR_0x8004, 1
	special AoL_TightObjectView
	aol_campan 0, 4, 2
	@ cam (22,11)
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox AoL_Text_WarGiovanniCharge, MSGBOX_DEFAULT
	closemessage
	@ back down to you the way the opening went up, along the east side: straight down the middle, the admins' line and
	@ all of you are on the screen at once for a moment, and that's more palettes than the GBA has
	aol_campan 6, 0, 8
	@ cam (28,11)
	aol_campan 0, 11, 8
	@ cam (28,22)
	aol_camreturn 8
	@ cam back on you (20,22)
	setvar VAR_0x8004, 0
	special AoL_TightObjectView
	@ (HO-OH left the area the game keeps loaded while the camera was up top: bring it back where it stands)
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_AOL_HOOH_EMPTY
	addobject LOCALID_AOL_WSP_HOOH
	turnobject LOCALID_AOL_WSP_HOOH, DIR_WEST
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	applymovement LOCALID_AOL_WSP_GOLD, Common_Movement_FaceUp
	applymovement LOCALID_AOL_WSP_STEVEN, Common_Movement_ExclamationMark
	waitmovement 0
	@ the whole mob roars and surges at you
	playse SE_M_EARTHQUAKE
	aol_fx_shake 2, 18, 2
	aol_fx_wait
	msgbox AoL_Text_WarStevenBrace, MSGBOX_DEFAULT
	closemessage
	@ test 107: GOLD sends HO-OH up. It sweeps their front rank with fire on the way, and stays up there for the rest
	@ of the war, raining fire on the grunts (FLAG_AOL_WAR_HOOH_SKY: src/aol_fx.c, the war all round you)
	applymovement LOCALID_AOL_WSP_GOLD, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox AoL_Text_War107GoldHoOhUp, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, LOCALID_AOL_WSP_HOOH
	special AoL_ObjectAbove
	aol_wfloat_start LOCALID_AOL_WSP_HOOH, 0, 0, 1
	playmoncry SPECIES_HO_OH, CRY_MODE_ROAR_1
	playse SE_M_FLY
	aol_wfloat_line LOCALID_AOL_WSP_HOOH, 0, -36, 24, 1
	playse SE_M_SACRED_FIRE
	aol_fx_stream 26, 22, 8, -60, 19, 21, 8, 0, 0, 30
	aol_fx_stream 26, 22, 8, -60, 25, 21, 8, 0, 0, 30, 6
	delay 22
	aol_fx_burst 18, 21, 8, 0, 6
	aol_fx_burst 20, 21, 8, 0, 6, 4
	aol_fx_burst 22, 21, 8, 0, 2, 8
	aol_fx_burst 24, 21, 8, 0, 6, 12
	aol_fx_burst 26, 21, 8, 0, 6, 16
	aol_fx_shake 2, 10, 2
	waitmoncry
	turnobject LOCALID_AOL_WSP_HOOH, DIR_EAST
	aol_wfloat_line LOCALID_AOL_WSP_HOOH, 36, -190, 36, 1
	aol_fx_wait
	removeobject LOCALID_AOL_WSP_HOOH
	setflag FLAG_AOL_HIDE_WAR_HOOH
	setflag FLAG_AOL_WAR_HOOH_SKY
	@ LUCAS, in (design note)
	@ manage?' and then ash and brock and dawn can show up and to help")
	applymovement LOCALID_AOL_WSP_LUCAS, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AoL_Text_War107TooMany, MSGBOX_DEFAULT
	closemessage
	@ ...and a bolt out of the sky into their front rank, from a PIKACHU on the stairs
	playmoncry SPECIES_PIKACHU, CRY_MODE_ENCOUNTER
	playse SE_THUNDER
	aol_fx_bolt 22, 21, 8, 0, 0, 160
	delay 10
	call AoL_EventScript_WarFlash
	aol_fx_burst 21, 21, 8, 0, 0
	aol_fx_burst 23, 21, 8, 0, 0, 4
	waitmoncry
	aol_fx_wait
	goto AoL_EventScript_WarHeroesArrive

@ ---------------------------------------------------------------- the clash ( (design note)
@ around and follow the battle, not just sit stagnant on groudon kyogre and rayquaza. It should follow the moves")
@ Starts and ends at cam (22,7), which has GIRATINA's head and RAYQUAZA's feet both in the shot. The camera stays
@ between x 18 and 25 so DIALGA and PALKIA, at 17 and 27, never leave the area the game keeps loaded.
AoL_EventScript_WarClash::
	aol_campan 0, -4, 2
	setvar VAR_0x8004, 0
	special AoL_TightObjectView
	@ cam (22,7): all three titans lunge
	applymovement LOCALID_AOL_WSP_GROUDON, AoL_Movement_WarLunge
	applymovement LOCALID_AOL_WSP_KYOGRE, AoL_Movement_WarLunge
	applymovement LOCALID_AOL_WSP_RAYQUAZA, AoL_Movement_WarLunge
	waitmovement LOCALID_AOL_WSP_RAYQUAZA
	@ GROUDON's Earth Power: the ground under DIALGA erupts
	aol_campan -4, 0, 4
	@ cam (18,7)
	playmoncry SPECIES_GROUDON, CRY_MODE_ROAR_1
	aol_fx_earthpower 17, 12, 8, 4, 17, 9, 8, -25, 17, 9, 8, -64
	aol_fx_wait
	waitmoncry
	@ KYOGRE's Hydro Pump on PALKIA: the camera follows the water across
	aol_campan 7, 0, 4
	@ cam (25,7)
	playmoncry SPECIES_KYOGRE, CRY_MODE_ROAR_1
	aol_fx_stream 27, 12, 8, -44, 27, 9, 8, -58, 1, 36, 40
	aol_fx_wait
	waitmoncry
	@ RAYQUAZA's Dragon Pulse on GIRATINA
	aol_campan -3, 0, 4
	@ cam (22,7)
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ROAR_1
	aol_fx_stream 22, 12, 8, -68, 22, 8, 8, -61, 2, 30, 52
	aol_fx_wait
	waitmoncry
	@ they shrug it off and answer, one at a time, and the camera goes to each: Roar of Time on GROUDON
	aol_campan -4, 0, 4
	@ cam (18,7)
	playmoncry SPECIES_DIALGA, CRY_MODE_ENCOUNTER
	applymovement LOCALID_AOL_WSP_DIALGA, AoL_Movement_WarStrike
	call AoL_EventScript_WarRoarOfTime
	aol_fx_burst 17, 12, 8, -32, 0
	aol_fx_wait
	applymovement LOCALID_AOL_WSP_GROUDON, AoL_Movement_WarKnockedBack
	waitmovement LOCALID_AOL_WSP_GROUDON
	waitmoncry
	@ Spacial Rend on KYOGRE
	aol_campan 7, 0, 4
	@ cam (25,7)
	playmoncry SPECIES_PALKIA, CRY_MODE_ENCOUNTER
	applymovement LOCALID_AOL_WSP_PALKIA, AoL_Movement_WarStrike
	call AoL_EventScript_WarSpacialRend
	aol_fx_wait
	applymovement LOCALID_AOL_WSP_KYOGRE, AoL_Movement_WarKnockedBack
	waitmovement LOCALID_AOL_WSP_KYOGRE
	waitmoncry
	@ Shadow Force on RAYQUAZA
	aol_campan -3, 0, 4
	@ cam (22,7)
	playmoncry SPECIES_GIRATINA_ORIGIN, CRY_MODE_ENCOUNTER
	applymovement LOCALID_AOL_WSP_GIRATINA, AoL_Movement_WarStrike
	call AoL_EventScript_WarShadowForce
	aol_fx_wait
	applymovement LOCALID_AOL_WSP_RAYQUAZA, AoL_Movement_WarKnockedBack
	waitmovement LOCALID_AOL_WSP_RAYQUAZA
	waitmoncry
	playmoncry SPECIES_GROUDON, CRY_MODE_WEAK
	waitmoncry
	return

@ test 105: the second half, after the admins (the war's been raging below meanwhile). Starts at cam (22,7).
AoL_EventScript_WarClash2::
	@ again, harder: GROUDON shakes the whole summit and the camera rides it, then sweeps across to KYOGRE and back
	applymovement LOCALID_AOL_WSP_GROUDON, AoL_Movement_WarLunge
	applymovement LOCALID_AOL_WSP_KYOGRE, AoL_Movement_WarLunge
	applymovement LOCALID_AOL_WSP_RAYQUAZA, AoL_Movement_WarLunge
	waitmovement LOCALID_AOL_WSP_RAYQUAZA
	aol_campan -4, 0, 4
	@ cam (18,7)
	playse SE_M_EARTHQUAKE
	aol_fx_shake 3, 20, 2
	aol_fx_burst 17, 9, 8, -31, 7
	aol_fx_burst 22, 8, 8, -31, 7, 6
	aol_fx_burst 27, 9, 8, -31, 7, 12
	delay 20
	aol_campan 7, 0, 4
	@ cam (25,7)
	aol_fx_stream 27, 12, 8, -44, 27, 9, 8, -58, 1, 28, 16
	delay 10
	aol_campan -3, 0, 4
	@ cam (22,7)
	aol_fx_stream 22, 12, 8, -68, 22, 8, 8, -61, 2, 24, 22
	aol_fx_wait
	@ and the trio answers all at once: the camera pulls back up for it
	aol_campan 0, -1, 2
	@ cam (22,6)
	playmoncry SPECIES_PALKIA, CRY_MODE_ENCOUNTER
	applymovement LOCALID_AOL_WSP_DIALGA, AoL_Movement_WarStrike
	applymovement LOCALID_AOL_WSP_PALKIA, AoL_Movement_WarStrike
	applymovement LOCALID_AOL_WSP_GIRATINA, AoL_Movement_WarStrike
	aol_fx_tint 5, 10, 8, 20, 20
	aol_fx_rings 17, 9, 8, -64, 1, 0, 2, 6, 1, 22
	aol_fx_slash 27, 12, 8, -32, 2
	aol_fx_stream 22, 8, 8, -64, 22, 12, 8, -32, 4, 18, 4
	aol_fx_burst 17, 12, 8, -32, 0, 10
	playse SE_M_HYPER_BEAM
	waitmoncry
	aol_fx_wait
	aol_campan 0, 1, 4
	@ cam (22,7)
	applymovement LOCALID_AOL_WSP_GROUDON, AoL_Movement_WarStaggerUp
	applymovement LOCALID_AOL_WSP_KYOGRE, AoL_Movement_WarStaggerUp
	applymovement LOCALID_AOL_WSP_RAYQUAZA, AoL_Movement_WarStaggerUp
	waitmovement LOCALID_AOL_WSP_RAYQUAZA
	waitse
	playmoncry SPECIES_KYOGRE, CRY_MODE_WEAK
	waitmoncry
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_WEAK
	waitmoncry
	return

@ the trio's answers in the clash: Roar of Time on GROUDON, Spacial Rend on KYOGRE, Shadow Force on RAYQUAZA
AoL_EventScript_WarRoarOfTime::
	aol_fx_tint 1, 8, 10, 30, 20
	playse SE_M_BIND
	aol_fx_rings 17, 9, 8, -64, 1, 0, 3, 7, 1, 26
	aol_fx_scatter 17, 9, 8, -64, 1, 10, 40, 22
	delay 10
	playse SE_M_GUST2
	return

AoL_EventScript_WarSpacialRend::
	aol_fx_tint 0, 8, 8, 24, 20
	aol_fx_slash 27, 12, 8, -32, 3
	delay 24
	return

AoL_EventScript_WarShadowForce::
	aol_fx_tint 3, 9, 8, 30, 20
	aol_fx_scatter 22, 8, 8, -64, 3, 10, 30, 20
	playse SE_M_FAINT_ATTACK
	hideobjectat LOCALID_AOL_WSP_GIRATINA, MAP_SPEAR_PILLAR
	delay 20
	aol_fx_stream 22, 8, 8, -64, 22, 12, 8, -32, 4, 16
	delay 24
	showobjectat LOCALID_AOL_WSP_GIRATINA, MAP_SPEAR_PILLAR
	aol_fx_burst 22, 12, 8, -32, 1
	playse SE_M_PSYBEAM
	return

@ ================================================================ 2. backup arrives, and the war breaks out
@ Test 107: "youve made way too big of a deal out of ash brock and dawn fighting jessie and james.
@ consider jessie and james and meowth small parts in this scene. have ash brock and dawn go fight them while brendan
@ fights his own grunts and lucas fights his own grunts too ... then the war triggers, everyone at the same time goes
@ to fight their grunts and gold waits for the player to move forward ad then it triggers the double battle with gold
@ and the admins."
AoL_EventScript_WarHeroesArrive::
	@ ASH, PIKACHU, DAWN and BROCK run up the stairs behind you
	clearflag FLAG_AOL_HIDE_WAR_HEROES
	aol_pin LOCALID_AOL_WSP_ASH, 23, 30, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_ASH_PIKACHU, 23, 31, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_DAWN, 21, 30, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_BROCK, 21, 31, MOVEMENT_TYPE_FACE_UP
	addobject LOCALID_AOL_WSP_ASH
	addobject LOCALID_AOL_WSP_ASH_PIKACHU
	addobject LOCALID_AOL_WSP_DAWN
	addobject LOCALID_AOL_WSP_BROCK
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_AOL_WSP_GOLD, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_AOL_WSP_BRENDAN, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_AOL_WSP_LUCAS, Common_Movement_WalkInPlaceFasterDown
	aol_campan 2, 3, 4
	@ cam (22,25): you at the top of the screen, the stairs below
	applymovement LOCALID_AOL_WSP_ASH, AoL_Movement_WarArriveUp3
	applymovement LOCALID_AOL_WSP_ASH_PIKACHU, AoL_Movement_WarArriveUp3
	applymovement LOCALID_AOL_WSP_DAWN, AoL_Movement_WarArriveUp3
	applymovement LOCALID_AOL_WSP_BROCK, AoL_Movement_WarArriveUp3
	waitmovement LOCALID_AOL_WSP_ASH
	waitmovement LOCALID_AOL_WSP_BROCK
	@ (they stop on the stairs: REGIGIGAS stands at the top of them)
	aol_pin LOCALID_AOL_WSP_ASH, 23, 27, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_ASH_PIKACHU, 23, 28, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_DAWN, 21, 27, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_BROCK, 21, 28, MOVEMENT_TYPE_FACE_UP
	msgbox AoL_Text_WarHeroesArrive, MSGBOX_DEFAULT
	closemessage
	@ JESSIE, JAMES and MEOWTH, hot on their heels up the mountain: heard from the bottom of the stairs, seen in the quick
	@ look at the fights below (with the grunts' lines, everyone here and TEAM ROCKET all on the screen at once, that's
	@ more sprite palettes than the GBA has)
	applymovement LOCALID_AOL_WSP_ASH, Common_Movement_ExclamationMark
	applymovement LOCALID_AOL_WSP_DAWN, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_WarJessieJames, MSGBOX_DEFAULT
	closemessage
	@ BRENDAN gives everyone a fight
	applymovement LOCALID_AOL_WSP_BRENDAN, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox AoL_Text_War107BrendanOrders, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_STEVEN, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox AoL_Text_WarStevenStays, MSGBOX_DEFAULT
	closemessage
	aol_camreturn 4
	@ cam on you (20,22). The war kicks off: everyone goes for their own fight at once. BRENDAN to the grunts on the
	@ west side, LUCAS and REGIGIGAS to the east, ASH, DAWN and BROCK back down the stairs at TEAM ROCKET.
	setvar VAR_0x8004, 1
	special AoL_TightObjectView
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	applymovement LOCALID_AOL_WSP_GOLD, Common_Movement_FaceUp
	sn_walkto LOCALID_AOL_WSP_BRENDAN, 18, 22, SN_SPEED_FAST, DIR_WEST, 0, 0
	sn_walkto LOCALID_AOL_WSP_LUCAS, 24, 21, SN_SPEED_FAST, DIR_EAST, 0, 1
	applymovement LOCALID_AOL_WSP_REGIGIGAS, AoL_Movement_War107RegiEast
	applymovement LOCALID_AOL_WSP_ASH, AoL_Movement_War107HeroDown
	applymovement LOCALID_AOL_WSP_ASH_PIKACHU, AoL_Movement_War107HeroDown
	applymovement LOCALID_AOL_WSP_DAWN, AoL_Movement_War107HeroDown
	applymovement LOCALID_AOL_WSP_BROCK, AoL_Movement_War107HeroDown
	playse SE_M_EXPLOSION
	aol_fx_burst 17, 21, 8, 0, 3
	aol_fx_burst 22, 20, 8, 0, 3, 6
	aol_fx_burst 27, 21, 8, 0, 3, 12
	aol_fx_shake 3, 14, 2
	delay 14
	@ (under the flash the front lines become the fights: crowd round 2. From here the war goes on all round you on its
	@ own, to the end: src/aol_fx.c, AoLFx_WarAmbientFrame)
	fadescreenswapbuffers FADE_TO_WHITE
	setvar VAR_AOL_WAR_SCENE, 2
	fadescreenswapbuffers FADE_FROM_WHITE
	waitmovement LOCALID_AOL_WSP_BRENDAN
	waitmovement LOCALID_AOL_WSP_LUCAS
	waitmovement LOCALID_AOL_WSP_REGIGIGAS
	waitmovement LOCALID_AOL_WSP_ASH
	waitmovement LOCALID_AOL_WSP_DAWN
	waitmovement LOCALID_AOL_WSP_ASH_PIKACHU
	waitmovement LOCALID_AOL_WSP_BROCK
	aol_fx_wait
	aol_pin LOCALID_AOL_WSP_BRENDAN, 18, 22, MOVEMENT_TYPE_FACE_LEFT
	aol_pin LOCALID_AOL_WSP_LUCAS, 24, 21, MOVEMENT_TYPE_FACE_RIGHT
	aol_pin LOCALID_AOL_WSP_REGIGIGAS, 27, 21, MOVEMENT_TYPE_FACE_RIGHT
	@ down at the stairs (out of sight from here), the crowd's ASH, PIKACHU, DAWN and BROCK take over from the real ones,
	@ fighting the crowd's JESSIE, JAMES and MEOWTH
	removeobject LOCALID_AOL_WSP_ASH
	removeobject LOCALID_AOL_WSP_ASH_PIKACHU
	removeobject LOCALID_AOL_WSP_DAWN
	removeobject LOCALID_AOL_WSP_BROCK
	setflag FLAG_AOL_HIDE_WAR_HEROES
	@ you and GOLD close up where HO-OH stood (BRENDAN went out between you)
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_War107StepRightUp
	applymovement LOCALID_AOL_WSP_GOLD, AoL_Movement_War107StepLeftUp
	waitmovement OBJ_EVENT_ID_PLAYER
	waitmovement LOCALID_AOL_WSP_GOLD
	aol_pin LOCALID_AOL_WSP_GOLD, 23, 22, MOVEMENT_TYPE_FACE_UP
	@ a quick look at each fight. Down the stairs first (behind a fade: on the way down, the fights on both sides and
	@ TEAM ROCKET are all in view at once, and that's more palettes than the GBA has)
	fadescreenswapbuffers FADE_TO_BLACK
	setvar VAR_0x8004, 1
	special AoL_CrowdHold
	aol_campan 1, 7, 8
	@ cam (22,29)
	setvar VAR_0x8004, 0
	special AoL_CrowdHold
	delay 4
	fadescreenswapbuffers FADE_FROM_BLACK
	playmoncry SPECIES_PIKACHU, CRY_MODE_ENCOUNTER
	playse SE_M_THUNDERBOLT2
	aol_fx_sparkles 22, 30, 8, 0, 4, 3, 10, 24, 2
	aol_fx_bolt 22, 31, 8, 0, 0, 48
	waitmoncry
	aol_fx_wait
	delay 30
	@ BRENDAN and SCEPTILE on the west side
	fadescreenswapbuffers FADE_TO_BLACK
	setvar VAR_0x8004, 1
	special AoL_CrowdHold
	aol_campan -7, -7, 8
	@ cam (15,22)
	setvar VAR_0x8004, 0
	special AoL_CrowdHold
	delay 4
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox AoL_Text_War107BrendanSceptile, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_SCEPTILE, CRY_MODE_ENCOUNTER
	aol_fx_slash 13, 20, 8, 0, 3
	delay 10
	aol_fx_burst 13, 20, 8, 0, 0
	aol_fx_burst 12, 19, 8, 0, 0, 8
	waitmoncry
	aol_fx_wait
	delay 20
	@ along to LUCAS and REGIGIGAS on the east side
	aol_campan 13, 0, 4
	@ cam (28,22)
	msgbox AoL_Text_War107LucasRegi, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_REGIGIGAS, CRY_MODE_ENCOUNTER
	aol_fx_charge 28, 22, 8, -16, 20, 2
	aol_fx_wait
	playse SE_M_MEGA_KICK
	aol_fx_burst 30, 21, 8, 0, 3
	aol_fx_burst 31, 23, 8, 0, 2, 6
	aol_fx_shake 2, 12, 2
	waitmoncry
	aol_fx_wait
	delay 20
	aol_camreturn 4
	@ cam back on you (21,22). GOLD waits for you to go first
	setvar VAR_0x8004, 0
	special AoL_TightObjectView
	applymovement LOCALID_AOL_WSP_GOLD, Common_Movement_WalkInPlaceFasterLeft
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_War107GoldWaits, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_GOLD, Common_Movement_FaceUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	setvar VAR_AOL_WAR, 2
	setvar VAR_0x8004, 4
	goto AoL_EventScript_WarBreak

@ test 107: the step forward off the top of the stairs (map.json: row 21, x 21-22, VAR_AOL_WAR 2)
AoL_EventScript_WarBreakGauntlet::
	lockall
	goto_if_unset FLAG_AOL_WAR_IN_BREAK, AoL_EventScript_WarBreakNone
	goto_if_set FLAG_AOL_WAR_GAUNTLET_DONE, AoL_EventScript_WarBreakNone
	call AoL_EventScript_WarBreakEnd
	sn_walkto OBJ_EVENT_ID_PLAYER, 21, 20, SN_SPEED_NORMAL, DIR_NORTH
	sn_walkto LOCALID_AOL_WSP_GOLD, 23, 20, SN_SPEED_NORMAL, DIR_NORTH, 0, 1
	waitmovement OBJ_EVENT_ID_PLAYER
	waitmovement LOCALID_AOL_WSP_GOLD
	aol_pin LOCALID_AOL_WSP_GOLD, 23, 20, MOVEMENT_TYPE_FACE_UP
@ (the whiteout comeback joins here)
AoL_EventScript_WarGauntletAdmins::
	setvar VAR_0x8004, 1
	special AoL_TightObjectView
	@ PROTON and MARS come down off their line to block the lane; the other four wait behind with MAXIE and ARCHIE (out
	@ of sight from here) and jump in during the battle as before
	clearflag FLAG_AOL_HIDE_WAR_GAUNTLET
	aol_pin LOCALID_AOL_WSP_PROTON, 19, 16, MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_MARS, 23, 16, MOVEMENT_TYPE_FACE_DOWN
	addobject LOCALID_AOL_WSP_PROTON
	addobject LOCALID_AOL_WSP_MARS
	applymovement LOCALID_AOL_WSP_PROTON, AoL_Movement_War107ProtonBlocks
	applymovement LOCALID_AOL_WSP_MARS, AoL_Movement_War107MarsBlocks
	waitmovement LOCALID_AOL_WSP_PROTON
	waitmovement LOCALID_AOL_WSP_MARS
	aol_pin LOCALID_AOL_WSP_PROTON, 21, 18, MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_MARS, 23, 18, MOVEMENT_TYPE_FACE_DOWN
	msgbox AoL_Text_WarAdminsBlock, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_GOLD, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox AoL_Text_WarGoldReady, MSGBOX_DEFAULT
	closemessage
	@ HO-OH answers from the sky: it fights on GOLD's team in this battle (and comes out without a ball)
	playmoncry SPECIES_HO_OH, CRY_MODE_ENCOUNTER
	aol_fx_sparkles 23, 20, 8, -40, 2, 1, 24, 30, 3
	waitmoncry
	aol_fx_wait
	applymovement LOCALID_AOL_WSP_GOLD, Common_Movement_FaceUp
	waitmovement 0
AoL_EventScript_WarGauntletBattle::
	setvar VAR_AOL_WAR_SCENE, 3
	@ test 105: with REGIGIGAS and GOLD here too, everyone in the engine's range down here (MAXIE, ARCHIE, GIOVANNI and
	@ MEWTWO, off the top of the screen, included) needed 17 palettes when the battle ended, and BRENDAN and LUCAS came
	@ back in someone else's colours. Only who's on the screen comes back; the rest join as the camera goes up to them.
	setvar VAR_0x8004, 1
	special AoL_TightObjectView
	special AoL_GauntletStart
	aol_war_tag MULTI_BATTLE_2_VS_2, TRAINER_JOHTO_AOL_WAR_PROTON, AoL_Text_WarProtonDefeat, TRAINER_JOHTO_AOL_WAR_MARS, AoL_Text_WarMarsDefeat, PARTNER_AOL_GOLD_WAR
	special AoL_GauntletEnd
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, AoL_EventScript_WarWhiteOut
	setflag FLAG_AOL_WAR_GAUNTLET_DONE
	@ beaten, they fall back: PROTON off to the left, MARS to the right (the other four went with the battle)
	msgbox AoL_Text_WarAdminsFallBack, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_PROTON, AoL_Movement_War107ProtonOut
	applymovement LOCALID_AOL_WSP_MARS, AoL_Movement_War107MarsOut
	waitmovement LOCALID_AOL_WSP_PROTON
	waitmovement LOCALID_AOL_WSP_MARS
	removeobject LOCALID_AOL_WSP_PROTON
	removeobject LOCALID_AOL_WSP_MARS
	setflag FLAG_AOL_HIDE_WAR_GAUNTLET
	setflag FLAG_AOL_HIDE_WAR_ARCHER
	@ BROCK, the war's nurse, comes up from the stairs
	setvar VAR_0x8004, 0
	call AoL_EventScript_WarBrockComes
	@ test 103: "make it optional if brock heals you. make him ask if you want it"
	msgbox AoL_Text_WarBrockHealGold, MSGBOX_YESNO
	closemessage
	call_if_eq VAR_RESULT, NO, AoL_EventScript_WarBrockNoGold
	call_if_eq VAR_RESULT, YES, AoL_EventScript_WarBrockYesGold
	setvar VAR_0x8004, 0
	call AoL_EventScript_WarBrockGoes
	@ GOLD goes to help LUCAS on the east side (the crowd's GOLD takes over there from round 3)
	applymovement LOCALID_AOL_WSP_GOLD, Common_Movement_FaceLeft
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_WarGoldStepsAside, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_AOL_WSP_GOLD, 24, 22, SN_SPEED_FAST, DIR_EAST, 0, 1
	waitmovement LOCALID_AOL_WSP_GOLD
	removeobject LOCALID_AOL_WSP_GOLD
	setflag FLAG_AOL_HIDE_WAR_GOLD
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	goto AoL_EventScript_WarMewtwoStrikes

@ the admins in their line on row 16
@ BROCK breaks off his fight at the bottom of the stairs (test 107: with ASH and DAWN against TEAM ROCKET) and comes up
@ to you. His crowd stand-in steps aside while he's here (FLAG_TEMP_1, src/data/aol_crowds.h).
@ VAR_0x8004 = which visit: 0 after the admins (you at (21,20)), 1 after MAXIE and ARCHIE (you at (23,16)), 2 after
@ CYRUS (you at (23,13)). He stops just below you.
AoL_EventScript_WarBrockComes::
	setflag FLAG_TEMP_1
	aol_pin LOCALID_AOL_WSP_BROCK, 20, 30, MOVEMENT_TYPE_FACE_UP
	addobject LOCALID_AOL_WSP_BROCK
	call_if_eq VAR_0x8004, 0, AoL_EventScript_WarBrockTo0
	call_if_eq VAR_0x8004, 1, AoL_EventScript_WarBrockTo1
	call_if_eq VAR_0x8004, 2, AoL_EventScript_WarBrockTo2
	waitmovement LOCALID_AOL_WSP_BROCK
	return

AoL_EventScript_WarBrockGoes::
	sn_walkto LOCALID_AOL_WSP_BROCK, 20, 30, SN_SPEED_FAST, DIR_SOUTH, 0, 3
	waitmovement LOCALID_AOL_WSP_BROCK
	removeobject LOCALID_AOL_WSP_BROCK
	clearflag FLAG_TEMP_1
	return

@ BROCK asks before he heals you (test 103). NO is checked first: its message leaves VAR_RESULT alone, so YES can't run too.
AoL_EventScript_WarBrockYesGold::
	aol_fx_sparkles 21, 20, 8, 0, 2, 2, 10, 50, 3
	aol_fx_sparkles 23, 20, 8, 0, 2, 2, 10, 50, 3
	call AoL_EventScript_WarHeal
	msgbox AoL_Text_WarBrockBackGold, MSGBOX_DEFAULT
	closemessage
	return
AoL_EventScript_WarBrockNoGold::
	msgbox AoL_Text_WarBrockNoGold, MSGBOX_DEFAULT
	closemessage
	return
AoL_EventScript_WarBrockYes::
	aol_fx_sparkles 23, 16, 8, 0, 2, 2, 10, 50, 3
	call AoL_EventScript_WarHeal
	msgbox AoL_Text_WarBrockBack, MSGBOX_DEFAULT
	closemessage
	return
AoL_EventScript_WarBrockNo::
	msgbox AoL_Text_WarBrockNo, MSGBOX_DEFAULT
	closemessage
	return
AoL_EventScript_WarBrockYesLucas::
	aol_fx_sparkles 23, 13, 8, 0, 2, 2, 10, 50, 3
	aol_fx_sparkles 21, 13, 8, 0, 2, 2, 10, 50, 3
	call AoL_EventScript_WarHeal
	return
AoL_EventScript_WarBrockNoLucas::
	msgbox AoL_Text_WarBrockNoLucas, MSGBOX_DEFAULT
	closemessage
	return

AoL_EventScript_WarBrockTo0::
	sn_walkto LOCALID_AOL_WSP_BROCK, 21, 21, SN_SPEED_FAST, DIR_NORTH, 0, 3
	return
AoL_EventScript_WarBrockTo1::
	sn_walkto LOCALID_AOL_WSP_BROCK, 23, 17, SN_SPEED_FAST, DIR_NORTH, 0, 3
	return
AoL_EventScript_WarBrockTo2::
	sn_walkto LOCALID_AOL_WSP_BROCK, 23, 14, SN_SPEED_FAST, DIR_NORTH, 0, 3
	return

@ ================================================================ 2b. MEWTWO's strike (test 105: after the admins)
@ The war's raging below. The trio and the titans are still at it up top when the camera goes back up; then MAXIE and
@ ARCHIE panic, MEWTWO goes round the back, STEVEN finds his way through, and the trio are taken.
AoL_EventScript_WarMewtwoStrikes::
	@ test 107: the trio and the titans' fight is scripted from here (WarClash2): the war all round you leaves them be
	setvar VAR_0x8004, 2
	special AoL_WarAmbient
	aol_campan 1, -13, 8
	@ cam (22,7)
	setvar VAR_0x8004, 0
	special AoL_TightObjectView
	call AoL_EventScript_WarClash2
	@ MAXIE and ARCHIE lose their nerve
	aol_campan 0, 4, 2
	@ cam (22,11)
	applymovement LOCALID_AOL_WSP_MAXIE, AoL_Movement_WarPanic
	applymovement LOCALID_AOL_WSP_ARCHIE, AoL_Movement_WarPanic
	waitmovement LOCALID_AOL_WSP_ARCHIE
	aol_pin LOCALID_AOL_WSP_MAXIE, 17, 14, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_ARCHIE, 27, 14, MOVEMENT_TYPE_FACE_UP
	msgbox AoL_Text_WarMaxieArchiePanic, MSGBOX_DEFAULT
	closemessage
	@ GIOVANNI sends MEWTWO round the back
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox AoL_Text_WarGiovanniMewtwo, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_MEWTWO, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	aol_fx_converge 20, 13, 8, 0, 0, 8, 28, 14
	aol_fx_rings 20, 13, 8, 0, 0, 1, 1, 8, 0, 14
	playse SE_M_TELEPORT
	delay 14
	fadescreenswapbuffers FADE_TO_WHITE
	setobjectxy LOCALID_AOL_WSP_MEWTWO, 14, 6
	aol_pin LOCALID_AOL_WSP_MEWTWO, 14, 6, MOVEMENT_TYPE_FACE_RIGHT
	turnobject LOCALID_AOL_WSP_MEWTWO, DIR_EAST
	fadescreenswapbuffers FADE_FROM_WHITE
	waitse
	aol_fx_wait
	aol_campan -4, -3, 2
	@ cam (18,8)
	aol_fx_rings 14, 6, 8, 0, 0, 0, 2, 8, 0, 18
	aol_fx_scatter 14, 6, 8, 0, 0, 8, 24, 16
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	waitmoncry
	@ behind the trio, it starts gathering a Psychic big enough for all three
	aol_fx_charge 14, 6, 8, 0
	delay 40
	@ STEVEN has seen it from the bottom of the plaza. The camera drops all the way back down to him.
	aol_campan 1, 14, 8
	@ cam (19,22)
	msgbox AoL_Text_WarStevenSeesIt, MSGBOX_DEFAULT
	closemessage
	msgbox AoL_Text_WarBrendanWait, MSGBOX_DEFAULT
	closemessage
	@ test 105 ( (design note)
	@ of people"): the mob's broken and fighting out on the flanks, so he goes straight up the open middle-west of the
	@ plaza, and the camera goes with him
	applymovement LOCALID_AOL_WSP_STEVEN, AoL_Movement_WarStevenRuns105
	delay 24
	aol_campan -4, 0, 2
	@ cam (15,22)
	aol_campan 0, -6, 2
	@ cam (15,16)
	aol_campan 0, -6, 2
	@ cam (15,10): MEWTWO at the top of the screen, STEVEN at the bottom, above the text box
	waitmovement LOCALID_AOL_WSP_STEVEN
	aol_pin LOCALID_AOL_WSP_STEVEN, 12, 12, MOVEMENT_TYPE_FACE_UP
	@ and sends METAGROSS out beside him
	msgbox AoL_Text_WarStevenMetagross, MSGBOX_DEFAULT
	closemessage
	playse SE_BALL_OPEN
	aol_fx_burst 11, 10, 8, -16, 0
	clearflag FLAG_AOL_HIDE_WAR_METAGROSS
	aol_pin LOCALID_AOL_WSP_METAGROSS, 11, 10, MOVEMENT_TYPE_FACE_UP
	addobject LOCALID_AOL_WSP_METAGROSS
	waitse
	playmoncry SPECIES_METAGROSS, CRY_MODE_ENCOUNTER
	waitmoncry
	aol_fx_wait
	msgbox AoL_Text_WarStevenBlocks, MSGBOX_DEFAULT
	closemessage
	@ MEWTWO breaks off, turns on him and throws a Shadow Ball; he runs straight into it
	aol_fx_stop
	applymovement LOCALID_AOL_WSP_MEWTWO, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	aol_fx_shadowball 14, 6, 8, 8, 12, 11, 8, 2, 30, 16
	delay 29
	applymovement LOCALID_AOL_WSP_STEVEN, AoL_Movement_WarStevenCharges
	delay 17
	waitmovement LOCALID_AOL_WSP_STEVEN
	removeobject LOCALID_AOL_WSP_STEVEN
	setflag FLAG_AOL_HIDE_WAR_SP_ASH
	clearflag FLAG_AOL_HIDE_WAR_DYING
	addobject LOCALID_AOL_WSP_STEVEN_DYING
	aol_fx_wait
	playmoncry SPECIES_METAGROSS, CRY_MODE_ENCOUNTER
	applymovement LOCALID_AOL_WSP_METAGROSS, AoL_Movement_WarStaggerDown
	waitmovement 0
	waitmoncry
	delay 20
	@ and turns back to finish what it came for
	aol_campan 5, -2, 2
	@ cam (20,8)
	applymovement LOCALID_AOL_WSP_MEWTWO, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	playmoncry SPECIES_MEWTWO, CRY_MODE_ROAR_1
	aol_fx_charge 14, 6, 8, 0, 30, 0
	aol_fx_tint 0, 11, 24, 50, 30
	waitmoncry
	aol_fx_wait
	aol_fx_psychic 14, 6, 16, 0, 17, 9, 8, -64, 0
	aol_fx_psychic 14, 6, 16, 0, 22, 8, 8, -64, 6
	aol_fx_psychic 14, 6, 16, 0, 27, 9, 8, -64, 12
	delay 18
	playse SE_M_PSYBEAM2
	aol_fx_shake 3, 16, 2
	applymovement LOCALID_AOL_WSP_DIALGA, AoL_Movement_WarStagger
	applymovement LOCALID_AOL_WSP_GIRATINA, AoL_Movement_WarStagger
	applymovement LOCALID_AOL_WSP_PALKIA, AoL_Movement_WarStagger
	waitmovement LOCALID_AOL_WSP_PALKIA
	aol_fx_wait
	waitse
	playmoncry SPECIES_DIALGA, CRY_MODE_WEAK
	waitmoncry
	playmoncry SPECIES_GIRATINA_ORIGIN, CRY_MODE_WEAK
	waitmoncry
	playmoncry SPECIES_PALKIA, CRY_MODE_WEAK
	waitmoncry
	@ the three are left dazed, stars round their heads, until the MASTER BALLS take them
	playse SE_M_DIZZY_PUNCH
	aol_fx_dizzy 17, 9, 8, -103, LOCALID_AOL_WSP_DIALGA
	aol_fx_dizzy 22, 8, 8, -94, LOCALID_AOL_WSP_GIRATINA
	aol_fx_dizzy 27, 9, 8, -86, LOCALID_AOL_WSP_PALKIA
	delay 40
	@ MEWTWO is gone again, back at GIOVANNI's side
	aol_fx_converge 14, 6, 8, 0, 0, 8, 28, 14
	aol_fx_rings 14, 6, 8, 0, 0, 1, 1, 8, 0, 14
	playse SE_M_TELEPORT
	delay 14
	fadescreenswapbuffers FADE_TO_WHITE
	setobjectxy LOCALID_AOL_WSP_MEWTWO, 20, 13
	aol_pin LOCALID_AOL_WSP_MEWTWO, 20, 13, MOVEMENT_TYPE_FACE_DOWN
	turnobject LOCALID_AOL_WSP_MEWTWO, DIR_SOUTH
	fadescreenswapbuffers FADE_FROM_WHITE
	waitse
	aol_fx_wait
	@ GIOVANNI calls the titans back. CYRUS takes DIALGA and PALKIA; GIRATINA GIOVANNI takes himself (the author:
	@ "I want Giovanni to be the one that master balls and catches giratina which is why giratina is a part of his team")
	aol_campan 2, 3, 2
	@ cam (22,11)
	msgbox AoL_Text_WarGiovanniBalls, MSGBOX_DEFAULT
	closemessage
	playse SE_BALL_OPEN
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_WSP_GROUDON
	removeobject LOCALID_AOL_WSP_KYOGRE
	removeobject LOCALID_AOL_WSP_RAYQUAZA
	setflag FLAG_AOL_HIDE_WAR_TITANS
	fadescreenswapbuffers FADE_FROM_WHITE
	waitse
	msgbox AoL_Text_WarCyrusAtOnce, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_AOL_WSP_CYRUS, 22, 11, SN_SPEED_FAST, DIR_NORTH, 0, 1
	waitmovement LOCALID_AOL_WSP_CYRUS
	aol_pin LOCALID_AOL_WSP_CYRUS, 22, 11, MOVEMENT_TYPE_FACE_UP
	aol_campan 0, -2, 2
	@ cam (22,9)
	applymovement LOCALID_AOL_WSP_CYRUS, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	aol_fx_ball 22, 11, 8, 0, 17, 9, 8, -64, 0, AOL_BALL_MASTER
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_WSP_DIALGA
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_ballcatch 26
	aol_fx_wait
	applymovement LOCALID_AOL_WSP_CYRUS, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	aol_fx_ball 22, 11, 8, 0, 27, 9, 8, -64, 0, AOL_BALL_MASTER
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_WSP_PALKIA
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_ballcatch 26
	aol_fx_wait
	applymovement LOCALID_AOL_WSP_CYRUS, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox AoL_Text_WarCyrusTwo, MSGBOX_DEFAULT
	closemessage
	@ GIOVANNI's own MASTER BALL for GIRATINA
	aol_campan 0, 2, 2
	@ cam (22,11)
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AoL_Text_WarGiovanniGiratina, MSGBOX_DEFAULT
	closemessage
	aol_campan 0, -3, 2
	@ cam (22,8)
	aol_fx_ball 21, 13, 8, 0, 22, 8, 8, -64, 0, AOL_BALL_MASTER
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_WSP_GIRATINA
	setflag FLAG_AOL_HIDE_WAR_TRIO
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_ballcatch 26
	aol_fx_wait
	msgbox AoL_Text_WarGiovanniGiratina2, MSGBOX_DEFAULT
	closemessage
	aol_campan 0, 3, 2
	@ cam (22,11)
	@ and the lines close up again: GIOVANNI and MEWTWO take the top by the altar, CYRUS stands below them, MAXIE and
	@ ARCHIE below him
	applymovement LOCALID_AOL_WSP_GIOVANNI, AoL_Movement_WarGiovanniToTop
	applymovement LOCALID_AOL_WSP_MEWTWO, AoL_Movement_WarMewtwoToTop
	applymovement LOCALID_AOL_WSP_CYRUS, AoL_Movement_WarCyrusToLine
	applymovement LOCALID_AOL_WSP_MAXIE, AoL_Movement_WarMaxieToLine
	applymovement LOCALID_AOL_WSP_ARCHIE, AoL_Movement_WarArchieToLine
	waitmovement LOCALID_AOL_WSP_GIOVANNI
	waitmovement LOCALID_AOL_WSP_CYRUS
	waitmovement LOCALID_AOL_WSP_MAXIE
	waitmovement LOCALID_AOL_WSP_ARCHIE
	waitmovement LOCALID_AOL_WSP_MEWTWO
	call AoL_EventScript_WarPinLines
	@ STEVEN: his last words, with only METAGROSS beside him
	aol_campan -7, 0, 2
	@ cam (15,11)
	delay 30
	playmoncry SPECIES_METAGROSS, CRY_MODE_WEAK
	waitmoncry
	msgbox AoL_Text_WarStevenLast, MSGBOX_DEFAULT
	closemessage
	delay 40
	@ he's gone
	removeobject LOCALID_AOL_WSP_STEVEN_DYING
	setflag FLAG_AOL_HIDE_WAR_DYING
	clearflag FLAG_AOL_HIDE_WAR_FALLEN
	addobject LOCALID_AOL_WSP_STEVEN_FALLEN
	delay 50
	@ BRENDAN, down by the admins' lane, sees it
	aol_campan 5, 10, 8
	@ cam (20,21)
	applymovement LOCALID_AOL_WSP_BRENDAN, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_WarBrendanNooo, MSGBOX_DEFAULT
	closemessage
	@ test 107: BRENDAN breaks off his fight on the west side; LUCAS runs over from the east to hold him back
	applymovement LOCALID_AOL_WSP_BRENDAN, AoL_Movement_WarBrendanLunges
	waitmovement 0
	sn_walkto LOCALID_AOL_WSP_LUCAS, 19, 21, SN_SPEED_FAST, DIR_WEST, 0, 1
	waitmovement LOCALID_AOL_WSP_LUCAS
	msgbox AoL_Text_WarLucasHolds, MSGBOX_DEFAULT
	closemessage
	delay 30
	sn_walkto LOCALID_AOL_WSP_LUCAS, 24, 21, SN_SPEED_FAST, DIR_EAST, 0, 1
	aol_move LOCALID_AOL_WSP_BRENDAN, AoL_Movement_War107BrendanBack
	waitmovement LOCALID_AOL_WSP_LUCAS
	aol_pin LOCALID_AOL_WSP_BRENDAN, 18, 22, MOVEMENT_TYPE_FACE_LEFT
	aol_pin LOCALID_AOL_WSP_LUCAS, 24, 21, MOVEMENT_TYPE_FACE_RIGHT
	@ GIOVANNI looks down on all of it (the author: framed two rows lower than before, so MAXIE and ARCHIE
	@ below CYRUS aren't hidden behind the text box while he talks)
	aol_campan 1, -8, 4
	@ cam (21,13)
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox AoL_Text_WarGiovanniWins, MSGBOX_DEFAULT
	closemessage
	delay 20
	aol_camreturn 8
	@ cam back on you (21,20). BRENDAN goes up to MAXIE and ARCHIE; LUCAS and REGIGIGAS come up behind.
	@ test 106: and you're let go, to walk up to them yourself (see AoL_EventScript_WarBreak below)
	applymovement LOCALID_AOL_WSP_BRENDAN, Common_Movement_WalkInPlaceFasterRight
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_WarBrendanBreak, MSGBOX_DEFAULT
	closemessage
	@ test 107: they leave their fights to SCEPTILE and REGIGIGAS (and GOLD, on the east side)
	sn_walkto LOCALID_AOL_WSP_BRENDAN, 21, 16, SN_SPEED_NORMAL, DIR_NORTH, 0, 1
	sn_walkto LOCALID_AOL_WSP_LUCAS, 24, 17, SN_SPEED_NORMAL, DIR_NORTH, 0, 2
	waitmovement LOCALID_AOL_WSP_BRENDAN
	waitmovement LOCALID_AOL_WSP_LUCAS
	aol_pin LOCALID_AOL_WSP_BRENDAN, 21, 16, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_LUCAS, 24, 17, MOVEMENT_TYPE_FACE_UP
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	setvar VAR_0x8004, 1
	goto AoL_EventScript_WarBreak

@ test 106: between battles. The pen goes up (AoL_WarPen, src/aol_war.c), the camera's yours again and the script
@ ends: you can use the menu (bag, team order, save) and walk up to the next fight. Its coord events take the pen
@ down and carry on. A save made here loads into the same spot: the map setup for the stage is this exact state, and
@ SpearPillar's ON_LOAD puts the pen back up (FLAG_AOL_WAR_IN_BREAK).
AoL_EventScript_WarBreak::
	aol_camreturn 4
	setvar VAR_0x8005, 0
	copyvar VAR_0x8006, VAR_0x8004
	setvar VAR_0x8004, 0
	special AoL_WarAmbient
	copyvar VAR_0x8004, VAR_0x8006
	setflag FLAG_AOL_WAR_IN_BREAK
	setvar VAR_0x8005, 0
	special AoL_WarPen
	releaseall
	end

AoL_EventScript_WarBreakEnd::
	clearflag FLAG_AOL_WAR_IN_BREAK
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 0
	special AoL_WarPen
	return

@ SpearPillar ON_LOAD (a save made between battles, or coming back to the map in the middle of one)
AoL_EventScript_WarPenOnLoad::
	goto_if_unset FLAG_AOL_WAR_IN_BREAK, Common_EventScript_NopReturn
	setvar VAR_0x8004, 0
	call_if_eq VAR_AOL_WAR, 2, AoL_EventScript_WarPenSet1
	call_if_unset FLAG_AOL_WAR_GAUNTLET_DONE, AoL_EventScript_WarPenSet4
	call_if_eq VAR_AOL_WAR, 3, AoL_EventScript_WarPenSet2
	call_if_eq VAR_AOL_WAR, 4, AoL_EventScript_WarPenSet3
	setvar VAR_0x8005, 1
	special AoL_WarPen
	return

AoL_EventScript_WarPenSet1::
	setvar VAR_0x8004, 1
	return
AoL_EventScript_WarPenSet2::
	setvar VAR_0x8004, 2
	return
AoL_EventScript_WarPenSet3::
	setvar VAR_0x8004, 3
	return
AoL_EventScript_WarPenSet4::
	goto_if_ne VAR_AOL_WAR, 2, Common_EventScript_NopReturn
	setvar VAR_0x8004, 4
	return

@ the pens' front rows (map.json coord events)
AoL_EventScript_WarBreakMaxieArchie::
	lockall
	goto_if_unset FLAG_AOL_WAR_IN_BREAK, AoL_EventScript_WarBreakNone
	call AoL_EventScript_WarBreakEnd
	sn_walkto OBJ_EVENT_ID_PLAYER, 23, 16, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement OBJ_EVENT_ID_PLAYER
	goto AoL_EventScript_WarBrendanTag

AoL_EventScript_WarBreakCyrus::
	lockall
	goto_if_unset FLAG_AOL_WAR_IN_BREAK, AoL_EventScript_WarBreakNone
	call AoL_EventScript_WarBreakEnd
	sn_walkto OBJ_EVENT_ID_PLAYER, 23, 13, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement OBJ_EVENT_ID_PLAYER
	goto AoL_EventScript_WarCyrusBattle

AoL_EventScript_WarBreakGiovanni::
	lockall
	goto_if_unset FLAG_AOL_WAR_IN_BREAK, AoL_EventScript_WarBreakNone
	call AoL_EventScript_WarBreakEnd
	sn_walkto OBJ_EVENT_ID_PLAYER, 23, 12, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement OBJ_EVENT_ID_PLAYER
	goto AoL_EventScript_WarRedTagParty

AoL_EventScript_WarBreakNone::
	releaseall
	end

@ ================================================================ 3. BRENDAN and you v MAXIE and ARCHIE
AoL_EventScript_WarBrendanTag::
	applymovement LOCALID_AOL_WSP_BRENDAN, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox AoL_Text_WarBrendanUp, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_BRENDAN, Common_Movement_FaceUp
	waitmovement 0
	@ MAXIE and ARCHIE step down out of their line to meet you
	applymovement LOCALID_AOL_WSP_MAXIE, AoL_Movement_WarMaxieSteps
	applymovement LOCALID_AOL_WSP_ARCHIE, AoL_Movement_WarArchieSteps
	waitmovement LOCALID_AOL_WSP_MAXIE
	waitmovement LOCALID_AOL_WSP_ARCHIE
	aol_pin LOCALID_AOL_WSP_MAXIE, 21, 15, MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_ARCHIE, 23, 15, MOVEMENT_TYPE_FACE_DOWN
	msgbox AoL_Text_WarMaxieArchie, MSGBOX_DEFAULT
	closemessage
	msgbox AoL_Text_WarBrendanThree, MSGBOX_DEFAULT
	closemessage
@ test 101: six each
AoL_EventScript_WarBrendanParty::
AoL_EventScript_WarBrendanBattle::
	aol_war_tag MULTI_BATTLE_2_VS_2, TRAINER_JOHTO_AOL_WAR_MAXIE, AoL_Text_WarMaxieDefeat, TRAINER_JOHTO_AOL_WAR_ARCHIE, AoL_Text_WarArchieDefeat, PARTNER_AOL_BRENDAN_WAR
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, AoL_EventScript_WarWhiteOut
	setvar VAR_AOL_WAR, 3
	msgbox AoL_Text_WarMaxieArchieAfter, MSGBOX_DEFAULT
	closemessage
	@ they back off to their places and stay there
	applymovement LOCALID_AOL_WSP_MAXIE, AoL_Movement_WarMaxieBack
	applymovement LOCALID_AOL_WSP_ARCHIE, AoL_Movement_WarArchieBack
	waitmovement LOCALID_AOL_WSP_MAXIE
	waitmovement LOCALID_AOL_WSP_ARCHIE
	aol_pin LOCALID_AOL_WSP_MAXIE, 20, 14, MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_ARCHIE, 24, 14, MOVEMENT_TYPE_FACE_DOWN
	msgbox AoL_Text_WarBrendanAfter, MSGBOX_DEFAULT
	closemessage
	@ BROCK again
	setvar VAR_0x8004, 1
	call AoL_EventScript_WarBrockComes
	msgbox AoL_Text_WarBrockHeal, MSGBOX_YESNO
	closemessage
	call_if_eq VAR_RESULT, NO, AoL_EventScript_WarBrockNo
	call_if_eq VAR_RESULT, YES, AoL_EventScript_WarBrockYes
	setvar VAR_0x8004, 1
	call AoL_EventScript_WarBrockGoes
	goto AoL_EventScript_WarCyrus

AoL_EventScript_WarWhiteOut::
	setvar VAR_0x8004, 0
	special AoL_TightObjectView
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate
	end

@ ================================================================ 4. LUCAS and you v CYRUS, then ARCEUS
@ test 101: a double battle, the player and LUCAS v CYRUS, who has DIALGA and PALKIA on his team.
AoL_EventScript_WarCyrus::
	applymovement LOCALID_AOL_WSP_LUCAS, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox AoL_Text_WarLucasCyrus, MSGBOX_DEFAULT
	closemessage
	@ test 106: LUCAS and REGIGIGAS go up to CYRUS; you're let go at (23,16) and walk up to (23,13) yourself
	applymovement LOCALID_AOL_WSP_LUCAS, AoL_Movement_WarLucasToCyrus
	sn_walkto LOCALID_AOL_WSP_REGIGIGAS, 17, 13, SN_SPEED_NORMAL, DIR_NORTH, 0, 3
	waitmovement LOCALID_AOL_WSP_LUCAS
	waitmovement LOCALID_AOL_WSP_REGIGIGAS
	aol_pin LOCALID_AOL_WSP_LUCAS, 21, 13, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_REGIGIGAS, 17, 13, MOVEMENT_TYPE_FACE_UP
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	setvar VAR_0x8004, 2
	goto AoL_EventScript_WarBreak

AoL_EventScript_WarCyrusBattle::
	msgbox AoL_Text_WarCyrus1, MSGBOX_DEFAULT
	closemessage
	aol_war_tag MULTI_BATTLE_2_VS_1, TRAINER_JOHTO_AOL_WAR_CYRUS, AoL_Text_WarCyrusDefeat, TRAINER_NONE, NULL, PARTNER_AOL_LUCAS_WAR
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, AoL_EventScript_WarWhiteOut
	setvar VAR_AOL_WAR, 4
	msgbox AoL_Text_WarCyrus2, MSGBOX_DEFAULT
	closemessage
	@ ( (design note) It
	@ stays at his side and goes with him to the west flank.)
	@ BROCK again
	setvar VAR_0x8004, 2
	call AoL_EventScript_WarBrockComes
	msgbox AoL_Text_WarBrockHealLucas, MSGBOX_YESNO
	closemessage
	call_if_eq VAR_RESULT, NO, AoL_EventScript_WarBrockNoLucas
	call_if_eq VAR_RESULT, YES, AoL_EventScript_WarBrockYesLucas
	setvar VAR_0x8004, 2
	call AoL_EventScript_WarBrockGoes
	@ LUCAS goes to help on the west flank (crowd round 4)
	applymovement LOCALID_AOL_WSP_LUCAS, Common_Movement_FaceRight
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_WarLucasAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_REGIGIGAS, AoL_Movement_WarRegiToFlank
	applymovement LOCALID_AOL_WSP_LUCAS, AoL_Movement_WarLucasToFlank
	waitmovement LOCALID_AOL_WSP_LUCAS
	waitmovement LOCALID_AOL_WSP_REGIGIGAS
	removeobject LOCALID_AOL_WSP_LUCAS
	removeobject LOCALID_AOL_WSP_REGIGIGAS
	setflag FLAG_AOL_HIDE_WAR_REGIGIGAS
	setflag FLAG_AOL_HIDE_WAR_SP_LEDGES
	setvar VAR_AOL_WAR_SCENE, 4
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	@ GIOVANNI has waited long enough
	aol_campan 0, -2, 2
	@ cam (23,11)
	msgbox AoL_Text_WarGiovanniCallIt, MSGBOX_DEFAULT
	closemessage
	aol_move LOCALID_AOL_WSP_CYRUS, AoL_Movement_WarUp2
	aol_pin LOCALID_AOL_WSP_CYRUS, 22, 10, MOVEMENT_TYPE_FACE_UP
	aol_campan -1, -3, 2
	@ cam (22,8)
	msgbox AoL_Text_WarCyrusArceus, MSGBOX_DEFAULT
	closemessage
	@ the eighteen PLATES (test 137: with the Blank Plate), laid out round the altar
	call AoL_EventScript_WarPlatesLayOut
	delay 20
	@ and the AZURE FLUTE to call it. Test 104: the
	@ real DPPt tune from his MIDI pack, played to the end (include/constants/aol_war.h).
	msgbox AoL_Text_WarCyrusFlute, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_AOL_AZURE_FLUTE, FALSE
	aol_fx_sparkles 22, 10, 8, -12, 1, 2, 12, AOL_AZURE_FLUTE_FRAMES, 5
	delay 60
	aol_fx_tint 2, 6, 60, 200, 40
	aol_fx_sparkles 22, 4, 8, 0, 2, 1, 64, 0, 3
	delay (AOL_AZURE_FLUTE_FRAMES - 60)
	call AoL_EventScript_WarQuake
	aol_campan 0, -3, 2
	@ cam (22,5)
	@ ARCEUS: light falls like snow and it comes down a column of light into the ring. Its music starts the moment it
	@ appears and plays until it's gone, battles aside (savebgm keeps it after a battle)
	playse SE_M_MORNING_SUN
	aol_fx_beam 22, 7, 8, 8, 2, 190, 144
	delay 30
	fadescreenswapbuffers FADE_TO_WHITE
	clearflag FLAG_AOL_HIDE_WAR_ARCEUS
	aol_pin LOCALID_AOL_WSP_ARCEUS, 22, 2, MOVEMENT_TYPE_FACE_DOWN
	addobject LOCALID_AOL_WSP_ARCEUS
	playbgm MUS_AOL_ARCEUS, FALSE
	savebgm MUS_AOL_ARCEUS
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_move LOCALID_AOL_WSP_ARCEUS, AoL_Movement_WarArceusDescends
	aol_pin LOCALID_AOL_WSP_ARCEUS, 22, 7, MOVEMENT_TYPE_FACE_DOWN
	aol_fx_stop
	playse SE_M_STRENGTH
	aol_fx_rings 22, 7, 8, -4, 2, 0, 2, 10, 1, 26
	aol_fx_scatter 22, 7, 8, -16, 2, 12, 40, 24
	aol_fx_burst 22, 7, 8, 6, 7
	aol_fx_shake 2, 12, 3
	playmoncry SPECIES_ARCEUS, CRY_MODE_ENCOUNTER
	waitmoncry
	aol_fx_wait
	delay 12
	@ Its grand entrance: "maybe all the plates should be laying sideways and when he arrives they
	@ stand up like they are now and come around him. each type he changes into the plate of that typing should glow."
	@ The PLATES CYRUS laid flat stand up one by one and sweep in to circle ARCEUS (src/aol_plates.c); it flashes
	@ through every type, that type's PLATE glowing as it goes, and back to Normal; then they return to the ring and
	@ stand round the altar.
	special AoL_PlatesSpawn
	call AoL_EventScript_WarPlatesNone
	special DrawWholeMapView
	special AoL_PlatesRise
	waitstate
	aol_fx_sparkles 22, 7, 8, -16, 2, 0, 18, 380, 3
	setvar VAR_0x8004, LOCALID_AOL_WSP_ARCEUS
	setvar VAR_0x8005, 20
	special AoL_ArceusTypeFlash
	waitstate
	playmoncry SPECIES_ARCEUS, CRY_MODE_ENCOUNTER
	aol_fx_rings 22, 7, 8, -16, 2, 0, 3, 8, 0, 0
	waitmoncry
	@ (design note)
	@ him". They do, round whichever ARCEUS is there, back in the circle after every battle and cutaway
	@ (SpearPillar ON_RESUME), and they rise away with it at the end.
	setflag FLAG_AOL_PLATES_CIRCLING
	aol_fx_wait
	delay 10
	aol_campan 0, 3, 2
	@ cam (22,8)
	msgbox AoL_Text_WarCyrusArceus2, MSGBOX_DEFAULT
	closemessage
	@ GIOVANNI was waiting for this
	msgbox AoL_Text_WarGiovanniArcher, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_AOL_HIDE_WAR_ARCHER
	aol_pin LOCALID_AOL_WSP_ARCHER, 29, 11, MOVEMENT_TYPE_FACE_LEFT
	addobject LOCALID_AOL_WSP_ARCHER
	aol_move LOCALID_AOL_WSP_ARCHER, AoL_Movement_WarArcherIn5
	aol_pin LOCALID_AOL_WSP_ARCHER, 24, 11, MOVEMENT_TYPE_FACE_LEFT
	msgbox AoL_Text_WarArcherPylons, MSGBOX_DEFAULT
	closemessage
	@ the relay pylons either side of it (standing there since the start) come alive and the signal locks on
	playse SE_M_CHARGE
	aol_fx_sparkles 19, 8, 8, -12, 4, 0, 8, 50, 4
	aol_fx_sparkles 25, 8, 8, -12, 4, 0, 8, 50, 4
	waitse
	aol_fx_tint 4, 7, 12, 70, 24
	aol_fx_psychic 19, 8, 8, -14, 22, 7, 8, -16, 0, 1
	aol_fx_psychic 25, 8, 8, -14, 22, 7, 8, -16, 4, 1
	aol_fx_sparkles 22, 7, 8, -16, 4, 0, 22, 70, 3
	delay 20
	playse SE_M_THUNDERBOLT2
	playmoncry SPECIES_ARCEUS, CRY_MODE_WEAK
	aol_move LOCALID_AOL_WSP_ARCEUS, AoL_Movement_WarStagger
	waitmoncry
	aol_fx_psychic 19, 8, 8, -14, 22, 7, 8, -16, 0, 1
	aol_fx_psychic 25, 8, 8, -14, 22, 7, 8, -16, 4, 1
	delay 20
	playse SE_M_THUNDERBOLT2
	aol_move LOCALID_AOL_WSP_ARCEUS, AoL_Movement_WarStagger
	aol_fx_wait
	aol_campan 0, 2, 2
	@ cam (22,10)
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AoL_Text_WarGiovanniArceus, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_CYRUS, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox AoL_Text_WarCyrusBetrayed, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_CYRUS, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	@ RED arrives just in time, flying in on CHARIZARD with MEW beside them; he lands where
	@ CYRUS stood, beside you
	@ (test 106: you stay at (23,13) now, a step below where the battle starts, and walk up to it after the break)
AoL_EventScript_WarRedFliesIn::   @ (a label only: lets the fly-in be played on its own in testing)
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement OBJ_EVENT_ID_PLAYER
	aol_campan 0, 1, 2
	@ cam (22,11)
	playmoncry SPECIES_CHARIZARD, CRY_MODE_ENCOUNTER
	clearflag FLAG_AOL_HIDE_WAR_RED_FLY
	aol_pin LOCALID_AOL_WSP_RED_FLY, 22, 12, MOVEMENT_TYPE_FACE_DOWN
	addobject LOCALID_AOL_WSP_RED_FLY
	turnobject LOCALID_AOL_WSP_RED_FLY, DIR_EAST
	aol_wfloat_start LOCALID_AOL_WSP_RED_FLY, -150, -110, 1 | 8
	clearflag FLAG_AOL_HIDE_WAR_MEW
	aol_pin LOCALID_AOL_WSP_MEW, 21, 13, MOVEMENT_TYPE_FACE_DOWN
	addobject LOCALID_AOL_WSP_MEW
	@ MEW flies alongside, a little above and behind CHARIZARD's wing so the two read apart, then drops to its spot
	@
	aol_wfloat_start LOCALID_AOL_WSP_MEW, -190, -146, 2 | 8
	aol_wfloat_line LOCALID_AOL_WSP_MEW, -10, -34, 80, 1, 0
	aol_wfloat_line LOCALID_AOL_WSP_RED_FLY, 0, -16, 80, 1
	waitmoncry
	@ test 185: the new flying sprite (side view only, so it stays facing east) settles onto the ground
	aol_wfloat_line LOCALID_AOL_WSP_MEW, 0, -6, 20, 1, 0
	aol_wfloat_line LOCALID_AOL_WSP_RED_FLY, 0, 14, 20, 1
	playse SE_M_WING_ATTACK
	delay 10
	@ RED hops down and CHARIZARD goes back in its ball; MEW stays at his side (the author: Pikachu is Ash's, not
	@ Red's, so no Pikachu with him any more)
	removeobject LOCALID_AOL_WSP_RED_FLY
	setflag FLAG_AOL_HIDE_WAR_RED_FLY
	clearflag FLAG_AOL_HIDE_WAR_RED
	aol_pin LOCALID_AOL_WSP_RED, 22, 12, MOVEMENT_TYPE_FACE_UP
	addobject LOCALID_AOL_WSP_RED
	playse SE_BALL_OPEN
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	aol_wfloat_start LOCALID_AOL_WSP_MEW, 0, -6, 2
	waitmoncry
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	@ (design note)
	@ their backs turned towards arceus"
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_FaceDown
	applymovement LOCALID_AOL_WSP_CYRUS, Common_Movement_FaceDown
	waitmovement 0
	setobjectmovementtype LOCALID_AOL_WSP_GIOVANNI, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_AOL_WSP_CYRUS, MOVEMENT_TYPE_FACE_DOWN
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_ExclamationMark
	applymovement LOCALID_AOL_WSP_CYRUS, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_WarGiovanniRed, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_RED, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox AoL_Text_WarRedReady, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_RED, Common_Movement_FaceUp
	waitmovement 0
	@ test 106: and the last break before GIOVANNI
	setvar VAR_0x8004, 3
	goto AoL_EventScript_WarBreak

AoL_EventScript_WarRedTagParty::
	msgbox AoL_Text_WarGiovanniTag, MSGBOX_DEFAULT
	closemessage
@ ================================================================ 5. RED and you v GIOVANNI; MEW
AoL_EventScript_WarRedParty::
AoL_EventScript_WarRedBattle::
	aol_camreturn 4
	aol_war_tag MULTI_BATTLE_2_VS_1, TRAINER_JOHTO_AOL_WAR_GIOVANNI, AoL_Text_WarGiovanniDefeat, TRAINER_NONE, NULL, PARTNER_AOL_RED_WAR
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, AoL_EventScript_WarWhiteOut
	msgbox AoL_Text_WarGiovanniAfter, MSGBOX_DEFAULT
	closemessage
	aol_campan 0, -1, 2
	@ cam (23,11)
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox AoL_Text_WarGiovanniMewtwo2, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	applymovement LOCALID_AOL_WSP_MEWTWO, AoL_Movement_WarStaggerUp
	waitmovement 0
	waitmoncry
	@ RED calls his friend
	aol_campan -3, 0, 2
	@ cam (20,11)
	applymovement LOCALID_AOL_WSP_RED, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox AoL_Text_WarRedMew, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	@ MEW blinks across to MEWTWO's side
	playse SE_M_TELEPORT
	aol_fx_sparkles 21, 13, 8, -6, 2, 0, 12, 20, 4
	removeobject LOCALID_AOL_WSP_MEW
	aol_pin LOCALID_AOL_WSP_MEW, 15, 10, MOVEMENT_TYPE_FACE_RIGHT
	clearflag FLAG_AOL_HIDE_WAR_MEW
	addobject LOCALID_AOL_WSP_MEW
	aol_move LOCALID_AOL_WSP_MEW, AoL_Movement_WarMewIn
	aol_pin LOCALID_AOL_WSP_MEW, 18, 10, MOVEMENT_TYPE_FACE_RIGHT
	aol_fx_sparkles 18, 10, 8, 0, 0, 0, 14, 30, 4
	waitmoncry
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_WarGiovanniMew, MSGBOX_DEFAULT
	closemessage
	@ MEWTWO lashes out with a Shadow Ball; MEW is too quick and it bursts behind
	applymovement LOCALID_AOL_WSP_MEWTWO, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	aol_fx_shadowball 20, 10, 0, 2, 18, 10, 8, 2, 24, 14, 0, 1
	delay 26
	aol_move LOCALID_AOL_WSP_MEW, AoL_Movement_WarMewDodge
	aol_fx_wait
	@ MEW's Psychic tears the armour apart
	playmoncry SPECIES_MEW, CRY_MODE_ENCOUNTER
	aol_fx_charge 18, 10, 8, 0, 24, 0
	waitmoncry
	aol_fx_wait
	aol_fx_tint 0, 10, 12, 70, 24
	aol_fx_psychic 18, 10, 14, 0, 20, 10, 6, 0
	delay 20
	aol_fx_burst 20, 10, 8, -4, 4
	aol_smoke 20, 10, 0
	aol_smoke 20, 9, 6
	applymovement LOCALID_AOL_WSP_MEWTWO, AoL_Movement_WarStagger
	waitmovement 0
	aol_fx_psychic 18, 10, 14, 0, 20, 10, 6, 0
	delay 20
	aol_fx_burst 20, 10, 8, -4, 4
	aol_smoke 19, 10, 0
	aol_smoke 21, 10, 6
	applymovement LOCALID_AOL_WSP_MEWTWO, AoL_Movement_WarStaggerUp
	waitmovement 0
	aol_fx_wait
	playse SE_BREAKABLE_DOOR
	aol_fx_burst 20, 10, 8, -4, 0
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_WSP_MEWTWO
	setflag FLAG_AOL_HIDE_WAR_SP_GIOVANNI
	clearflag FLAG_AOL_HIDE_WAR_MEWTWO_FREE
	aol_pin LOCALID_AOL_WSP_MEWTWO_FREE, 20, 10, MOVEMENT_TYPE_FACE_DOWN
	addobject LOCALID_AOL_WSP_MEWTWO_FREE
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_scatter 20, 10, 8, -4, 5, 8, 24, 26
	waitse
	aol_smoke 20, 10, 0
	aol_fx_wait
	delay 20
	playmoncry SPECIES_MEWTWO, CRY_MODE_NORMAL
	waitmoncry
	setvar VAR_AOL_WAR, 5
	@ MEW is pleased with itself. ( (design note)
	@ freeing mew two, he should leave after arceus leaves and red should make a comment on it too")
	aol_move LOCALID_AOL_WSP_MEW, AoL_Movement_WarMewHappy
	msgbox AoL_Text_WarRedThanks, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	waitmoncry
@ ================================================================ 6. MEWTWO frees ARCEUS; ARCEUS breaks the signal
@ (design note)
@ freed to free the other legendaries of their brain washing"
AoL_EventScript_WarMewtwoFreesArceus::
	aol_campan 2, -2, 2
	@ cam (22,9)
	applymovement LOCALID_AOL_WSP_MEWTWO_FREE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AoL_Text_WarMewtwoPylons, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_WarGiovanniNoMewtwo, MSGBOX_DEFAULT
	closemessage
	@ MEWTWO's Psychic crushes both pylons
	@
	playmoncry SPECIES_MEWTWO, CRY_MODE_ROAR_1
	aol_fx_charge 20, 10, 8, -12, 30, 0
	aol_fx_tint 0, 9, 16, 140, 30
	waitmoncry
	aol_fx_wait
	playse SE_M_PSYBEAM
	aol_fx_psychic 20, 10, 8, -12, 19, 8, 8, -14, 0
	aol_fx_psychic 20, 10, 8, -12, 25, 8, 8, -14, 6
	delay 24
	playse SE_M_CHARGE
	aol_fx_sparkles 19, 8, 8, -12, 4, 0, 10, 36, 3
	aol_fx_sparkles 25, 8, 8, -12, 4, 0, 10, 36, 3
	applymovement LOCALID_AOL_WSP_PYLON1, AoL_Movement_WarPylonShakes
	applymovement LOCALID_AOL_WSP_PYLON2, AoL_Movement_WarPylonShakes
	waitmovement LOCALID_AOL_WSP_PYLON2
	waitse
	playse SE_M_EXPLOSION
	aol_fx_burst 19, 8, 8, -8, 3
	aol_fx_burst 25, 8, 8, -8, 3, 6
	delay 12
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_WSP_PYLON1
	removeobject LOCALID_AOL_WSP_PYLON2
	setflag FLAG_AOL_HIDE_WAR_PYLONS
	fadescreenswapbuffers FADE_FROM_WHITE
	waitse
	aol_smoke 19, 8, 0
	aol_smoke 25, 8, 0
	aol_fx_wait
	@ ARCEUS is free of them
	playmoncry SPECIES_ARCEUS, CRY_MODE_ENCOUNTER
	aol_fx_rings 22, 7, 8, -16, 2, 0, 1, 8, 1, 24
	aol_fx_shake 2, 10, 3
	waitmoncry
	aol_fx_wait
	@ ARCHER runs for it
	applymovement LOCALID_AOL_WSP_ARCHER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox AoL_Text_WarArcherFlees, MSGBOX_DEFAULT
	closemessage
	aol_move LOCALID_AOL_WSP_ARCHER, AoL_Movement_WarArcherOut7
	removeobject LOCALID_AOL_WSP_ARCHER
	setflag FLAG_AOL_HIDE_WAR_ARCHER
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AoL_Text_WarGiovanniStill, MSGBOX_DEFAULT
	closemessage
	@ the ZAP PLATE rises out of the ring and into ARCEUS, and it turns Electric
	aol_campan 0, -1, 2
	@ cam (22,8)
	playse SE_M_CHARGE
	@
	aol_plate_take AOL_PLATE_ID_ZAP
	delay 20
	aol_plate_move 0xFF, 0, 40, 26
	aol_fx_tint 2, 8, 20, 50, 24
	aol_fx_converge 22, 7, 8, -16, 4, 14, 52, 22, 2
	aol_fx_rings 22, 7, 8, -16, 2, 1, 3, 9, 0, 22
	delay 44
	playse SE_M_REFLECT
	fadescreenswapbuffers FADE_TO_WHITE
	aol_plate_hide
	removeobject LOCALID_AOL_WSP_ARCEUS
	setflag FLAG_AOL_HIDE_WAR_ARCEUS
	clearflag FLAG_AOL_HIDE_WAR_ARCEUS_E
	aol_pin LOCALID_AOL_WSP_ARCEUS_E, 22, 7, MOVEMENT_TYPE_FACE_DOWN
	addobject LOCALID_AOL_WSP_ARCEUS_E
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_rings 22, 7, 8, -16, 2, 0, 2, 8, 1, 24
	aol_fx_scatter 22, 7, 8, -16, 4, 10, 40, 20
	playse SE_M_THUNDERBOLT2
	waitse
	aol_fx_sparkles 22, 7, 8, -16, 4, 0, 28, 0, 5
	playmoncry SPECIES_ARCEUS_ELECTRIC, CRY_MODE_ENCOUNTER
	waitmoncry
	msgbox AoL_Text_WarArceusSignal, MSGBOX_DEFAULT
	closemessage
	@ Judgment: it gathers itself and a bolt of lightning goes straight up out of it, down the signal to GOLDENROD
	aol_campan 0, -4, 2
	@ cam (22,4)
	aol_fx_tint 5, 7, 16, 40, 24
	aol_fx_converge 22, 7, 8, -16, 4, 14, 60, 16, 1
	playse SE_M_SUPERSONIC
	delay 34
	playse SE_THUNDER
	aol_fx_bolt 22, 7, 8, -30, 1, 192
	delay 6
	call AoL_EventScript_WarFlash
	aol_fx_wait
	@ the blast throws everyone back down the plaza (they're placed for the finale while the screen is white)
	aol_campan 0, 6, 4
	@ cam (22,10)
	playse SE_M_EXPLOSION
	aol_fx_burst 22, 8, 8, 0, 3
	aol_fx_shake 4, 16, 2
	call AoL_EventScript_WarQuake
	aol_fx_wait
	aol_fx_stop 1
	setvar VAR_AOL_WAR, 6
	@ GOLDENROD next, and ARCEUS's music doesn't stop for it ( (design note)
	@ tower gets struck by lightning"): GOLDENROD's ON_TRANSITION keeps it as the saved song, and this flag keeps the
	@ warp from fading it out
	setflag FLAG_DONT_TRANSITION_MUSIC
	setvar VAR_AOL_WAR_SCENE, 9
	fadescreen FADE_TO_WHITE
	aol_camreturn 16
	warpsilent MAP_GOLDENROD_CITY, 16, 13
	waitstate
	releaseall
	end

@ ---- Goldenrod City: the Radio Tower takes it (ON_TRANSITION, ON_WARP_INTO_MAP and ON_FRAME there, scene 9) ----
AoL_EventScript_WarGoldenrodMusic::
	savebgm MUS_AOL_ARCEUS
	return

AoL_EventScript_WarGoldenrodHide::
	hideobjectat OBJ_EVENT_ID_PLAYER, MAP_GOLDENROD_CITY
	end

AoL_EventScript_WarGoldenrod::
	lockall
	setvar VAR_AOL_WAR_SCENE, 8
	delay 20
	@ up to the top of the RADIO TOWER: the sky goes dark and the big dish starts to crackle
	aol_campan 0, -2, 2
	aol_fx_tint 6, 7, 30, 90, 40
	playse SE_M_CHARGE
	aol_fx_sparkles 15, 9, 4, 15, 4, 0, 14, 44, 3
	waitse
	delay 16
	@ the bolt comes down out of the sky onto it
	playse SE_THUNDER
	aol_fx_bolt 15, 9, 4, 15, 0, 192
	delay 8
	call AoL_EventScript_WarFlash
	playse SE_M_EXPLOSION
	aol_fx_burst 15, 9, 4, 15, 3
	call AoL_EventScript_GRTowerWreck
	special DrawWholeMapView
	aol_fx_blaze 15, 9, 8, 8, 36, 14
	aol_smoke 15, 9, 0
	aol_smoke 14, 9, 4
	aol_smoke 15, 10, 8
	aol_smoke 16, 9, 12
	aol_fx_wait
	waitse
	@ and again, down the mast onto the dish below
	aol_campan 0, 2, 4
	playse SE_THUNDER
	aol_fx_bolt 19, 16, 5, 13, 0, 192
	delay 8
	call AoL_EventScript_WarFlash
	playse SE_M_EXPLOSION
	aol_fx_burst 19, 16, 5, 13, 3
	aol_fx_blaze 15, 14, 8, 8, 36, 56
	aol_fx_blaze 19, 16, 8, 8, 22, 12
	aol_smoke 19, 16, 0
	aol_smoke 18, 16, 4
	aol_smoke 19, 17, 8
	aol_fx_wait
	waitse
	aol_fx_burst 15, 9, 4, 8, 4
	aol_fx_burst 19, 16, 5, 6, 4, 10
	aol_smoke 15, 9, 0
	aol_smoke 19, 16, 10
	aol_fx_wait
	delay 80
	aol_camreturn 8
	aol_fx_stop 1
	@ Chapter 4 notes s8: "lets have arceus destroy all the towers the enemies have going, not just the
	@ goldenrod one. The battle tower one too". So on to the BATTLE TOWER in the FIGHT AREA (GALACTIC's base, whose drill
	@ powers GIOVANNI's relay pylons), then Aqua and Magma's tower in LILYCOVE, then back to SPEAR PILLAR.
	setvar VAR_AOL_WAR_SCENE, 10
	fadescreen FADE_TO_WHITE
	warpsilent MAP_FIGHT_AREA, 51, 17
	waitstate
	releaseall
	end

@ ---- Fight Area: the Battle Tower takes it too (ON_TRANSITION, ON_WARP_INTO_MAP and ON_FRAME there, scene 10) ----
AoL_EventScript_WarBattleTowerHide::
	hideobjectat OBJ_EVENT_ID_PLAYER, MAP_FIGHT_AREA
	hideobjectat LOCALID_SN_FIGHTAREA_BARRY, MAP_FIGHT_AREA
	hideobjectat LOCALID_SN_FA_FLINT, MAP_FIGHT_AREA
	hideobjectat LOCALID_SN_FA_VOLKNER, MAP_FIGHT_AREA
	hideobjectat LOCALID_SN_FA_PALMER, MAP_FIGHT_AREA
	hideobjectat LOCALID_SN_FA_BUCK, MAP_FIGHT_AREA
	end

AoL_EventScript_WarBattleTower::
	lockall
	setvar VAR_AOL_WAR_SCENE, 8
	delay 20
	@ the author: up the radio tower Galactic built on top of the Battle Tower to its dish, still beaming; the sky
	@ goes dark and it crackles
	aol_campanto 51, 8, 2
	aol_fx_tint 6, 7, 30, 90, 40
	playse SE_M_SUPERSONIC
	aol_fx_rings 51, 4, 0, 4, 1, 0, 3, 12
	aol_fx_wait
	playse SE_M_CHARGE
	aol_fx_sparkles 51, 4, 0, 4, 4, 0, 14, 44, 3
	waitse
	delay 16
	@ Judgment: the dish is torn off the roof
	playse SE_THUNDER
	aol_fx_bolt 51, 4, 0, 8, 0, 192
	delay 8
	call AoL_EventScript_WarFlash
	playse SE_M_EXPLOSION
	aol_fx_burst 51, 4, 0, 8, 3
	call AoL_EventScript_FATowerWreck
	special DrawWholeMapView
	@ (design note) (picked B: cracks,
	@ scorch marks and smashed windows; the fire's out after the war)
	aol_fx_blaze 51, 4, 0, 8, 40, 14
	aol_fx_burst 50, 3, 8, 8, 4, 6
	aol_fx_burst 52, 4, 8, 8, 4, 12
	@ and again, down through the tower into the drill under the Battle Tower
	delay 10
	playse SE_THUNDER
	aol_fx_bolt 51, 10, 0, 8, 0, 192
	delay 8
	call AoL_EventScript_WarFlash
	playse SE_M_EXPLOSION
	aol_fx_burst 51, 10, 0, 8, 3
	aol_fx_blaze 51, 9, 0, 8, 40, 52
	aol_fx_burst 50, 12, 8, 0, 4, 6
	aol_fx_burst 53, 12, 8, 8, 4, 12
	call AoL_EventScript_WarQuake
	aol_fx_wait
	waitse
	delay 80
	aol_camreturn 8
	aol_fx_stop 1
	@ on to Aqua and Magma's tower in Lilycove
	setvar VAR_AOL_WAR_SCENE, 11
	fadescreen FADE_TO_WHITE
	warpsilent MAP_LILYCOVE_CITY, 76, 14
	waitstate
	releaseall
	end

@ ---- Lilycove: Aqua and Magma's tower comes down too (ON_TRANSITION, ON_WARP_INTO_MAP and ON_FRAME there, scene 11)
AoL_EventScript_WarLilycoveHide::
	hideobjectat OBJ_EVENT_ID_PLAYER, MAP_LILYCOVE_CITY
	end

AoL_EventScript_WarLilycove::
	lockall
	setvar VAR_AOL_WAR_SCENE, 8
	delay 20
	aol_campanto 70, 7, 2
	aol_fx_tint 6, 7, 30, 90, 40
	playse SE_M_SUPERSONIC
	aol_fx_rings 70, 3, 8, 4, 1, 0, 3, 12
	aol_fx_wait
	playse SE_M_CHARGE
	aol_fx_sparkles 70, 3, 8, 4, 4, 0, 14, 44, 3
	waitse
	delay 16
	playse SE_THUNDER
	aol_fx_bolt 70, 3, 8, 8, 0, 192
	delay 8
	call AoL_EventScript_WarFlash
	playse SE_M_EXPLOSION
	aol_fx_burst 70, 3, 8, 8, 3
	call AoL_EventScript_LYTowerWreck
	special DrawWholeMapView
	aol_fx_blaze 70, 3, 8, 8, 34, 14
	aol_fx_burst 69, 2, 8, 8, 4, 6
	aol_fx_burst 71, 3, 8, 8, 4, 12
	delay 10
	playse SE_THUNDER
	aol_fx_bolt 70, 9, 8, 8, 0, 192
	delay 8
	call AoL_EventScript_WarFlash
	playse SE_M_EXPLOSION
	aol_fx_burst 70, 9, 8, 8, 3
	aol_fx_blaze 70, 8, 8, 8, 34, 48
	aol_fx_burst 69, 11, 8, 0, 4, 6
	aol_fx_burst 72, 11, 8, 8, 4, 12
	call AoL_EventScript_WarQuake
	aol_fx_wait
	waitse
	delay 30
	msgbox AoL_Text_WarTowersDown, MSGBOX_DEFAULT
	closemessage
	aol_camreturn 8
	aol_fx_stop 1
	setvar VAR_AOL_WAR_SCENE, 4
	fadescreen FADE_TO_BLACK
	warpsilent MAP_SPEAR_PILLAR, 22, 21
	waitstate
	releaseall
	end

@ ================================================================ test 113: the relics
@ On the altar: the ADAMANT CRYSTAL to DIALGA's side, the GRISEOUS ORB in the middle under GIRATINA, the LUSTROUS GLOBE
@ to PALKIA's side.

@ the trio's map objects use VAR_OBJ_GFX_ID_1..3 (SpearPillar map.json): normal / Altered until they take the relics,
@ Origin from then until each lets its relic go in the finale. Called from SpearPillar's ON_TRANSITION.
AoL_EventScript_WarTrioGfx::
	@ (design note) The old
	@ fallback for saves from before test 113 also gave them Origin Forme the moment they were summoned, so the change
	@ when they took their relics didn't show; now it's only ever the flag set as they take them.
	goto_if_set FLAG_AOL_WAR_TRIO_ORIGIN, AoL_EventScript_WarTrioGfxOrigin
AoL_EventScript_WarTrioGfxBase::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_AOL_WAR_DIALGA
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_AOL_WAR_PALKIA
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_AOL_WAR_GIRATINA_ALTERED
	return
AoL_EventScript_WarTrioGfxOrigin::
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_AOL_WAR_DIALGA_ORIGIN
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_AOL_WAR_PALKIA_ORIGIN
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_AOL_WAR_GIRATINA
	return

@ the summoning: DIALGA (17,9), PALKIA (27,9) and GIRATINA (22,8) each pull their relic off the altar (cam (22,5))
AoL_EventScript_WarTrioTakeRelics::
	delay 20
	@ DIALGA and the ADAMANT CRYSTAL
	playmoncry SPECIES_DIALGA, CRY_MODE_NORMAL
	aol_fx_relic AOL_RELIC_CRYSTAL_X, AOL_RELIC_CRYSTAL_Y, AOL_RELIC_CRYSTAL_OX, AOL_RELIC_CRYSTAL_OY, 17, 9, 8, -56, 0, 40, 1
	aol_fx_wait
	waitmoncry
	aol_fx_tint 1, 10, 6, 10, 20
	fadescreenswapbuffers FADE_TO_WHITE
	aol_setgfx LOCALID_AOL_WSP_DIALGA, OBJ_EVENT_GFX_AOL_WAR_DIALGA_ORIGIN
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_rings 17, 9, 8, -64, 1, 0, 2, 10, 1, 24
	aol_fx_scatter 17, 9, 8, -64, 1, 10, 36, 24
	playmoncry SPECIES_DIALGA_ORIGIN, CRY_MODE_ENCOUNTER
	aol_fx_shake 2, 10, 3
	waitmoncry
	aol_fx_wait
	@ PALKIA and the LUSTROUS GLOBE
	playmoncry SPECIES_PALKIA, CRY_MODE_NORMAL
	aol_fx_relic AOL_RELIC_GLOBE_X, AOL_RELIC_GLOBE_Y, AOL_RELIC_GLOBE_OX, AOL_RELIC_GLOBE_OY, 27, 9, 8, -56, 1, 40, 1
	aol_fx_wait
	waitmoncry
	aol_fx_tint 0, 10, 6, 10, 20
	fadescreenswapbuffers FADE_TO_WHITE
	aol_setgfx LOCALID_AOL_WSP_PALKIA, OBJ_EVENT_GFX_AOL_WAR_PALKIA_ORIGIN
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_rings 27, 9, 8, -64, 0, 0, 2, 10, 1, 24
	aol_fx_scatter 27, 9, 8, -64, 0, 10, 36, 24
	playmoncry SPECIES_PALKIA_ORIGIN, CRY_MODE_ENCOUNTER
	aol_fx_shake 2, 10, 3
	waitmoncry
	aol_fx_wait
	@ GIRATINA and the GRISEOUS ORB: the shadows come out of its back (Origin)
	playmoncry SPECIES_GIRATINA, CRY_MODE_NORMAL
	aol_fx_relic AOL_RELIC_ORB_X, AOL_RELIC_ORB_Y, AOL_RELIC_ORB_OX, AOL_RELIC_ORB_OY, 22, 8, 8, -56, 2, 34, 1
	aol_fx_wait
	waitmoncry
	aol_fx_tint 3, 10, 6, 10, 20
	fadescreenswapbuffers FADE_TO_BLACK
	aol_setgfx LOCALID_AOL_WSP_GIRATINA, OBJ_EVENT_GFX_AOL_WAR_GIRATINA
	fadescreenswapbuffers FADE_FROM_BLACK
	aol_fx_rings 22, 8, 8, -64, 3, 0, 2, 10, 1, 24
	aol_fx_scatter 22, 8, 8, -64, 3, 10, 30, 22
	playmoncry SPECIES_GIRATINA_ORIGIN, CRY_MODE_ENCOUNTER
	aol_fx_shake 2, 12, 3
	waitmoncry
	aol_fx_wait
	setflag FLAG_AOL_WAR_TRIO_ORIGIN
	call AoL_EventScript_WarTrioGfxOrigin
	return

@ the finale: VAR_0x8008 0 DIALGA, 1 PALKIA, 2 GIRATINA lets its relic go: it drops to the ground in front of it in a
@ flash of its colour, and it's back to its normal (or Altered) form
AoL_EventScript_WarTrioDropRelic::
	switch VAR_0x8008
	case 1, AoL_EventScript_WarTrioDropRelicPalkia
	case 2, AoL_EventScript_WarTrioDropRelicGiratina
	aol_fx_relic AOL_FIN_DIALGA_X, AOL_FIN_DIALGA_Y, 8, -56, AOL_FIN_DIALGA_X, AOL_FIN_DIALGA_Y, 8, 6, 0, 26, 2
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_WHITE
	aol_setgfx LOCALID_AOL_WSP_DIALGA, OBJ_EVENT_GFX_AOL_WAR_DIALGA
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_rings AOL_FIN_DIALGA_X, AOL_FIN_DIALGA_Y, 8, 6, 1, 0, 1, 8, 0, 18
	playmoncry SPECIES_DIALGA, CRY_MODE_NORMAL
	waitmoncry
	return
AoL_EventScript_WarTrioDropRelicPalkia::
	aol_fx_relic AOL_FIN_PALKIA_X, AOL_FIN_PALKIA_Y, 8, -56, AOL_FIN_PALKIA_X, AOL_FIN_PALKIA_Y, 8, 6, 1, 26, 2
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_WHITE
	aol_setgfx LOCALID_AOL_WSP_PALKIA, OBJ_EVENT_GFX_AOL_WAR_PALKIA
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_rings AOL_FIN_PALKIA_X, AOL_FIN_PALKIA_Y, 8, 6, 0, 0, 1, 8, 0, 18
	playmoncry SPECIES_PALKIA, CRY_MODE_NORMAL
	waitmoncry
	return
AoL_EventScript_WarTrioDropRelicGiratina::
	@ GIRATINA's orb lands a tile to the left, clear of the tear it goes home through
	aol_fx_relic AOL_FIN_GIRATINA_X, AOL_FIN_GIRATINA_Y, 8, -56, (AOL_FIN_GIRATINA_X - 1), AOL_FIN_GIRATINA_Y, 0, 6, 2, 26, 2
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_BLACK
	aol_setgfx LOCALID_AOL_WSP_GIRATINA, OBJ_EVENT_GFX_AOL_WAR_GIRATINA_ALTERED
	fadescreenswapbuffers FADE_FROM_BLACK
	aol_fx_rings (AOL_FIN_GIRATINA_X - 1), AOL_FIN_GIRATINA_Y, 0, 6, 2, 0, 1, 8, 0, 18
	playmoncry SPECIES_GIRATINA, CRY_MODE_NORMAL
	waitmoncry
	return

@ after GROUDON and KYOGRE have gone (cam (24,10)): CYRUS's last three BALLS crack and UXIE, MESPRIT and AZELF come
@ out where the relics lie, take one each and go home to their lakes
AoL_EventScript_WarLakeTrioTakeRelics::
	aol_campan -2, 0, 4
	@ cam (22,10)
	playse SE_BALL_OPEN
	msgbox AoL_Text_WarLakeTrioFree, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_AOL_HIDE_WAR_LAKE_TRIO
	aol_pin LOCALID_AOL_WSP_AZELF, AOL_FIN_DIALGA_X, (AOL_FIN_DIALGA_Y - 1), MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_MESPRIT, AOL_FIN_PALKIA_X, (AOL_FIN_PALKIA_Y - 1), MOVEMENT_TYPE_FACE_DOWN
	aol_pin LOCALID_AOL_WSP_UXIE, (AOL_FIN_GIRATINA_X - 1), (AOL_FIN_GIRATINA_Y - 1), MOVEMENT_TYPE_FACE_DOWN
	aol_fx_burst AOL_FIN_DIALGA_X, (AOL_FIN_DIALGA_Y - 1), 8, -8, 1
	aol_fx_burst AOL_FIN_PALKIA_X, (AOL_FIN_PALKIA_Y - 1), 8, -8, 0
	aol_fx_burst (AOL_FIN_GIRATINA_X - 1), (AOL_FIN_GIRATINA_Y - 1), 8, -8, 2
	fadescreenswapbuffers FADE_TO_WHITE
	addobject LOCALID_AOL_WSP_AZELF
	addobject LOCALID_AOL_WSP_MESPRIT
	addobject LOCALID_AOL_WSP_UXIE
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_wfloat_start LOCALID_AOL_WSP_AZELF, 0, -10, 2
	aol_wfloat_start LOCALID_AOL_WSP_MESPRIT, 0, -10, 2
	aol_wfloat_start LOCALID_AOL_WSP_UXIE, 0, -10, 2
	playmoncry SPECIES_AZELF, CRY_MODE_NORMAL
	waitmoncry
	playmoncry SPECIES_MESPRIT, CRY_MODE_NORMAL
	waitmoncry
	playmoncry SPECIES_UXIE, CRY_MODE_NORMAL
	waitmoncry
	aol_fx_wait
	@ each relic rises into its new keeper
	aol_fx_relic AOL_FIN_DIALGA_X, AOL_FIN_DIALGA_Y, 8, 6, AOL_FIN_DIALGA_X, (AOL_FIN_DIALGA_Y - 1), 8, -14, 0, 30, 1
	aol_fx_relic AOL_FIN_PALKIA_X, AOL_FIN_PALKIA_Y, 8, 6, AOL_FIN_PALKIA_X, (AOL_FIN_PALKIA_Y - 1), 8, -14, 1, 30, 1
	aol_fx_relic (AOL_FIN_GIRATINA_X - 1), AOL_FIN_GIRATINA_Y, 0, 6, (AOL_FIN_GIRATINA_X - 1), (AOL_FIN_GIRATINA_Y - 1), 8, -14, 2, 30, 1
	aol_fx_wait
	msgbox AoL_Text_WarLakeTrioTookRelics, MSGBOX_DEFAULT
	closemessage
	@ and they're gone, up and away
	playse SE_M_TELEPORT
	aol_wfloat_line LOCALID_AOL_WSP_AZELF, 0, -150, 30, 1, 0
	aol_wfloat_line LOCALID_AOL_WSP_MESPRIT, 0, -150, 30, 1, 0
	aol_wfloat_line LOCALID_AOL_WSP_UXIE, 0, -150, 30, 1
	removeobject LOCALID_AOL_WSP_AZELF
	removeobject LOCALID_AOL_WSP_MESPRIT
	removeobject LOCALID_AOL_WSP_UXIE
	setflag FLAG_AOL_HIDE_WAR_LAKE_TRIO
	clearflag FLAG_AOL_WAR_TRIO_ORIGIN
	special AoL_FxRelicClear
	aol_fx_wait
	aol_campan 2, 0, 4
	@ cam (24,10), as before
	return

@ ================================================================ 7. the finale
@ SpearPillar ON_FRAME, VAR_TEMP_5 = 7 (set by the VAR 6 setup when you land back at (22,21))
@ Where the legendaries burst out (my calls, so that none of them hides ARCEUS on the altar): DIALGA and PALKIA up on
@ the wings, GIRATINA in front of the altar (far enough forward that its wings clear ARCEUS), GROUDON and KYOGRE on the
@ corners, RAYQUAZA coiled above the carved door behind it. The bosses stand just in front of GIRATINA.
	@ (AOL_FIN_DIALGA/PALKIA/GIRATINA_X/Y are set at the top of the file: test 113's relic scenes use them earlier)
	.set AOL_FIN_GROUDON_X, 15
	.set AOL_FIN_GROUDON_Y, 14
	.set AOL_FIN_KYOGRE_X, 29
	.set AOL_FIN_KYOGRE_Y, 14
	.set AOL_FIN_RAYQUAZA_X, 22
	.set AOL_FIN_RAYQUAZA_Y, 5
	@ the tear GIRATINA goes home through, and the bosses after it
	.set AOL_TEAR_X, 22
	.set AOL_TEAR_Y, 13

	@ a legendary bursts out of its cracked MASTER BALL and stays (test 103: they all come out before ARCEUS speaks)
	.macro aol_burstout id:req, species:req, x:req, y:req, oy:req, color:req
	aol_pin \id, \x, \y, MOVEMENT_TYPE_FACE_DOWN
	playse SE_BALL_OPEN
	aol_fx_burst \x, \y, 8, \oy, 0
	fadescreenswapbuffers FADE_TO_WHITE
	addobject \id
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_rings \x, \y, 8, \oy, \color, 0, 1, 8, 1, 22
	waitse
	playmoncry \species, CRY_MODE_ENCOUNTER
	waitmoncry
	aol_fx_wait
	.endm

	@ banished through the tear at (AOL_TEAR_X, AOL_TEAR_Y)
	.macro aol_intotear id:req
	aol_fx_converge AOL_TEAR_X, AOL_TEAR_Y, 8, -16, 3, 10, 30, 16, 1
	aol_fx_rings AOL_TEAR_X, AOL_TEAR_Y, 8, -16, 3, 1, 2, 8, 0, 16
	aol_fx_sparkles AOL_TEAR_X, AOL_TEAR_Y, 8, -16, 3, 2, 10, 24, 2
	playse SE_M_FAINT_ATTACK
	delay 26
	playse SE_M_TELEPORT
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject \id
	fadescreenswapbuffers FADE_FROM_BLACK
	waitse
	aol_fx_wait
	.endm

AoL_EventScript_WarFinale::
	lockall
	setvar VAR_TEMP_5, 0
	setvar VAR_AOL_WAR_SCENE, 4
	clearflag FLAG_DONT_TRANSITION_MUSIC
	@ everyone picks themselves up
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_AOL_WSP_RED, AoL_Movement_WarStaggerUp
	applymovement LOCALID_AOL_WSP_BRENDAN, AoL_Movement_WarStaggerUp
	waitmovement LOCALID_AOL_WSP_BRENDAN
	@ MEW, thrown back with RED, floats up beside him again
	aol_wfloat_start LOCALID_AOL_WSP_MEW, 0, -6, 2
	delay 30
	aol_campan 0, -7, 2
	@ cam (22,14)
	applymovement LOCALID_AOL_WSP_GIOVANNI, AoL_Movement_WarStaggerUp
	applymovement LOCALID_AOL_WSP_CYRUS, AoL_Movement_WarStaggerUp
	applymovement LOCALID_AOL_WSP_MAXIE, AoL_Movement_WarStaggerUp
	applymovement LOCALID_AOL_WSP_ARCHIE, AoL_Movement_WarStaggerUp
	waitmovement LOCALID_AOL_WSP_ARCHIE
	delay 20
	@ the signal is gone, and every MASTER BALL on the summit cracks at once ( (design note)
	@ come out of their pokeballs")
	playse SE_BALL_OPEN
	aol_fx_sparkles 23, 15, 8, 0, 5, 2, 8, 20, 3
	aol_fx_sparkles 21, 15, 8, 0, 5, 2, 8, 20, 3
	aol_fx_sparkles 18, 16, 8, 0, 5, 2, 8, 20, 3
	aol_fx_sparkles 26, 16, 8, 0, 5, 2, 8, 20, 3
	waitse
	msgbox AoL_Text_WarBallsCrack, MSGBOX_DEFAULT
	closemessage
	aol_fx_wait
	@ They burst out one at a time, the camera going to each. All six stay inside the area the game keeps loaded as
	@ long as the camera stays between x 19 and 24 and rows 5 and 10, so it does until each has gone (and the heroes
	@ two rows further down stay out of it: the game holds 16 characters at most). Their flags stay set throughout
	@ (addobject shows them anyway), so none of them can pop up early at its old spot.
	aol_campan -3, -5, 4
	@ cam (19,9): CYRUS's two first, DIALGA and PALKIA, up on the wings
	aol_burstout LOCALID_AOL_WSP_DIALGA, SPECIES_DIALGA_ORIGIN, AOL_FIN_DIALGA_X, AOL_FIN_DIALGA_Y, -64, 1
	aol_campan 5, 0, 4
	@ cam (24,9)
	aol_burstout LOCALID_AOL_WSP_PALKIA, SPECIES_PALKIA_ORIGIN, AOL_FIN_PALKIA_X, AOL_FIN_PALKIA_Y, -64, 0
	@ ARCHIE's KYOGRE and MAXIE's GROUDON on the corners
	aol_campan 0, 1, 4
	@ cam (24,10)
	aol_burstout LOCALID_AOL_WSP_KYOGRE, SPECIES_KYOGRE, AOL_FIN_KYOGRE_X, AOL_FIN_KYOGRE_Y, -32, 1
	aol_campan -5, 0, 4
	@ cam (19,10)
	aol_burstout LOCALID_AOL_WSP_GROUDON, SPECIES_GROUDON, AOL_FIN_GROUDON_X, AOL_FIN_GROUDON_Y, -32, 4
	@ GIOVANNI's two: GIRATINA in front of the altar, RAYQUAZA straight up above the carved door
	aol_campan 3, 0, 4
	@ cam (22,10)
	aol_burstout LOCALID_AOL_WSP_GIRATINA, SPECIES_GIRATINA_ORIGIN, AOL_FIN_GIRATINA_X, AOL_FIN_GIRATINA_Y, -64, 3
	aol_campan 0, -4, 4
	@ cam (22,6)
	aol_burstout LOCALID_AOL_WSP_RAYQUAZA, SPECIES_RAYQUAZA, AOL_FIN_RAYQUAZA_X, AOL_FIN_RAYQUAZA_Y, -32, 1
	@ ARCEUS sets the ZAP PLATE back in its place and is itself again
	aol_campan 0, 3, 2
	@ cam (22,9)
	playse SE_M_REFLECT
	aol_plate_show AOL_PLATE_ID_ZAP, 0xFF, 0, AOL_PLATE_GLOW
	delay 2
	aol_plate_rejoin
	delay 26
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_WSP_ARCEUS_E
	setflag FLAG_AOL_HIDE_WAR_ARCEUS_E
	clearflag FLAG_AOL_HIDE_WAR_ARCEUS
	aol_pin LOCALID_AOL_WSP_ARCEUS, 22, 7, MOVEMENT_TYPE_FACE_DOWN
	addobject LOCALID_AOL_WSP_ARCEUS
	fadescreenswapbuffers FADE_FROM_WHITE
	waitse
	aol_fx_sparkles AOL_PLATE_ZAP_X, AOL_PLATE_ZAP_Y, 8, 4, 2, 2, 8, 20, 3
	playmoncry SPECIES_ARCEUS, CRY_MODE_NORMAL
	waitmoncry
	aol_fx_wait
	@ "arceus tells them they may leave now and that he'll handle this"
	msgbox AoL_Text_WarArceusFreesThem, MSGBOX_DEFAULT
	closemessage
	@ DIALGA, PALKIA and GIRATINA go home to their own dimensions ( (design note)
	@ to there respective dimensions"). DIALGA: time folds in on it in blue and it goes up the column of light it came by
	aol_campan -3, 0, 2
	@ cam (19,9)
	@ test 113: it lets the ADAMANT CRYSTAL go (it drops to the ground) and is itself again
	setvar VAR_0x8008, 0
	call AoL_EventScript_WarTrioDropRelic
	playmoncry SPECIES_DIALGA, CRY_MODE_ENCOUNTER
	aol_fx_tint 1, 8, 16, 60, 20
	aol_fx_rings AOL_FIN_DIALGA_X, AOL_FIN_DIALGA_Y, 8, -56, 1, 1, 3, 8, 1, 26
	aol_fx_converge AOL_FIN_DIALGA_X, AOL_FIN_DIALGA_Y, 8, -56, 1, 12, 48, 24, 2
	waitmoncry
	playse SE_M_MORNING_SUN
	aol_fx_beam AOL_FIN_DIALGA_X, AOL_FIN_DIALGA_Y, 8, -28, 1, 40, 144
	delay 30
	playse SE_M_TELEPORT
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_WSP_DIALGA
	fadescreenswapbuffers FADE_FROM_WHITE
	waitse
	aol_fx_wait
	@ PALKIA: it cuts space open in pink and steps through
	aol_campan 5, 0, 4
	@ cam (24,9)
	setvar VAR_0x8008, 1
	call AoL_EventScript_WarTrioDropRelic
	playmoncry SPECIES_PALKIA, CRY_MODE_ENCOUNTER
	aol_fx_tint 0, 7, 16, 50, 20
	aol_fx_slash AOL_FIN_PALKIA_X, AOL_FIN_PALKIA_Y, 8, -56, 2
	delay 14
	aol_fx_portal AOL_FIN_PALKIA_X, AOL_FIN_PALKIA_Y, 8, -56, 46, 0
	waitmoncry
	delay 20
	aol_move LOCALID_AOL_WSP_PALKIA, AoL_Movement_WarStepUpSlow
	playse SE_M_TELEPORT
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_WSP_PALKIA
	fadescreenswapbuffers FADE_FROM_WHITE
	waitse
	aol_fx_wait
	@ GIRATINA: a tear to the Distortion World opens behind it, and it sinks back through. The tear stays open.
	aol_campan -2, 1, 4
	@ cam (22,10)
	setvar VAR_0x8008, 2
	call AoL_EventScript_WarTrioDropRelic
	call AoL_EventScript_WarQuake
	aol_fx_tint 3, 9, 20, 200, 40
	playse SE_M_SELF_DESTRUCT
	clearflag FLAG_AOL_HIDE_WAR_RIFT
	aol_pin LOCALID_AOL_WSP_RIFT, AOL_TEAR_X, AOL_TEAR_Y, MOVEMENT_TYPE_FACE_DOWN
	addobject LOCALID_AOL_WSP_RIFT
	setvar VAR_0x8004, LOCALID_AOL_WSP_RIFT
	setvar VAR_0x8005, 40
	setvar VAR_0x8006, 0
	special AoL_ObjGrow
	waitstate
	waitse
	aol_fx_rings AOL_TEAR_X, AOL_TEAR_Y, 8, -16, 3, 0, 2, 10, 1, 26
	aol_fx_sparkles AOL_TEAR_X, AOL_TEAR_Y, 8, -16, 3, 2, 28, 0, 4
	playmoncry SPECIES_GIRATINA, CRY_MODE_ENCOUNTER
	waitmoncry
	aol_move LOCALID_AOL_WSP_GIRATINA, AoL_Movement_WarStepUpSlow
	playse SE_M_FAINT_ATTACK
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_AOL_WSP_GIRATINA
	fadescreenswapbuffers FADE_FROM_BLACK
	waitse
	@ RAYQUAZA takes to the sky (my reading of "Kyogre by flying off": RAYQUAZA flies, GROUDON and KYOGRE run)
	aol_campan 0, -4, 4
	@ cam (22,6)
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	aol_move LOCALID_AOL_WSP_RAYQUAZA, AoL_Movement_WarRayquazaLeaves
	removeobject LOCALID_AOL_WSP_RAYQUAZA
	waitmoncry
	@ GROUDON lumbers off the west side of the summit and out of sight, KYOGRE off the east
	aol_campan -3, 4, 4
	@ cam (19,10)
	playmoncry SPECIES_GROUDON, CRY_MODE_ROAR_1
	aol_move LOCALID_AOL_WSP_GROUDON, AoL_Movement_WarGroudonRunsOff
	removeobject LOCALID_AOL_WSP_GROUDON
	waitmoncry
	aol_campan 5, 0, 4
	@ cam (24,10)
	playmoncry SPECIES_KYOGRE, CRY_MODE_ROAR_1
	aol_move LOCALID_AOL_WSP_KYOGRE, AoL_Movement_WarKyogreRunsOff
	removeobject LOCALID_AOL_WSP_KYOGRE
	waitmoncry
	@ test 113 ( (design note)
	@ lustrious globe"): CYRUS's last three BALLS crack, and the lake trio take the relics home
	call AoL_EventScript_WarLakeTrioTakeRelics
	setflag FLAG_AOL_HIDE_WAR_TRIO
	setflag FLAG_AOL_HIDE_WAR_TITANS
	@ the grunts saw that open, and they've run (crowd round 5)
	setvar VAR_AOL_WAR_SCENE, 5
	@ judgement. The camera is up on ARCEUS when ARCEUS speaks (cam (22,9)) and down on the bosses when they do (cam
	@ (22,14)), so whoever is talking is always above the text box
	aol_campan -2, -1, 4
	@ cam (22,9)
	aol_fx_sparkles 22, 7, 8, -16, 2, 0, 30, 0, 6
	msgbox AoL_Text_WarArceusJudge1, MSGBOX_DEFAULT
	closemessage
	aol_campan 0, 6, 2
	@ cam (22,15)
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox AoL_Text_WarGiovanniOrders, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_AOL_WSP_MEWTWO_FREE, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox AoL_Text_WarMewtwoRefuses, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_QuestionMark
	waitmovement 0
	msgbox AoL_Text_WarGiovanniDesperate, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_MEWTWO_FREE, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	aol_campan 0, -6, 2
	@ cam (22,9)
	msgbox AoL_Text_WarArceusJudge2, MSGBOX_DEFAULT
	closemessage
	msgbox AoL_Text_WarArceusJudge3, MSGBOX_DEFAULT
	closemessage
	aol_fx_stop
	aol_campan 0, 6, 2
	@ cam (22,15)
	@ CYRUS walks in on his own
	applymovement LOCALID_AOL_WSP_CYRUS, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AoL_Text_WarCyrusLast, MSGBOX_DEFAULT
	closemessage
	aol_move LOCALID_AOL_WSP_CYRUS, AoL_Movement_WarCyrusToTear
	aol_intotear LOCALID_AOL_WSP_CYRUS
	@ the other three run for it
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox AoL_Text_WarGiovanniRuns, MSGBOX_DEFAULT
	closemessage
	msgbox AoL_Text_WarMaxieArchieLast, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WSP_GIOVANNI, AoL_Movement_WarFleeGiovanni
	applymovement LOCALID_AOL_WSP_MAXIE, AoL_Movement_WarFleeMaxie
	applymovement LOCALID_AOL_WSP_ARCHIE, AoL_Movement_WarFleeArchie
	aol_campan 0, 3, 2
	@ cam (22,18): all three well above the text box and in from the screen edges
	waitmovement LOCALID_AOL_WSP_GIOVANNI
	waitmovement LOCALID_AOL_WSP_MAXIE
	waitmovement LOCALID_AOL_WSP_ARCHIE
	@ ARCEUS sees them going, takes the MIND PLATE and turns Psychic, and brings them back itself ( (design note)
	@ arceus to use the psychich plate to change to a psychich type and do it himself once he sees them trying to flee")
	aol_campan 0, -9, 4
	@ cam (22,9)
	playmoncry SPECIES_ARCEUS, CRY_MODE_ROAR_1
	waitmoncry
	playse SE_M_CHARGE
	@
	aol_plate_take AOL_PLATE_ID_MIND
	delay 20
	aol_plate_move 0xFF, 0, 40, 26
	aol_fx_tint 0, 9, 20, 50, 24
	aol_fx_converge 22, 7, 8, -16, 0, 14, 52, 22, 2
	aol_fx_rings 22, 7, 8, -16, 0, 1, 3, 9, 0, 22
	delay 44
	playse SE_M_REFLECT
	fadescreenswapbuffers FADE_TO_WHITE
	aol_plate_hide
	removeobject LOCALID_AOL_WSP_ARCEUS
	setflag FLAG_AOL_HIDE_WAR_ARCEUS
	clearflag FLAG_AOL_HIDE_WAR_ARCEUS_P
	aol_pin LOCALID_AOL_WSP_ARCEUS_P, 22, 7, MOVEMENT_TYPE_FACE_DOWN
	addobject LOCALID_AOL_WSP_ARCEUS_P
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_rings 22, 7, 8, -16, 0, 0, 2, 8, 1, 24
	aol_fx_scatter 22, 7, 8, -16, 0, 10, 40, 20
	waitse
	playmoncry SPECIES_ARCEUS_PSYCHIC, CRY_MODE_ENCOUNTER
	waitmoncry
	aol_fx_wait
	@ its Psychic catches all three in the middle of the plaza
	aol_campan 0, 9, 4
	@ cam (22,18)
	aol_fx_tint 0, 10, 16, 300, 30
	playse SE_M_PSYBEAM
	aol_fx_psychic 22, 7, 8, -16, 17, 18, 8, -12, 0
	aol_fx_psychic 22, 7, 8, -16, 16, 19, 8, -12, 6
	aol_fx_psychic 22, 7, 8, -16, 28, 19, 8, -12, 12
	aol_fx_wait
	aol_fx_sparkles 17, 18, 8, -12, 0, 0, 10, 0, 6
	aol_fx_sparkles 16, 19, 8, -12, 0, 0, 10, 0, 6
	aol_fx_sparkles 28, 19, 8, -12, 0, 0, 10, 0, 6
	applymovement LOCALID_AOL_WSP_GIOVANNI, Common_Movement_ExclamationMark
	applymovement LOCALID_AOL_WSP_MAXIE, Common_Movement_ExclamationMark
	applymovement LOCALID_AOL_WSP_ARCHIE, Common_Movement_ExclamationMark
	waitmovement LOCALID_AOL_WSP_ARCHIE
	msgbox AoL_Text_WarGiovanniCaught, MSGBOX_DEFAULT
	closemessage
	msgbox AoL_Text_WarArceusDrags, MSGBOX_DEFAULT
	closemessage
	aol_fx_stop
	@ dragged backwards up the plaza to the tear: ARCHIE and MAXIE first, then GIOVANNI
	playse SE_M_PSYBEAM
	aol_fx_tint 0, 9, 12, 240, 24
	applymovement LOCALID_AOL_WSP_ARCHIE, AoL_Movement_WarDragArchie
	applymovement LOCALID_AOL_WSP_MAXIE, AoL_Movement_WarDragMaxie
	aol_campan 0, -4, 2
	@ cam (22,14)
	waitmovement LOCALID_AOL_WSP_ARCHIE
	waitmovement LOCALID_AOL_WSP_MAXIE
	aol_intotear LOCALID_AOL_WSP_ARCHIE
	aol_intotear LOCALID_AOL_WSP_MAXIE
	playse SE_M_PSYBEAM
	aol_fx_tint 0, 9, 12, 200, 24
	applymovement LOCALID_AOL_WSP_GIOVANNI, AoL_Movement_WarDragGiovanni
	msgbox AoL_Text_WarGiovanniLast, MSGBOX_DEFAULT
	closemessage
	waitmovement LOCALID_AOL_WSP_GIOVANNI
	aol_intotear LOCALID_AOL_WSP_GIOVANNI
	aol_fx_stop
	setflag FLAG_AOL_HIDE_WAR_SP
	@ the tear closes
	aol_fx_converge AOL_TEAR_X, AOL_TEAR_Y, 8, -16, 3, 12, 44, 18, 1
	aol_fx_rings AOL_TEAR_X, AOL_TEAR_Y, 8, -16, 3, 1, 2, 8, 1, 20
	playse SE_M_TELEPORT
	setvar VAR_0x8004, LOCALID_AOL_WSP_RIFT
	setvar VAR_0x8005, 24
	setvar VAR_0x8006, 1
	special AoL_ObjGrow
	waitstate
	removeobject LOCALID_AOL_WSP_RIFT
	setflag FLAG_AOL_HIDE_WAR_RIFT
	waitse
	aol_fx_wait
	delay 30
	@ and the MIND PLATE goes back in its place
	aol_campan 0, -5, 2
	@ cam (22,9)
	playse SE_M_REFLECT
	aol_plate_show AOL_PLATE_ID_MIND, 0xFF, 0, AOL_PLATE_GLOW
	delay 2
	aol_plate_rejoin
	delay 26
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_WSP_ARCEUS_P
	setflag FLAG_AOL_HIDE_WAR_ARCEUS_P
	clearflag FLAG_AOL_HIDE_WAR_ARCEUS
	aol_pin LOCALID_AOL_WSP_ARCEUS, 22, 7, MOVEMENT_TYPE_FACE_DOWN
	addobject LOCALID_AOL_WSP_ARCEUS
	fadescreenswapbuffers FADE_FROM_WHITE
	waitse
	aol_fx_sparkles AOL_PLATE_MIND_X, AOL_PLATE_MIND_Y, 8, 4, 0, 2, 8, 20, 3
	aol_fx_wait
	aol_camreturn 4
	@ the others come up the plaza: ASH, PIKACHU, DAWN, BROCK, GOLD and LUCAS
	clearflag FLAG_AOL_HIDE_WAR_HEROES
	clearflag FLAG_AOL_HIDE_WAR_GOLD
	clearflag FLAG_AOL_HIDE_WAR_SP_LEDGES
	@ (they start on the stairs, below the bottom of the screen, and come up in three files)
	aol_pin LOCALID_AOL_WSP_BROCK, 21, 27, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_DAWN, 21, 28, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_ASH, 22, 27, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_LUCAS, 23, 27, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_ASH_PIKACHU, 23, 28, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_GOLD, 23, 29, MOVEMENT_TYPE_FACE_UP
	addobject LOCALID_AOL_WSP_ASH
	addobject LOCALID_AOL_WSP_ASH_PIKACHU
	addobject LOCALID_AOL_WSP_DAWN
	addobject LOCALID_AOL_WSP_BROCK
	addobject LOCALID_AOL_WSP_GOLD
	addobject LOCALID_AOL_WSP_LUCAS
	applymovement LOCALID_AOL_WSP_BROCK, AoL_Movement_WarFinaleUp6
	applymovement LOCALID_AOL_WSP_DAWN, AoL_Movement_WarFinaleUp6
	applymovement LOCALID_AOL_WSP_ASH, AoL_Movement_WarFinaleUp5
	applymovement LOCALID_AOL_WSP_LUCAS, AoL_Movement_WarFinaleUp6
	applymovement LOCALID_AOL_WSP_ASH_PIKACHU, AoL_Movement_WarFinaleUp6
	applymovement LOCALID_AOL_WSP_GOLD, AoL_Movement_WarFinaleGoldUp
	waitmovement LOCALID_AOL_WSP_ASH
	waitmovement LOCALID_AOL_WSP_ASH_PIKACHU
	waitmovement LOCALID_AOL_WSP_GOLD
	waitmovement LOCALID_AOL_WSP_DAWN
	call AoL_EventScript_WarPinHeroesUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox AoL_Text_WarHeroesAfter, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	@ ARCEUS thanks you all
	aol_campan 0, -12, 2
	@ cam (22,9)
	playmoncry SPECIES_ARCEUS, CRY_MODE_NORMAL
	aol_fx_sparkles 22, 7, 8, -16, 2, 0, 30, 0, 6
	waitmoncry
	msgbox AoL_Text_WarArceusThanks, MSGBOX_DEFAULT
	closemessage
	@ and MEWTWO
	aol_move LOCALID_AOL_WSP_MEWTWO_FREE, AoL_Movement_WarMewtwoToArceus2
	aol_pin LOCALID_AOL_WSP_MEWTWO_FREE, 20, 9, MOVEMENT_TYPE_FACE_UP
	msgbox AoL_Text_WarArceusMewtwo1, MSGBOX_DEFAULT
	closemessage
	msgbox AoL_Text_WarMewtwoArceus, MSGBOX_DEFAULT
	closemessage
	msgbox AoL_Text_WarArceusMewtwo2, MSGBOX_DEFAULT
	closemessage
	aol_fx_stop
	delay 30
	@ MEWTWO goes to RED, asks him to find it one day, and vanishes
	applymovement LOCALID_AOL_WSP_MEWTWO_FREE, AoL_Movement_WarMewtwoToRed2
	aol_campan 0, 10, 1
	@ cam (22,19): MEWTWO and RED both well above the text box
	waitmovement LOCALID_AOL_WSP_MEWTWO_FREE
	aol_pin LOCALID_AOL_WSP_MEWTWO_FREE, 22, 19, MOVEMENT_TYPE_FACE_DOWN
	applymovement LOCALID_AOL_WSP_RED, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AoL_Text_WarMewtwoRed, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox AoL_Text_WarRedMewtwo, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MEWTWO, CRY_MODE_NORMAL
	aol_fx_charge 22, 19, 8, -12, 30, 0
	waitmoncry
	aol_fx_wait
	playse SE_M_TELEPORT
	aol_fx_rings 22, 19, 8, -12, 0, 1, 2, 6
	aol_fx_sparkles 22, 19, 8, -12, 0, 3, 18, 24, 2
	delay 16
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_WSP_MEWTWO_FREE
	setflag FLAG_AOL_HIDE_WAR_MEWTWO_FREE
	fadescreenswapbuffers FADE_FROM_WHITE
	waitse
	aol_fx_wait
	applymovement LOCALID_AOL_WSP_RED, Common_Movement_QuestionMark
	waitmovement 0
	delay 40
	@ ARCEUS goes back up into the sky in its beam, the PLATES circling it, and its music goes with it (the author
	@ 10:12am: "Don't make him say the plates will scatter out again, just make him float back into the sky in his
	@ beam again with the plates")
	aol_campan 0, -10, 2
	@ cam (22,9)
	msgbox AoL_Text_WarArceusLeaves, MSGBOX_DEFAULT
	closemessage
	aol_fx_tint 2, 6, 30, 140, 40
	playse SE_M_MORNING_SUN
	aol_fx_beam 22, 7, 8, 8, 2, 200, 144
	aol_fx_sparkles 22, 7, 8, -16, 2, 2, 36, 160, 3
	delay 30
	playmoncry SPECIES_ARCEUS, CRY_MODE_ENCOUNTER
	aol_move LOCALID_AOL_WSP_ARCEUS, AoL_Movement_WarArceusRises
	playse SE_M_HEAL_BELL
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_WSP_ARCEUS
	setflag FLAG_AOL_HIDE_WAR_ARCEUS
	@ the plates rose away with it
	special AoL_PlatesEnd
	clearflag FLAG_AOL_PLATES_CIRCLING
	call AoL_EventScript_WarPlatesNone
	special DrawWholeMapView
	savebgm MUS_DUMMY
	fadedefaultbgm
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_scatter 22, 7, 8, 0, 2, 17, 40, 30
	aol_fx_scatter 22, 4, 8, 0, 2, 12, 36, 30
	waitse
	waitmoncry
	aol_fx_wait
	delay 30
	@ and MEW goes too, now ARCEUS has, with a word from RED
	aol_campan 0, 9, 3
	applymovement LOCALID_AOL_WSP_RED, Common_Movement_FaceRight
	waitmovement 0
	aol_move LOCALID_AOL_WSP_MEW, AoL_Movement_WarMewHappy
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	waitmoncry
	msgbox AoL_Text_WarRedMewBye, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	aol_move LOCALID_AOL_WSP_MEW, AoL_Movement_WarMewLeaves
	removeobject LOCALID_AOL_WSP_MEW
	setflag FLAG_AOL_HIDE_WAR_MEW
	waitmoncry
	applymovement LOCALID_AOL_WSP_RED, Common_Movement_FaceUp
	waitmovement 0
	delay 20
	@ every hero runs to STEVEN ( (design note)
	@ in on him before Brendan talks about the funeral"); nobody could get to him until now
	applymovement LOCALID_AOL_WSP_BRENDAN, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_WarBrendanSteven1, MSGBOX_DEFAULT
	closemessage
	aol_camreturn 4
	applymovement LOCALID_AOL_WSP_BRENDAN, AoL_Movement_WarToSteven
	applymovement LOCALID_AOL_WSP_RED, AoL_Movement_WarToSteven
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_WarToSteven
	applymovement LOCALID_AOL_WSP_BROCK, AoL_Movement_WarToSteven
	applymovement LOCALID_AOL_WSP_LUCAS, AoL_Movement_WarToSteven
	applymovement LOCALID_AOL_WSP_GOLD, AoL_Movement_WarToSteven
	applymovement LOCALID_AOL_WSP_DAWN, AoL_Movement_WarToSteven
	applymovement LOCALID_AOL_WSP_ASH, AoL_Movement_WarToSteven
	applymovement LOCALID_AOL_WSP_ASH_PIKACHU, AoL_Movement_WarToSteven
	waitmovement LOCALID_AOL_WSP_BRENDAN
	waitmovement LOCALID_AOL_WSP_ASH_PIKACHU
	waitmovement OBJ_EVENT_ID_PLAYER
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	applymovement LOCALID_AOL_WSP_DAWN, Common_Movement_FaceUp
	waitmovement 0
	delay 30
	@ BROCK checks on him (my call)
	msgbox AoL_Text_WarBrockSteven, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox AoL_Text_WarBrendanSteven2, MSGBOX_DEFAULT
	closemessage
	delay 30
	@ METAGROSS will not leave him; BRENDAN puts it back in STEVEN's ball
	playmoncry SPECIES_METAGROSS, CRY_MODE_WEAK
	waitmoncry
	applymovement LOCALID_AOL_WSP_BRENDAN, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AoL_Text_WarBrendanMetagross, MSGBOX_DEFAULT
	closemessage
	playse SE_BALL_OPEN
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_WSP_METAGROSS
	setflag FLAG_AOL_HIDE_WAR_METAGROSS
	fadescreenswapbuffers FADE_FROM_WHITE
	waitse
	delay 30
	@ BRENDAN, by STEVEN
	applymovement LOCALID_AOL_WSP_BRENDAN, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox AoL_Text_WarBrendanFuneral, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_AOL_WSP_BRENDAN, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 60
	setflag FLAG_AOL_WAR_OVER
	setvar VAR_AOL_WAR, 7
	setvar VAR_AOL_WAR_SCENE, 0
AoL_EventScript_WarEndToFuneral:: @ (a label so the last step can be played by itself in testing)
	special AoL_CrowdStop
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_AOL_WSP_RED
	removeobject LOCALID_AOL_WSP_BRENDAN
	removeobject LOCALID_AOL_WSP_STEVEN_FALLEN
	removeobject LOCALID_AOL_WSP_ASH
	removeobject LOCALID_AOL_WSP_ASH_PIKACHU
	removeobject LOCALID_AOL_WSP_BROCK
	removeobject LOCALID_AOL_WSP_DAWN
	removeobject LOCALID_AOL_WSP_GOLD
	removeobject LOCALID_AOL_WSP_LUCAS
	setflag FLAG_AOL_HIDE_WAR_RED
	setflag FLAG_AOL_HIDE_WAR_SP_BRENDAN
	setflag FLAG_AOL_HIDE_WAR_FALLEN
	setflag FLAG_AOL_HIDE_WAR_HEROES
	setflag FLAG_AOL_HIDE_WAR_GOLD
	setflag FLAG_AOL_HIDE_WAR_SP_LEDGES
	delay 60
	@ test 178: "Chapter 5", "Age of Legends", in the black between the war and the funeral
	setvar VAR_0x8004, 5
	setvar VAR_0x8005, 1
	special AoL_ShowChapterCard
	waitstate
	@ test 188: "when the chapter 5 card fades you should already be at the funeral. Blip straight from
	@ the war to the funeral." Mt. Pyre's summit runs AoL_EventScript_Funeral as you arrive (FLAG_AOL_WAR_OVER is set).
	@ Time has passed: your team is rested, and a whiteout now takes you to Lilycove, not back to Sinnoh.
	special HealPlayerParty
	setrespawn HEAL_LOCATION_LILYCOVE_CITY
	warpsilent MAP_MT_PYRE_SUMMIT, 23, 31
	waitstate
	releaseall
	end

@ the heroes where they stand after coming up the plaza
@ the heroes in one block round you, the same shape they'll stand in round STEVEN:
@   row 20  BRENDAN 21, RED 22, RED's PIKACHU 23
@   row 21  BROCK 21, you 22, LUCAS 23, GOLD 24
@   row 22  DAWN 21, ASH 22, ASH's PIKACHU 23
@ (moved 8 left and 9 up, it puts BRENDAN beside STEVEN and BROCK by his side, and leaves the tiles in front of him
@ clear so he can still be seen)
AoL_EventScript_WarPinHeroesUp::
	aol_pin LOCALID_AOL_WSP_BROCK, 21, 21, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_DAWN, 21, 22, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_ASH, 22, 22, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_LUCAS, 23, 21, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_ASH_PIKACHU, 23, 22, MOVEMENT_TYPE_FACE_UP
	aol_pin LOCALID_AOL_WSP_GOLD, 24, 21, MOVEMENT_TYPE_FACE_UP
	return


@ ================================================================ shared effects
AoL_EventScript_WarFlash::
	fadescreenswapbuffers FADE_TO_WHITE
	fadescreenswapbuffers FADE_FROM_WHITE
	return

AoL_EventScript_WarQuake::
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	waitse
	return

AoL_EventScript_WarHeal::
	playfanfare MUS_HEAL
	fadescreenswapbuffers FADE_TO_WHITE
	special HealPlayerParty
	fadescreenswapbuffers FADE_FROM_WHITE
	waitfanfare
	return

@ ================================================================ movements
@ ================================================================ test 103 movements
@ test 103: every walk below has its own lane
@ GIOVANNI (20,13) up to (21,10); MEWTWO follows two steps behind to (20,10)
AoL_Movement_WarGiovanniToTop:
	walk_up
	walk_up
	walk_up
	walk_right
	face_down
	step_end

AoL_Movement_WarMewtwoToTop:
	delay_16
	delay_16
	walk_up
	walk_up
	walk_up
	walk_right
	face_down
	step_end

AoL_Movement_WarCyrusToLine:
	walk_down
	face_down
	step_end

AoL_Movement_WarMaxieToLine:
	walk_right
	walk_right
	walk_right
	walk_right
	face_down
	step_end

AoL_Movement_WarArchieToLine:
	walk_left
	walk_left
	walk_left
	face_down
	step_end

@ along row 22 to the mob in single file, the one in front going furthest: DAWN (14,22), BROCK, ASH, PIKACHU (row 23
@ has the tops of the front pillars in it)
@ out to the flanks once the mob has broken: DAWN along row 21 to (31,21); ASH (13,20), PIKACHU (14,20), BROCK (13,22)
@ up the lane to the admins: you (22,24)->(21,18), GOLD (22,26)->(23,18) behind you, BRENDAN and LUCAS straight up
@ BROCK from the west flank (13,22) along row 22 and up to you
AoL_Movement_WarMaxieSteps:
	walk_right
	walk_down
	face_down
	step_end

AoL_Movement_WarArchieSteps:
	walk_left
	walk_down
	face_down
	step_end

AoL_Movement_WarMaxieBack:
	walk_up
	walk_left
	face_down
	step_end

AoL_Movement_WarArchieBack:
	walk_up
	walk_right
	face_down
	step_end

@ LUCAS (24,17) round behind you to (21,13)
AoL_Movement_WarLucasToCyrus:
	delay_16
	delay_16
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	face_up
	step_end

AoL_Movement_WarUp2:
	walk_up
	walk_up
	face_up
	step_end

AoL_Movement_WarArcherIn5:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	face_left
	step_end

AoL_Movement_WarArcherOut7:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

@ CYRUS (23,16) into the tear at (22,13)
AoL_Movement_WarCyrusToTear:
	walk_slow_up
	walk_slow_left
	walk_slow_up
	walk_slow_up
	step_end

AoL_Movement_WarFinaleUp5:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	face_up
	step_end

AoL_Movement_WarFinaleUp6:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	face_up
	step_end

AoL_Movement_WarFinaleGoldUp:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_up
	walk_fast_up
	face_up
	step_end

@ MEWTWO (19,15) up beside ARCEUS to (20,9), then down to RED: (22,19)
AoL_Movement_WarMewtwoToArceus2:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_up
	face_up
	step_end

AoL_Movement_WarMewtwoToRed2:
	walk_down
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	face_down
	step_end

@ everyone to STEVEN at once: the block of heroes keeps its shape all the way, so nobody crosses anybody
AoL_Movement_WarToSteven:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	face_left
	step_end

@ STEVEN's METAGROSS, from beside him at the stairs (21,23) round the west end of the grunts' line to (11,10)
@ STEVEN, from (22,23) along row 22 under the mob and up the open west side to (12,12); AoL_Movement_WarStevenCharges
@ takes the last step into the Shadow Ball
AoL_Movement_WarArriveUp3:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	face_up
	step_end

@ BRENDAN starts for STEVEN
AoL_Movement_WarBrendanLunges:
	walk_fast_up
	face_up
	step_end

@ LUCAS gets to him first (24,24) -> (21,23)
@ CYRUS, out of the ritual spot (22,10) to the side of the altar (24,11)
@ JESSIE, JAMES and MEOWTH go up and away
AoL_Movement_WarBlastOff:
	jump_in_place_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	step_end

@ GOLD (23,18) off to the east flank
@ LUCAS (21,13) off to the west flank
@ REGIGIGAS ahead of LUCAS down to the west flank (it stands where his path turns down)
AoL_Movement_WarRegiToFlank:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	face_left
	step_end

AoL_Movement_WarLucasToFlank:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	face_left
	step_end

@ the ROCKET admins fall back off the west side of the lane
@ the GALACTIC commanders off the east side
AoL_Movement_WarPylonShakes:
	jump_in_place_down
	jump_in_place_down
	step_end

AoL_Movement_WarStepUpSlow:
	walk_slow_up
	step_end

@ GROUDON off the west side of the summit
AoL_Movement_WarGroudonRunsOff:
	face_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

@ KYOGRE off the east side
AoL_Movement_WarKyogreRunsOff:
	face_right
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
	step_end

@ GIOVANNI (21,16) -> (17,18)
AoL_Movement_WarFleeGiovanni:
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	face_down
	step_end

@ MAXIE (17,17) -> (16,19)
AoL_Movement_WarFleeMaxie:
	walk_fast_left
	walk_fast_down
	walk_fast_down
	face_down
	step_end

@ ARCHIE (27,17) -> (28,19)
AoL_Movement_WarFleeArchie:
	walk_fast_right
	walk_fast_down
	walk_fast_down
	face_down
	step_end

@ dragged backwards up to the tear: ARCHIE (28,19) -> (23,14)
AoL_Movement_WarDragArchie:
	face_down
	lock_facing_direction
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	unlock_facing_direction
	step_end

@ MAXIE (16,19) -> (21,14)
AoL_Movement_WarDragMaxie:
	face_down
	lock_facing_direction
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	unlock_facing_direction
	step_end

@ GIOVANNI (17,18) -> (22,14)
AoL_Movement_WarDragGiovanni:
	face_down
	lock_facing_direction
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	unlock_facing_direction
	step_end

AoL_Movement_WarGiratinaEmerges:
	walk_slow_down
	walk_slow_down
	step_end

AoL_Movement_WarLunge:
	lock_facing_direction
	walk_fast_up
	walk_fast_down
	unlock_facing_direction
	step_end

AoL_Movement_WarStrike:
	walk_in_place_fast_down
	walk_in_place_fast_down
	step_end

AoL_Movement_WarKnockedBack:
	lock_facing_direction
	jump_in_place_up
	face_down
	unlock_facing_direction
	step_end

AoL_Movement_WarStaggerUp:
	jump_in_place_up
	face_up
	step_end

AoL_Movement_WarStagger:
	jump_in_place_down
	face_down
	step_end

AoL_Movement_WarStaggerDown:
	jump_in_place_down
	step_end

AoL_Movement_WarPanic:
	emote_exclamation_mark
	jump_in_place_up
	lock_facing_direction
	walk_fast_down
	unlock_facing_direction
	step_end

@ the last two steps, straight into the Shadow Ball
AoL_Movement_WarStevenCharges:
	walk_fast_up
	face_up
	step_end

AoL_Movement_WarStepDownSlow:
	walk_slow_down
	step_end

@ CYRUS out of the middle of the fight, into line with the other commanders
AoL_Movement_WarArceusDescends:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	step_end

@ test 101
AoL_Movement_WarMewIn:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	face_right
	step_end

AoL_Movement_WarMewDodge:
	jump_in_place_left
	figure_8
	face_right
	step_end

AoL_Movement_WarMewHappy:
	face_right
	emote_heart
	figure_8
	step_end

AoL_Movement_WarMewLeaves:
	walk_faster_up
	face_up
	walk_faster_up
	face_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	step_end

AoL_Movement_WarRayquazaLeaves:
	walk_faster_up
	walk_faster_up
	face_up
	walk_faster_up
	face_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	step_end

@ GIOVANNI runs for the stairs; MAXIE and ARCHIE back away; then all three are dragged backwards to the tear
AoL_Movement_WarArceusRises:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

@ ================================================================ Red and Mew
@ Red is taken with Mew, the one POKeMON he has never had. It doesn't join his team; they become friends
@ and it goes. Near the end, on MT. CORONET, he finds it again and asks it to help in the war.

@ Cinnabar, the moment you walk out of the MANSION after the rescue (VAR_AOL_KANTO_STORY 3).
AoL_EventScript_RedMewCinnabarSetup::
	setflag FLAG_AOL_HIDE_RED_MEW
	goto_if_set FLAG_AOL_RED_MET_MEW, Common_EventScript_NopReturn
	goto_if_unset FLAG_AOL_MEW_RESCUED, Common_EventScript_NopReturn
	goto_if_ne VAR_AOL_KANTO_STORY, 3, Common_EventScript_NopReturn
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 8, Common_EventScript_NopReturn
	goto_if_gt VAR_0x8005, 4, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_RED_MEW
	setvar VAR_TEMP_4, 1
	return

AoL_EventScript_RedMewCinnabar::
	lockall
	setvar VAR_TEMP_4, 2
	delay 20
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	aol_move LOCALID_AOL_MEW_CINNABAR, AoL_Movement_RedMewIn
	waitmoncry
	applymovement LOCALID_AOL_RED_CINNABAR, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	applymovement LOCALID_AOL_RED_CINNABAR, Common_Movement_ExclamationMark
	waitmovement 0
	delay 20
	aol_move LOCALID_AOL_MEW_CINNABAR, AoL_Movement_RedMewCircle
	applymovement LOCALID_AOL_RED_CINNABAR, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AoL_Text_RedMewCinnabar1, MSGBOX_DEFAULT
	closemessage
	delay 30
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	aol_move LOCALID_AOL_MEW_CINNABAR, AoL_Movement_RedMewHeart
	waitmoncry
	msgbox AoL_Text_RedMewCinnabar2, MSGBOX_DEFAULT
	closemessage
	delay 20
	aol_move LOCALID_AOL_MEW_CINNABAR, AoL_Movement_RedMewOff
	removeobject LOCALID_AOL_MEW_CINNABAR
	delay 40
	applymovement LOCALID_AOL_RED_CINNABAR, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox AoL_Text_RedMewCinnabar3, MSGBOX_DEFAULT
	closemessage
	aol_move LOCALID_AOL_RED_CINNABAR, AoL_Movement_RedLeavesCinnabar
	removeobject LOCALID_AOL_RED_CINNABAR
	setflag FLAG_AOL_HIDE_RED_MEW
	setflag FLAG_AOL_RED_MET_MEW
	releaseall
	end

@ Mt. Coronet 6F, on the way up to the war (VAR_AOL_WAR 1).
AoL_EventScript_RedMewCoronetSetup::
	setflag FLAG_AOL_HIDE_RED_MEW
	@ Chapter 4 notes s8: you do the walk up on your own, and RED doesn't meet you on the way with MEW.
	@ (The scene below is kept but never runs.)
	return
	goto_if_ne VAR_AOL_WAR, 1, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_RED_MEW_CORONET, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_RED_MEW
	return

AoL_Movement_RedMewIn:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_slow_left
	face_left
	step_end

AoL_Movement_RedMewCircle:
	figure_8
	walk_up
	walk_left
	face_down
	step_end

AoL_Movement_RedMewHeart:
	jump_in_place_down
	emote_heart
	figure_8
	face_down
	step_end

AoL_Movement_RedMewOff:
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	step_end

AoL_Movement_RedLeavesCinnabar:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

@ paths split by compact_war.py (same moves, different start)

@ ---------------------------------------------------------------- test 105 movements
AoL_Movement_WarJumpLeft:
	jump_2_left
	face_right
	step_end

@ from (20,23): up the open middle-west of the plaza to (12,12)
AoL_Movement_WarStevenRuns105:
	@ test 107: up the lane (the plaza's lower corners are all fighting now) and along row 15, in front of MAXIE
	delay_16
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_up
	face_up
	step_end

@ from (25,21) along row 21 to (19,21), under BRENDAN
@ ---------------------------------------------------------------- test 107 movements
@ (unseen) from the arrival spot (22,31) to where HO-OH lands (22,22), round REGIGIGAS at the top of the stairs
@ notes s8: up the stairs from MT. CORONET (22,31), round REGIGIGAS (22,25), to the top at (20,22)
AoL_Movement_WarWalkUpAlone:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	face_right
	step_end

AoL_Movement_War107StepRightUp:
	walk_right
	face_up
	step_end

AoL_Movement_War107StepLeftUp:
	walk_left
	face_up
	step_end

@ REGIGIGAS (22,25) -> (27,21), to LUCAS's fight on the east side
AoL_Movement_War107RegiEast:
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	face_right
	step_end

@ ASH, PIKACHU, DAWN and BROCK back down the stairs to TEAM ROCKET
AoL_Movement_War107HeroDown:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

@ PROTON (19,16) and MARS (23,16) come down to block the lane at (21,18) and (23,18)
AoL_Movement_War107ProtonBlocks:
	walk_right
	walk_right
	walk_down
	walk_down
	face_down
	step_end

AoL_Movement_War107MarsBlocks:
	walk_down
	walk_down
	face_down
	step_end

AoL_Movement_War107ProtonOut:
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

AoL_Movement_War107MarsOut:
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

AoL_Movement_War107BrendanBack:
	walk_down
	face_left
	step_end

@ SpearPillar ON_RESUME (after a battle, a cutaway or a Continue): the plates back in their circle round ARCEUS. At
@ stage 6 ARCEUS is still holding the ZAP PLATE.
AoL_EventScript_WarPlatesOnResume::
	goto_if_unset FLAG_AOL_PLATES_CIRCLING, Common_EventScript_NopReturn
	goto_if_ge VAR_AOL_WAR, 7, Common_EventScript_NopReturn
	setvar VAR_0x8004, 0xFF
	call_if_eq VAR_AOL_WAR, 6, AoL_EventScript_WarPlatesLeaveOutZap
	special AoL_PlatesCircleNow
	return

AoL_EventScript_WarPlatesLeaveOutZap::
	setvar VAR_0x8004, AOL_PLATE_ID_ZAP
	return
