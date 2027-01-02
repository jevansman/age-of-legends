@ Age of Legends test 137: story review fixes.

@ ---------------------------------------------------------------- J3: Gold rings after the Radio Tower
@ The Azure Flute scene in the Ruins of Alph lab (VAR_AOL_SILVER 4 -> 5) was easy to miss. Gold now phones
@ the first time you're outdoors in Johto after the Radio Tower (FourRegions_GetPendingStoryScript).
AoL_EventScript_GoldCallAlph::
	lockall
	delay 30
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_GoldCallAlph
	call AoL_EventScript_PhoneHangUp
	setflag FLAG_AOL_GOLD_CALLED_ALPH
	releaseall
	end

AoL_Text_GoldCallAlph:
	.string "… … … … … … … … … … … Beep!\p"
	.string "Phone: Gold\p"
	.string "Gold: {PLAYER}! Nice work at the Radio\n"
	.string "Tower.\p"
	.string "Listen, meet me at the Ruins of Alph.\n"
	.string "The research lab.\p"
	.string "Something's wrong.\n"
	.string "I'll explain when you get here.\p"
	.string "Click!$"

@ ---------------------------------------------------------------- #7: Johto homecoming
@ After the Johto League, Mom rings first (she watched it on TV), then Oak's Hoenn call follows straight on.
AoL_EventScript_MomCallJohto::
	lockall
	delay 30
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_MomCallJohto
	call AoL_EventScript_PhoneHangUp
	setflag FLAG_AOL_MOM_CALLED_JOHTO
	delay 60
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_OakCallHoenn
	call AoL_EventScript_PhoneHangUp
	setflag FLAG_AOL_OAK_CALLED_HOENN
	releaseall
	end

AoL_Text_MomCallJohto:
	.string "… … … … … … … … … … … Beep!\p"
	.string "Phone: Mom\p"
	.string "Mom: {PLAYER}! I saw it all on TV!\n"
	.string "Johto's Champion now, too!\p"
	.string "Two regions! I don't know where you get\n"
	.string "it from. Well, maybe a little from me.\p"
	.string "Are you eating properly?\n"
	.string "Getting enough sleep?\p"
	.string "Oh, listen to me. Go on, sweetheart.\n"
	.string "I'm so proud of you.\p"
	.string "Click!$"

@ ---------------------------------------------------------------- Seafoam a badge early (Articuno)
@ With Koga's badge you can surf Route 19 and Route 20 east of Seafoam (FourRegions_SeaRoughKind). Until Sabrina's
@ badge, a line of breakers west of the island (coord events at x 52) turns you back before Cinnabar.
AoL_EventScript_Route20Breakers::
	goto_if_set FLAG_KANTO_BADGE06_GET, AoL_EventScript_Route20BreakersEnd
	lockall
	msgbox AoL_Text_Route20Breakers, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_Route20Back
	waitmovement 0
	releaseall
AoL_EventScript_Route20BreakersEnd:
	end

AoL_Movement_Route20Back:
	walk_right
	step_end

AoL_Text_Route20Breakers:
	.string "Huge breakers are crashing in west of\n"
	.string "Seafoam.\p"
	.string "It's far too rough to Surf out there\n"
	.string "right now.$"

@ ================================================================ KANTO: Seafoam B4F, the Icicle Plate and Articuno
@ (design note) ARCHER (test 163) and a grunt dig the Plate out of the ice on Articuno's ledge; the
@ digging wakes Articuno, which freezes their drill and flies off to roam Kanto. They keep the Plate (Escape Rope).
@ You come up the steps from the water (coord events at (10,3) and (11,3)). Articuno sleeps at (9,2), the digger
@ is at (13,2) facing the wall, the lookout at (12,3).
	.set SF_G1, LOCALID_AOL_SEAFOAM_GRUNT1
	.set SF_G2, LOCALID_AOL_SEAFOAM_GRUNT2
	.set SF_BIRD, LOCALID_AOL_SEAFOAM_ARTICUNO

AoL_EventScript_SeafoamIcicle::
	lockall
	setvar VAR_TEMP_3, 1
	hidefollower 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	aol_plate_show AOL_PLATE_ID_ICICLE, 13, 1
	aol_plate_move 13, 1, 1, 10
	playse SE_M_ROCK_THROW
	aol_fx_burst 13, 1, 8, 8, 7
	aol_fx_wait
	msgbox AoL_Text_SF_Digger1, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement SF_G2, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_SF_Lookout1, MSGBOX_DEFAULT
	closemessage
	playse SE_M_ROCK_THROW
	aol_fx_burst 13, 1, 8, 8, 7
	aol_fx_shake 2, 10, 2
	aol_fx_wait
	playse SE_M_REFLECT
	aol_plate_show AOL_PLATE_ID_ICICLE, 13, 1, AOL_PLATE_GLOW
	aol_plate_move 13, 1, 1, 10
	aol_fx_sparkles 13, 1, 8, 4, 2, 3, 14, 40
	aol_fx_wait
	aol_plate_pocket
	delay 16
	applymovement SF_G1, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_SF_Digger2, MSGBOX_DEFAULT
	closemessage
	@ the ice behind them cracks: Articuno wakes
	aol_fx_shake 3, 24, 2
	playse SE_M_ICY_WIND
	aol_fx_sparkles 9, 2, 8, -4, 2, 2, 18, 40
	delay 20
	playmoncry SPECIES_ARTICUNO, CRY_MODE_ENCOUNTER
	waitmoncry
	applymovement SF_G2, Common_Movement_ExclamationMark
	applymovement SF_G1, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_SF_Lookout2, MSGBOX_DEFAULT
	closemessage
	@ an icy blast over the grunts and their drill
	playse SE_M_BLIZZARD
	aol_fx_sparkles 13, 2, 8, 0, 2, 1, 24, 50, 2
	aol_fx_burst 13, 1, 8, 8, 4
	aol_fx_shake 2, 20, 2
	aol_fx_wait
	msgbox AoL_Text_SF_Digger3, MSGBOX_DEFAULT
	closemessage
	playse SE_WARP_OUT
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject SF_G1
	removeobject SF_G2
	fadescreenswapbuffers FADE_FROM_WHITE
	delay 30
	@ Articuno looks at you, then rises out through the cave roof
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	playmoncry SPECIES_ARTICUNO, CRY_MODE_NORMAL
	waitmoncry
	setvar VAR_0x8004, SF_BIRD
	special AoL_ObjectAbove
	aol_float_start SF_BIRD, 0, 0, FLOAT_FLAP
	aol_float_line SF_BIRD, 0, -10, 16, 1
	aol_fx_sparkles 9, 2, 8, -12, 2, 2, 16, 30
	aol_float_line SF_BIRD, 0, -120, 40, 2
	removeobject SF_BIRD
	setseenmon SPECIES_ARTICUNO
	setflag FLAG_AOL_ARTICUNO_ROAMING
	setflag FLAG_AOL_PLATE_ICICLE_SEEN
	setflag FLAG_HIDE_ARTICUNO
	delay 20
	bufferspeciesname STR_VAR_1, SPECIES_ARTICUNO
	bufferstring STR_VAR_2, AoL_Text_Kanto
	call AoL_EventScript_SightingsBeep
	releaseall
	end

@ test 163: ARCHER leads the dig, so Articuno freezes a named admin's gear.
AoL_Text_SF_Digger1:
	.string "Archer: Careful. Chip it free, don't\n"
	.string "crack it.\p"
	.string "The Boss wants this one whole.$"
AoL_Text_SF_Lookout1:
	.string "Grunt: Archer, sir! A kid followed us\n"
	.string "all the way down here!\p"
	.string "Beat it! This Plate's going to the Boss!$"
AoL_Text_SF_Digger2:
	.string "Archer: The Icicle Plate.\p"
	.string "And a child, watching.\n"
	.string "How quaint.\p"
	.string "Remember the name Archer, child.\n"
	.string "You won't see it coming next time.$"
AoL_Text_SF_Lookout2:
	.string "Grunt: W-what's that noise?\n"
	.string "The ice is moving!\p"
	.string "That's no statue… That's Articuno!$"
AoL_Text_SF_Digger3:
	.string "Grunt: The drill! It's frozen solid!\p"
	.string "Archer: Leave it. We have what we\n"
	.string "came for. Withdraw!$"
AoL_Text_Kanto::
	.string "Kanto$"

AoL_Text_Sinnoh::
	.string "Sinnoh$"

@ ================================================================ KANTO: the Power Plant, the Zap Plate and Zapdos
@ (design note) Zapdos nests on the
@ generator at (5,10); a grunt is prying the Zap Plate out of the generator (7,11) from (6,11), another keeps watch
@ at (4,11). You walk up onto the grating (coord events along row 12). They get the Plate out, Zapdos wakes and
@ chases them out along the corridor, then flies off.
	.set PP_G1, LOCALID_AOL_PP_GRUNT1
	.set PP_G2, LOCALID_AOL_PP_GRUNT2
	.set PP_BIRD, LOCALID_AOL_PP_ZAPDOS

AoL_EventScript_PowerPlantZap::
	lockall
	setvar VAR_TEMP_3, 1
	hidefollower 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	playse SE_PIN
	applymovement PP_G2, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_PP_Lookout1, MSGBOX_DEFAULT
	closemessage
	aol_plate_show AOL_PLATE_ID_ZAP, 7, 11
	playse SE_M_THUNDERBOLT
	aol_fx_sparkles 7, 11, 8, 0, 4, 0, 12, 24
	aol_fx_wait
	msgbox AoL_Text_PP_Digger1, MSGBOX_DEFAULT
	closemessage
	playse SE_M_THUNDERBOLT2
	aol_fx_sparkles 7, 11, 8, 0, 4, 3, 16, 30
	aol_plate_show AOL_PLATE_ID_ZAP, 7, 11, AOL_PLATE_GLOW
	aol_fx_wait
	aol_plate_pocket
	delay 16
	applymovement PP_G1, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_PP_Digger2, MSGBOX_DEFAULT
	closemessage
	@ the lights flicker and Zapdos wakes
	aol_fx_shake 2, 16, 2
	playse SE_M_CHARGE
	aol_fx_sparkles 5, 10, 8, -4, 4, 4, 20, 40
	aol_fx_wait
	playmoncry SPECIES_ZAPDOS, CRY_MODE_ENCOUNTER
	waitmoncry
	applymovement PP_G1, Common_Movement_ExclamationMark
	applymovement PP_G2, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_PP_Lookout2, MSGBOX_DEFAULT
	closemessage
	playse SE_M_THUNDER_WAVE
	aol_fx_burst 6, 11, 8, 0, 0
	aol_fx_burst 4, 11, 8, 0, 0, 4
	aol_fx_shake 3, 20, 2
	aol_fx_wait
	@ they run for it, down off the grating and away east along the corridor, and Zapdos goes after them
	sn_walkto PP_G2, 9, 13, SN_SPEED_FAST, DIR_EAST, 0, 0
	sn_walkto PP_G1, 10, 13, SN_SPEED_FAST, DIR_EAST, 0, 1
	waitmovement PP_G1
	waitmovement PP_G2
	@ test 163 (Plates plan): in the panic the Plate slips out of his hands and clatters onto the grating
	aol_plate_show AOL_PLATE_ID_ZAP, 10, 13
	playse SE_M_ROCK_THROW
	applymovement PP_G2, AoL_Movement_PP_Run
	applymovement PP_G1, AoL_Movement_PP_Run
	delay 16
	setvar VAR_0x8004, PP_BIRD
	special AoL_ObjectAbove
	aol_float_start PP_BIRD, 0, 0, FLOAT_FLAP
	playmoncry SPECIES_ZAPDOS, CRY_MODE_NORMAL
	aol_float_line PP_BIRD, 0, -12, 12, 1
	aol_float_line PP_BIRD, 64, 40, 20, 0
	aol_float_line PP_BIRD, 200, 30, 24, 2
	waitmovement PP_G1
	removeobject PP_G1
	removeobject PP_G2
	removeobject PP_BIRD
	waitmoncry
	setseenmon SPECIES_ZAPDOS
	setflag FLAG_AOL_ZAPDOS_ROAMING
	setflag FLAG_AOL_PLATE_ZAP_SEEN
	setflag FLAG_HIDE_ZAPDOS
	delay 30
	@ you pick it up: you hold the Zap Plate until MEWTWO takes it back at the Pokemon Mansion
	msgbox AoL_Text_PP_Dropped, MSGBOX_DEFAULT
	closemessage
	aol_plate_hide
	giveitem ITEM_ZAP_PLATE
	setflag FLAG_AOL_HELD_ZAP_PLATE
	bufferspeciesname STR_VAR_1, SPECIES_ZAPDOS
	bufferstring STR_VAR_2, AoL_Text_Kanto
	call AoL_EventScript_SightingsBeep
	releaseall
	end

