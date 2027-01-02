@ Age of Legends (handoff 02, item 4): Silver's limited role in Johto.
@ Slowpoke Well: Gold introduces Silver (Giovanni's son) while Silver is
@ already beating grunts. They leave to look into the wider operation and the
@ player beats Proton. Kurt is not involved. Dialogue mostly placeholder;
@ Gold's and Silver's first lines are the author's.

AoL_EventScript_WellMeetSilver::
	lockall
	specialvar VAR_RESULT, FourRegions_GetRegionBadgeCount
	goto_if_lt VAR_RESULT, 1, AoL_EventScript_WellNotYet
	@ test 127: SILVER, GOLD and the grunt are already there as you walk in (SlowpokeWell_B1F_OnTransition)
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox AoL_Text_WellSilverFinish, MSGBOX_DEFAULT
	closemessage
	playse SE_M_HYDRO_PUMP
	waitse
	@ test 137: the Mind Plate's in his hands as he runs (every Plate taken on screen)
	setvar VAR_0x8004, AOL_PLATE_ID_MIND
	setvar VAR_0x8005, LOCALID_AOL_WELL_GRUNT
	setvar VAR_0x8006, 22
	special AoL_ScenePlateHold
	msgbox AoL_Text_WellGruntFlees, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WELL_GRUNT, AoL_Movement_WellGruntFlee
	waitmovement 0
	special AoL_ScenePlateHide
	removeobject LOCALID_AOL_WELL_GRUNT
	playse SE_PIN
	applymovement LOCALID_AOL_WELL_GOLD, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_AOL_WELL_GOLD, AoL_Movement_WellGoldStep
	waitmovement 0
	call AoL_EventScript_WellGoldGreeting
	closemessage
	applymovement LOCALID_AOL_WELL_SILVER, AoL_Movement_WellSilverJoin
	waitmovement 0
	msgbox AoL_Text_WellGoldIntroSilver, MSGBOX_DEFAULT
	msgbox AoL_Text_WellSilverReply, MSGBOX_DEFAULT
	@ the author: Gold shows his Suicune here. Test 137: the beasts don't get loose here any
	@ more; each has its own scene (Entei: Burned Tower, Raikou: Olivine Lighthouse, Suicune: Lake of Rage).
	closemessage
	playse SE_BALL_OPEN
	addobject LOCALID_AOL_WELL_SUICUNE
	waitse
	playmoncry SPECIES_SUICUNE, CRY_MODE_NORMAL
	waitmoncry
	msgbox AoL_Text_WellGoldSuicune, MSGBOX_DEFAULT
	closemessage
	playse SE_BALL
	removeobject LOCALID_AOL_WELL_SUICUNE
	@ test 137: this flag no longer lets the beasts loose (each has its own scene now); it still clears the Rocket
	@ grunt off Azalea's west gate (AoL_EventScript_AzaleaWellRocket) and old saves' roamers keep working by it
	setflag FLAG_AOL_BEASTS_ROAMING
	msgbox AoL_Text_WellPlan, MSGBOX_DEFAULT
	call_if_set FLAG_AOL_SPROUT_DONE, AoL_EventScript_WellSprout  @ test 223
	msgbox AoL_Text_WellPlan2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_WELL_SILVER, AoL_Movement_WellSilverLeave
	applymovement LOCALID_AOL_WELL_GOLD, AoL_Movement_WellGoldLeave
	waitmovement 0
	removeobject LOCALID_AOL_WELL_SILVER
	removeobject LOCALID_AOL_WELL_GOLD
	setvar VAR_AOL_SILVER, 1
	releaseall
	end

AoL_EventScript_WellNotYet::
	releaseall
	end

@ test 127: SILVER, GOLD and the grunt stand in the well (FLAG_TEMP_1, cleared on every map load) until you've seen
@ the scene; hidden before you have a JOHTO badge, as the scene waits for one too
SlowpokeWell_B1F_OnTransition::
	goto_if_ne VAR_AOL_SILVER, 0, SlowpokeWell_B1F_EventScript_HideSilver
	specialvar VAR_RESULT, FourRegions_GetRegionBadgeCount
	goto_if_lt VAR_RESULT, 1, SlowpokeWell_B1F_EventScript_HideSilver
	end
SlowpokeWell_B1F_EventScript_HideSilver:
	setflag FLAG_TEMP_1
	end

@ Further in: Proton comes to meet you.
AoL_EventScript_WellProton::
	lockall
	aol_crew_in LOCALID_AOL_WELL_PROTON, side=DIR_NORTH, flags=3  @ test 127: walks in from off screen
	call_if_unset FLAG_AOL_SPROUT_DONE, AoL_EventScript_WellProtonHello
	call_if_set FLAG_AOL_SPROUT_DONE, AoL_EventScript_WellProtonHelloSprout  @ test 223
	msgbox AoL_Text_WellProtonIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_AOL_PROTON_WELL, AoL_Text_WellProtonDefeat
	msgbox AoL_Text_WellProtonAfter, MSGBOX_DEFAULT
	closemessage
	aol_crew_out LOCALID_AOL_WELL_PROTON, flags=4
	@ 27 Nov: a happy SLOWPOKE cry instead of a narration box
	delay 30
	playmoncry SPECIES_SLOWPOKE, CRY_MODE_NORMAL
	waitmoncry
	setvar VAR_AOL_SILVER, 2
	releaseall
	end

AoL_Movement_WellGruntFlee:
	face_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

AoL_Movement_WellGoldStep:
	walk_down
	step_end

AoL_Movement_WellSilverJoin:
	walk_down
	face_left
	step_end

AoL_Movement_WellSilverLeave:
	face_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

AoL_Movement_WellGoldLeave:
	delay_16
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

AoL_Text_WellSilverFinish::
	.string "???: Feraligatr.\n"
	.string "Finish it.$"

AoL_Text_WellGruntFlees::
	.string "Grunt: Gah! You're a monster!\p"
	.string "…But the plate's coming with me!\n"
	.string "I'm outta here!$"

@ the author: you usually meet GOLD first on ROUTE 27's beach (the SHAMOUTI trip), so his
@ greeting here says so; if you came into JOHTO another way, it's his own first-meeting line as before.
AoL_EventScript_WellGoldGreeting::
	goto_if_set FLAG_AOL_SHAMOUTI_MET, AoL_EventScript_WellGoldGreetingAgain
	msgbox AoL_Text_WellGoldHello, MSGBOX_DEFAULT
	return

AoL_EventScript_WellGoldGreetingAgain::
	msgbox AoL_Text_WellGoldHelloAgain, MSGBOX_DEFAULT
	return

AoL_Text_WellGoldHelloAgain::
	.string "Gold: Whoa, a Trainer down here?\p"
	.string "…{PLAYER}?! Small world!\n"
	.string "Didn't think I'd see you again\l"
	.string "this soon.$"

AoL_Text_WellGoldHello::
	.string "???: Whoa, a Trainer down here?\p"
	.string "Wait… you're {PLAYER}! Red told\n"
	.string "me about you. I'm Gold.$"

AoL_Text_WellGoldIntroSilver::
	.string "Gold: This is Silver.\n"
	.string "We used to be rivals.\p"
	.string "He's also Giovanni's son.$"

AoL_Text_WellSilverReply::
	.string "Silver: Don't associate me with\n"
	.string "that man.$"

AoL_Text_WellGoldSuicune::
	.string "Gold: Before you go in, meet my partner.\n"
	.string "This is Suicune.\p"
	.string "It chose to travel with me years ago.\n"
	.string "It's one of Johto's three legendary\l"
	.string "beasts.\p"
	.string "Suicune's been restless lately.\n"
	.string "It can feel the others stirring:\l"
	.string "Raikou, Entei, even another Suicune.\p"
	.string "Something's waking them up.\n"
	.string "If you meet one, it won't run from you.\l"
	.string "They're looking for Trainers they can\l"
	.string "trust.$"

AoL_Text_WellPlan::
	.string "Silver: That grunt was carrying a\n"
	.string "stone tablet.\p"
	.string "Gold: The old folks in Azalea say a\n"
	.string "plate's been buried under this well\l"
	.string "since before the town was built.\p"
	.string "The Slowpoke here have been dozing\n"
	.string "on it for centuries.$"

@ test 223: the dish on Sprout Tower was the first sign
AoL_EventScript_WellSprout:
	msgbox AoL_Text_WellSprout, MSGBOX_DEFAULT
	return
AoL_Text_WellSprout:
	.string "Gold: And you're the one who stopped\n"
	.string "them on Sprout Tower, right?\l"
	.string "The whole of Violet's talking about it.\p"
	.string "A dish on a roof, and now a plate out\n"
	.string "of a well. I can't see how they fit\l"
	.string "together yet.$"

AoL_Text_WellPlan2::
	.string "Silver: Their Admin is deeper in.\n"
	.string "He's yours. I'm going after the one\l"
	.string "with the plate.\p"
	.string "Gold: This is bigger than one well.\n"
	.string "Go get him, {PLAYER}!$"

AoL_EventScript_WellProtonHello:
	msgbox AoL_Text_WellProtonHello, MSGBOX_DEFAULT
	return
AoL_EventScript_WellProtonHelloSprout:
	msgbox AoL_Text_WellProtonHelloSprout, MSGBOX_DEFAULT
	return
AoL_Text_WellProtonHello:
	.string "Proton: Another brat?\n"
	.string "First that red-haired punk, now you!$"
AoL_Text_WellProtonHelloSprout:
	.string "Proton: Another brat?\n"
	.string "First that red-haired punk, now you!\p"
	.string "…Wait. My dish on Sprout Tower.\n"
	.string "My grunts swore it was the wind.\p"
	.string "That was YOU?!$"

AoL_Text_WellProtonIntro::
	.string "Well, you're too late this time.\n"
	.string "We came for the Mind Plate under\l"
	.string "this well, and my grunt already\l"
	.string "ran off with it.\p"
	.string "I'm Proton, the scariest guy in\n"
	.string "Team Rocket. Let me show you why!$"

AoL_Text_WellProtonDefeat::
	.string "Tch… you're no better than that kid!\p"
	.string "I'll remember your face, kid.$"

AoL_Text_WellProtonAfter::
	.string "Proton: Fine, keep your Slowpoke.\n"
	.string "The Mind Plate's on its way to the\l"
	.string "Boss. We've got bigger plans.\p"
	.string "You'll hear us on the radio soon\n"
	.string "enough!$"


@ Galactic HQ 4F, right after Cyrus leaves (handoff 02, item 4): Silver brings
@ what he's learned about the villain alliance and Project Domination.
AoL_EventScript_HQSilver::
	addobject LOCALID_AOL_HQ_SILVER
	playse SE_EXIT
	applymovement LOCALID_AOL_HQ_SILVER, AoL_Movement_HQSilverIn
	waitmovement 0
	msgbox AoL_Text_HQSilver, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_HQ_SILVER, AoL_Movement_HQSilverOut
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_AOL_HQ_SILVER
	return

AoL_Movement_HQSilverIn:
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

AoL_Movement_HQSilverOut:
	face_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

AoL_Text_HQSilver::
	.string "Silver: You again. Good.\p"
	.string "I've been through their files.\n"
	.string "Galactic isn't working alone.\p"
	.string "Rocket, Magma, Aqua and Galactic.\n"
	.string "My father brought them together, and\l"
	.string "his money keeps them there.\p"
	.string "They call it Project Domination.\n"
	.string "Machines that control legends.\p"
	.string "And that Goldenrod mast we wrecked?\n"
	.string "There's a new one sitting in a\l"
	.string "warehouse. Bigger than before.\p"
	.string "All they need is the tower back.\p"
	.string "Mewtwo came first.\n"
	.string "Then the weather trio from Hoenn.\p"
	.string "Now they want the ones who made time\n"
	.string "and space.\p"
	.string "They aren't ready yet.\n"
	.string "When they are, it'll be at Mt. Coronet.\p"
	.string "Get stronger. You'll need it.$"

@ Goldenrod Radio Tower (master script J02 + handoff 02, item 4). With 7 Johto
@ badges, Gold meets you at the door: Rocket has taken the tower to boost the
@ Mahogany signal. On 5F, Archer is at the transmitter; Silver arrives, takes
@ the machine while you beat Archer, then leaves to find Giovanni. Rocket
@ keeps its research. Compact placeholder version.
AoL_EventScript_RadioGold::
	lockall
	specialvar VAR_RESULT, FourRegions_GetRegionBadgeCount
	goto_if_lt VAR_RESULT, 7, AoL_EventScript_RadioNotYet
	goto_if_unset FLAG_AOL_MAHOGANY_DONE, AoL_EventScript_RadioNotYet
	aol_crew_in LOCALID_AOL_RADIO_GOLD, flags=3  @ test 127: walks in from off screen
	msgbox AoL_Text_RadioGold, MSGBOX_DEFAULT
	closemessage
	aol_crew_out LOCALID_AOL_RADIO_GOLD
	setvar VAR_AOL_SILVER, 3
	releaseall
	end

AoL_EventScript_RadioNotYet::
	releaseall
	end

AoL_EventScript_RadioTop::
	lockall
	@ Ariana first (27 Nov: full takeover). Test 127: everyone walks in from off screen
	aol_crew_in LOCALID_AOL_RADIO_ARIANA, flags=1
	msgbox AoL_Text_RadioAriana1, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_JOHTO_AOL_ARIANA_RADIO, AoL_Text_RadioArianaDefeat
	msgbox AoL_Text_RadioAriana2, MSGBOX_DEFAULT
	closemessage
	aol_crew_out LOCALID_AOL_RADIO_ARIANA
	aol_crew_in LOCALID_AOL_RADIO_ARCHER, flags=1
	msgbox AoL_Text_RadioArcher1, MSGBOX_DEFAULT
	closemessage
	@ SILVER comes up the stairs behind you (test 127: from the stairs, not next to you)
	setobjectxyperm LOCALID_AOL_RADIO_SILVER, 24, 5
	addobject LOCALID_AOL_RADIO_SILVER
	playse SE_EXIT
	sn_walktoplayer LOCALID_AOL_RADIO_SILVER, SN_SPEED_FAST
	waitmovement LOCALID_AOL_RADIO_SILVER
	msgbox AoL_Text_RadioSilver1, MSGBOX_DEFAULT
	special AoL_HealBetweenBattles
	msgbox AoL_Text_RadioSilverHeal, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_JOHTO_AOL_ARCHER_RADIO, AoL_Text_RadioArcherDefeat
	msgbox AoL_Text_RadioArcherAfter, MSGBOX_DEFAULT
	closemessage
	aol_crew_out LOCALID_AOL_RADIO_ARCHER
	playse SE_BANG
	waitse
	msgbox AoL_Text_RadioSilver2, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_AOL_RADIO_SILVER
	fadescreenswapbuffers FADE_FROM_BLACK
	setvar VAR_AOL_SILVER, 4
	setflag FLAG_AOL_HIDE_RADIO_ROCKETS
	releaseall
	end

AoL_Text_RadioGold::
	.string "Gold: {PLAYER}! You heard the radio\n"
	.string "too? Team Rocket took the tower!\p"
	.string "They're boosting that signal from\n"
	.string "Mahogany. The one that drove the\l"
	.string "Gyarados at the lake wild.\p"
	.string "I'll keep the grunts busy down\n"
	.string "here. Get to the top floor!$"

AoL_Text_RadioArcher1::
	.string "Archer: The child from the Seafoam\n"
	.string "Islands. I told you to remember the\l"
	.string "name.\p"
	.string "And now you've embarrassed Proton,\n"
	.string "too. I'm Archer, Team Rocket's top\l"
	.string "Admin.\p"
	.string "We began with one dish on a wooden\n"
	.string "tower in Violet. From this one, our\l"
	.string "signal reaches every Pokémon in Johto.$"

AoL_Text_RadioSilver1::
	.string "Silver: Not for much longer.\p"
	.string "Archer: The Boss's son. You should\n"
	.string "be standing with us.\p"
	.string "Silver: I'll take the transmitter.\n"
	.string "{PLAYER}, he's yours.$"

AoL_Text_RadioArcherDefeat::
	.string "Hmph. As expected of the ones\n"
	.string "who beat Proton.$"

AoL_Text_RadioArcherAfter::
	.string "Archer: Shut it down, then.\n"
	.string "It no longer matters.\p"
	.string "The research is already gone.\n"
	.string "Johto was only ever the test.\p"
	.string "And towers can always be rebuilt.$"

AoL_Text_RadioSilver2::
	.string "Silver: The transmitter's wrecked.\n"
	.string "The signal's gone.\p"
	.string "But he's right. They copied\n"
	.string "everything and sent it out.\p"
	.string "My father's taking it somewhere.\n"
	.string "I'm going after him.$"
