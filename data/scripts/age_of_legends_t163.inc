@ Age of Legends test 163: the author's story pacing plan (every pick
@ approved 16 Dec 13:25 "i think its all good"), plus "make sure you are forced to go do and see every scene so nothings
@ missable accidentally" and "stark mountain to be before the 7th gym ... make candice at the battle zone". All new
@ dialogue here is a draft.

@

@ ================================================================ KANTO Plates: MEWTWO takes back the Zap Plate
@ Called from AoL_EventScript_MansionRescue right after MEWTWO appears, if you picked up the Zap Plate at the Power
@ Plant (FLAG_AOL_HELD_ZAP_PLATE). You stand at (4,13), GIOVANNI at (5,10).
AoL_EventScript_MansionTakeZap::
	goto_if_unset FLAG_AOL_HELD_ZAP_PLATE, Common_EventScript_NopReturn
	msgbox AoL_Text_MansionZap1, MSGBOX_DEFAULT
	closemessage
	playse SE_M_PSYBEAM2
	aol_fx_sparkles 4, 13, 8, 0, 2, 4, 16, 30
	aol_plate_show AOL_PLATE_ID_ZAP, 4, 13, AOL_PLATE_GLOW
	aol_fx_wait
	setvar VAR_0x8004, ITEM_ZAP_PLATE
	special AoL_TakeStoryItem
	clearflag FLAG_AOL_HELD_ZAP_PLATE
	aol_plate_move 5, 10, 40, 8
	delay 44
	aol_plate_pocket
	delay 8
	msgbox AoL_Text_MansionZap2, MSGBOX_DEFAULT
	closemessage
	return

AoL_Text_MansionZap1:
	.string "Giovanni: And one more thing.\p"
	.string "My men tell me you picked something\n"
	.string "up at the Power Plant.\p"
	.string "That belongs to me.$"

AoL_Text_MansionZap2:
	.string "The Zap Plate was pulled out of\n"
	.string "{PLAYER}'s Bag!\p"
	.string "Giovanni: Thank you for keeping it\n"
	.string "safe for me.$"

@ ================================================================ JOHTO Plates: PROTON takes the Fist Plate
@ Kiyo gave it to you on Route 42 (FLAG_AOL_HELD_FIST_PLATE). While Rocket hold the Radio Tower (VAR_AOL_SILVER 3),
@ PROTON walks up to you as you arrive on 4F, battles you and, beaten, takes it in his Koffing's smoke. His battle
@ used to be skippable; it isn't while you carry the Plate.
AoL_EventScript_ProtonFistSetup::
	setvar VAR_TEMP_4, 0
	goto_if_unset FLAG_AOL_HELD_FIST_PLATE, Common_EventScript_NopReturn
	goto_if_ne VAR_AOL_SILVER, 3, Common_EventScript_NopReturn
	goto_if_defeated TRAINER_JOHTO_AOL_PROTON_RADIO, Common_EventScript_NopReturn
	setvar VAR_TEMP_4, 1
	return

AoL_EventScript_ProtonFistApproach::
	lockall
	setvar VAR_TEMP_4, 2
	playse SE_PIN
	applymovement LOCALID_AOL_RADIO_PROTON, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walktoplayer LOCALID_AOL_RADIO_PROTON, SN_SPEED_NORMAL
	waitmovement LOCALID_AOL_RADIO_PROTON
	sn_playerface LOCALID_AOL_RADIO_PROTON
	waitmovement 0
	msgbox AoL_Text_ProtonFist1, MSGBOX_DEFAULT
	closemessage
	@ (a battle started from the map, not by talking to him: trainerbattle_single would want an object to have run it)
	trainerbattle_no_intro TRAINER_JOHTO_AOL_PROTON_RADIO, AoL_Text_RadioProtonDefeat
	call AoL_EventScript_ProtonTakesFist
	msgbox AoL_Text_RadioProtonAfter, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

AoL_EventScript_ProtonTakesFist::
	goto_if_unset FLAG_AOL_HELD_FIST_PLATE, Common_EventScript_NopReturn
	lockall
	msgbox AoL_Text_ProtonFist2, MSGBOX_DEFAULT
	closemessage
	playse SE_M_HAZE
	fadescreenswapbuffers FADE_TO_WHITE
	setvar VAR_0x8004, ITEM_FIST_PLATE
	special AoL_TakeStoryItem
	clearflag FLAG_AOL_HELD_FIST_PLATE
	delay 40
	fadescreenswapbuffers FADE_FROM_WHITE
	msgbox AoL_Text_ProtonFist3, MSGBOX_DEFAULT
	closemessage
	releaseall
	return

AoL_Text_ProtonFist1:
	.string "Proton: Well, well. The brat from the\n"
	.string "Slowpoke Well.\p"
	.string "And a little bird tells me you're\n"
	.string "carrying something of ours.\p"
	.string "The old karate man's Plate.$"

AoL_Text_ProtonFist2:
	.string "Proton: Fine. You win the battle.\p"
	.string "But I'm still taking that Plate.\n"
	.string "Koffing! Smokescreen!$"

AoL_Text_ProtonFist3:
	.string "When the smoke cleared, the Fist Plate\n"
	.string "was gone from {PLAYER}'s Bag!\p"
	.string "Proton: Ha! Looking for this?\n"
	.string "The Boss will be pleased.$"

@ ================================================================ HOENN 5C: Brendan says hello in Petalburg
@ The first time you're in Petalburg City with your Hoenn starter (FourRegions_GetPendingStoryScript), Brendan walks
@ over from the Gym. Mt. Pyre is no longer where you first see him in Hoenn.
AoL_EventScript_BrendanPetalburg::
	lockall
	setflag FLAG_AOL_BRENDAN_PETALBURG
	hidefollower 0
	aol_crew_in LOCALID_AOL_BRENDAN_PETALBURG, flags=3
	msgbox AoL_Text_BrendanPetalburg, MSGBOX_DEFAULT
	closemessage
	aol_crew_out LOCALID_AOL_BRENDAN_PETALBURG
	releaseall
	end

AoL_Text_BrendanPetalburg:
	.string "Brendan: {PLAYER}! Over here!\p"
	.string "You made it to Hoenn! I heard your\n"
	.string "boat was coming in.\p"
	.string "That's the Petalburg Gym. Norman's.\n"
	.string "Tough as they come. Save him for\l"
	.string "later.\p"
	.string "Steven? He's off chasing a Rocket\n"
	.string "lead. Rocket money keeps turning up\l"
	.string "in Rustboro, apparently.\p"
	.string "Roxanne's Gym is up that way, too.\n"
	.string "Good place to start. See you around!$"