AoL_Movement_PP_Run:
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

AoL_Text_PP_Lookout1:
	.string "Grunt: Shh! Keep it down, kid!\n"
	.string "You'll wake the bird!$"
AoL_Text_PP_Digger1:
	.string "Grunt: Ow! Ow! This thing's wedged right\n"
	.string "in the generator…\p"
	.string "Hold still… just a little more…$"
AoL_Text_PP_Digger2:
	.string "Grunt: Yes! The Zap Plate!\p"
	.string "No wonder this whole plant kept\n"
	.string "shorting out.$"
AoL_Text_PP_Dropped:
	.string "The grunt dropped the Plate as he ran!\n"
	.string "It's lying on the grating.$"
AoL_Text_PP_Lookout2:
	.string "Grunt: Uh… the bird's awake.\p"
	.string "It's awake and it looks REALLY angry!\n"
	.string "RUN!$"

@ ================================================================ KANTO: Cinnabar's volcano, the Flame Plate and Moltres
@ (design note) The first time you set foot on Cinnabar (Sabrina's badge opens the sea; checked in
@ FourRegions_GetPendingStoryScript, so it waits until you're off the water), Rocket is drilling into the island's
@ volcano for the Flame Plate. The drill wakes Moltres instead; it erupts out of the bore hole and flies off to
@ roam Kanto. The Plate was never here: a dropped order sends them to Hoenn's Mt. Chimney, Magma's job.
@ The drill (a pylon) stands on the sandy patch at (16,5), grunts at (15,6) and (18,6), Moltres comes up at (17,5).
	.set CIN_DRILL, LOCALID_AOL_CIN_DRILL
	.set CIN_G1, LOCALID_AOL_CIN_GRUNT1
	.set CIN_G2, LOCALID_AOL_CIN_GRUNT2
	.set CIN_BIRD, LOCALID_AOL_CIN_MOLTRES

AoL_EventScript_CinnabarDigSetup::
	setflag FLAG_AOL_HIDE_CIN_MOLTRES
	setflag FLAG_AOL_HIDE_CIN_DIG
	goto_if_set FLAG_AOL_MOLTRES_ROAMING, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_CAUGHT_ROAMER_MOLTRES, Common_EventScript_NopReturn
	goto_if_set FLAG_KANTO_GAME_CLEAR, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_CIN_DIG
	return

AoL_EventScript_CinnabarMoltres::
	lockall
	hidefollower 0
	playse SE_PIN
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	aol_campanto 17, 7, 3
	playse SE_M_ROCK_THROW
	aol_fx_burst 16, 5, 8, 8, 7
	aol_fx_shake 1, 12, 2
	aol_fx_wait
	msgbox AoL_Text_CIN_G1a, MSGBOX_DEFAULT
	closemessage
	applymovement CIN_G2, Common_Movement_FaceUp
	waitmovement 0
	msgbox AoL_Text_CIN_G2a, MSGBOX_DEFAULT
	closemessage
	@ the ground heaves and the bore hole spits fire
	aol_fx_shake 3, 30, 2
	playse SE_M_HEAT_WAVE
	aol_fx_burst 17, 5, 8, 0, 6
	aol_fx_burst 17, 5, 8, -8, 6, 6
	aol_fx_burst 17, 5, 8, -16, 6, 12
	aol_fx_wait
	addobject CIN_BIRD
	setvar VAR_0x8004, CIN_BIRD
	special AoL_ObjectAbove
	aol_float_start CIN_BIRD, 0, 24, FLOAT_FLAP | FLOAT_HIDDEN
	aol_float_flags CIN_BIRD, FLOAT_FLAP
	playse SE_M_FLAMETHROWER
	aol_float_line CIN_BIRD, 0, -14, 24, 1
	playmoncry SPECIES_MOLTRES, CRY_MODE_ENCOUNTER
	aol_fx_sparkles 17, 5, 8, -14, 1, 3, 20, 30
	waitmoncry
	applymovement CIN_G1, Common_Movement_ExclamationMark
	applymovement CIN_G2, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_CIN_G1b, MSGBOX_DEFAULT
	closemessage
	@ Moltres turns its fire on the drill
	playse SE_M_FLAMETHROWER
	aol_fx_burst 16, 5, 8, 0, 6
	aol_fx_burst 16, 5, 8, -10, 2, 8
	aol_fx_shake 2, 16, 2
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject CIN_DRILL
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_burst 16, 5, 8, 0, 4
	msgbox AoL_Text_CIN_G2b, MSGBOX_DEFAULT
	closemessage
	playse SE_WARP_OUT
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject CIN_G1
	removeobject CIN_G2
	fadescreenswapbuffers FADE_FROM_WHITE
	@ up, round over the island, and away over the sea
	playmoncry SPECIES_MOLTRES, CRY_MODE_NORMAL
	aol_float_line CIN_BIRD, 0, -40, 20, 1
	aol_float_line CIN_BIRD, -160, -120, 40, 2
	removeobject CIN_BIRD
	waitmoncry
	setflag FLAG_AOL_HIDE_CIN_MOLTRES
	setflag FLAG_AOL_HIDE_CIN_DIG
	setseenmon SPECIES_MOLTRES
	setflag FLAG_AOL_MOLTRES_ROAMING
	delay 20
	@ what the grunts left behind
	playse SE_PIN
	msgbox AoL_Text_CIN_Orders, MSGBOX_DEFAULT
	closemessage
	aol_camreturn 3
	bufferspeciesname STR_VAR_1, SPECIES_MOLTRES
	bufferstring STR_VAR_2, AoL_Text_Kanto
	call AoL_EventScript_SightingsBeep
	releaseall
	end

AoL_Text_CIN_G1a:
	.string "Grunt: Keep drilling!\n"
	.string "The Boss says the Flame Plate's down\l"
	.string "there, right in the heart of the\l"
	.string "volcano!$"
AoL_Text_CIN_G2a:
	.string "Grunt: It's getting really hot over\n"
	.string "here…\p"
	.string "Is the ground supposed to glow like\n"
	.string "that?$"
AoL_Text_CIN_G1b:
	.string "Grunt: That's no Plate!\n"
	.string "That's Moltres!$"
AoL_Text_CIN_G2b:
	.string "Grunt: The drill's toast!\n"
	.string "Forget it, we're out of here!$"
AoL_Text_CIN_Orders:
	.string "A scorched page blew out of a grunt's\n"
	.string "pocket.\p"
	.string "“Orders: the Flame Plate.\n"
	.string "Try under Cinnabar's volcano first.\p"
	.string "“If it isn't there, it's under Mt.\n"
	.string "Chimney in Hoenn. Leave that one to\l"
	.string "Magma.”$"

@ ================================================================ JOHTO: the Burned Tower, Morty and Entei
@ the author: Entei "Burned Tower", "Morty is down there", no Rocket. Entei lies under the ash at (17,13);
@ Morty watches from (20,13). It rises, looks at you both and leaps away through the burned-out roof.
	.set BT_ENTEI, LOCALID_AOL_BT_ENTEI
	.set BT_MORTY, LOCALID_AOL_BT_MORTY

AoL_EventScript_BurnedTowerEntei::
	lockall
	setvar VAR_TEMP_1, 0
	setvar VAR_TEMP_3, 1
	hidefollower 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_BT_Morty1, MSGBOX_DEFAULT
	closemessage
	@ the ash stirs
	aol_fx_shake 1, 16, 2
	playse SE_M_EMBER
	aol_fx_burst 17, 13, 8, 0, 4
	aol_fx_wait
	playse SE_PIN
	applymovement BT_MORTY, Common_Movement_ExclamationMark
	waitmovement 0
	aol_fx_shake 2, 20, 2
	playse SE_M_HEAT_WAVE
	aol_fx_burst 17, 13, 8, 0, 6
	aol_fx_burst 17, 13, 8, -8, 6, 6
	aol_fx_wait
	addobject BT_ENTEI
	setvar VAR_0x8004, BT_ENTEI
	special AoL_ObjectAbove
	aol_float_start BT_ENTEI, 0, 16, FLOAT_HIDDEN
	aol_float_flags BT_ENTEI, 0
	aol_float_line BT_ENTEI, 0, 0, 20, 1
	playmoncry SPECIES_ENTEI, CRY_MODE_ENCOUNTER
	aol_fx_sparkles 17, 13, 8, -4, 1, 2, 18, 30
	waitmoncry
	msgbox AoL_Text_BT_Morty2, MSGBOX_DEFAULT
	closemessage
	@ it looks at you, then bounds up and out through the roof
	turnobject BT_ENTEI, DIR_EAST
	delay 30
	playmoncry SPECIES_ENTEI, CRY_MODE_NORMAL
	aol_float_line BT_ENTEI, 16, -24, 10, 1
	aol_float_line BT_ENTEI, 40, -160, 24, 2
	removeobject BT_ENTEI
	waitmoncry
	setseenmon SPECIES_ENTEI
	setflag FLAG_AOL_ENTEI_ROAMING
	setflag FLAG_AOL_BURNED_TOWER_DONE
	delay 30
	applymovement BT_MORTY, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_BT_Morty3, MSGBOX_DEFAULT
	closemessage
	sn_walkto BT_MORTY, 26, 7, SN_SPEED_NORMAL, DIR_NORTH, 0, 0
	waitmovement BT_MORTY
	playse SE_EXIT
	removeobject BT_MORTY
	bufferspeciesname STR_VAR_1, SPECIES_ENTEI
	bufferstring STR_VAR_2, AoL_Text_Johto
	call AoL_EventScript_SightingsBeep
	releaseall
	end

AoL_Text_BT_Morty1:
	.string "Morty: Shh… Can you feel it, too?\p"
	.string "I'm Morty, Ecruteak's Gym Leader.\n"
	.string "My family has watched over this tower\l"
	.string "for generations.\p"
	.string "The old stories say a legend sleeps\n"
	.string "under the ash. I come down here every\l"
	.string "day, hoping to see it.$"
AoL_Text_BT_Morty2:
	.string "Morty: Entei…\p"
	.string "It's real. It was here all along.$"
AoL_Text_BT_Morty3:
	.string "Morty: I've waited my whole life for\n"
	.string "that.\p"
	.string "I'm glad someone else was here to see\n"
	.string "it.\p"
	.string "I'll be at my Gym. Come and challenge me\n"
	.string "whenever you're ready.$"

@ ================================================================ JOHTO: Olivine Lighthouse, Raikou
@ Called from AoL_EventScript_LH_Rockets (age_of_legends_johto_t122.inc) once the grunts have run, in place of
@ you pulling the cables. Raikou lands at (154,10), left of Amphy (156,10); the machine is at (157,10).
	.set LH_RAIKOU, LOCALID_AOL_LH_RAIKOU

AoL_EventScript_LH_Raikou::
	@ thunder right overhead
	playse SE_THUNDER
	fadescreenswapbuffers FADE_TO_WHITE
	delay 4
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_shake 2, 16, 2
	delay 20
	playse SE_THUNDER
	addobject LH_RAIKOU
	setvar VAR_0x8004, LH_RAIKOU
	special AoL_ObjectAbove
	aol_float_start LH_RAIKOU, -64, -96, FLOAT_HIDDEN
	aol_float_flags LH_RAIKOU, 0
	aol_float_line LH_RAIKOU, 0, 0, 16, 2
	playse SE_M_ROCK_THROW
	aol_fx_burst 154, 10, 8, 0, 7
	aol_fx_shake 3, 12, 2
	playmoncry SPECIES_RAIKOU, CRY_MODE_ENCOUNTER
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	waitmoncry
	@ it goes for the machine soaking up Amphy's power
	playse SE_M_THUNDERBOLT
	aol_fx_stream 154, 10, 8, -8, 157, 10, 8, -8, 2, 20
	aol_fx_sparkles 157, 10, 8, -10, 4, 3, 16, 24, 2
	aol_fx_wait
	playse SE_M_EXPLOSION
	aol_fx_burst 157, 10, 8, -8, 2
	aol_fx_shake 2, 16, 2
	removeobject LOCALID_AOL_LH_PYLON
	aol_fx_burst 157, 10, 8, -8, 4, 6
	aol_fx_wait
	delay 20
	@ a long look at you, then gone
	turnobject LH_RAIKOU, DIR_SOUTH
	delay 40
	playmoncry SPECIES_RAIKOU, CRY_MODE_NORMAL
	playse SE_THUNDER
	aol_float_line LH_RAIKOU, -40, -40, 8, 1
	aol_float_line LH_RAIKOU, -160, -160, 18, 2
	removeobject LH_RAIKOU
	waitmoncry
	setseenmon SPECIES_RAIKOU
	setflag FLAG_AOL_RAIKOU_ROAMING
	delay 20
	bufferspeciesname STR_VAR_1, SPECIES_RAIKOU
	bufferstring STR_VAR_2, AoL_Text_Johto
	call AoL_EventScript_SightingsBeep
	return

@ ================================================================ JOHTO: Lake of Rage, the second Suicune
@ Called from AoL_EventScript_LakeGold (age_of_legends_rocket_johto.inc). Rocket's signal has fouled the lake;
@ Suicune rises at (30,32), out on the water, cleans it and races away across the lake.
	.set LAKE_SUICUNE, LOCALID_AOL_LAKE_SUICUNE

AoL_EventScript_LakeSuicune::
	applymovement LOCALID_AOL_LAKE_GOLD, Common_Movement_FaceUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	aol_campanto 30, 34, 3  @ test 225: two tiles higher, its crest was off the top of the screen
	delay 20
	playse SE_M_SURF
	aol_fx_burst 30, 32, 8, 0, 5
	aol_fx_wait
	addobject LAKE_SUICUNE
	setvar VAR_0x8004, LAKE_SUICUNE
	special AoL_ObjectAbove
	aol_float_start LAKE_SUICUNE, 0, 12, FLOAT_HIDDEN | FLOAT_BOB
	aol_float_line LAKE_SUICUNE, 0, -2, 24, 1
	playmoncry SPECIES_SUICUNE, CRY_MODE_ENCOUNTER
	waitmoncry
	@ the water clears around it
	playse SE_M_MIST
	aol_fx_rings 30, 32, 8, 0, 2, 0, 4, 10, 1
	aol_fx_sparkles 30, 32, 8, -4, 2, 2, 40, 60, 3
	aol_fx_wait
	delay 20
	playmoncry SPECIES_SUICUNE, CRY_MODE_NORMAL
	aol_float_flags LAKE_SUICUNE, 0
	aol_float_line LAKE_SUICUNE, -120, -20, 30, 2
	aol_float_line LAKE_SUICUNE, -260, -60, 20, 0
	removeobject LAKE_SUICUNE
	waitmoncry
	setseenmon SPECIES_SUICUNE
	setflag FLAG_AOL_SUICUNE_ROAMING
	aol_camreturn 3
	applymovement LOCALID_AOL_LAKE_GOLD, Common_Movement_FacePlayer
	waitmovement 0
	return

@ ================================================================ HOENN: Island Cave (Route 105), Aqua's divers and Regice
@ (design note) Two Aqua divers hack at the frozen back wall for a Plate. Regice
@ breaks out, freezes their gear and drifts away. You walk in from the entrance (coord events along row 28).
	.set IC_D1, LOCALID_AOL_IC_DIVER1
	.set IC_D2, LOCALID_AOL_IC_DIVER2
	.set IC_REGI, LOCALID_AOL_IC_REGICE

AoL_EventScript_IslandCaveRegice::
	lockall
	setvar VAR_TEMP_3, 1
	hidefollower 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	aol_campanto 8, 23, 3
	playse SE_M_ROCK_THROW
	aol_fx_burst 7, 20, 8, 8, 7
	aol_fx_wait
	msgbox AoL_Text_IC_D1a, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement IC_D2, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement IC_D2, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_IC_D2a, MSGBOX_DEFAULT
	closemessage
	playse SE_M_ROCK_THROW
	aol_fx_burst 8, 20, 8, 8, 7
	aol_fx_shake 2, 16, 2
	aol_fx_wait
	@ the wall gives way, and something is behind it
	playse SE_M_ICY_WIND
	aol_fx_sparkles 8, 20, 8, 0, 2, 3, 20, 40
	setmetatile 7, 19, METATILE_Cave_SealedChamberEntrance_TopLeft, TRUE
	setmetatile 8, 19, METATILE_Cave_SealedChamberEntrance_TopMid, TRUE
	setmetatile 9, 19, METATILE_Cave_SealedChamberEntrance_TopRight, TRUE
	setmetatile 7, 20, METATILE_Cave_SealedChamberEntrance_BottomLeft, TRUE
	setmetatile 8, 20, METATILE_Cave_SealedChamberEntrance_BottomMid, FALSE
	setmetatile 9, 20, METATILE_Cave_SealedChamberEntrance_BottomRight, TRUE
	special DrawWholeMapView
	setflag FLAG_SYS_BRAILLE_REGICE_COMPLETED
	aol_fx_wait
	addobject IC_REGI
	setvar VAR_0x8004, IC_REGI
	special AoL_ObjectAbove
	aol_float_start IC_REGI, 0, -8, FLOAT_HIDDEN
	aol_float_flags IC_REGI, 0
	aol_float_line IC_REGI, 0, 0, 16, 1
	playmoncry SPECIES_REGICE, CRY_MODE_ENCOUNTER
	waitmoncry
	applymovement IC_D1, Common_Movement_ExclamationMark
	applymovement IC_D2, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_IC_D1b, MSGBOX_DEFAULT
	closemessage
	playse SE_M_BLIZZARD
	aol_fx_sparkles 8, 22, 8, 0, 2, 1, 32, 50, 2
	aol_fx_burst 7, 21, 8, 0, 4
	aol_fx_burst 10, 22, 8, 0, 4, 4
	aol_fx_shake 2, 20, 2
	aol_fx_wait
	msgbox AoL_Text_IC_D2b, MSGBOX_DEFAULT
	closemessage
	playse SE_WARP_OUT
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject IC_D1
	removeobject IC_D2
	fadescreenswapbuffers FADE_FROM_WHITE
	delay 30
	@ it drifts down the cave, past you, and out to sea (the camera stays up here until it's gone: an object the
	@ camera leaves behind can be despawned mid-flight, and the flight never ends)
	playmoncry SPECIES_REGICE, CRY_MODE_NORMAL
	aol_float_line IC_REGI, 32, 48, 30, 3
	aol_float_line IC_REGI, 32, 160, 40, 2
	removeobject IC_REGI
	waitmoncry
	aol_camreturn 3
	setseenmon SPECIES_REGICE
	setflag FLAG_AOL_REGICE_ROAMING
	delay 20
	bufferspeciesname STR_VAR_1, SPECIES_REGICE
	bufferstring STR_VAR_2, AoL_Text_Hoenn
	call AoL_EventScript_SightingsBeep
	releaseall
	end

AoL_Text_IC_D1a:
	.string "Diver: Keep chipping!\n"
	.string "Archie says there's a Plate frozen in\l"
	.string "this wall somewhere!$"
AoL_Text_IC_D2a:
	.string "Diver: Hey, we've got company!\p"
	.string "Get lost, kid! This is Team Aqua\n"
	.string "business!$"
AoL_Text_IC_D1b:
	.string "Diver: That's no Plate!\p"
	.string "It's… It's moving!$"
AoL_Text_IC_D2b:
	.string "Diver: Our gear's frozen solid!\p"
	.string "Forget the Plate! Back to the sub!$"

@ ================================================================ HOENN: the Ancient Tomb (Route 120), Steven and Registeel
@ (design note) After
@ the Devon Scope on Route 120, Steven asks you to meet him in the Ancient Tomb. Its sealed wall has cracked open;
@ Registeel marches out past you both, and he tells you about the Regis (the old Route 120 speech moved here),
@ ending on the carvings' "one who towed the continents" and his friend Lucas in Sinnoh (Snowpoint Temple later).
	.set AT_STEVEN, LOCALID_AOL_AT_STEVEN
	.set AT_REGI, LOCALID_AOL_AT_REGISTEEL

AoL_EventScript_AncientTombRegisteel::
	lockall
	setvar VAR_TEMP_3, 1
	hidefollower 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	applymovement AT_STEVEN, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_AT_Steven1, MSGBOX_DEFAULT
	closemessage
	applymovement AT_STEVEN, Common_Movement_FaceUp
	waitmovement 0
	aol_campanto 8, 23, 3
	aol_fx_shake 2, 20, 2
	playse SE_M_ROCK_THROW
	aol_fx_burst 8, 20, 8, 8, 7
	aol_fx_burst 7, 20, 8, 8, 7, 4
	aol_fx_burst 9, 20, 8, 8, 7, 8
	aol_fx_wait
	setmetatile 7, 19, METATILE_Cave_SealedChamberEntrance_TopLeft, TRUE
	setmetatile 8, 19, METATILE_Cave_SealedChamberEntrance_TopMid, TRUE
	setmetatile 9, 19, METATILE_Cave_SealedChamberEntrance_TopRight, TRUE
	setmetatile 7, 20, METATILE_Cave_SealedChamberEntrance_BottomLeft, TRUE
	setmetatile 8, 20, METATILE_Cave_SealedChamberEntrance_BottomMid, FALSE
	setmetatile 9, 20, METATILE_Cave_SealedChamberEntrance_BottomRight, TRUE
	special DrawWholeMapView
	setflag FLAG_SYS_REGISTEEL_PUZZLE_COMPLETED
	addobject AT_REGI
	playmoncry SPECIES_REGISTEEL, CRY_MODE_ENCOUNTER
	aol_fx_sparkles 8, 20, 8, -6, 0, 3, 16, 24
	waitmoncry
	@ Steven steps aside; Registeel marches out past you both, down the right side and out of the tomb
	applymovement AT_STEVEN, AoL_Movement_AT_StevenAside
	waitmovement 0
	aol_camreturn 3
	sn_walkto OBJ_EVENT_ID_PLAYER, 6, 27, SN_SPEED_FAST, DIR_EAST, 0, 1
	waitmovement OBJ_EVENT_ID_PLAYER
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	applymovement AT_REGI, AoL_Movement_AT_RegiOut
	waitmovement AT_REGI
	playse SE_EXIT
	removeobject AT_REGI
	setseenmon SPECIES_REGISTEEL
	setflag FLAG_AOL_REGISTEEL_ROAMING
	delay 30
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	applymovement AT_STEVEN, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_AT_Steven2, MSGBOX_DEFAULT
	closemessage
	sn_walkto AT_STEVEN, 8, 29, SN_SPEED_NORMAL, DIR_SOUTH, 0, 0
	waitmovement AT_STEVEN
	playse SE_EXIT
	removeobject AT_STEVEN
	bufferspeciesname STR_VAR_1, SPECIES_REGISTEEL
	bufferstring STR_VAR_2, AoL_Text_Hoenn
	call AoL_EventScript_SightingsBeep
	releaseall
	end

AoL_Movement_AT_StevenAside:
	walk_left
	face_right
	step_end

AoL_Movement_AT_RegiOut:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	step_end

AoL_Text_AT_Steven1:
	.string "Steven: {PLAYER}{KUN}, you came. Good.\p"
	.string "This tomb's been rumbling for days.\n"
	.string "Someone's been digging at the sealed\l"
	.string "wall.\p"
	.string "Listen…$"
AoL_Text_AT_Steven2:
	.string "Steven: Registeel…\p"
	.string "When Brendan was Champion, he found\n"
	.string "Regirock, Regice and Registeel sealed\l"
	.string "in Hoenn's old tombs.\p"
	.string "We thought they were the only ones.\n"
	.string "They weren't.\p"
	.string "All the digging Magma and Aqua have\n"
	.string "been doing is waking another three.\p"
	.string "They'll be out on Hoenn's routes.\n"
	.string "If you cross paths with one, be ready.\l"
	.string "They won't come quietly.\p"
	.string "The carvings in here say all three\n"
	.string "answer to something older.\l"
	.string "The one who towed the continents into\l"
	.string "place.\p"
	.string "A friend of mine in Sinnoh, Lucas, has\n"
	.string "been chasing that story for years.\l"
	.string "I think I'll give him a call.\p"
	.string "Well, let's meet again somewhere.$"

@ ================================================================ HOENN: Route 111's desert, Magma's dig and Regirock
@ (design note) Two Magma grunts dig by the Desert Ruins for a Plate (they only ever
@ found the Flame Plate). The sand heaves and Regirock rises at (27,90); they run, and it lumbers off north. Starts
@ the first time you're in the desert round the ruins (FourRegions_GetPendingStoryScript).
	.set R111_G1, LOCALID_AOL_R111_GRUNT1
	.set R111_G2, LOCALID_AOL_R111_GRUNT2
	.set R111_REGI, LOCALID_AOL_R111_REGIROCK

AoL_EventScript_R111DigSetup::
	setflag FLAG_AOL_HIDE_R111_REGIROCK
	setflag FLAG_AOL_HIDE_R111_DIG
	goto_if_set FLAG_AOL_REGIROCK_ROAMING, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_CAUGHT_ROAMER_REGIROCK, Common_EventScript_NopReturn
	goto_if_set FLAG_HOENN_GAME_CLEAR, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_R111_DIG
	return

AoL_EventScript_R111Regirock::
	lockall
	hidefollower 0
	playse SE_PIN
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	aol_campanto 29, 90, 3
	playse SE_M_DIG
	aol_fx_burst 28, 90, 8, 8, 7
	aol_fx_wait
	msgbox AoL_Text_R111_G1a, MSGBOX_DEFAULT
	closemessage
	msgbox AoL_Text_R111_G2a, MSGBOX_DEFAULT
	closemessage
	@ the sand heaves
	aol_fx_shake 2, 24, 2
	playse SE_M_ROCK_THROW
	aol_fx_burst 27, 90, 8, 0, 7
	aol_fx_burst 27, 89, 8, 0, 7, 4
	aol_fx_burst 26, 90, 8, 0, 7, 8
	aol_fx_wait
	addobject R111_REGI
	setvar VAR_0x8004, R111_REGI
	special AoL_ObjectAbove
	aol_float_start R111_REGI, 0, 16, FLOAT_HIDDEN
	aol_float_flags R111_REGI, 0
	aol_float_line R111_REGI, 0, 0, 30, 1
	playmoncry SPECIES_REGIROCK, CRY_MODE_ENCOUNTER
	aol_fx_burst 27, 90, 8, 4, 7
	waitmoncry
	applymovement R111_G1, Common_Movement_ExclamationMark
	applymovement R111_G2, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_R111_G1b, MSGBOX_DEFAULT
	closemessage
	playse SE_M_ROCK_THROW
	aol_fx_burst 29, 90, 8, 0, 7
	aol_fx_shake 2, 12, 2
	aol_fx_wait
	msgbox AoL_Text_R111_G2b, MSGBOX_DEFAULT
	closemessage
	@ they run south out of the desert
	applymovement R111_G1, AoL_Movement_R111_Run
	applymovement R111_G2, AoL_Movement_R111_Run
	waitmovement R111_G1
	waitmovement R111_G2
	removeobject R111_G1
	removeobject R111_G2
	@ Regirock lumbers off north into the sandstorm
	applymovement R111_REGI, AoL_Movement_R111_RegiAway
	waitmovement R111_REGI
	removeobject R111_REGI
	setseenmon SPECIES_REGIROCK
	setflag FLAG_AOL_REGIROCK_ROAMING
	setflag FLAG_AOL_HIDE_R111_DIG
	setflag FLAG_AOL_HIDE_R111_REGIROCK
	aol_camreturn 3
	bufferspeciesname STR_VAR_1, SPECIES_REGIROCK
	bufferstring STR_VAR_2, AoL_Text_Hoenn
	call AoL_EventScript_SightingsBeep
	releaseall
	end

AoL_Movement_R111_Run:
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

AoL_Movement_R111_RegiAway:
	face_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

AoL_Text_R111_G1a:
	.string "Grunt: Dig faster! Maxie says there's\n"
	.string "another Plate somewhere under these\l"
	.string "ruins!$"
AoL_Text_R111_G2a:
	.string "Grunt: We've dug half the desert\n"
	.string "already…\p"
	.string "And now the sand's shaking.\n"
	.string "That can't be good.$"
AoL_Text_R111_G1b:
	.string "Grunt: That's not a Plate!\p"
	.string "It's a walking pile of rocks!$"
AoL_Text_R111_G2b:
	.string "Grunt: It's coming this way!\n"
	.string "Forget the Plate! RUN!$"

@ ================================================================ SINNOH: Route 213 beach, Jessie and James get Heart Swapped
@ (design note) After Wake's badge, Jessie, James and Meowth are fishing
@ off the beach for their lunch and hook Manaphy by accident. It swaps their hearts, Phione turns up, they argue in
@ each other's voices and Manaphy's Water Gun blasts them off; then the two swim away to roam Sinnoh's sea.
@ J&J at (46,30) and (48,30), Meowth fishing at (47,30); Manaphy comes up at (47,31), Phione at (49,32).
	.set R213_JESSIE, LOCALID_AOL_R213_JESSIE
	.set R213_JAMES, LOCALID_AOL_R213_JAMES
	.set R213_MEOWTH, LOCALID_AOL_R213_MEOWTH
	.set R213_MANAPHY, LOCALID_AOL_R213_MANAPHY
	.set R213_PHIONE, LOCALID_AOL_R213_PHIONE

AoL_EventScript_R213Setup::
	setflag FLAG_AOL_HIDE_R213_MANAPHY
	setflag FLAG_AOL_HIDE_R213_JJ
	setvar VAR_TEMP_3, 1
	@ test 163 (pacing plan timeline): Manaphy comes before Pastoria now, so Maylene's badge is enough (was Wake's)
	goto_if_unset FLAG_BADGE04_GET, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_MANAPHY_ROAMING, Common_EventScript_NopReturn
	goto_if_set FLAG_SN_GAME_CLEAR, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_R213_JJ
	setvar VAR_TEMP_3, 0
	return

