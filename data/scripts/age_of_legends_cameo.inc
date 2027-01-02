@ Age of Legends tests 182-185: people and Pokemon put on the map just for a scene, and flight (src/aol_cameo.c).
@ Included before every script file that uses them.

	.set AOL_GFX_MEW, SPECIES_MEW + 0x4000
	.set AOL_GFX_CHARIZARD, SPECIES_CHARIZARD + 0x4000
	.set AOL_GFX_HOOH, SPECIES_HO_OH + 0x4000
	.set LOCALID_CAMEO_MEW, 231
	.set LOCALID_CAMEO_RED, 232
	.set LOCALID_CAMEO_ZARD, 233
	.set LOCALID_CAMEO_GOLD, 234
	.set LOCALID_CAMEO_HOOH, 235

	@ People and Pokemon put on the map just for a scene (src/aol_cameo.c). x, y from you (or the map's own
	@ with flags 4); flags 1 no shadow, 2 starts hidden, 8 drawn in front.
	@ (Pokemon-style sprites have no walk_faster: those frames are them going into a Poke Ball)
	.macro aol_cameo gfx:req, id:req, x:req, y:req, dir=0, flags=0
	setvar VAR_0x8004, \gfx
	setvar VAR_0x8005, \id
	setvar VAR_0x8006, \x
	setvar VAR_0x8007, \y
	setvar VAR_0x8008, \dir
	setvar VAR_0x8009, \flags
	special AoL_CameoSpawn
	.endm

	@ effects at someone put on the map here (or you, 255): the spot moves with them
	.macro aol_cameo_point id:req, ox:req, oy:req
	setvar VAR_0x8004, \id
	setvar VAR_0x8005, \ox
	setvar VAR_0x8006, \oy
	special AoL_CameoPoint
	.endm
	.macro aol_cameo_sparkles id:req, ox:req, oy:req, color=2, mode=0, radius=16, frames=0, every=4
	aol_cameo_point \id, \ox, \oy
	setvar VAR_0x8006, \color
	setvar VAR_0x8007, \mode
	setvar VAR_0x8008, \radius
	setvar VAR_0x8009, \frames
	setvar VAR_0x800A, \every
	special AoL_FxSparkles
	.endm
	.macro aol_cameo_burst id:req, ox:req, oy:req, kind=0, delay=0
	aol_cameo_point \id, \ox, \oy
	setvar VAR_0x8006, \kind
	setvar VAR_0x8007, \delay
	special AoL_FxBurst
	.endm

	.macro aol_cameo_out id:req
	setvar VAR_0x8004, \id
	special AoL_CameoRemove
	.endm

	@ test 183: someone flies. They're drawn (x0, y0) pixels off their own tile and glide to (x1, y1) over
	@ `frames` (up is negative), flapping. flags 1 slows into the end, 2 starts slow, 4 then hovers there,
	@ 8 it has landed: back on its own tile, its shadow back.
	.macro aol_fly id:req, x0:req, y0:req, x1:req, y1:req, frames:req, flags=0
	setvar VAR_0x8004, \id
	setvar VAR_0x8005, \x0
	setvar VAR_0x8006, \y0
	setvar VAR_0x8007, \x1
	setvar VAR_0x8008, \y1
	setvar VAR_0x8009, \frames
	setvar VAR_0x800A, \flags
	special AoL_CameoFly
	waitstate
	.endm

	@ the same, at a spot held in two variables (the map's own coordinates)
	.macro aol_cameo_vars gfx:req, id:req, xvar:req, yvar:req, dir=0, flags=5
	copyvar VAR_0x8006, \xvar
	copyvar VAR_0x8007, \yvar
	setvar VAR_0x8004, \gfx
	setvar VAR_0x8005, \id
	setvar VAR_0x8008, \dir
	setvar VAR_0x8009, \flags | 4
	special AoL_CameoSpawn
	.endm
