@ Age of Legends test 131: every HM is needed somewhere and is only ever obtained once.
@ WHIRLPOOL (HM09, from CHUCK) calms a whirlpool on the water; DEFOG (HM10, SOLACEON RUINS) blows a fog bank
@ away from a lake cave. Both are objects you press A at (or use the move from the party menu while facing
@ one); each vanishes on a temp flag, so it's back next time you come in. HMs work from the bag (four_regions.c).

AoL_EventScript_Whirlpool::
	lockall
	checkfieldmove FIELD_MOVE_WHIRLPOOL, TRUE
	goto_if_eq VAR_RESULT, PARTY_SIZE, AoL_EventScript_CantWhirlpool
	setfieldeffectargument 0, VAR_RESULT
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	buffermovename STR_VAR_2, MOVE_WHIRLPOOL
	msgbox AoL_Text_WantToWhirlpool, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_HMObstacleCancel
	msgbox AoL_Text_MonCalmWhirlpool, MSGBOX_DEFAULT
	closemessage
AoL_EventScript_WhirlpoolCommon:
	dofieldeffect FLDEFF_AOL_USE_WHIRLPOOL
	waitstate
	removeobject VAR_LAST_TALKED
	releaseall
	end

@ from the party menu, facing one
EventScript_AoLUseWhirlpool::
	lockall
	goto AoL_EventScript_WhirlpoolCommon

EventScript_AoLUseDefogOnBank::
	lockall
	goto AoL_EventScript_FogBankCommon

AoL_EventScript_CantWhirlpool::
	msgbox AoL_Text_CantWhirlpool, MSGBOX_DEFAULT
	releaseall
	end

AoL_EventScript_FogBank::
	lockall
	checkfieldmove FIELD_MOVE_DEFOG, TRUE
	goto_if_eq VAR_RESULT, PARTY_SIZE, AoL_EventScript_CantDefog
	setfieldeffectargument 0, VAR_RESULT
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	buffermovename STR_VAR_2, MOVE_DEFOG
	msgbox AoL_Text_WantToDefog, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_HMObstacleCancel
	msgbox Text_MonClearFog, MSGBOX_DEFAULT
	closemessage
AoL_EventScript_FogBankCommon:
	dofieldeffect FLDEFF_AOL_CLEAR_FOG_BANK
	waitstate
	special AoL_ClearFogBankNeighbours
	removeobject VAR_LAST_TALKED
	releaseall
	end

@ Chapter 4 replay: the fog wall over Route 210 past the narrows and Route 211 outside the
@ Mt. Coronet exit (src/aol_coronet_fog.c). A sign event on the tiles you bump into; Defog from the party menu works too.
AoL_EventScript_FogWall::
	special AoL_FogInFront
	goto_if_eq VAR_RESULT, 0, AoL_EventScript_FogWallGone
	lockall
	checkfieldmove FIELD_MOVE_DEFOG, TRUE
	goto_if_eq VAR_RESULT, PARTY_SIZE, AoL_EventScript_CantDefog
	setfieldeffectargument 0, VAR_RESULT
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	buffermovename STR_VAR_2, MOVE_DEFOG
	msgbox AoL_Text_WantToDefog, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_HMObstacleCancel
	msgbox Text_MonClearFog, MSGBOX_DEFAULT
	closemessage
	goto AoL_EventScript_FogWallClear

EventScript_AoLUseDefogOnWall::
	lockall
AoL_EventScript_FogWallClear:
	dofieldeffect FLDEFF_AOL_CLEAR_FOG_BANK
	waitstate
	@ test 182: the first time on Route 210, Mew is in the fog and Red lands a moment too late (age_of_legends_t182.inc)
	setvar VAR_0x8004, 2
	special AoL_CameoMewDue
	call_if_eq VAR_RESULT, TRUE, AoL_EventScript_MewFogPrep
	special AoL_FogClear
	waitstate
	setvar VAR_0x8004, 2
	special AoL_CameoMewDue
	call_if_eq VAR_RESULT, TRUE, AoL_EventScript_MewFogScene
	releaseall
	end