AoL_EventScript_R213Manaphy::
	lockall
	setvar VAR_TEMP_3, 1
	hidefollower 0
	playse SE_PIN
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	aol_campanto 47, 30, 3
	msgbox AoL_Text_R213_1, MSGBOX_DEFAULT
	closemessage
	@ a bite
	playse SE_M_SURF
	aol_fx_burst 47, 31, 8, 0, 5
	applymovement R213_MEOWTH, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_R213_2, MSGBOX_DEFAULT
	closemessage
	applymovement R213_MEOWTH, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playse SE_M_SURF
	aol_fx_burst 47, 31, 8, 0, 5
	addobject R213_MANAPHY
	setvar VAR_0x8004, R213_MANAPHY
	special AoL_ObjectAbove
	aol_float_start R213_MANAPHY, 0, 8, FLOAT_HIDDEN | FLOAT_BOB
	aol_float_line R213_MANAPHY, 0, -6, 16, 1
	playmoncry SPECIES_MANAPHY, CRY_MODE_NORMAL
	waitmoncry
	applymovement R213_JESSIE, Common_Movement_ExclamationMark
	applymovement R213_JAMES, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_R213_3, MSGBOX_DEFAULT
	closemessage
	@ Heart Swap
	playse SE_M_HEAL_BELL
	aol_fx_rings 47, 31, 8, -6, 2, 0, 3, 8
	aol_fx_sparkles 46, 30, 8, -8, 2, 0, 10, 30
	aol_fx_sparkles 48, 30, 8, -8, 2, 0, 10, 30
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_WHITE
	delay 10
	fadescreenswapbuffers FADE_FROM_WHITE
	applymovement R213_JESSIE, Common_Movement_FaceRight
	applymovement R213_JAMES, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_R213_4, MSGBOX_DEFAULT
	closemessage
	@ Phione pops up to see what the fuss is
	playse SE_M_SURF
	aol_fx_burst 49, 32, 8, 0, 5
	addobject R213_PHIONE
	setvar VAR_0x8004, R213_PHIONE
	special AoL_ObjectAbove
	aol_float_start R213_PHIONE, 0, 8, FLOAT_HIDDEN | FLOAT_BOB
	aol_float_line R213_PHIONE, 0, -4, 16, 1
	playmoncry SPECIES_PHIONE, CRY_MODE_NORMAL
	waitmoncry
	msgbox AoL_Text_R213_5, MSGBOX_DEFAULT
	closemessage
	@ Water Gun: they blast off, still swapped
	playse SE_M_HYDRO_PUMP
	aol_fx_stream 47, 31, 8, -6, 47, 30, 8, -8, 1, 16
	aol_fx_burst 47, 30, 8, -8, 5
	aol_fx_burst 46, 30, 8, -8, 5, 3
	aol_fx_burst 48, 30, 8, -8, 5, 6
	aol_fx_wait
	applymovement R213_JESSIE, AoL_Movement_WarBlastOff
	applymovement R213_JAMES, AoL_Movement_WarBlastOff
	applymovement R213_MEOWTH, AoL_Movement_WarBlastOff
	msgbox AoL_Text_R213_BlastOff, MSGBOX_DEFAULT
	closemessage
	waitmovement R213_JESSIE
	removeobject R213_JESSIE
	removeobject R213_JAMES
	removeobject R213_MEOWTH
	@ the two of them look at you, then swim off out to sea
	delay 20
	playmoncry SPECIES_MANAPHY, CRY_MODE_NORMAL
	aol_float_flags R213_MANAPHY, FLOAT_BOB
	aol_float_flags R213_PHIONE, FLOAT_BOB
	aol_float_line R213_PHIONE, 120, 30, 50, 3, 0
	aol_float_line R213_MANAPHY, 140, 30, 60, 3
	removeobject R213_MANAPHY
	removeobject R213_PHIONE
	waitmoncry
	setseenmon SPECIES_MANAPHY
	setseenmon SPECIES_PHIONE
	setflag FLAG_AOL_MANAPHY_ROAMING
	setflag FLAG_AOL_HIDE_R213_JJ
	aol_camreturn 3
	bufferstring STR_VAR_1, AoL_Text_ManaphyNames
	bufferstring STR_VAR_2, AoL_Text_Sinnoh
	call AoL_EventScript_SightingsBeep
	releaseall
	end