@ ================================================================ HOENN 5B: the Slateport harbour meeting
@ The first time you're in Slateport with Brawly's badge (FourRegions_GetPendingStoryScript), Steven finds you and
@ takes you into the harbour, where you watch Giovanni, Maxie and Archie meet. This is now where Giovanni forces the
@ truce (it used to be on Mt. Pyre's summit) and hands Maxie the Red Orb, which is why Maxie can raise Groudon at
@ Mt. Chimney (MY CALL: his men took it from Mt. Pyre's altar; only the Blue Orb is left there for Archie).
AoL_EventScript_SlateportSteven::
	lockall
	setflag FLAG_AOL_SLATEPORT_SPY
	hidefollower 0
	aol_crew_in LOCALID_AOL_SLATEPORT_STEVEN, flags=3
	msgbox AoL_Text_SlateportSteven1, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_AOL_SLATEPORT_STEVEN
	warp MAP_SLATEPORT_CITY_HARBOR, 0
	waitstate
	releaseall
	end

AoL_EventScript_SlateportMeetingSetup::
	setflag FLAG_AOL_HIDE_SLATEPORT_MEETING
	setvar VAR_TEMP_2, 0
	goto_if_unset FLAG_AOL_SLATEPORT_SPY, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_SLATEPORT_MEETING_DONE, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_SLATEPORT_MEETING
	setflag FLAG_HIDE_SLATEPORT_CITY_HARBOR_PATRONS
	setvar VAR_TEMP_2, 1
	return

AoL_EventScript_SlateportMeeting::
	lockall
	setvar VAR_TEMP_2, 2
	hidefollower 0
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_SM_PlayerIn
	waitmovement 0
	msgbox AoL_Text_SM_Steven1, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	playbgm MUS_RG_ROCKET_HIDEOUT, FALSE
	msgbox AoL_Text_SM_1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SM_ARCHIE, AoL_Movement_SM_SquareUp
	applymovement LOCALID_AOL_SM_MAXIE, AoL_Movement_SM_SquareUp
	waitmovement 0
	msgbox AoL_Text_SM_2, MSGBOX_DEFAULT
	closemessage
	@ Mewtwo's eyes glow and the whole harbour shakes
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	playse SE_M_PSYBEAM2
	fadescreenswapbuffers FADE_TO_WHITE
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_shake 2, 20, 2
	waitmoncry
	applymovement LOCALID_AOL_SM_ARCHIE, Common_Movement_ExclamationMark
	applymovement LOCALID_AOL_SM_MAXIE, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_SM_3, MSGBOX_DEFAULT
	closemessage
	@ the Red Orb
	playse SE_ORB
	msgbox AoL_Text_SM_4, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SM_GIOVANNI, Common_Movement_FaceRight
	waitmovement 0
	delay 30
	msgbox AoL_Text_SM_5, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_AOL_SM_GIOVANNI
	removeobject LOCALID_AOL_SM_PERSIAN
	removeobject LOCALID_AOL_SM_MEWTWO
	removeobject LOCALID_AOL_SM_MAXIE
	removeobject LOCALID_AOL_SM_ARCHIE
	fadescreenswapbuffers FADE_FROM_BLACK
	fadedefaultbgm
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	applymovement LOCALID_AOL_SM_STEVEN, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_SM_Steven2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SM_STEVEN, AoL_Movement_SM_StevenOut
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_AOL_SM_STEVEN
	setflag FLAG_AOL_HIDE_SLATEPORT_MEETING
	setflag FLAG_AOL_SLATEPORT_MEETING_DONE
	setflag FLAG_AOL_PYRE_TRUCE_DONE
	releaseall
	end

AoL_Movement_SM_PlayerIn:
	walk_up
	step_end

AoL_Movement_SM_SquareUp:
	jump_in_place_right
	step_end

AoL_Movement_SM_StevenOut:
	walk_down
	walk_down
	set_invisible
	step_end

AoL_Text_SlateportSteven1:
	.string "Steven: {PLAYER}! Good, you're here.\p"
	.string "My Rocket lead came good. Someone's\n"
	.string "meeting in the harbour, right now.\p"
	.string "Come with me. And keep quiet.$"

AoL_Text_SM_Steven1:
	.string "Steven: Shh… Stay down.\n"
	.string "Over there, by the dock.$"

AoL_Text_SM_1:
	.string "Archie: What's HE doing here,\n"
	.string "Giovanni?\p"
	.string "Magma and Aqua don't share a dock.\p"
	.string "Maxie: The feeling is entirely\n"
	.string "mutual, Archie.$"

AoL_Text_SM_2:
	.string "Archie: Land, land, land. Your lot\n"
	.string "would pave the ocean if you could!\p"
	.string "Maxie: And yours would drown the\n"
	.string "world for a few more fish.$"

AoL_Text_SM_3:
	.string "Giovanni: Squabbling like children.\p"
	.string "I pay both of you. I armed both of\n"
	.string "you. So hear me well.\p"
	.string "From now on, you work together.\p"
	.string "Or neither of you gets anything from\n"
	.string "me ever again.\p"
	.string "Do I make myself clear?\p"
	.string "Maxie: …Crystal clear.\p"
	.string "Archie: …Fine. For now.$"

AoL_Text_SM_4:
	.string "Giovanni handed Maxie something round\n"
	.string "and glowing red.\p"
	.string "Giovanni: My men took this from the\n"
	.string "altar on Mt. Pyre. The Red Orb.\p"
	.string "Groudon will answer it, Maxie.\n"
	.string "You know where it sleeps.\p"
	.string "Archie: And the Blue Orb?\p"
	.string "Giovanni: Still on its altar.\n"
	.string "You'll fetch it when I say so.$"

AoL_Text_SM_5:
	.string "Giovanni: …Oh, and Steven.\p"
	.string "Do bring the child out from behind\n"
	.string "you next time.\p"
	.string "I remember that face from Kanto.$"

AoL_Text_SM_Steven2:
	.string "Steven: …He knew we were here the\n"
	.string "whole time.\p"
	.string "So Giovanni is making them cooperate.\n"
	.string "And Maxie has the Red Orb.\p"
	.string "Groudon sleeps somewhere under a\n"
	.string "volcano. If I'm right, that means\l"
	.string "Mt. Chimney.\p"
	.string "I'll keep an eye on Magma. You keep\n"
	.string "going, {PLAYER}. Wattson's Gym in\l"
	.string "Mauville is next.\p"
	.string "And thank you. It helps to have\n"
	.string "someone who's seen Giovanni before.$"

@ ================================================================ HOENN 1A/5A: Groudon at Mt. Chimney
@ Called from AoL_EventScript_ChimneyPlate once Maxie holds the Flame Plate. He raises the Red Orb Giovanni gave him in
@ Slateport, GROUDON surges up out of the crater, Giovanni's MEWTWO pins it and Maxie throws a MASTER BALL. A short
@ version of the old Magma Hideout capture (which is now GROUDON's holding cell). Maxie (13,6) faces you; the crater is
@ (15..18, 4..6). Jessie and James's double battle still follows (AoL_EventScript_ChimneyScouts).
AoL_EventScript_ChimneyGroudon::
	applymovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_FaceRight
	waitmovement 0
	delay 20
	setvar VAR_RESULT, 0
	playfanfare MUS_AWAKEN_LEGEND
	playse SE_ORB
	special DoOrbEffect
	delay 50
	@ the crater answers
	playse SE_M_EARTHQUAKE
	aol_fx_shake 1, 30, 3
	aol_fx_burst 15, 5, 8, 0, 6
	aol_fx_burst 18, 5, 8, 0, 6, 14
	aol_fx_burst 16, 4, 8, 0, 6, 26
	delay 40
	@ GROUDON surges up out of the fire
	addobject LOCALID_AOL_MC_GROUDON
	aol_float_start LOCALID_AOL_MC_GROUDON, 0, 30, FLOAT_HIDDEN
	aol_fx_tint 4, 6, 8, 40, 20
	aol_fx_burst 17, 5, 8, -8, 3
	aol_fx_burst 16, 5, 8, 0, 6, 4
	aol_float_line LOCALID_AOL_MC_GROUDON, 0, 0, 34, 1, 0
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
	aol_fx_shake 3, 20, 2
	aol_float_wait LOCALID_AOL_MC_GROUDON
	waitmoncry
	special FadeOutOrbEffect
	delay 20
	msgbox AoL_Text_MC_Maxie1, MSGBOX_DEFAULT
	closemessage
	@ MEWTWO teleports in and pins it
	playse SE_M_TELEPORT
	addobject LOCALID_AOL_MC_MEWTWO
	aol_float_start LOCALID_AOL_MC_MEWTWO, 0, -6, FLOAT_HIDDEN | FLOAT_BOB
	aol_fx_sparkles 14, 4, 8, -12, 0, 3, 20, 24
	aol_float_line LOCALID_AOL_MC_MEWTWO, 0, -6, 2, 0, 1
	aol_fx_wait
	playmoncry SPECIES_GROUDON, CRY_MODE_NORMAL
	playse SE_M_FLAMETHROWER
	aol_fx_stream 17, 4, 4, -20, 14, 4, 12, -12, 0, 40
	delay 8
	playse SE_M_REFLECT
	aol_fx_rings 14, 4, 8, -12, 0, 0, 3, 10, 0
	aol_fx_wait
	waitmoncry
	playmoncry SPECIES_MEWTWO, CRY_MODE_NORMAL
	playse SE_M_PSYBEAM2
	aol_fx_rings 17, 4, 8, -16, 0, 1, 4, 8, 1
	aol_float_line LOCALID_AOL_MC_GROUDON, 0, -20, 30, 3
	waitmoncry
	aol_float_line LOCALID_AOL_MC_GROUDON, 0, 2, 6, 2
	playse SE_M_EARTHQUAKE
	aol_fx_shake 4, 20, 2
	aol_fx_burst 17, 5, 8, 0, 7
	aol_float_line LOCALID_AOL_MC_GROUDON, 0, 0, 4, 1
	aol_fx_sparkles 17, 4, 8, -16, 0, 4, 28, 80
	playmoncry SPECIES_GROUDON, CRY_MODE_WEAK
	aol_fx_wait
	waitmoncry
	msgbox AoL_Text_MC_Pinned, MSGBOX_DEFAULT
	closemessage
	@ the MASTER BALL
	msgbox AoL_Text_MC_Maxie2, MSGBOX_DEFAULT
	closemessage
	aol_fx_ball 13, 6, 8, -16, 17, 4, 8, -16, 0, AOL_BALL_MASTER
	aol_fx_wait
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_MC_GROUDON
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_ballcatch 30
	aol_fx_wait
	delay 20
	playse SE_M_TELEPORT
	aol_fx_sparkles 14, 4, 8, -12, 0, 3, 20, 24
	delay 6
	removeobject LOCALID_AOL_MC_MEWTWO
	aol_fx_wait
	setflag FLAG_AOL_CHIMNEY_GROUDON
	applymovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AoL_Text_MC_Maxie3, MSGBOX_DEFAULT
	closemessage
	return

AoL_Text_MC_Maxie1:
	.string "Maxie: There you are.\p"
	.string "Every tremor in Hoenn has been you,\n"
	.string "prowling the magma below us.\p"
	.string "Now, Mewtwo! Bring it to heel!$"

AoL_Text_MC_Pinned:
	.string "Mewtwo's psychic power has Groudon\n"
	.string "pinned to the crater's edge!$"

AoL_Text_MC_Maxie2:
	.string "Maxie: Giovanni gave us one task, and\n"
	.string "the ball to finish it with.$"

AoL_Text_MC_Maxie3:
	.string "Maxie: …Groudon is ours.\p"
	.string "Run along back to Steven, child.\n"
	.string "Tell him Team Magma sends its regards.\p"
	.string "Team Magma, we're leaving!$"

@ ================================================================ HOENN 1A: the Magma Hideout is Groudon's holding cell
@ Maxie caught GROUDON at Mt. Chimney. Here it's held down in the lava under the signal tower by MEWTWO, and TABITHA
@ (Emerald's 4F Tabitha, moved from (22,4) to where Maxie used to stand) guards it. Beat her and MEWTWO teleports
@ GROUDON away for Maxie. Maxie isn't here any more (FLAG_AOL_HIDE_MH_MAXIE). Ends the way the old capture did, so the
@ Slateport harbour (Aqua steal the sub) and everything after go on as before.
AoL_EventScript_MagmaCellSetup::
	setflag FLAG_AOL_HIDE_MH_MAXIE
	goto_if_set FLAG_AOL_MH_CELL_DONE, AoL_EventScript_MagmaCellSetupDone
	goto_if_unset FLAG_AOL_CHIMNEY_GROUDON, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON
	return
AoL_EventScript_MagmaCellSetupDone:
	setflag FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON
	return

AoL_EventScript_MagmaCellTabitha::
	trainerbattle_single TRAINER_HOENN_TABITHA_MAGMA_HIDEOUT, AoL_Text_MHC_Intro, AoL_Text_MHC_Defeat, AoL_EventScript_MagmaCellBeaten
	goto AoL_EventScript_MagmaCellAfter

@ straight after the battle, however it started (she spots you, or you talk to her)
AoL_EventScript_MagmaCellBeaten::
	goto_if_set FLAG_AOL_MH_CELL_DONE, AoL_EventScript_MagmaCellAfter
	lockall
	msgbox AoL_Text_MHC_After1, MSGBOX_DEFAULT
	closemessage
	@ MEWTWO lifts GROUDON out of the lava and they're gone
	playmoncry SPECIES_MEWTWO, CRY_MODE_NORMAL
	aol_fx_rings 16, 17, 8, -8, 0, 1, 3, 8, 1
	aol_fx_sparkles 16, 17, 8, -8, 0, 4, 24, 50
	aol_fx_wait
	waitmoncry
	playse SE_M_TELEPORT
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	removeobject LOCALID_AOL_MH_MEWTWO
	fadescreenswapbuffers FADE_FROM_WHITE
	setflag FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON
	msgbox AoL_Text_MHC_After2, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_AOL_MH_CELL_DONE
	clearflag FLAG_HIDE_SLATEPORT_CITY_CAPTAIN_STERN
	clearflag FLAG_HIDE_SLATEPORT_CITY_GABBY_AND_TY
	setvar VAR_SLATEPORT_CITY_STATE, 1
	setflag FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT
	setvar VAR_SLATEPORT_HARBOR_STATE, 1
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MAGMA_HIDEOUT_4F_TABITHA
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_1
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_2
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_3
	setflag FLAG_HIDE_MAGMA_HIDEOUT_GRUNTS
	fadescreen FADE_FROM_BLACK
	releaseall
	end

AoL_EventScript_MagmaCellAfter:
	msgbox AoL_Text_MHC_After2, MSGBOX_AUTOCLOSE
	end

AoL_Text_MHC_Intro:
	.string "Tabitha: Hehehe… Come to see the\n"
	.string "Boss's prize?\p"
	.string "Down there, in the lava. Groudon.\n"
	.string "Mewtwo holds it, and I hold the door.\p"
	.string "Nobody gets near it. Least of all\n"
	.string "Steven Stone's little helper!$"

AoL_Text_MHC_Defeat:
	.string "Ugh… The Boss won't like this…$"

AoL_Text_MHC_After1:
	.string "Tabitha: Fine. You win.\p"
	.string "But you can't set it free. Nobody\n"
	.string "can, now.\p"
	.string "Mewtwo! The Boss's orders!\n"
	.string "Move it!$"

AoL_Text_MHC_After2:
	.string "Tabitha: Hehehe… Gone. Somewhere you\n"
	.string "will never find it.\p"
	.string "Team Aqua had better be ready.\n"
	.string "Groudon won't wait forever.$"

@ ================================================================ HOENN 1B: the short Aqua Hideout raid
@ The first time you come into the hideout once the Magma Hideout is done (Groudon moved), Archie meets you just inside
@ the door with two grunts, has them take back the Spooky Plate (if Tasha gave it to you), and leaves in the sub. The
@ rest of the hideout stays as it is, with its grunts, but there's nothing you have to do down there any more (Archie's
@ B2F battle is gone: MY CALL, so Maxie and Archie still have the same number of battles, two each now).
AoL_EventScript_AquaRaidSetup::
	setvar VAR_TEMP_1, 0
	goto_if_set FLAG_AOL_AQUA_RAID_DONE, Common_EventScript_NopReturn
	goto_if_set FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, Common_EventScript_NopReturn
	goto_if_unset FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, Common_EventScript_NopReturn
	goto_if_unset FLAG_HIDE_AQUA_HIDEOUT_1F_GRUNT_1_BLOCKING_ENTRANCE, Common_EventScript_NopReturn  @ after Slateport's sub theft
	setvar VAR_TEMP_1, 1
	return

AoL_EventScript_AquaRaid::
	lockall
	setvar VAR_TEMP_1, 2
	hidefollower 0
	delay 20
	playse SE_PIN
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	aol_crew_in LOCALID_AOL_AH_ARCHIE, LOCALID_AOL_AH_GRUNT1, LOCALID_AOL_AH_GRUNT2, flags=1
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	msgbox AoL_Text_AR_Archie1, MSGBOX_DEFAULT
	closemessage
	call_if_set FLAG_AOL_HELD_SPOOKY_PLATE, AoL_EventScript_AquaRaidTakeSpooky
	msgbox AoL_Text_AR_Archie3, MSGBOX_DEFAULT
	closemessage
	aol_crew_out LOCALID_AOL_AH_ARCHIE, LOCALID_AOL_AH_GRUNT1, LOCALID_AOL_AH_GRUNT2
	@ somewhere below, the sub's engines start and it's gone
	delay 30
	playse SE_M_DIVE
	aol_fx_shake 1, 30, 2
	delay 40
	msgbox AoL_Text_AR_Sub, MSGBOX_DEFAULT
	closemessage
	fadedefaultbgm
	setflag FLAG_AOL_AQUA_RAID_DONE
	setflag FLAG_AOL_HIDE_AQUA_HIDEOUT_ARCHIE
	setflag FLAG_HIDE_AQUA_HIDEOUT_B2F_SUBMARINE_SHADOW
	setflag FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE
	setflag FLAG_HIDE_LILYCOVE_CITY_AQUA_GRUNTS
	releaseall
	end

AoL_EventScript_AquaRaidTakeSpooky::
	msgbox AoL_Text_AR_Archie2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_AH_GRUNT1, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_M_VITAL_THROW
	setvar VAR_0x8004, ITEM_SPOOKY_PLATE
	special AoL_TakeStoryItem
	clearflag FLAG_AOL_HELD_SPOOKY_PLATE
	msgbox AoL_Text_AR_Taken, MSGBOX_DEFAULT
	closemessage
	return

AoL_Text_AR_Archie1:
	.string "Archie: Fufufu… Well, well.\n"
	.string "Steven Stone's little helper.\p"
	.string "You've come too late, kid. Maxie's\n"
	.string "had his turn, and the sub's fuelled.\p"
	.string "Kyogre is waiting for me somewhere\n"
	.string "very, very deep.$"

AoL_Text_AR_Archie2:
	.string "Archie: Oh, and one more thing.\p"
	.string "My boys on Mt. Pyre tell me some\n"
	.string "creepy lady gave you their Plate.\p"
	.string "That's Aqua's. Take it, lads!$"

AoL_Text_AR_Taken:
	.string "The Aqua Grunt snatched the Spooky\n"
	.string "Plate out of {PLAYER}'s Bag!$"

AoL_Text_AR_Archie3:
	.string "Archie: No time to sink you today.\n"
	.string "Cast off, boys! Kyogre won't catch\l"
	.string "itself!$"

AoL_Text_AR_Sub:
	.string "Somewhere deep below, engines roared,\n"
	.string "then faded away…\p"
	.string "Team Aqua's submarine is gone.$"

@ ================================================================ HOENN 1C: Mt. Pyre as the quiet beat
@ Called from MtPyre_Summit_EventScript_TeamAquaExits once ARCHIE has gone with the BLUE ORB (after Fortree). STEVEN
@ and BRENDAN walk up the path; most of this is the old after-Juan visit (AoL_EventScript_PyreVisit, no longer used).
AoL_EventScript_PyreQuietBeat::
	clearflag FLAG_AOL_HIDE_PYRE_VISITORS
	setobjectxyperm LOCALID_AOL_PYRE_STEVEN, 23, 16
	setobjectxyperm LOCALID_AOL_PYRE_BRENDAN, 24, 16
	addobject LOCALID_AOL_PYRE_STEVEN
	addobject LOCALID_AOL_PYRE_BRENDAN
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	applymovement LOCALID_AOL_PYRE_STEVEN, MtPyre_Summit_Movement_AoLGiovanniUpPath
	applymovement LOCALID_AOL_PYRE_BRENDAN, MtPyre_Summit_Movement_AoLGiovanniUpPath
	waitmovement 0
	msgbox AoL_Text_PQ_1, MSGBOX_DEFAULT
	msgbox AoL_Text_PQ_2, MSGBOX_DEFAULT
	msgbox AoL_Text_PyreOrbs, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_PYRE_STEVEN, Common_Movement_FaceRight
	waitmovement 0
	delay 90
	msgbox AoL_Text_PyreStevenQuiet, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_PYRE_STEVEN, Common_Movement_FaceUp
	waitmovement 0
	msgbox AoL_Text_PQ_3, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_AOL_PYRE_STEVEN
	removeobject LOCALID_AOL_PYRE_BRENDAN
	setflag FLAG_AOL_HIDE_PYRE_VISITORS
	setflag FLAG_AOL_PYRE_VISIT
	fadescreenswapbuffers FADE_FROM_BLACK
	return

AoL_Text_PQ_1:
	.string "Steven: {PLAYER}. We saw Aqua's men\n"
	.string "running down the mountain.\p"
	.string "The Red Orb and the Blue Orb rested on\n"
	.string "this altar for longer than Hoenn has\l"
	.string "had a name.\p"
	.string "And now it is bare.$"

AoL_Text_PQ_2:
	.string "Brendan: Magma's had the Red Orb since\n"
	.string "Slateport, and now Aqua have the Blue.\p"
	.string "Those two can't share a boat ride, but\n"
	.string "Giovanni's got them sharing everything.$"

AoL_Text_PQ_3:
	.string "Brendan: You can get sentimental\n"
	.string "later, Steven. Come on.\p"
	.string "{PLAYER}, keep heading east. Steven and\n"
	.string "I will find out where Aqua's going.$"

@ ================================================================ HOENN 1D: the Space Center briefing
@ After Tate and Liza's badge there's no Magma raid on the Space Center any more. Walking towards it (Emerald's Team
@ Magma trigger) Brendan finds you and you go in together; or if you walk in yourself, the briefing plays anyway.
@ No battle, just the stakes. It ends the way Emerald's raid did (Steven waits at home with HM DIVE).
@ MY CALL: Brendan's old "we'll warn Wallace and get Sootopolis ready" line is gone; he says they'll watch the sea.
AoL_EventScript_MossdeepBrendan::
	lockall
	hidefollower 0
	aol_crew_in LOCALID_AOL_MOSSDEEP_BRENDAN, flags=3
	msgbox AoL_Text_MB_1, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_AOL_MOSSDEEP_BRENDAN
	warp MAP_MOSSDEEP_CITY_SPACE_CENTER_1F, 0
	waitstate
	releaseall
	end

AoL_EventScript_SpaceCenterBriefingSetup::
	setflag FLAG_AOL_HIDE_SC_BRIEFING
	setvar VAR_TEMP_1, 0
	goto_if_set FLAG_AOL_SPACE_CENTER_BRIEFING, Common_EventScript_NopReturn
	goto_if_ne VAR_MOSSDEEP_CITY_STATE, 1, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_SC_BRIEFING
	setvar VAR_TEMP_1, 1
	return

AoL_EventScript_SpaceCenterBriefing::
	lockall
	setvar VAR_TEMP_1, 2
	hidefollower 0
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_SC_PlayerUp
	waitmovement 0
	msgbox AoL_Text_SC_1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SC_BRENDAN, Common_Movement_FaceLeft
	applymovement LOCALID_AOL_SC_STEVEN, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_SC_2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SC_BRENDAN, Common_Movement_FaceDown
	applymovement LOCALID_AOL_SC_STEVEN, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_SC_3, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_AOL_SC_STEVEN
	removeobject LOCALID_AOL_SC_BRENDAN
	setflag FLAG_AOL_HIDE_SC_BRIEFING
	setflag FLAG_AOL_SPACE_CENTER_BRIEFING
	@ where Emerald's Space Center raid used to leave things
	setvar VAR_MOSSDEEP_CITY_STATE, 3
	setvar VAR_MOSSDEEP_SPACE_CENTER_STATE, 3
	setflag FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_1F_TEAM_MAGMA
	setflag FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_2F_TEAM_MAGMA
	setflag FLAG_HIDE_MOSSDEEP_CITY_TEAM_MAGMA
	setflag FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_2F_STEVEN
	setflag FLAG_DEFEATED_MAGMA_SPACE_CENTER
	setflag FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_MAGMA_NOTE
	clearflag FLAG_HIDE_MOSSDEEP_CITY_STEVENS_HOUSE_STEVEN
	setvar VAR_STEVENS_HOUSE_STATE, 1
	setflag FLAG_HIDE_MOSSDEEP_CITY_SCOTT
	fadescreen FADE_FROM_BLACK
	releaseall
	end

AoL_Movement_SC_PlayerUp:
	walk_up
	walk_up
	step_end

AoL_Text_MB_1:
	.string "Brendan: {PLAYER}! There you are!\p"
	.string "Steven's at the Space Center.\n"
	.string "He's found out where Aqua went.\l"
	.string "Come on!$"

AoL_Text_SC_1:
	.string "Steven: {PLAYER}. Thank you for coming.\p"
	.string "The Space Center tracked Aqua's sub\n"
	.string "after it left Lilycove.\p"
	.string "It dived off Route 128, right above\n"
	.string "the Seafloor Cavern.\p"
	.string "Kyogre sleeps somewhere down there.\n"
	.string "And Archie has the Blue Orb.$"

AoL_Text_SC_2:
	.string "Brendan: Maxie already has Groudon.\n"
	.string "If Archie gets Kyogre too…\p"
	.string "Steven: Then Giovanni holds both. He\n"
	.string "could set them on each other.\p"
	.string "Or on Hoenn.$"

AoL_Text_SC_3:
	.string "Steven: Come to my house here in\n"
	.string "Mossdeep. I have something that will\l"
	.string "let you dive.\p"
	.string "You'll need it to reach Sootopolis,\n"
	.string "and Juan's Gym. The last Badge.\p"
	.string "And then, to follow Aqua down.\p"
	.string "Brendan: We'll be watching the sea.\n"
	.string "Go get 'em, {PLAYER}!$"

@ ================================================================ SINNOH Plates: MEWTWO takes the Insect Plate at Lake Valor
@ Called from the Valor cavern scene once Azelf is caught, if Gardenia gave you the Plate (FLAG_AOL_HELD_INSECT_PLATE).
@ You stand in the passage at (15,23); SATURN is at (19,19).
AoL_EventScript_ValorTakeInsect::
	goto_if_unset FLAG_AOL_HELD_INSECT_PLATE, Common_EventScript_NopReturn
	msgbox AoL_Text_VI_1, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MEWTWO, CRY_MODE_NORMAL
	playse SE_M_PSYBEAM2
	aol_fx_sparkles 15, 23, 8, 0, 2, 4, 16, 30
	aol_plate_show AOL_PLATE_ID_INSECT, 15, 23, AOL_PLATE_GLOW
	aol_fx_wait
	waitmoncry
	setvar VAR_0x8004, ITEM_INSECT_PLATE
	special AoL_TakeStoryItem
	clearflag FLAG_AOL_HELD_INSECT_PLATE
	aol_plate_move 19, 19, 40, 8
	delay 44
	aol_plate_pocket
	delay 8
	msgbox AoL_Text_VI_2, MSGBOX_DEFAULT
	closemessage
	return

AoL_Text_VI_1:
	.string "Saturn: And one more thing.\p"
	.string "Our grunt in Eterna Forest says the\n"
	.string "Gym Leader gave you something of ours.\p"
	.string "Mewtwo. Take it.$"

AoL_Text_VI_2:
	.string "The Insect Plate was pulled out of\n"
	.string "{PLAYER}'s Bag!\p"
	.string "Saturn: The Insect Plate. Giovanni will\n"
	.string "want this one too.$"

@ ================================================================ SINNOH 4D: Lucas in Twinleaf
@ The first time you're in Twinleaf Town with your Sinnoh starter (FourRegions_GetPendingStoryScript), Lucas, Sinnoh's
@ former Champion, comes out of his house (the big house, (16,18)) to welcome you, and drops his first hint about
@ Team Galactic. His line at Lake Acuity is a reunion now.
AoL_EventScript_LucasTwinleaf::
	lockall
	setflag FLAG_AOL_LUCAS_TWINLEAF
	hidefollower 0
	playse SE_EXIT
	addobject LOCALID_AOL_TWINLEAF_LUCAS
	setobjectxy LOCALID_AOL_TWINLEAF_LUCAS, 16, 19
	delay 8
	playse SE_PIN
	applymovement LOCALID_AOL_TWINLEAF_LUCAS, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walktoplayer LOCALID_AOL_TWINLEAF_LUCAS, SN_SPEED_NORMAL
	waitmovement LOCALID_AOL_TWINLEAF_LUCAS
	sn_playerface LOCALID_AOL_TWINLEAF_LUCAS
	waitmovement 0
	msgbox AoL_Text_LucasTwinleaf, MSGBOX_DEFAULT
	closemessage
	aol_crew_out LOCALID_AOL_TWINLEAF_LUCAS
	releaseall
	end

AoL_Text_LucasTwinleaf:
	.string "Lucas: Hey! You must be {PLAYER}!\n"
	.string "Professor Rowan said you'd come.\p"
	.string "I'm Lucas. I used to be Sinnoh's\n"
	.string "Champion. Welcome to Twinleaf!\p"
	.string "Listen, keep your eyes open out there.\p"
	.string "There's a group called Team Galactic\n"
	.string "in strange space suits.\p"
	.string "Lately they're everywhere. Poking\n"
	.string "around the lakes, digging in caves,\l"
	.string "putting up power lines…\p"
	.string "I don't know what they're after yet.\n"
	.string "But I don't like it.\p"
	.string "Anyway! Good luck with the Gyms.\n"
	.string "Roark in Oreburgh is the first!$"

@ ================================================================ SINNOH 6A: the Shaymin tablet in Floaroma Meadow
@ The first time you come into the meadow (once you have your Sinnoh starter), there's an old tablet in the flowers
@ by the entrance. Reading it ripples the Gracidea, and Shaymin darts out and away; it roams Sinnoh from then on
@ (sAoLRoamers). Route 224's tablet, Oak and Marley scene are gone; Route 224 keeps its stone for the Palkia rift.
AoL_EventScript_MeadowTabletSetup::
	setvar VAR_TEMP_3, 1
	goto_if_set FLAG_AOL_SHAYMIN_TABLET, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_CAUGHT_ROAMER_SHAYMIN, Common_EventScript_NopReturn
	goto_if_set FLAG_SN_DONE_SHAYMIN, Common_EventScript_NopReturn
	goto_if_unset FLAG_SINNOH_STARTER_RECEIVED, Common_EventScript_NopReturn
	setvar VAR_TEMP_3, 0
	return

AoL_EventScript_MeadowTablet::
	lockall
	setvar VAR_TEMP_3, 1
	hidefollower 0
	delay 16
	msgbox AoL_Text_MT_1, MSGBOX_DEFAULT
	closemessage
	@ the Gracidea ripple out from the stone
	playse SE_M_HEAL_BELL
	aol_fx_rings 11, 48, 8, 0, 2, 0, 3, 12, 0
	aol_fx_sparkles 11, 48, 8, 0, 2, 0, 32, 60
	aol_fx_wait
	waitse
	aol_walk_in LOCALID_AOL_MEADOW_SHAYMIN, 11, 47, 0, 4
	playmoncry SPECIES_SHAYMIN, CRY_MODE_NORMAL
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	waitmoncry
	delay 20
	aol_crew_out LOCALID_AOL_MEADOW_SHAYMIN, flags=4
	setseenmon SPECIES_SHAYMIN
	setflag FLAG_AOL_SHAYMIN_TABLET
	msgbox AoL_Text_MT_2, MSGBOX_DEFAULT
	closemessage
	bufferspeciesname STR_VAR_1, SPECIES_SHAYMIN
	bufferstring STR_VAR_2, AoL_Text_Sinnoh
	call AoL_EventScript_SightingsBeep
	releaseall
	end

@ (AoL_EventScript_R224Rift moved to age_of_legends_t165.inc in test 165)

AoL_Text_MT_1:
	.string "There's an old stone tablet half hidden\n"
	.string "in the flowers.\p"
	.string "“Thanks to the one who blooms\n"
	.string "in gratitude, the flowers of this\l"
	.string "meadow never fade.”$"

AoL_Text_MT_2:
	.string "The little Pokémon darted off through\n"
	.string "the Gracidea and was gone!$"

@ MY CALL (Shaymin pick, Route 224 as the Palkia rift spot): a placeholder until the rift worlds are built.
AoL_Text_R224Rift:
	.string "An old stone, worn smooth, where the\n"
	.string "sea seems to meet the sky.\p"
	.string "Far to the north, past the end of the\n"
	.string "long land bridge, the sky itself\l"
	.string "looks torn open…$"

@ ================================================================ SINNOH 4C: Giovanni's pylons
@ Pylons (the war's pylon sprite) and a grunt stringing cables on Routes 203, 206 and 211 (west), from your first steps
@ in Sinnoh until the war is over (their hide flag is FLAG_AOL_WAR_OVER). They feed the Battle Zone tower (Charon's
@ lab says so). MY CALL: the grunts only talk; no new battles.
AoL_EventScript_SinnohPylon::
	msgbox AoL_Text_SinnohPylon, MSGBOX_SIGN
	end

AoL_EventScript_PylonGrunt203::
	msgbox AoL_Text_PylonGrunt203, MSGBOX_NPC
	end

AoL_EventScript_PylonGrunt206::
	msgbox AoL_Text_PylonGrunt206, MSGBOX_NPC
	end

AoL_EventScript_PylonGrunt211::
	msgbox AoL_Text_PylonGrunt211, MSGBOX_NPC
	end

AoL_Text_SinnohPylon:
	.string "A tall metal pylon, brand new.\p"
	.string "Thick cables run from it, off towards\n"
	.string "Mt. Coronet.$"

AoL_Text_PylonGrunt203:
	.string "Galactic Grunt: Move along, kid.\n"
	.string "Just stringing some power lines.\p"
	.string "Very important client. Pays well.\n"
	.string "Pays in Kanto money, weirdly.$"

AoL_Text_PylonGrunt206:
	.string "Galactic Grunt: Another pylon, another\n"
	.string "hundred metres of cable…\p"
	.string "Where does it all go? Mt. Coronet,\n"
	.string "then who knows. Not my job to ask.$"

AoL_Text_PylonGrunt211:
	.string "Galactic Grunt: These lines go right\n"
	.string "through the mountain and out the other\l"
	.string "side.\p"
	.string "All the way to the Battle Zone, they\n"
	.string "say. Don't ask me why.$"

@ ================================================================ SINNOH Plates: Jupiter sails off from Iron Island
@ The first time you arrive on Iron Island (before the mine scene), a Galactic boat pulls away from the far side of the
@ dock: JUPITER, with the Lustrous Globe and the Iron Plate. Inside the mine the grunts then tell you she "already got the
@ globe out". MY CALL: shown as your ferry comes in (it's how the scene can be seen at all).
AoL_EventScript_IronJupiterSetup::
	setvar VAR_TEMP_1, 0
	goto_if_set FLAG_AOL_IRON_JUPITER_SEEN, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_IRON_GLOBE_SEEN, Common_EventScript_NopReturn
	goto_if_set FLAG_SN_GAME_CLEAR, Common_EventScript_NopReturn
	setvar VAR_TEMP_1, 1
	return

AoL_EventScript_IronJupiter::
	lockall
	setvar VAR_TEMP_1, 2
	setflag FLAG_AOL_IRON_JUPITER_SEEN
	hidefollower 0
	delay 20
	playse SE_PIN
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	addobject LOCALID_AOL_IRON_BOAT
	addobject LOCALID_AOL_IRON_JUPITER
	setvar VAR_0x8004, LOCALID_AOL_IRON_JUPITER
	special AoL_ObjectAbove
	aol_float_start LOCALID_AOL_IRON_BOAT, 0, 0, 0
	aol_float_start LOCALID_AOL_IRON_JUPITER, 0, -6, 0
	aol_plate_inhands AOL_PLATE_ID_IRON, LOCALID_AOL_IRON_JUPITER
	msgbox AoL_Text_IJ_1, MSGBOX_DEFAULT
	closemessage
	aol_plate_pocket
	delay 16
	playse SE_M_SURF
	aol_float_line LOCALID_AOL_IRON_BOAT, -24, 64, 60, 2, 0
	aol_float_line LOCALID_AOL_IRON_JUPITER, -24, 58, 60, 2
	removeobject LOCALID_AOL_IRON_JUPITER
	removeobject LOCALID_AOL_IRON_BOAT
	msgbox AoL_Text_IJ_2, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

AoL_Text_IJ_1:
	.string "Jupiter: Hm? A ferry. Late, as usual.\p"
	.string "One glowing globe and one iron\n"
	.string "tablet, fresh out of the mine.\p"
	.string "Tell whoever's still down there to\n"
	.string "stop digging. We have what we came for.$"

AoL_Text_IJ_2:
	.string "The Galactic boat sped away across\n"
	.string "the sea…$"

@ ================================================================ SINNOH: Stark Mountain before the 7th Gym; Candice
@ (design note)
@ and shes not findable until after you do the stark mountain stuff." Snowpoint Gym is shut while Candice is away
@ (scene gate). She turns up in the Fight Area, by the ferry, once you've seen what Galactic's drill did to Stark
@ Mountain (FLAG_AOL_STARK_CRYSTAL_SEEN); talk to her and she sails home and opens her Gym.
@ MY CALL: she was training in the Battle Zone and got stuck when the drill set the mountain rumbling.
AoL_EventScript_FACandiceSetup::
	setflag FLAG_AOL_HIDE_FA_CANDICE
	goto_if_set FLAG_AOL_CANDICE_FOUND, Common_EventScript_NopReturn
	goto_if_set FLAG_BADGE07_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_AOL_STARK_CRYSTAL_SEEN, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_FA_CANDICE
	return

AoL_EventScript_FACandice::
	lock
	faceplayer
	msgbox AoL_Text_FACandice, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_AOL_CANDICE_FOUND
	@ she hurries off to the ferry (a fade, so she never walks through you whichever side you talked from)
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_AOL_FA_CANDICE
	playse SE_SHIP
	delay 30
	fadescreen FADE_FROM_BLACK
	setflag FLAG_AOL_HIDE_FA_CANDICE
	release
	end

AoL_Movement_FACandiceAway:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	set_invisible
	step_end

AoL_Text_FACandice:
	.string "Candice: Brrr… Oh! A Trainer!\p"
	.string "I'm Candice, Snowpoint's Gym Leader.\n"
	.string "I came out here to train in the\l"
	.string "Battle Zone…\p"
	.string "…and then Team Galactic started that\n"
	.string "drill, and Stark Mountain wouldn't\l"
	.string "stop rumbling.\p"
	.string "Rocks came down all over the path. I\n"
	.string "was stuck up there for days!\p"
	.string "The rumbling's stopped, and you've\n"
	.string "been right inside the mountain?\l"
	.string "That's diamond-dust cool!\p"
	.string "Well, the path's clear again, so I'm\n"
	.string "going home. Come to Snowpoint and I'll\l"
	.string "give you the battle of your life.\l"
	.string "Let's focus!$"

@ ================================================================ test 164: Gym training
@ Walk into a Gym you haven't beaten with anyone under the level cap and the Gym Guide offers to train your whole team
@ up to the cap (src/four_regions.c AoL_GymTrainingDue: once per visit, after the Gym's door checks). New level-up moves
@ fill empty slots; anything that can evolve by level does, with the usual scene. Dialogue is a draft.
AoL_EventScript_GymTrainOffer::
	lockall
	specialvar VAR_RESULT, AoL_GymTrainCheck
	goto_if_eq VAR_RESULT, 0, AoL_EventScript_GymTrainEnd
	playse SE_PIN
	msgbox AoL_Text_GymTrainAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_GymTrainNo
	closemessage
	fadescreen FADE_TO_BLACK
	specialvar VAR_RESULT, AoL_GymTrainParty
	delay 30
	fadescreen FADE_FROM_BLACK
	playfanfare MUS_LEVEL_UP
	message AoL_Text_GymTrainDone
	waitmessage
	waitfanfare
	msgbox AoL_Text_GymTrainMoves, MSGBOX_DEFAULT
	closemessage
	goto_if_eq VAR_0x8004, FALSE, AoL_EventScript_GymTrainEnd
	callnative AoL_GymTrainEvolve
AoL_EventScript_GymTrainEnd:
	releaseall
	end

AoL_EventScript_GymTrainNo:
	msgbox AoL_Text_GymTrainNo, MSGBOX_DEFAULT
	releaseall
	end

AoL_Text_GymTrainAsk:
	.string "Gym Guide: Hold on a second,\n"
	.string "challenger!\p"
	.string "Some of your Pokémon look a bit\n"
	.string "under-trained for the Leader.\p"
	.string "Would you like to train them here at\n"
	.string "the Gym before you take the Leader\l"
	.string "on? We'll get them all up to\l"
	.string "Lv. {STR_VAR_1}.$"

AoL_Text_GymTrainDone:
	.string "Your team trained hard with the\n"
	.string "Gym's Trainers!\p"
	.string "Every Pokémon is now at least\n"
	.string "Lv. {STR_VAR_1}!$"

AoL_Text_GymTrainMoves:
	.string "Gym Guide: Any new moves they picked\n"
	.string "up went into free move slots.\p"
	.string "The rest can be remembered from a\n"
	.string "Pokémon's summary. Good luck!$"

AoL_Text_GymTrainNo:
	.string "Gym Guide: No problem! I'll ask again\n"
	.string "next time you come in.$"

@ ================================================================ test 164: the Palkia rift (Flower Paradise)
@ tools/aol164/palkia_rift.py builds the torn bridge and island. MY CALL: the rift is there all game (Palkia's space has
@ been coming apart since Galactic's experiments) and the tear holds shut until the rift worlds are built (the author's
@ plan: the relics open them). Text is a draft.
@ (AoL_EventScript_PalkiaRiftOpen moved to age_of_legends_t165.inc in test 165: the tear is only there while the rift is open)

AoL_EventScript_PalkiaRiftPortal::
	lockall
	playse SE_M_GUST2
	aol_fx_shake 1, 16, 2
	msgbox AoL_Text_PalkiaRiftPortal, MSGBOX_DEFAULT
	releaseall
	end

AoL_Text_PalkiaRiftPortal:
	.string "A tear in space itself, turning slowly\n"
	.string "in the dark.\p"
	.string "Beyond it there's only a starry void,\n"
	.string "with islands of pale stone drifting\l"
	.string "in it…\p"
	.string "Something on the other side is\n"
	.string "holding it shut.$"
