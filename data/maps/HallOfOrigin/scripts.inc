HallOfOrigin_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, HallOfOrigin_OnTransitionSN
	.byte 0

@ Age of Legends test 123: "Arceus will be fought at the hall of origins using the azure flute
@ after obtaining all other pokemon in the game". The carved door on SPEAR PILLAR still only opens for WORLD
@ CHAMPIONS with every other POKeMON (SpearPillar's ON_LOAD). ARCEUS doesn't wait on the dais any more: play
@ CYRUS's AZURE FLUTE (left on SPEAR PILLAR's altar after the war) and it comes down a column of light.
@ Test 190: the carved door never opens. The flute is played on SPEAR PILLAR, a stairway of light
@ comes down, and ARCEUS comes down here as you reach the top of the stair (data/scripts/age_of_legends_t190.inc).
@ The dais and the flute below only call it back if it left.
@ One battle:
@ the PLATES rise and circle it, then it's Absolute Multitype from its first move (src/aol_arceus.c) and it can be
@ caught. Every ARCEUS has base 260 in every stat (src/pokemon.c), perfect IVs and a SERIOUS nature.
@ No running (my call). Knock it out and it goes back up into the light; the flute calls it again.
HallOfOrigin_OnTransitionSN:
	setflag FLAG_SN_HIDE_ARCEUS
	clearflag FLAG_AOL_ARCEUS_PHASE2
	end

@ the dais: with the flute in your BAG you can play it here too
HallOfOrigin_EventScript_Dais::
	lockall
	goto_if_set FLAG_SN_DONE_ARCEUS, HallOfOrigin_EventScript_DaisQuiet
	checkitem ITEM_AZURE_FLUTE
	goto_if_eq VAR_RESULT, FALSE, HallOfOrigin_EventScript_DaisWaiting
	specialvar VAR_RESULT, AoL_AzureFluteCanCallArceus
	goto_if_eq VAR_RESULT, FALSE, HallOfOrigin_EventScript_DaisWaiting
	msgbox HallOfOrigin_Text_DaisPlay, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, HallOfOrigin_EventScript_CallArceus
	releaseall
	end

HallOfOrigin_EventScript_DaisWaiting:
	msgbox HallOfOrigin_Text_DaisWaiting, MSGBOX_DEFAULT
	releaseall
	end

HallOfOrigin_EventScript_DaisQuiet:
	@ test 137: a save that caught Arceus before the Legend Plate existed finds it lying on the dais
	goto_if_unset FLAG_AOL_LEGEND_PLATE_GIVEN, HallOfOrigin_EventScript_DaisLegendPlate
	msgbox HallOfOrigin_Text_DaisQuiet, MSGBOX_DEFAULT
	releaseall
	end

HallOfOrigin_EventScript_DaisLegendPlate:
	call HallOfOrigin_EventScript_LegendPlateOnDais
	releaseall
	end

@ the AZURE FLUTE used from the BAG (src/item_use.c, ItemUseOutOfBattle_AzureFlute)
HallOfOrigin_EventScript_AzureFlute::
	lockall
HallOfOrigin_EventScript_CallArceus:
	hidefollower 0
	sn_walkto LOCALID_PLAYER, 8, 8, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	msgbox HallOfOrigin_Text_PlayFlute, MSGBOX_DEFAULT
	closemessage
	@ the whole tune, like CYRUS on the summit; ARCEUS answers as its last note dies away
	playbgm MUS_AOL_AZURE_FLUTE, FALSE
	aol_fx_sparkles 8, 8, 8, -12, 1, 2, 12, AOL_AZURE_FLUTE_FRAMES, 5
	delay 60
	aol_fx_tint 2, 6, 60, 200, 40
	aol_fx_sparkles 8, 4, 8, 0, 2, 1, 64, 0, 3
	delay (AOL_AZURE_FLUTE_FRAMES - 60)