AoL_Text_ManaphyNames::
	.string "Manaphy and Phione$"

AoL_Text_R213_1:
	.string "Meowth: C'mon, fishies…\n"
	.string "Meowth's stomach is beggin' here.\p"
	.string "James: Three days of instant noodles.\n"
	.string "Surely the sea owes us one fish.$"
AoL_Text_R213_2:
	.string "Meowth: A bite! A big one! Reel it in!$"
AoL_Text_R213_3:
	.string "Jessie: That's no fish… It's adorable!\p"
	.string "James: Manaphy! The Prince of the Sea!\p"
	.string "Meowth: Forget lunch! Grab it!$"
AoL_Text_R213_4:
	.string "James: Huh? Why is my hair so long?\n"
	.string "And so… red?\p"
	.string "Jessie: Why am I wearing YOUR face?!\p"
	.string "James, give me back my body this\n"
	.string "instant!\p"
	.string "James: Gladly! Your hair weighs a ton!\p"
	.string "Meowth: Dis is a nightmare…$"
AoL_Text_R213_5:
	.string "Meowth: Uh-oh. It brought a friend.$"
AoL_Text_R213_BlastOff:
	.string "James: We're still swaaapped!\p"
	.string "Meowth: Team Rocket's blastin' off\n"
	.string "agaaain!$"