AoL_EventScript_FogWallGone:
	end

AoL_EventScript_CantDefog::
	msgbox AoL_Text_CantDefog, MSGBOX_DEFAULT
	releaseall
	end

AoL_EventScript_HMObstacleCancel::
	closemessage
	releaseall
	end

AoL_Text_WantToWhirlpool:
	.string "It's a vicious whirlpool!\n"
	.string "Would you like to use Whirlpool?$"

AoL_Text_CantWhirlpool:
	.string "It's a vicious whirlpool!\p"
	.string "A Pokémon may be able to calm it.$"

@ Chapter 4 replay: the banks are on Route 210 and at Route 211's exit from Mt. Coronet now
AoL_Text_WantToDefog:
	.string "A thick fog has rolled down off\n"
	.string "Mt. Coronet.\p"
	.string "Would you like to use Defog?$"

AoL_Text_CantDefog:
	.string "A thick fog has rolled down off\n"
	.string "Mt. Coronet. You can't see a thing\l"
	.string "through it.\p"
	.string "A Pokémon may be able to blow it away.$"

@ Rough seas (test 131): you keep SURF from Kanto, so the water that SURF used to open is stormy until the badge
@ that would have given it (four_regions.c FourRegions_SeaRoughKind).
AoL_EventScript_JohtoSeaTooRough::
	lockall
	msgbox AoL_Text_JohtoSeaTooRough, MSGBOX_DEFAULT
	releaseall
	end

AoL_EventScript_HoennSeaTooRough::
	lockall
	msgbox AoL_Text_HoennSeaTooRough, MSGBOX_DEFAULT
	releaseall
	end

AoL_EventScript_SinnohSeaTooRough::
	lockall
	msgbox AoL_Text_SinnohSeaTooRough, MSGBOX_DEFAULT
	releaseall
	end

AoL_Text_SinnohSeaTooRough:
	.string "A storm is churning up the channel\n"
	.string "on the way to Canalave.\p"
	.string "It's far too rough to Surf right now.$"

AoL_Text_JohtoSeaTooRough:
	.string "A storm is whipping up the strait\n"
	.string "between Olivine and Cianwood.\p"
	.string "The sailors say nobody's getting\n"
	.string "across until it blows over.\p"
	.string "It's far too rough to Surf right now.$"

AoL_Text_HoennSeaTooRough:
	.string "The water's churning and the waves\n"
	.string "are huge. Strange weather keeps\l"
	.string "rolling in off Hoenn's seas.\p"
	.string "It's far too rough to Surf right now.$"

@ ROUTE 111 (test 131): you can smash rocks from BROCK's badge on, so a worker keeps the rockslide north of
@ MAUVILLE shut until WATTSON's badge (the only way to ROUTE 112, LAVARIDGE and FALLARBOR).
AoL_EventScript_HoennRockslide111::
	msgbox AoL_Text_HoennRockslide111, MSGBOX_NPC
	end

AoL_Text_HoennRockslide111:
	.string "Whoa, hold it! There was a rockslide\n"
	.string "up here, and the cliffs are still\l"
	.string "coming down.\p"
	.string "Wattson's got us shoring them up.\n"
	.string "Nobody goes north till he says so!$"

@ FUEGO IRONWORKS (test 131): you can SURF from the start of SINNOH, so the ironworks' back way into FLOAROMA
@ MEADOW stays shut until the meadow's own story starts (the town's GALACTIC grunts leave, ROUTE 205 girl).
@ AoL NOT IN THIS GAME: the Floaroma Galactic grunts / Fuego back-door workers (cut, S2) - hidden for good by FLAG_HIDE_FLOAROMA_GRUNTS. Never runs; kept so the map builds.
AoL_EventScript_FuegoBackDoor::
	msgbox AoL_Text_FuegoBackDoor, MSGBOX_NPC
	end