@ test 190: HallOfOrigin_EventScript_Arrive (the top of the stair) joins here without the tune
HallOfOrigin_EventScript_ArceusComesDown::
	aol_campan 0, -2, 2
	@ ARCEUS comes down a column of light onto the dais
	playse SE_M_MORNING_SUN
	aol_fx_beam 8, 6, 8, 8, 2, 190, 144
	delay 30
	fadescreenswapbuffers FADE_TO_WHITE
	clearflag FLAG_SN_HIDE_ARCEUS
	aol_pin LOCALID_HALL_OF_ORIGIN_ARCEUS, 8, 1, MOVEMENT_TYPE_FACE_DOWN
	addobject LOCALID_HALL_OF_ORIGIN_ARCEUS
	playbgm MUS_AOL_ARCEUS, FALSE
	savebgm MUS_AOL_ARCEUS
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_move LOCALID_HALL_OF_ORIGIN_ARCEUS, AoL_Movement_WarArceusDescends
	aol_pin LOCALID_HALL_OF_ORIGIN_ARCEUS, 8, 6, MOVEMENT_TYPE_FACE_DOWN
	aol_fx_stop
	playse SE_M_STRENGTH
	aol_fx_rings 8, 6, 8, -4, 2, 0, 2, 10, 1, 26
	aol_fx_scatter 8, 6, 8, -16, 2, 12, 40, 24
	aol_fx_burst 8, 6, 8, 6, 7
	aol_fx_shake 2, 12, 3
	playmoncry SPECIES_ARCEUS, CRY_MODE_ENCOUNTER
	waitmoncry
	aol_fx_wait
	delay 20
	aol_campan 0, 2, 2
	msgbox HallOfOrigin_Text_Arceus1, MSGBOX_DEFAULT
	closemessage
	@ its PLATES rise out of the light and circle it
	playse SE_M_COSMIC_POWER
	aol_fx_converge 8, 6, 8, -16, 2, 18, 64, 40, 2
	aol_fx_converge 8, 6, 8, -16, 1, 18, 56, 40, 2
	aol_fx_converge 8, 6, 8, -16, 0, 18, 48, 40, 2
	aol_fx_wait
	aol_fx_tint 5, 12, 10, 20, 20
	aol_fx_rings 8, 6, 8, -16, 0, 0, 3, 8, 0, 0
	aol_fx_rings 8, 6, 8, -16, 1, 0, 3, 8, 0, 0
	aol_fx_rings 8, 6, 8, -16, 2, 0, 3, 8, 1, 0
	aol_fx_sparkles 8, 6, 8, -16, 2, 0, 28, 120, 3
	aol_fx_shake 2, 16, 3
	playmoncry SPECIES_ARCEUS, CRY_MODE_ENCOUNTER
	waitmoncry
	aol_fx_wait
	@ test 163: "make arceus have all the plates swirling around him when you meet him"
	@ (after the light show has finished, so the effects have handed back the sprite memory the Plates need)
	setvar VAR_0x8004, 0xFF
	special AoL_PlatesCircleNow
	playse SE_M_REFLECT
	delay 30
	msgbox HallOfOrigin_Text_Arceus3, MSGBOX_DEFAULT
	closemessage
	@ one battle: Absolute Multitype from the first move, and it can be caught (src/four_regions.c)
	setflag FLAG_AOL_NO_RUNNING
	setflag FLAG_AOL_ARCEUS_PHASE2
	setwildbattle SPECIES_ARCEUS, 100
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_AOL_ARCEUS_PHASE2
	specialvar VAR_RESULT, GetBattleOutcome
	copyvar VAR_0x8009, VAR_RESULT
	@ test 163: the battle wiped the Plates' sprites; they're back circling it straight away
	setvar VAR_0x8004, 0xFF
	special AoL_PlatesCircleNow
	delay 10
	copyvar VAR_RESULT, VAR_0x8009
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, HallOfOrigin_EventScript_ArceusCaught
	@ test 138: "Arceus should accept you as his friend to call apon him at any time for battle
	@ but not be catchable. He should function just like any other pokemon being in your party though."
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, HallOfOrigin_EventScript_ArceusFriend
	@ gone some other way (or no room for it): it goes back up into the light and waits for the flute again
HallOfOrigin_EventScript_ArceusLeaves:
	clearflag FLAG_AOL_NO_RUNNING
	clearflag FLAG_AOL_ARCEUS_PHASE2
	delay 30
	@ test 137: the first time, ARCEUS joins its Plates into the LEGEND PLATE and gives it to you
	call_if_unset FLAG_AOL_LEGEND_PLATE_GIVEN, HallOfOrigin_EventScript_ArceusGivesLegendPlate
	msgbox HallOfOrigin_Text_ArceusAgain, MSGBOX_DEFAULT
	closemessage
	special AoL_PlatesEnd
	playse SE_M_MORNING_SUN
	aol_fx_beam 8, 6, 8, 8, 2, 120, 144
	aol_move LOCALID_HALL_OF_ORIGIN_ARCEUS, HallOfOrigin_Movement_ArceusRises
	removeobject LOCALID_HALL_OF_ORIGIN_ARCEUS
	setflag FLAG_SN_HIDE_ARCEUS
	aol_fx_wait
	fadedefaultbgm
	releaseall
	end