AoL_EventScript_SetTemp3::
	setvar VAR_TEMP_3, 1
	return

@ ================================================================ PLATES
@ ---------------------------------------------------------------- KANTO: Viridian Forest, the Meadow Plate
@ "Meadow: lone grunt digs it from a tree stump, laughs, walks off." There's no stump in the forest's tiles, so he
@ digs under the roots of a big tree (my call). He's at (9,27) under the tree; you trip it at the foot of the only
@ way north (row 26, x 3-7) or by talking to him. No battle: he laughs and strolls off with it.
	.set VF_G, LOCALID_AOL_VF_GRUNT

AoL_EventScript_ViridianForestMeadow::
	lockall
	setvar VAR_TEMP_3, 1
	playse SE_M_DIG
	aol_fx_burst 9, 26, 8, 8, 7
	aol_fx_wait
	msgbox AoL_Text_VF_1, MSGBOX_DEFAULT
	closemessage
	playse SE_M_DIG
	aol_fx_burst 9, 26, 8, 8, 7
	aol_fx_shake 1, 8, 2
	aol_fx_wait
	playse SE_M_REFLECT
	aol_plate_show AOL_PLATE_ID_MEADOW, 9, 26, AOL_PLATE_GLOW
	aol_plate_move 9, 26, 1, 10
	aol_fx_sparkles 9, 26, 8, 4, 2, 2, 14, 40
	aol_fx_wait
	applymovement VF_G, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	aol_plate_pocket
	delay 16
	msgbox AoL_Text_VF_2, MSGBOX_DEFAULT
	closemessage
	applymovement VF_G, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement VF_G, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_VF_3, MSGBOX_DEFAULT
	closemessage
	sn_walkto VF_G, 17, 31, SN_SPEED_NORMAL
	waitmovement VF_G
	removeobject VF_G
	setflag FLAG_AOL_PLATE_MEADOW_SEEN
	releaseall
	end

AoL_Text_VF_1:
	.string "Grunt: Old map says it's under the\n"
	.string "oldest tree in the forest…\l"
	.string "Come on, come on…$"
AoL_Text_VF_2:
	.string "Grunt: Heh heh heh… There you are.\n"
	.string "The Meadow Plate!$"
AoL_Text_VF_3:
	.string "Grunt: Huh? A kid?\p"
	.string "Ha! Relax, kid. You didn't see a thing.\p"
	.string "Team Rocket was never here!$"

@ ---------------------------------------------------------------- KANTO/JOHTO: Indigo Plateau, the Blank Plate
@ "Blank (Indigo, while the League is closed): Lance chased the grunts off but they got it; he tells you." The
@ first time you reach the Plateau with eight Johto badges, Lance is waiting by the door at (11,8) (however you
@ arrive: an ON_FRAME table runs it). He walks over, tells you, and goes in ahead of you.
AoL_EventScript_IndigoLanceBlank::
	@ test 163: shown, not told. You arrive as Lance's Dragonite blasts two
	@ grunts out of the League door; the one with the Blank Plate gets away on a Pidgeot, the other ropes out.
	lockall
	setvar VAR_TEMP_3, 1
	hidefollower 0
	aol_campanto 11, 9, 3
	playse SE_M_EXPLOSION
	aol_fx_shake 2, 12, 2
	opendoor 11, 6
	waitdooranim
	@ both grunts come flying out of the door
	addobject LOCALID_AOL_INDIGO_GRUNT1
	applymovement LOCALID_AOL_INDIGO_GRUNT1, AoL_Movement_IndigoFlungLeft
	aol_fx_burst 11, 7, 8, 0, 2
	delay 8
	addobject LOCALID_AOL_INDIGO_GRUNT2
	applymovement LOCALID_AOL_INDIGO_GRUNT2, AoL_Movement_IndigoFlungRight
	waitmovement LOCALID_AOL_INDIGO_GRUNT1
	waitmovement LOCALID_AOL_INDIGO_GRUNT2
	aol_fx_wait
	@ Dragonite comes out after them
	addobject LOCALID_AOL_INDIGO_DRAGONITE
	playmoncry SPECIES_DRAGONITE, CRY_MODE_ENCOUNTER
	aol_fx_shake 1, 10, 2
	waitmoncry
	msgbox AoL_Text_IndigoBlank1, MSGBOX_DEFAULT
	closemessage
	@ the one with the Plate checks he's still got it, and throws out a Pidgeot
	applymovement LOCALID_AOL_INDIGO_GRUNT1, Common_Movement_FaceDown
	waitmovement 0
	aol_plate_inhands AOL_PLATE_ID_BLANK, LOCALID_AOL_INDIGO_GRUNT1
	delay 40
	aol_plate_pocket
	delay 16
	aol_fx_ball 10, 9, 8, 0, 9, 9, 8, 0, 1
	aol_fx_wait
	addobject LOCALID_AOL_INDIGO_PIDGEOT
	setobjectxy LOCALID_AOL_INDIGO_PIDGEOT, 9, 9
	playmoncry SPECIES_PIDGEOT, CRY_MODE_NORMAL
	waitmoncry
	playse SE_M_WING_ATTACK
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_INDIGO_GRUNT1
	fadescreenswapbuffers FADE_FROM_WHITE
	setvar VAR_0x8004, LOCALID_AOL_INDIGO_PIDGEOT
	special AoL_ObjectAbove
	aol_float_start LOCALID_AOL_INDIGO_PIDGEOT, 0, 0, FLOAT_FLAP
	aol_float_line LOCALID_AOL_INDIGO_PIDGEOT, 0, -16, 12, 1
	aol_float_line LOCALID_AOL_INDIGO_PIDGEOT, -40, -160, 30, 2
	removeobject LOCALID_AOL_INDIGO_PIDGEOT
	@ the other one ropes out
	msgbox AoL_Text_IndigoBlank2, MSGBOX_DEFAULT
	closemessage
	playse SE_WARP_OUT
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_INDIGO_GRUNT2
	fadescreenswapbuffers FADE_FROM_WHITE
	@ Lance steps out after them
	applymovement LOCALID_AOL_INDIGO_DRAGONITE, Common_Movement_WalkRight
	waitmovement 0
	addobject LOCALID_AOL_INDIGO_LANCE
	closedoor 11, 6
	waitdooranim
	msgbox AoL_Text_IndigoBlank3, MSGBOX_DEFAULT
	closemessage
	aol_camreturn 3
	playse SE_PIN
	applymovement LOCALID_AOL_INDIGO_LANCE, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walktoplayer LOCALID_AOL_INDIGO_LANCE, SN_SPEED_NORMAL
	waitmovement LOCALID_AOL_INDIGO_LANCE
	applymovement LOCALID_AOL_INDIGO_LANCE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AoL_Text_IndigoLance2, MSGBOX_DEFAULT
	closemessage
	playse SE_BALL_OPEN
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_INDIGO_DRAGONITE
	fadescreenswapbuffers FADE_FROM_WHITE
	sn_walkto LOCALID_AOL_INDIGO_LANCE, 11, 7, SN_SPEED_NORMAL
	waitmovement LOCALID_AOL_INDIGO_LANCE
	opendoor 11, 6
	waitdooranim
	applymovement LOCALID_AOL_INDIGO_LANCE, AoL_Movement_IndigoLanceIn
	waitmovement 0
	closedoor 11, 6
	waitdooranim
	removeobject LOCALID_AOL_INDIGO_LANCE
	setflag FLAG_AOL_PLATE_BLANK_SEEN
	releaseall
	end