AoL_Text_FuegoBackDoor:
	.string "Sorry, the back way into Floaroma\n"
	.string "Meadow is shut.\p"
	.string "Some shady types in spacesuits have\n"
	.string "been poking around the meadow, so\l"
	.string "Mr. Fuego's keeping this door locked.$"

@ ROCK TUNNEL (test 131): FLASH (HM05, Oak's aide on ROUTE 2) is needed. Without it you can't see a thing and
@ turn back; with it your POKéMON lights the way as you go in (every floor).
AoL_RockTunnel_OnFrame:
	map_script_2 VAR_TEMP_9, 0, AoL_EventScript_RockTunnelDark
	.2byte 0

AoL_EventScript_RockTunnelDark::
	lockall
	setvar VAR_TEMP_9, 1
	goto_if_set FLAG_SYS_USE_FLASH, AoL_EventScript_RockTunnelLit
	checkfieldmove FIELD_MOVE_FLASH, TRUE
	goto_if_eq VAR_RESULT, PARTY_SIZE, AoL_EventScript_RockTunnelTurnBack
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	msgbox AoL_Text_RockTunnelUseFlash, MSGBOX_DEFAULT
	closemessage
	playse SE_M_REFLECT
	setflag FLAG_SYS_USE_FLASH
	animateflash 1
	setflashlevel 1
AoL_EventScript_RockTunnelLit:
	releaseall
	end

AoL_EventScript_RockTunnelTurnBack::
	msgbox AoL_Text_RockTunnelTooDark, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ge VAR_0x8005, 20, AoL_EventScript_RockTunnelOutSouth
	warp MAP_ROUTE10, 0
	waitstate
	releaseall
	end

AoL_EventScript_RockTunnelOutSouth:
	warp MAP_ROUTE10, 1
	waitstate
	releaseall
	end

AoL_Text_RockTunnelUseFlash:
	.string "It's pitch-black in here!\p"
	.string "{STR_VAR_1}, light the way!$"

AoL_Text_RockTunnelTooDark:
	.string "It's pitch-black in here. You can't\n"
	.string "see your own feet.\p"
	.string "You'd never find your way through\n"
	.string "without Flash.$"

@ MT. SILVER (test 131): FLY-only (its peak, after the WORLD TOURNAMENT); the gate's mountain door is closed.
@ Test harness only (tools/four_regions runscript.py); nothing in the game calls it.
AoL_Text_MonCalmWhirlpool:
	.string "{STR_VAR_1}, calm the whirlpool!$"

@ Test harness only (tools/four_regions runscript.py); nothing in the game calls it.
AoL_EventScript_TestHMKit::
	additem ITEM_HM_CUT
	additem ITEM_HM_FLY
	additem ITEM_HM_SURF
	additem ITEM_HM_STRENGTH
	additem ITEM_HM_FLASH
	additem ITEM_HM_ROCK_SMASH
	additem ITEM_HM_WATERFALL
	additem ITEM_HM_DIVE
	additem ITEM_HM_WHIRLPOOL
	additem ITEM_HM_DEFOG
	additem ITEM_HM_ROCK_CLIMB
	setflag FLAG_JOHTO_BADGE05_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE06_GET
	end

@ Age of Legends test 164 ( (design note)
@ just so you can test it properly"). HARNESS ONLY: nothing in the game calls these. The party is emptied first.
@ My team, all level 100 with the Legend Plate (Judgment first, so its type picker comes up):
AoL_EventScript_TestArceusTeam::
	special ZeroPlayerPartyMons
	@ 1 lead: Taunt first, so it can't Calm Mind or Recover, then boost and Judgment
	givemon SPECIES_ARCEUS, 100, ITEM_LEGEND_PLATE, ITEM_POKE_BALL, NATURE_TIMID, hpEv=4, spAtkEv=252, speedEv=252, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_TAUNT, move2=MOVE_JUDGMENT, move3=MOVE_CALM_MIND, move4=MOVE_RECOVER
	@ 2 the answer to a boosted Arceus: Perish Song, then Protect and Recover until the count runs out
	givemon SPECIES_ARCEUS, 100, ITEM_LEGEND_PLATE, ITEM_POKE_BALL, NATURE_BOLD, hpEv=252, defEv=4, spDefEv=252, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_PERISH_SONG, move2=MOVE_PROTECT, move3=MOVE_RECOVER, move4=MOVE_JUDGMENT
	@ 3 Swords Dance physical (Extreme Speed first: a non-Judgment move must leave its type alone)
	givemon SPECIES_ARCEUS, 100, ITEM_LEGEND_PLATE, ITEM_POKE_BALL, NATURE_JOLLY, hpEv=4, atkEv=252, speedEv=252, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_EXTREME_SPEED, move2=MOVE_SWORDS_DANCE, move3=MOVE_SHADOW_CLAW, move4=MOVE_EARTHQUAKE
	@ 4 Calm Mind special
	givemon SPECIES_ARCEUS, 100, ITEM_LEGEND_PLATE, ITEM_POKE_BALL, NATURE_TIMID, hpEv=4, spAtkEv=252, speedEv=252, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_JUDGMENT, move2=MOVE_CALM_MIND, move3=MOVE_RECOVER, move4=MOVE_EARTH_POWER
	@ 5 second Taunt lead
	givemon SPECIES_ARCEUS, 100, ITEM_LEGEND_PLATE, ITEM_POKE_BALL, NATURE_CALM, hpEv=252, spDefEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_TAUNT, move2=MOVE_JUDGMENT, move3=MOVE_RECOVER, move4=MOVE_CALM_MIND
	@ 6 second Perish Song
	givemon SPECIES_ARCEUS, 100, ITEM_LEGEND_PLATE, ITEM_POKE_BALL, NATURE_BOLD, hpEv=252, defEv=252, spDefEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_PERISH_SONG, move2=MOVE_PROTECT, move3=MOVE_RECOVER, move4=MOVE_JUDGMENT
	special HealPlayerParty
	end

@ HARNESS ONLY: an Arceus WITHOUT the Legend Plate (should stay plain Normal) and a Pikachu holding it (no effect).
AoL_EventScript_TestArceusNoPlate::
	special ZeroPlayerPartyMons
	givemon SPECIES_ARCEUS, 100, ITEM_NONE, ITEM_POKE_BALL, NATURE_TIMID, hpEv=4, spAtkEv=252, speedEv=252, move1=MOVE_JUDGMENT, move2=MOVE_CALM_MIND, move3=MOVE_RECOVER, move4=MOVE_EARTH_POWER
	givemon SPECIES_PIKACHU, 100, ITEM_LEGEND_PLATE, ITEM_POKE_BALL, NATURE_TIMID, move1=MOVE_THUNDERBOLT, move2=MOVE_SURF, move3=MOVE_PROTECT, move4=MOVE_QUICK_ATTACK
	special HealPlayerParty
	end

@ HARNESS ONLY (test 164): a low-level team for the Gym training offer (two of them evolve on the way up).
AoL_EventScript_TestLowTeam::
	special ZeroPlayerPartyMons
	givemon SPECIES_CHARMANDER, 5
	givemon SPECIES_PIDGEY, 5
	givemon SPECIES_GEODUDE, 12
	givemon SPECIES_PIKACHU, 25
	special HealPlayerParty
	end

@ HARNESS ONLY (test 164): ready for the Hall of Origin (every other Pokemon caught, World Champion, the Azure Flute).
AoL_EventScript_TestHallReady::
	special AoL_TestCompleteDex
	setflag FLAG_AOL_WORLD_CHAMPION
	setflag FLAG_AOL_WAR_OVER
	clearflag FLAG_SN_DONE_ARCEUS
	clearflag FLAG_AOL_LEGEND_PLATE_GIVEN
	additem ITEM_AZURE_FLUTE
	end