HallOfOrigin_EventScript_ArceusFriend:
	clearflag FLAG_AOL_NO_RUNNING
	clearflag FLAG_AOL_ARCEUS_PHASE2
	delay 30
	call_if_unset FLAG_AOL_LEGEND_PLATE_GIVEN, HallOfOrigin_EventScript_ArceusGivesLegendPlate
	specialvar VAR_RESULT, AoL_LegendHasRoom
	goto_if_eq VAR_RESULT, FALSE, HallOfOrigin_EventScript_ArceusNoRoom
	msgbox HallOfOrigin_Text_ArceusFriend, MSGBOX_DEFAULT
	@ test 170: you're asked first. No = it goes back up into the light and waits; the flute
	@ calls it straight back to ask again (no battle: AoL_LegendSetWaiting)
	msgbox HallOfOrigin_Text_ArceusOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HallOfOrigin_EventScript_ArceusNotYet
	setvar VAR_0x8004, SPECIES_ARCEUS
	setvar VAR_0x8005, FALSE
	special AoL_LegendSetWaiting
	closemessage
	@ no ball: ARCEUS comes down off the dais in its own light and joins you
	playse SE_M_MORNING_SUN
	aol_fx_tint 2, 6, 20, 40, 30
	aol_fx_converge 8, 8, 8, -12, 2, 18, 56, 30, 2
	aol_move LOCALID_HALL_OF_ORIGIN_ARCEUS, HallOfOrigin_Movement_ArceusToYou
	fadescreenswapbuffers FADE_TO_WHITE
	special AoL_PlatesEnd
	removeobject LOCALID_HALL_OF_ORIGIN_ARCEUS
	setflag FLAG_SN_HIDE_ARCEUS
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_wait
	setvar VAR_0x8004, BALL_CHERISH
	special AoL_GiveDefeatedLegend
	copyvar VAR_0x8008, VAR_RESULT
	setflag FLAG_SN_DONE_ARCEUS
	playfanfare MUS_OBTAIN_ITEM
	message HallOfOrigin_Text_ArceusJoined
	waitmessage
	waitfanfare
	closemessage
	call_if_eq VAR_0x8008, MON_GIVEN_TO_PC, Common_EventScript_TransferredToPC
	fadedefaultbgm
	releaseall
	end

HallOfOrigin_EventScript_ArceusNotYet:
	setvar VAR_0x8004, SPECIES_ARCEUS
	setvar VAR_0x8005, TRUE
	special AoL_LegendSetWaiting
	closemessage
	goto HallOfOrigin_EventScript_ArceusLeaves   @ (its "When you are ready, play the flute again" line)

HallOfOrigin_Text_ArceusOffer:
	.string "Will you accept Arceus's friendship?$"

HallOfOrigin_EventScript_ArceusNoRoom:
	msgbox HallOfOrigin_Text_ArceusNoRoom, MSGBOX_DEFAULT
	closemessage
	goto HallOfOrigin_EventScript_ArceusLeaves

HallOfOrigin_Movement_ArceusToYou:
	walk_slow_down
	step_end

HallOfOrigin_EventScript_ArceusCaught:
	clearflag FLAG_AOL_NO_RUNNING
	special AoL_PlatesEnd
	removeobject LOCALID_HALL_OF_ORIGIN_ARCEUS
	setflag FLAG_SN_HIDE_ARCEUS
	setflag FLAG_SN_DONE_ARCEUS
	@ test 137: its Plates' light gathers on the empty dais and becomes the LEGEND PLATE
	call_if_unset FLAG_AOL_LEGEND_PLATE_GIVEN, HallOfOrigin_EventScript_LegendPlateOnDais
	fadedefaultbgm
	releaseall
	end

HallOfOrigin_EventScript_ArceusGivesLegendPlate:
	msgbox HallOfOrigin_Text_ArceusLegendPlate, MSGBOX_DEFAULT
	closemessage
	call HallOfOrigin_EventScript_PlatesBecomeOne
	giveitem ITEM_LEGEND_PLATE
	setflag FLAG_AOL_LEGEND_PLATE_GIVEN
	return