AoL_Movement_IndigoFlungLeft:
	face_up
	lock_facing_direction
	jump_down
	jump_down
	walk_fast_left
	unlock_facing_direction
	face_up
	step_end

AoL_Movement_IndigoFlungRight:
	face_up
	lock_facing_direction
	jump_down
	jump_down
	walk_fast_right
	walk_fast_right
	unlock_facing_direction
	face_up
	step_end

AoL_Movement_IndigoLanceIn:
	walk_up
	set_invisible
	step_end

AoL_Text_IndigoBlank1:
	.string "Grunt: Gah! That Dragonite's a monster!\p"
	.string "Grunt: Who cares, I've got the Plate!\n"
	.string "I'm out of here!$"
AoL_Text_IndigoBlank2:
	.string "Grunt: H-hey! Wait for me!$"
AoL_Text_IndigoBlank3:
	.string "???: Tch. Let him go, Dragonite.\n"
	.string "He's already gone.$"
AoL_Text_IndigoLance2:
	.string "Lance: {PLAYER}, isn't it?\n"
	.string "Eight Johto Badges. Word travels\l"
	.string "fast up here.\p"
	.string "I'm Lance. You saw that, I take it.\p"
	.string "While the League was closed, Team\n"
	.string "Rocket broke into the Plateau.\p"
	.string "This League was built over an old\n"
	.string "shrine. Under it lay a Plate with no\l"
	.string "colour at all. The Blank Plate.\p"
	.string "I chased them up through the tunnels,\n"
	.string "and that one got away with it.\p"
	.string "Kanto, Johto… and now here.\n"
	.string "Giovanni wants every last one.\p"
	.string "…That's mine to worry about.\n"
	.string "Yours is up there.\p"
	.string "The Elite Four are waiting. So am I.$"

@ ---------------------------------------------------------------- JOHTO: Route 42, the Fist Plate
@ "Fist (Mt. Mortar): Kiyo fights the grunts, they slip away. No Tyrogue gift." The Rocket "guard" on the Route 42
@ gate was their lookout; once Jasmine's Badge clears him off, the diggers come running out of Mt. Mortar's west
@ door (18,7) with the Plate, Kiyo right behind them. You trip it walking east from the gate (column x=14).
@ My call: it plays on Route 42 outside the door, not deep in the cave, since Mt. Mortar is optional (and Surf
@ goes round it).
	.set R42_G1, LOCALID_AOL_R42_GRUNT1
	.set R42_G2, LOCALID_AOL_R42_GRUNT2
	.set R42_KIYO, LOCALID_AOL_R42_KIYO
	.set R42_LEE, LOCALID_AOL_R42_HITMONLEE
	.set R42_KOF, LOCALID_AOL_R42_KOFFING

AoL_EventScript_Route42Fist::
	lockall
	setvar VAR_TEMP_3, 1
	hidefollower 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	aol_campanto 17, 10, 3
	playse SE_M_ROCK_THROW
	aol_fx_shake 1, 8, 2
	delay 10
	@ the two of them pile out of the cave
	addobject R42_G1
	applymovement R42_G1, AoL_Movement_R42_G1Out
	delay 12
	addobject R42_G2
	applymovement R42_G2, AoL_Movement_R42_G2Out
	waitmovement R42_G1
	waitmovement R42_G2
	msgbox AoL_Text_R42_1, MSGBOX_DEFAULT
	closemessage
	addobject R42_KIYO
	applymovement R42_KIYO, Common_Movement_WalkDown
	waitmovement R42_KIYO
	msgbox AoL_Text_R42_2, MSGBOX_DEFAULT
	closemessage
	@ Hitmonlee and Koffing out
	aol_fx_ball 18, 8, 8, 0, 18, 9, 8, -8, 1
	aol_fx_wait
	addobject R42_LEE
	aol_fx_burst 18, 9, 8, -8, 0
	playmoncry SPECIES_HITMONLEE, CRY_MODE_NORMAL
	waitmoncry
	aol_fx_ball 19, 10, 8, 0, 19, 9, 8, -8, 1
	aol_fx_wait
	addobject R42_KOF
	aol_fx_burst 19, 9, 8, -8, 0
	playmoncry SPECIES_KOFFING, CRY_MODE_NORMAL
	waitmoncry
	msgbox AoL_Text_R42_3, MSGBOX_DEFAULT
	closemessage
	@ Hi Jump Kick
	applymovement R42_LEE, AoL_Movement_R42_LeeKick
	waitmovement R42_LEE
	playse SE_M_MEGA_KICK
	aol_fx_burst 19, 9, 8, -8, 3
	aol_fx_shake 2, 10, 2
	aol_fx_wait
	applymovement R42_KOF, AoL_Movement_R42_KofReel
	waitmovement R42_KOF
	@ test 163 (Plates plan): the kick knocks the Plate out of his pocket
	aol_plate_show AOL_PLATE_ID_FIST, 18, 10
	playse SE_M_ROCK_THROW
	@ Smokescreen, and they're gone, without it
	msgbox AoL_Text_R42_4, MSGBOX_DEFAULT
	closemessage
	playse SE_M_HAZE
	aol_fx_burst 19, 9, 8, -8, 4
	aol_fx_burst 18, 10, 8, -8, 4, 4
	aol_fx_burst 17, 10, 8, -8, 4, 8
	aol_fx_burst 19, 10, 8, -8, 4, 6
	delay 20
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject R42_G1
	removeobject R42_G2
	removeobject R42_KOF
	delay 20
	fadescreenswapbuffers FADE_FROM_BLACK
	aol_fx_wait
	delay 30
	applymovement R42_LEE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox AoL_Text_R42_5, MSGBOX_DEFAULT
	closemessage
	playse SE_BALL_OPEN
	aol_fx_burst 18, 9, 8, -8, 4
	removeobject R42_LEE
	aol_fx_wait
	aol_camreturn 3
	@ Kiyo picks it up and asks you to carry it
	aol_plate_pocket
	applymovement R42_KIYO, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_R42_6, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_FIST_PLATE
	setflag FLAG_AOL_HELD_FIST_PLATE
	msgbox AoL_Text_R42_7, MSGBOX_DEFAULT
	closemessage
	applymovement R42_KIYO, AoL_Movement_R42_KiyoBack
	waitmovement R42_KIYO
	removeobject R42_KIYO
	setflag FLAG_AOL_PLATE_FIST_SEEN
	releaseall
	end

AoL_Movement_R42_G1Out:
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_down
	face_up
	step_end

AoL_Movement_R42_G2Out:
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_down
	face_up
	step_end

AoL_Movement_R42_LeeKick:
	face_right
	jump_in_place_right
	step_end

AoL_Movement_R42_KofReel:
	lock_facing_direction
	walk_fast_up
	walk_fast_down
	unlock_facing_direction
	step_end

AoL_Movement_R42_KiyoBack:
	face_up
	delay_8
	walk_up
	set_invisible
	step_end

AoL_Text_R42_1:
	.string "Grunt: Go, go, go! He's right behind us!\p"
	.string "Grunt: Who knew some karate nut lived\n"
	.string "down there?!$"
AoL_Text_R42_2:
	.string "???: Hiyaaah! Thieves!\p"
	.string "That Plate has hung in my training hall\n"
	.string "since my master's master's day!\l"
	.string "Give it back!$"
AoL_Text_R42_3:
	.string "Grunt: Not a chance! Koffing, cover us!\p"
	.string "???: Hitmonlee! Hi Jump Kick!$"
AoL_Text_R42_4:
	.string "Grunt: The Plate! I dropped the Plate!\p"
	.string "Grunt: Leave it! Koffing, Smokescreen!\n"
	.string "NOW!$"
AoL_Text_R42_5:
	.string "???: …Gone. Smoke. The oldest trick\n"
	.string "there is.\p"
	.string "But they ran without their prize.$"
@ test 163 (Plates plan): Kiyo wins it back and asks you to carry it. PROTON takes it from you in the Radio Tower.
AoL_Text_R42_6:
	.string "???: You there. You saw them?\p"
	.string "I am Kiyo, the Karate King.\n"
	.string "I train in the heart of this mountain.\p"
	.string "This Plate holds the spirit of every\n"
	.string "fighter who ever trained here.\p"
	.string "They will come back for it. And I\n"
	.string "cannot guard it and train at once.\p"
	.string "You. Carry it for me. Far from this\n"
	.string "mountain, where they won't look.$"
AoL_Text_R42_7:
	.string "Kiyo: If they come for it, give them a\n"
	.string "kick from me.\p"
	.string "Hmph. I must train harder. Hiyah!$"

@ ---------------------------------------------------------------- HOENN: Mt. Pyre 4F, the Spooky Plate
@ "Spooky (Mt. Pyre 4F): Aqua grave robbers; the Channeler battles you while they run." The first time you come up
@ to 4F, two Aqua grunts are prising the Plate out of the old pale grave at (3,10). Tasha the Hex Maniac (11,7)
@ comes over and battles you "for the spirits" while they slip away down the stairs. My call: 4F is off the main
@ way up the mountain, so the Pokéfan on 1F mentions the shovels going upstairs.
	.set PY_A1, LOCALID_AOL_PYRE4F_AQUA1
	.set PY_A2, LOCALID_AOL_PYRE4F_AQUA2
	.set PY_TASHA, LOCALID_AOL_PYRE4F_TASHA