HallOfOrigin_EventScript_LegendPlateOnDais:
	delay 30
	call HallOfOrigin_EventScript_PlatesBecomeOne
	msgbox HallOfOrigin_Text_LegendPlateOnDais, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_LEGEND_PLATE
	setflag FLAG_AOL_LEGEND_PLATE_GIVEN
	return

@ test 163: "after you beat him make an animation where they all compress into 1 plate the legend
@ plate which is what arceus gives to you". The circling Plates spiral in to ARCEUS's chest and become one glowing
@ Plate (MY CALL: drawn with the Blank Plate's sprite, glowing gold), which floats down to you.
HallOfOrigin_EventScript_PlatesBecomeOne:
	setvar VAR_0x8004, 0xFF
	special AoL_PlatesCircleNow
	delay 4
	special AoL_PlatesGather
	waitstate
	playse SE_SHINY
	fadescreenswapbuffers FADE_TO_WHITE
	aol_plate_show AOL_PLATE_ID_BLANK, 0xFF, 0, AOL_PLATE_GLOW | AOL_PLATE_BOB
	delay 8
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_rings 8, 6, 8, -8, 2, 0, 3, 8, 1, 0
	aol_fx_sparkles 8, 6, 8, -8, 2, 0, 20, 60, 3
	aol_fx_wait
	msgbox HallOfOrigin_Text_PlatesBecameOne, MSGBOX_DEFAULT
	closemessage
	aol_plate_move 8, 8, 40, 8
	delay 44
	aol_plate_pocket
	return

HallOfOrigin_Text_PlatesBecameOne:
	.string "The Plates spun into one, and became\n"
	.string "the Legend Plate!$"

HallOfOrigin_Movement_ArceusRises:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

HallOfOrigin_Text_DaisWaiting:
	.string "A dais of pale stone.\p"
	.string "The air above it hums, as if it's\n"
	.string "waiting to hear a song…$"

HallOfOrigin_Text_DaisPlay:
	.string "A dais of pale stone.\p"
	.string "The Azure Flute is trembling in\n"
	.string "your Bag…\p"
	.string "Play the Azure Flute?$"

HallOfOrigin_Text_DaisQuiet:
	.string "A dais of pale stone.\n"
	.string "All is quiet now.$"

HallOfOrigin_Text_PlayFlute:
	.string "{PLAYER} played the Azure Flute…$"

HallOfOrigin_Text_Arceus1:
	.string "Arceus: …The Azure Flute.\p"
	.string "The last time it was played, it was\n"
	.string "to put me in chains.\p"
	.string "You stood on the summit against\n"
	.string "those who would bend this world.\p"
	.string "And now every Pokémon in it has\n"
	.string "gathered around one Trainer.\p"
	.string "Show me the bonds you have forged.$"

HallOfOrigin_Text_Arceus3:
	.string "Arceus's 18 Plates rose out of the\n"
	.string "light and circled it!\p"
	.string "Arceus: Face the Origin of every\n"
	.string "type!$"

HallOfOrigin_Text_ArceusLegendPlate:
	.string "Arceus: Eighteen Plates, scattered\n"
	.string "across this world and stolen for a war.\p"
	.string "Let them be one, and let them be yours.$"

HallOfOrigin_Text_LegendPlateOnDais:
	.string "The light of Arceus's Plates gathered\n"
	.string "on the dais…\p"
	.string "…and became a single Plate!$"

HallOfOrigin_Text_ArceusAgain:
	.string "Arceus: Your strength is true.\p"
	.string "When you are ready, play the flute\n"
	.string "again. I will hear it.$"

HallOfOrigin_Text_ArceusFriend:
	.string "Arceus: No ball was made that could\n"
	.string "hold me.\p"
	.string "But I will walk beside you, as a\n"
	.string "friend.\p"
	.string "Call on me, {PLAYER}, and I will\n"
	.string "stand with you in every battle.$"

HallOfOrigin_Text_ArceusJoined:
	.string "Arceus joined {PLAYER}'s team\n"
	.string "as a friend!$"

HallOfOrigin_Text_ArceusNoRoom:
	.string "Arceus: I would walk with you, but\n"
	.string "there is no place left at your side.$"