AoL_EventScript_PyreSpooky::
	lockall
	setvar VAR_TEMP_3, 1
	hidefollower 0
	aol_campanto 3, 10, 3
	playse SE_M_DIG
	aol_fx_burst 3, 10, 8, 4, 7
	aol_fx_wait
	msgbox AoL_Text_PY_1, MSGBOX_DEFAULT
	closemessage
	playse SE_M_DIG
	aol_fx_burst 3, 10, 8, 4, 7
	aol_fx_wait
	playse SE_M_CONFUSE_RAY
	aol_plate_show AOL_PLATE_ID_SPOOKY, 3, 10, AOL_PLATE_GLOW
	aol_fx_sparkles 3, 10, 8, 0, 3, 3, 16, 40
	aol_fx_wait
	aol_plate_pocket
	delay 16
	msgbox AoL_Text_PY_2, MSGBOX_DEFAULT
	closemessage
	aol_camreturn 3
	@ they spot you
	playse SE_PIN
	applymovement PY_A2, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement PY_A1, Common_Movement_FacePlayer
	applymovement PY_A2, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AoL_Text_PY_3, MSGBOX_DEFAULT
	closemessage
	@ Tasha drifts over
	sn_walktoplayer PY_TASHA, SN_SPEED_SLOW
	waitmovement PY_TASHA
	applymovement PY_TASHA, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AoL_Text_PY_4, MSGBOX_DEFAULT
	closemessage
	@ the grunts take their chance and run for the stairs as the battle starts
	msgbox AoL_Text_PY_5, MSGBOX_DEFAULT
	closemessage
	@ test 163 (Plates plan): in their hurry they drop the Plate by the grave
	aol_plate_show AOL_PLATE_ID_SPOOKY, 3, 11
	playse SE_M_ROCK_THROW
	applymovement PY_A1, AoL_Movement_PY_A1Run
	applymovement PY_A2, AoL_Movement_PY_A2Run
	delay 16
	setflag FLAG_AOL_PLATE_SPOOKY_SEEN
	goto_if_defeated TRAINER_HOENN_TASHA, AoL_EventScript_PyreSpookyNoBattle
	trainerbattle_no_intro TRAINER_HOENN_TASHA, MtPyre_4F_Text_TashaDefeat
	applymovement PY_TASHA, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_ETHER, 2
	goto AoL_EventScript_PyreSpookyEnd
AoL_EventScript_PyreSpookyNoBattle:
	waitmovement PY_A1
	removeobject PY_A1
	waitmovement PY_A2
	removeobject PY_A2
AoL_EventScript_PyreSpookyEnd:
	msgbox AoL_Text_PY_6, MSGBOX_DEFAULT
	closemessage
	aol_plate_hide
	giveitem ITEM_SPOOKY_PLATE
	setflag FLAG_AOL_HELD_SPOOKY_PLATE
	msgbox AoL_Text_PY_7, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

AoL_Movement_PY_A1Run:
	walk_fast_down
	walk_fast_down
	set_invisible
	step_end

AoL_Movement_PY_A2Run:
	walk_fast_down
	walk_fast_down
	walk_fast_left
	set_invisible
	step_end

AoL_Text_PY_1:
	.string "Aqua Grunt: Dig, dig, dig…\n"
	.string "The old carving said it's buried under\l"
	.string "this grave.\p"
	.string "Aqua Grunt: Hurry up!\n"
	.string "This place gives me the creeps!$"
AoL_Text_PY_2:
	.string "Aqua Grunt: Got it! The Spooky Plate!\p"
	.string "Archie's gonna love this.\n"
	.string "One more for Team Aqua!$"
AoL_Text_PY_3:
	.string "Aqua Grunt: Uh-oh. Company.\p"
	.string "Aqua Grunt: It's that Trainer Archie\n"
	.string "warned us about!$"
AoL_Text_PY_4:
	.string "Tasha: Hehehe… Leave them be…\p"
	.string "The spirits are restless.\n"
	.string "They want to play…\p"
	.string "…with you.$"
AoL_Text_PY_5:
	.string "Aqua Grunt: Uh… thanks, lady!\n"
	.string "Later, kid!$"
AoL_Text_PY_6:
	.string "Tasha: The old grave…\n"
	.string "They took something out of it.\p"
	.string "And dropped it again, running from\n"
	.string "the spirits. Hehehe…\p"
	.string "The spirits don't want it here now.\n"
	.string "And they don't want THEM to have it.\p"
	.string "You keep it.$"
AoL_Text_PY_7:
	.string "Tasha: Hehehe… Keep it close.\n"
	.string "They'll come looking for it…$"

@ ---------------------------------------------------------------- HOENN: Meteor Falls, the Draco Plate
@ "Draco (Meteor Falls): Archie and grunts pull it from behind the falls (replaces the Meteorite)." Archie and two
@ grunts on the ledge under the big waterfall; his Sharpedo (13,15) dives in behind the falls and comes back with
@ the Plate. You trip it stepping off the bridge from Route 114 (17,17-18), or coming up the steps from the
@ Route 115 side (13-14,20); from that side they don't walk past you, they just go (VAR_TEMP_4).
	.set MF_ARCHIE, LOCALID_AOL_MF_ARCHIE
	.set MF_G1, LOCALID_AOL_MF_GRUNT1
	.set MF_G2, LOCALID_AOL_MF_GRUNT2
	.set MF_SHARP, LOCALID_AOL_MF_SHARPEDO

AoL_EventScript_MeteorFallsDracoSouth::
	setvar VAR_TEMP_4, 1
AoL_EventScript_MeteorFallsDraco::
	lockall
	setvar VAR_TEMP_3, 1
	hidefollower 0
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	aol_campanto 13, 15, 3
	msgbox AoL_Text_MF_1, MSGBOX_DEFAULT
	closemessage
	@ Sharpedo dives in behind the falls
	playmoncry SPECIES_SHARPEDO, CRY_MODE_NORMAL
	setvar VAR_0x8004, MF_SHARP
	special AoL_ObjectAbove
	aol_float_start MF_SHARP, 0, 0, FLOAT_BOB
	aol_float_line MF_SHARP, 0, -24, 24, 1
	playse SE_M_DIVE
	aol_fx_burst 13, 14, 8, 0, 5
	removeobject MF_SHARP
	aol_fx_wait
	delay 40
	aol_fx_shake 1, 10, 2
	playse SE_M_REFLECT
	aol_plate_show AOL_PLATE_ID_DRACO, 13, 12, AOL_PLATE_GLOW
	aol_fx_sparkles 13, 12, 8, 0, 1, 3, 16, 40
	aol_fx_wait
	delay 20
	@ back out through the water with it
	playse SE_M_SURF
	aol_fx_burst 13, 14, 8, 0, 5
	addobject MF_SHARP
	setvar VAR_0x8004, MF_SHARP
	special AoL_ObjectAbove
	aol_float_start MF_SHARP, 0, -24, FLOAT_BOB
	aol_plate_move 13, 15, 20, 8
	aol_float_line MF_SHARP, 0, 0, 20, 1
	aol_plate_hold AOL_PLATE_ID_DRACO, MF_SHARP, 2
	playmoncry SPECIES_SHARPEDO, CRY_MODE_NORMAL
	waitmoncry
	delay 10
	msgbox AoL_Text_MF_2, MSGBOX_DEFAULT
	closemessage
	aol_plate_pocket
	delay 16
	aol_camreturn 3
	playse SE_PIN
	applymovement MF_G2, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement MF_G2, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AoL_Text_MF_3, MSGBOX_DEFAULT
	closemessage
	applymovement MF_ARCHIE, Common_Movement_FacePlayer
	applymovement MF_G1, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AoL_Text_MF_4, MSGBOX_DEFAULT
	closemessage
	@ Sharpedo back in its Ball, and they're off down the steps
	playse SE_BALL_OPEN
	aol_fx_burst 13, 15, 8, -8, 4
	removeobject MF_SHARP
	aol_fx_wait
	goto_if_eq VAR_TEMP_4, 1, AoL_EventScript_MeteorFallsDracoFade
	applymovement MF_ARCHIE, AoL_Movement_MF_ArchieOut
	applymovement MF_G1, AoL_Movement_MF_G1Out
	applymovement MF_G2, AoL_Movement_MF_G2Out
	waitmovement MF_ARCHIE
	waitmovement MF_G1
	waitmovement MF_G2
	removeobject MF_ARCHIE
	removeobject MF_G1
	removeobject MF_G2
	goto AoL_EventScript_MeteorFallsDracoEnd
AoL_EventScript_MeteorFallsDracoFade:
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject MF_ARCHIE
	removeobject MF_G1
	removeobject MF_G2
	fadescreenswapbuffers FADE_FROM_BLACK
AoL_EventScript_MeteorFallsDracoEnd:
	setflag FLAG_AOL_PLATE_DRACO_SEEN
	fadedefaultbgm
	releaseall
	end

@ down the steps at (14,19) and away west
AoL_Movement_MF_ArchieOut:
	walk_right
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	set_invisible
	step_end

AoL_Movement_MF_G1Out:
	delay_16
	delay_16
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	set_invisible
	step_end

AoL_Movement_MF_G2Out:
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	set_invisible
	step_end

AoL_Text_MF_1:
	.string "Archie: The old sailors' song says it's in\n"
	.string "the rock behind the falls.\l"
	.string "Let's find out if they were lying!\p"
	.string "Sharpedo! In you go!$"
AoL_Text_MF_2:
	.string "Archie: Wahahaha! There she is!\n"
	.string "The Draco Plate!\p"
	.string "Good work, Sharpedo.\n"
	.string "That's one more for Team Aqua.$"
AoL_Text_MF_3:
	.string "Aqua Grunt: Boss! We've got company!$"
AoL_Text_MF_4:
	.string "Archie: Ahoy! You're the kid my crew\n"
	.string "keeps bumping into.\p"
	.string "Don't look so sour.\n"
	.string "This Plate's been gathering moss behind\l"
	.string "a waterfall for ages.\p"
	.string "Giovanni pays well for every one we\n"
	.string "bring him, and Maxie hasn't found a\l"
	.string "single one yet. Wahahaha!\p"
	.string "Team Aqua, we're leaving!$"

@ ---------------------------------------------------------------- SINNOH: Oreburgh Gate, the Earth Plate
@ "Earth (Oreburgh Gate): Roark's miner says Galactic dug through the floor last night." A fresh hole at (17,22)
@ (OreburghGate_1F_OnLoadAoL keeps it there, blocked off), and one of Roark's workers by it. He calls you over as
@ you come through (column x=14), tells you, and heads off to Oreburgh to tell Roark.
AoL_EventScript_OreburghGateEarth::
	@ test 163 (Plates plan): shown, not told. MARS climbs up out of the hole in the floor with the Earth Plate.
	lockall
	setvar VAR_TEMP_3, 1
	hidefollower 0
	applymovement LOCALID_AOL_OG_WORKER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_AOL_OG_WORKER, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AoL_Text_OG_1, MSGBOX_DEFAULT
	closemessage
	aol_campanto 17, 21, 3
	applymovement LOCALID_AOL_OG_WORKER, Common_Movement_FaceDown
	waitmovement 0
	@ something scrabbles up out of the hole
	playse SE_M_DIG
	aol_fx_burst 17, 22, 8, 4, 7
	aol_fx_wait
	addobject LOCALID_AOL_OG_MARS
	setobjectxy LOCALID_AOL_OG_MARS, 18, 22
	applymovement LOCALID_AOL_OG_MARS, AoL_Movement_OG_MarsOut
	waitmovement 0
	aol_plate_inhands AOL_PLATE_ID_EARTH, LOCALID_AOL_OG_MARS
	msgbox AoL_Text_OG_2, MSGBOX_DEFAULT
	closemessage
	aol_plate_pocket
	delay 16
	applymovement LOCALID_AOL_OG_MARS, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AoL_Text_OG_Mars, MSGBOX_DEFAULT
	closemessage
	aol_camreturn 3
	sn_walkto LOCALID_AOL_OG_MARS, 25, 20, SN_SPEED_FAST
	waitmovement LOCALID_AOL_OG_MARS
	removeobject LOCALID_AOL_OG_MARS
	applymovement LOCALID_AOL_OG_WORKER, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AoL_Text_OG_3, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_AOL_OG_WORKER, 25, 20, SN_SPEED_FAST
	waitmovement LOCALID_AOL_OG_WORKER
	removeobject LOCALID_AOL_OG_WORKER
	setflag FLAG_AOL_PLATE_EARTH_SEEN
	releaseall
	end

AoL_Movement_OG_MarsOut:
	jump_in_place_up
	face_down
	step_end

AoL_Text_OG_1:
	.string "Worker: Hey! You there!\n"
	.string "Watch your step! There's a hole!$"
AoL_Text_OG_2:
	.string "???: Phew! Dirt EVERYWHERE.\n"
	.string "But I got you, didn't I?\p"
	.string "The Earth Plate!$"
AoL_Text_OG_Mars:
	.string "???: Oh! Hi there!\p"
	.string "I'm Mars, a Commander of Team\n"
	.string "Galactic. Don't mind me!\p"
	.string "Just borrowing something from under\n"
	.string "your cave. Forever. Bye!$"
AoL_Text_OG_3:
	.string "Worker: She dug straight down through\n"
	.string "the floor, all the way to the old\l"
	.string "tunnels underneath!\p"
	.string "Team Galactic. Who digs up a cave in\n"
	.string "the middle of the day?\p"
	.string "I'm off to tell Roark.\n"
	.string "He'll go spare when he hears!$"

AoL_EventScript_ClearTemp3::
	setvar VAR_TEMP_3, 0
	return

@ Past the point in the story where a Plate scene belongs (or an older save that's already there): it's marked seen,
@ so its people never turn up later (e.g. a Rocket grunt in Viridian Forest after Brock's Badge).
AoL_EventScript_PlateSceneTooLate_Meadow::
	setflag FLAG_AOL_PLATE_MEADOW_SEEN
	return
AoL_EventScript_PlateSceneTooLate_Spooky::
	setflag FLAG_AOL_PLATE_SPOOKY_SEEN
	setvar VAR_TEMP_3, 1
	end
AoL_EventScript_PlateSceneTooLate_Earth::
	setflag FLAG_AOL_PLATE_EARTH_SEEN
	setvar VAR_TEMP_3, 1
	end
AoL_EventScript_PlateSceneTooLate_Insect::
	setflag FLAG_AOL_PLATE_INSECT_SEEN
	return
AoL_EventScript_PlateSceneTooLate_Dread::
	setflag FLAG_AOL_PLATE_DREAD_SEEN
	return

@ ---------------------------------------------------------------- SINNOH: Eterna Forest, the Insect Plate
@ "Insect (Eterna Forest): a grunt digs it from a mossy rock, Beautifly and bugs swarm him, Gardenia chases him; he
@ gets away; she asks you to meet her at the Gym." The grunt is at the Moss Rock (5,58) as you come up into the
@ clearing (row 64). The forest's Beautifly and Dustox come down on him; he bolts past you to the south with the
@ Plate, Gardenia runs in from the north path (19,56) after him, gives up at the edge of the clearing and talks to you.
	.set EF_G, LOCALID_AOL_EF_GRUNT
	.set EF_GARD, LOCALID_AOL_EF_GARDENIA
	.set EF_B1, LOCALID_AOL_EF_BEAUTIFLY1
	.set EF_B2, LOCALID_AOL_EF_BEAUTIFLY2
	.set EF_DX, LOCALID_AOL_EF_DUSTOX

AoL_EventScript_EternaForestInsect::
	lockall
	setvar VAR_TEMP_3, 1
	hidefollower 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	aol_campanto 8, 59, 3
	playse SE_M_DIG
	aol_fx_burst 5, 58, 8, 8, 7
	aol_fx_wait
	msgbox AoL_Text_EF_1, MSGBOX_DEFAULT
	closemessage
	playse SE_M_DIG
	aol_fx_burst 5, 58, 8, 8, 7
	aol_fx_wait
	playse SE_M_REFLECT
	aol_plate_show AOL_PLATE_ID_INSECT, 5, 58, AOL_PLATE_GLOW
	aol_fx_sparkles 5, 58, 8, 0, 2, 3, 14, 40
	aol_fx_wait
	aol_plate_pocket
	delay 16
	msgbox AoL_Text_EF_2, MSGBOX_DEFAULT
	closemessage
	@ the forest answers: the trees rustle and its bugs come down on him
	playse SE_M_GUST
	aol_fx_shake 1, 12, 2
	aol_fx_sparkles 6, 59, 8, -8, 0, 2, 40, 60, 2
	addobject EF_B1
	addobject EF_B2
	addobject EF_DX
	setvar VAR_0x8004, EF_B1
	special AoL_ObjectAbove
	setvar VAR_0x8004, EF_B2
	special AoL_ObjectAbove
	setvar VAR_0x8004, EF_DX
	special AoL_ObjectAbove
	aol_float_start EF_B1, -64, -48, FLOAT_FLAP | FLOAT_BOB | FLOAT_HIDDEN
	aol_float_start EF_B2, 64, -56, FLOAT_FLAP | FLOAT_BOB | FLOAT_HIDDEN
	aol_float_start EF_DX, 0, -72, FLOAT_FLAP | FLOAT_BOB | FLOAT_HIDDEN
	aol_float_line EF_B1, 0, -10, 30, 1, 0
	aol_float_line EF_B2, 0, -12, 30, 1, 0
	aol_float_line EF_DX, 0, -14, 30, 1
	playmoncry SPECIES_BEAUTIFLY, CRY_MODE_NORMAL
	playse SE_PIN
	applymovement EF_G, Common_Movement_ExclamationMark
	waitmovement 0
	waitmoncry
	aol_fx_sparkles 6, 59, 8, -4, 0, 1, 20, 40
	playse SE_M_GUST
	aol_fx_burst 6, 59, 8, -4, 7
	aol_fx_wait
	msgbox AoL_Text_EF_3, MSGBOX_DEFAULT
	closemessage
	@ Gardenia, from the north path
	addobject EF_GARD
	msgbox AoL_Text_EF_4, MSGBOX_DEFAULT
	closemessage
	applymovement EF_GARD, AoL_Movement_EF_GardIn
	@ he bolts south past you, still holding the Plate; the bugs scatter back into the trees
	aol_float_line EF_B1, -80, -64, 30, 1, 0
	aol_float_line EF_B2, 80, -64, 30, 1, 0
	aol_float_line EF_DX, 0, -96, 30, 1, 0
	aol_camreturn 4
	@ test 163 (Plates plan): with the bugs all over him he drops the Plate and runs without it
	aol_plate_show AOL_PLATE_ID_INSECT, 5, 60
	playse SE_M_ROCK_THROW
	sn_walkto EF_G, 13, 72, SN_SPEED_FASTER
	waitmovement EF_G
	removeobject EF_G
	removeobject EF_B1
	removeobject EF_B2
	removeobject EF_DX
	waitmovement EF_GARD
	sn_walktoplayer EF_GARD, SN_SPEED_FAST
	waitmovement EF_GARD
	applymovement EF_GARD, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AoL_Text_EF_5, MSGBOX_DEFAULT
	closemessage
	aol_plate_hide
	giveitem ITEM_INSECT_PLATE
	setflag FLAG_AOL_HELD_INSECT_PLATE
	msgbox AoL_Text_EF_6, MSGBOX_DEFAULT
	closemessage
	sn_walkto EF_GARD, 19, 56, SN_SPEED_FAST
	waitmovement EF_GARD
	removeobject EF_GARD
	setflag FLAG_AOL_PLATE_INSECT_SEEN
	releaseall
	end

AoL_Movement_EF_GardIn:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	step_end

AoL_Text_EF_1:
	.string "Galactic Grunt: The Commander said it's\n"
	.string "under the moss on the old rock…\l"
	.string "Ugh, this stuff gets everywhere…$"
AoL_Text_EF_2:
	.string "Galactic Grunt: There!\n"
	.string "The Insect Plate! Easy!$"
AoL_Text_EF_3:
	.string "Galactic Grunt: Bugs! Bugs everywhere!\n"
	.string "Get off! GET OFF!$"
AoL_Text_EF_4:
	.string "???: Hey! You put that back!\n"
	.string "That belongs to this forest!$"
AoL_Text_EF_5:
	.string "???: Phew… He's quick for someone\n"
	.string "covered in Beautifly.\p"
	.string "Oh! Sorry. I'm Gardenia, the Gym Leader\n"
	.string "in Eterna City.\p"
	.string "I come here to check on the forest's\n"
	.string "Pokémon, and I found that Galactic\l"
	.string "creep digging under the Moss Rock.\p"
	.string "The bugs made him drop it, look.\n"
	.string "Whatever this tablet is, they didn't\l"
	.string "want it taken.\p"
	.string "But he'll be back for it, and the\n"
	.string "forest can't guard it twice.\p"
	.string "You take it. A Trainer on the move is\n"
	.string "harder to rob than a rock.$"
AoL_Text_EF_6:
	.string "Gardenia: Come and find me at my Gym\n"
	.string "in Eterna. I'd love a battle!$"

@ ---------------------------------------------------------------- SINNOH: Route 209, the Dread Plate
@ "Dread (Lost Tower): a grunt runs down the stairs past you with it." My call: the Lost Tower itself is optional,
@ so he comes flying out of its door and down its front steps (61,15 to 61,18) as you head north on Route 209 (row
@ 13 of the path to Solaceon), and runs off south.
AoL_EventScript_Route209Dread::
	lockall
	setvar VAR_TEMP_3, 1
	hidefollower 0
	aol_campanto 58, 16, 3
	playse SE_EXIT
	addobject LOCALID_AOL_R209_GRUNT
	applymovement LOCALID_AOL_R209_GRUNT, AoL_Movement_R209_Out
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_AOL_R209_GRUNT, Common_Movement_ExclamationMark
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	aol_plate_inhands AOL_PLATE_ID_DREAD, LOCALID_AOL_R209_GRUNT
	msgbox AoL_Text_R209_1, MSGBOX_DEFAULT
	closemessage
	aol_plate_pocket
	delay 16
	applymovement LOCALID_AOL_R209_GRUNT, AoL_Movement_R209_Away
	waitmovement 0
	removeobject LOCALID_AOL_R209_GRUNT
	aol_camreturn 3
	setflag FLAG_AOL_PLATE_DREAD_SEEN
	releaseall
	end

AoL_Movement_R209_Out:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	face_left
	step_end

AoL_Movement_R209_Away:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	set_invisible
	step_end

AoL_Text_R209_1:
	@ test 163 (Plates plan): CHARON takes it, his first appearance
	.string "???: Kehehe… Ghosts! Real ones, all the\n"
	.string "way up on the top floor! Fascinating!\p"
	.string "And the Dread Plate, too. Science is\n"
	.string "full of happy accidents.\p"
	.string "Hm? A child. I am Charon, Team\n"
	.string "Galactic's scientist. Remember the\l"
	.string "name. Everyone does, eventually.\p"
	.string "Now step aside. Kehehe…$"
