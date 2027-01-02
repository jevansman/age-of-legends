@ Age of Legends, Johto. Dialogue is placeholder except Steven's first line,
@ which is from the author's 26 Nov handoff.

@ Embedded Tower (Route 47), late in Johto: Steven and Brendan examine the
@ carvings of the land, sea and sky Pokemon. The weather trio isn't named yet.
AoL_EventScript_EmbeddedTowerNotYet::
	releaseall
	end

AoL_Text_TowerSteven1::
	.string "Steven: These inscriptions are\n"
	.string "almost identical to ones we've\l"
	.string "discovered in Hoenn.\p"
	.string "Two immensely powerful Pokémon\n"
	.string "shaped the land and seas.\p"
	.string "A third descended from the heavens\n"
	.string "whenever their conflict threatened\l"
	.string "the world.\p"
	.string "But why is their history recorded\n"
	.string "here in Johto?$"

AoL_Text_TowerBrendan1::
	.string "Brendan: Maybe people came here\n"
	.string "from Hoenn, long ago.\p"
	.string "Or maybe someone wanted the story\n"
	.string "kept far away from them.$"

@ Age of Legends: Johto is a walk from Kanto, through the
@ Pokemon League Reception Gate at the west end of Route 22. It opens once
@ Kanto's Champion is beaten. The first time, Elm meets you in the gate: your
@ party goes to the PC and he drives you to his lab in New Bark for a Johto
@ starter. Later crossings check Johto's level cap, like the ferry does.
AoL_EventScript_GateFromKanto::
	lockall
	setvar VAR_TEMP_1, 0
	goto_if_set FLAG_JOHTO_STARTER_RECEIVED, AoL_EventScript_GateCapCheck
	specialvar VAR_RESULT, FourRegions_IsKantoChampionDefeated
	@ the author: Elm no longer waits in the gate. You walk Routes 26 and 27 with your Kanto team
	@ and he meets you as you step ashore in New Bark Town.
	goto AoL_EventScript_GateClosed

@ 27 Nov: one League for both regions, walked the HeartGold way. Before you're Champion you may
@ come in from Route 22 and head north to Victory Road; only the south door (Johto) stays shut.
AoL_EventScript_GateClosed:
	releaseall
	end

AoL_EventScript_GateNorth::
	lockall
	specialvar VAR_RESULT, FourRegions_GetRegionBadgeCount
	goto_if_ge VAR_RESULT, 8, AoL_EventScript_GateNorthOk
	goto_if_set FLAG_KANTO_GAME_CLEAR, AoL_EventScript_GateNorthJohto
	msgbox AoL_Text_GateNeedKantoBadges, MSGBOX_DEFAULT
	goto AoL_EventScript_GateNorthBack
AoL_EventScript_GateNorthJohto:
	msgbox AoL_Text_GateNeedJohtoBadges, MSGBOX_DEFAULT
AoL_EventScript_GateNorthBack:
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_GateStepDown
	waitmovement 0
	releaseall
	end
AoL_EventScript_GateNorthOk:
	@ 11 Dec playthrough fix: Mew must be rescued before the League (was only checked at the closed old gate)
	goto_if_set FLAG_KANTO_GAME_CLEAR, AoL_EventScript_GateNorthOk2
	goto_if_ge VAR_AOL_KANTO_STORY, 3, AoL_EventScript_GateNorthOk2
	goto_if_eq VAR_AOL_KANTO_STORY, 2, AoL_EventScript_GateNorthRed
	msgbox AoL_Text_LeagueGateClosed, MSGBOX_DEFAULT
	goto AoL_EventScript_GateNorthBack
AoL_EventScript_GateNorthRed:
	msgbox AoL_Text_LeagueGateRed, MSGBOX_DEFAULT
	goto AoL_EventScript_GateNorthBack
AoL_EventScript_GateNorthOk2:
	setvar VAR_TEMP_2, 1
	releaseall
	end

@ Test 122: the south door wants the PASSPORT Oak gives you at the end
@ of Chapter 1, not a Champion's title. Saves that finished Kanto before the passport existed get
@ it from the officer (Oak "sent it ahead").
AoL_EventScript_GateSouth::
	lockall
	goto_if_set FLAG_JOHTO_STARTER_RECEIVED, AoL_EventScript_GateSouthCap
	checkitem ITEM_PASSPORT
	goto_if_eq VAR_RESULT, TRUE, AoL_EventScript_GateSouthPassport
	goto_if_ge VAR_AOL_KANTO_STORY, 5, AoL_EventScript_GateSouthOakSentIt
	goto_if_set FLAG_KANTO_GAME_CLEAR, AoL_EventScript_GateSouthAskOak
	msgbox AoL_Text_GateClosed, MSGBOX_DEFAULT
	goto AoL_EventScript_GateSouthBack
AoL_EventScript_GateSouthAskOak:  @ test 220: a Champion who hasn't seen Oak yet
	msgbox AoL_Text_GateAskOak, MSGBOX_DEFAULT
	goto AoL_EventScript_GateSouthBack
AoL_EventScript_GateSouthOakSentIt:
	msgbox AoL_Text_GateOakSentPassport, MSGBOX_DEFAULT
	giveitem_msg AoL_Text_ReceivedPassport, ITEM_PASSPORT, 1, MUS_RG_OBTAIN_KEY_ITEM
AoL_EventScript_GateSouthPassport:
	textcolor NPC_TEXT_COLOR_MALE
	msgbox AoL_Text_GatePassportOk, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_3, 1
AoL_EventScript_GateSouthOpen:
	releaseall
	end
AoL_EventScript_GateSouthSeeOfficer:
	msgbox AoL_Text_GateSeeOfficer, MSGBOX_DEFAULT
AoL_EventScript_GateSouthBack:
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_GateStepUp
	waitmovement 0
	releaseall
	end
AoL_EventScript_GateSouthCap:
	setvar VAR_TEMP_3, 1
	goto AoL_EventScript_GateCapCheck

AoL_Movement_GateStepDown:
	walk_down
	step_end

AoL_Movement_GateStepUp:
	walk_up
	step_end

AoL_Text_GateNeedKantoBadges:
	.string "Officer: Victory Road and the\n"
	.string "Pokémon League are through here.\p"
	.string "Only Trainers with all eight\n"
	.string "Kanto Badges may pass!$"

AoL_Text_GateNeedJohtoBadges:
	.string "Officer: Champion! I'm sorry, but\n"
	.string "the League is closed while the\l"
	.string "Elite Four changes over.\p"
	.string "It reopens to Trainers with all\n"
	.string "eight Johto Badges!$"

AoL_Text_GateSeeOfficer:
	.string "Officer: Champion! Prof. Elm asked\n"
	.string "to see you before you cross.\p"
	.string "Check in with the officer at the\n"
	.string "Route 22 door first, please.$"

AoL_EventScript_GateTurnBack:
	warp MAP_ROUTE22, 8, 7
	waitstate
	releaseall
	end

AoL_EventScript_GateCapCheck:
	setvar VAR_0x8009, FR_REGION_JOHTO
	special FourRegions_CheckFerryParty
	goto_if_eq VAR_RESULT, FR_FERRY_OK, AoL_EventScript_GateCapOk
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	goto_if_eq VAR_RESULT, FR_FERRY_NO_MONS, AoL_EventScript_GateNoMons
	goto_if_eq VAR_RESULT, FR_FERRY_PC_FULL, AoL_EventScript_GatePCFull
	msgbox AoL_Text_GateOverCap, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_GateNotNow
	special FourRegions_DepositOverCapMons
	playse SE_PC_LOGIN
	msgbox FourRegions_Text_SentToPC, MSGBOX_DEFAULT
AoL_EventScript_GateCapOk:
	releaseall
	end

AoL_EventScript_GateNoMons:
	msgbox AoL_Text_GateAllOverCap, MSGBOX_DEFAULT
	closemessage
	goto AoL_EventScript_GateTurnBack

AoL_EventScript_GatePCFull:
	msgbox AoL_Text_GatePCFull, MSGBOX_DEFAULT
	closemessage
	goto AoL_EventScript_GateTurnBack

AoL_EventScript_GateNotNow:
	msgbox AoL_Text_GateNotNow, MSGBOX_DEFAULT
	closemessage
	goto AoL_EventScript_GateTurnBack

@ Elm's lab, straight after the drive from the gate.
AoL_EventScript_ElmLabStarter::
	lockall
	setvar VAR_FR_ARRIVAL_SCENE, 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	call FourRegions_EventScript_JohtoStarter
	releaseall
	end

@ Ash runs in from Route 29 the first time you leave Elm's lab. Losing this
@ one doesn't send you to a Pokemon Center (your starter is level 5).
AoL_EventScript_AshJNewBark::
	lockall
	playbgm MUS_RG_ENCOUNTER_RIVAL, FALSE
	aol_crew_in LOCALID_AOL_ASH_JNEW_BARK, LOCALID_AOL_PIKACHU_JNEW_BARK, LOCALID_AOL_MISTY_JNEW_BARK, LOCALID_AOL_BROCK_JNEW_BARK, flags=3  @ test 127: walks in from off screen
	msgbox AoL_Text_AshJNewBark_Intro, MSGBOX_DEFAULT
	trainerbattle_earlyrival TRAINER_JOHTO_AOL_ASH_NEW_BARK, RIVAL_BATTLE_HEAL_AFTER, AoL_Text_AshJNewBark_Defeat, AoL_Text_AshJNewBark_Victory
	@ ...and if your brand new starter just beat PIKACHU, ASH takes it hard
	specialvar VAR_RESULT, GetBattleOutcome
	call_if_eq VAR_RESULT, B_OUTCOME_WON, AoL_EventScript_AshJNewBarkWhine
	msgbox AoL_Text_AshJNewBark_After, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_RG_RIVAL_EXIT, FALSE
	aol_crew_out LOCALID_AOL_ASH_JNEW_BARK, LOCALID_AOL_PIKACHU_JNEW_BARK, LOCALID_AOL_MISTY_JNEW_BARK, LOCALID_AOL_BROCK_JNEW_BARK
	setvar VAR_AOL_ASH_JOHTO, 1
	fadedefaultbgm
	releaseall
	end

AoL_EventScript_AshJNewBarkWhine::
	msgbox AoL_Text_AshJNewBark_Whine, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_PIKACHU_JNEW_BARK, AoL_Movement_PikachuSheepish
	waitmovement 0
	msgbox AoL_Text_AshJNewBark_Whine2, MSGBOX_DEFAULT
	return

AoL_Movement_PikachuSheepish:
	face_up
	delay_16
	face_down
	delay_16
	step_end

AoL_Text_GateClosed:
	.string "Officer: Hold it! Past this gate\n"
	.string "is Johto.\p"
	.string "Nobody crosses the border without\n"
	.string "a Passport, I'm afraid.\p"
	.string "The League is north of here, past\n"
	.string "Victory Road. Good luck!$"

AoL_Text_GateAskOak:
	.string "Officer: Hold it! Past this gate\n"
	.string "is Johto.\p"
	.string "Even a Champion needs a Passport.\p"
	.string "Prof. Oak was asking after you.\n"
	.string "Try his lab in Pallet Town.$"

AoL_Text_GatePassportOk:
	.string "Officer: Passport, please.\p"
	.string "…{PLAYER}, Kanto's Champion.\n"
	.string "Signed by Prof. Oak himself!\p"
	.string "Everything's in order.\n"
	.string "Welcome to Johto!$"

AoL_Text_GateOakSentPassport:
	.string "Officer: Oh! You're Kanto's\n"
	.string "Champion!\p"
	.string "Prof. Oak sent your Passport\n"
	.string "ahead. Here you go.$"

AoL_Text_ReceivedPassport::
	.string "{PLAYER} received the Passport!$"

AoL_Text_GateOverCap:
	.string "Officer: Welcome back to Johto!\p"
	.string "{STR_VAR_2}'s level cap is {STR_VAR_1}.\n"
	.string "{STR_VAR_3} over it.\p"
	.string "They'll wait for you in the PC.\n"
	.string "Go on into Johto?$"

AoL_Text_GateAllOverCap:
	.string "Officer: {STR_VAR_2}'s level cap is\n"
	.string "{STR_VAR_1}, and all your Pokémon are\l"
	.string "over it.\p"
	.string "Bring at least one Pokémon at or\n"
	.string "under the cap, then come back.$"

AoL_Text_GatePCFull:
	.string "Officer: {STR_VAR_2}'s level cap is\n"
	.string "{STR_VAR_1}. Some of your Pokémon are\l"
	.string "over it, but your PC is full.\p"
	.string "Free up {STR_VAR_3} first.$"

AoL_Text_GateNotNow:
	.string "Officer: All right. Johto will\n"
	.string "still be here!$"

AoL_Text_GateOfficerChat:
	.string "This gate joins Kanto and Johto.\p"
	.string "Route 22 and Viridian City are\n"
	.string "this way. Johto's Route 26 is\l"
	.string "through the south door.\p"
	.string "Have your Passport ready!$"

AoL_Text_GateElmIntro:
	.string "Prof. Elm: {PLAYER}! At last! I'm Prof.\n"
	.string "Elm, from New Bark Town.\p"
	.string "Prof. Oak told me everything…\n"
	.string "Giovanni, Mewtwo, and the Plates Rocket\l"
	.string "has been stealing.\p"
	.string "The Johto League starts every Trainer\n"
	.string "from abroad fresh, even a Champion.$"

AoL_Text_GateElmFreshStart:
	.string "Your Pokémon will wait for you in\n"
	.string "the PC, and I'll give you a new\l"
	.string "partner at my lab.\p"
	.string "Ready to start out in Johto?$"

AoL_Text_GateElmPCFull:
	.string "Prof. Elm: Oh dear. Your PC can't\n"
	.string "take {STR_VAR_3} more Pokémon.\p"
	.string "Make some room, then come back.\n"
	.string "I'll be here!$"

AoL_Text_GateElmNotReady:
	.string "Prof. Elm: No rush! Come back\n"
	.string "whenever you're ready.$"

AoL_Text_ElmLabChat:
	.string "Prof. Elm: How are you and your partner\n"
	.string "getting along?\p"
	.string "If you hear anything about those\n"
	.string "Plates, come and tell me!$"

AoL_Text_AshJNewBark_Intro:
	.string "Ash: {PLAYER}?! You're in Johto too?\p"
	.string "I just got here! I'm signing up for\n"
	.string "the Johto League with Prof. Elm.\p"
	.string "I left everyone else with Prof. Oak.\n"
	.string "It's just me and Pikachu again!\p"
	.string "Misty: And us. As usual.\p"
	.string "Brock: Somebody has to make sure\n"
	.string "he eats.\p"
	.string "Ash: Let's see your new partner!\n"
	.string "Pikachu'll go easy on you!$"

AoL_Text_AshJNewBark_Whine:
	.string "Ash: Pikachu! We just made it\n"
	.string "through a whole region together…\p"
	.string "…and you can't beat a brand new\n"
	.string "starter?!$"

AoL_Text_AshJNewBark_Whine2:
	.string "Pikachu: Pika…\p"
	.string "Misty: Some things never change.$"

AoL_Text_AshJNewBark_Defeat:
	.string "Whoa! Your new partner's tough!$"

AoL_Text_AshJNewBark_Victory:
	.string "Ash: Yeah! Pikachu's still got it!$"

AoL_Text_AshJNewBark_After:
	.string "Ash: The first Gym's in Violet City,\n"
	.string "right? Race you there!$"

@ Age of Legends: once you leave for Johto, Kanto moves on.
@ Blue takes over Viridian Gym, Janine takes Fuchsia Gym from Koga, and Lance
@ becomes Kanto's Champion.
AoL_EventScript_KantoAfterYouLeave::
	setflag FLAG_AOL_KANTO_NEW_ERA
	return

@ ---------------------------------------------------------------------------
@ Age of Legends: Hoenn's weather trio. Giovanni has brought Magma and Aqua together (they still loathe
@ each other): Magma caught Groudon before your 8th badge, Aqua catches Kyogre at Seafloor Cavern, and they
@ set the two on each other on the open sea to draw Rayquaza down, where Giovanni takes it (the author;
@ data/scripts/age_of_legends_open_sea.inc). That replaced the Sky Pillar showdown (27 Nov): Sky Pillar is
@ kept for Deoxys later, so Maxie and Archie never stand at its top now.
AoL_EventScript_SkyPillarAdminsCheck::
	setflag FLAG_AOL_HIDE_SKY_PILLAR_ADMINS
	return

@ Ever Grande: the League waits until the open-sea scene is over (VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE = 1).
AoL_EventScript_LeagueClosedForTrio::
	msgbox AoL_Text_LeagueClosedForTrio, MSGBOX_DEFAULT
	releaseall
	end

AoL_Text_LeagueClosedForTrio:
	.string "…But the League is closed for now.\p"
	.string "Team Aqua was seen diving near\n"
	.string "Route 128, and Team Magma's moving\l"
	.string "too. Until that's dealt with, no\l"
	.string "challengers go through.$"

@ test 136 (play-test): Celebi only roamed if you thought to check the shrine, and nothing pointed you to it. Now the
@ scene plays by itself the first time you walk along the path just below the shrine (row 38).
AoL_EventScript_IlexShrineAuto::
	setvar VAR_TEMP_9, 1
	@ test 182: Mew playing with Celebi at the shrine, and Red a moment too late (age_of_legends_t182.inc)
	setvar VAR_0x8004, 0
	special AoL_CameoMewDue
	goto_if_eq VAR_RESULT, TRUE, AoL_EventScript_IlexMewAuto
	goto_if_set FLAG_AOL_CELEBI_ROAMING, AoL_EventScript_IlexShrineAutoEnd
	lockall
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 31, AoL_EventScript_IlexAutoFromLeft
	call_if_eq VAR_0x8004, 33, AoL_EventScript_IlexAutoFromRight
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
	goto AoL_EventScript_IlexShrine

AoL_EventScript_IlexShrineAutoEnd:
	end

AoL_EventScript_IlexAutoFromLeft:
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkRight
	waitmovement 0
	return

AoL_EventScript_IlexAutoFromRight:
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkLeft
	waitmovement 0
	return

@ Ilex Forest shrine: Celebi shows itself the first time you
@ check the shrine, at any point in Johto, then roams Johto's routes.
AoL_EventScript_IlexShrine::
	lockall
	goto_if_set FLAG_AOL_CELEBI_ROAMING, AoL_EventScript_IlexShrineQuiet
	msgbox AoL_Text_IlexShrine, MSGBOX_DEFAULT
	closemessage
	@ 27 Nov: shown, not narrated. The shrine shudders, Celebi floats out of it,
	@ loops once around you giggling, then vanishes in a flash.
	call AoL_EventScript_IlexPlayerBelowShrine
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 2
	special ShakeCamera
	waitstate
	playse SE_M_HEAL_BELL
	setobjectxyperm LOCALID_AOL_ILEX_CELEBI, 32, 36
	addobject LOCALID_AOL_ILEX_CELEBI
	setobjectxy LOCALID_AOL_ILEX_CELEBI, 32, 36
	waitse
	playmoncry SPECIES_CELEBI, CRY_MODE_NORMAL
	applymovement LOCALID_AOL_ILEX_CELEBI, AoL_Movement_IlexCelebiLoop
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_IlexPlayerWatches
	waitmovement 0
	waitmoncry
	msgbox AoL_Text_IlexCelebi, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_CELEBI, CRY_MODE_NORMAL
	applymovement LOCALID_AOL_ILEX_CELEBI, AoL_Movement_IlexCelebiRise
	waitmovement 0
	playse SE_M_TELEPORT
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_ILEX_CELEBI
	fadescreenswapbuffers FADE_FROM_WHITE
	waitmoncry
	setflag FLAG_AOL_CELEBI_ROAMING
	msgbox AoL_Text_IlexCelebiGone, MSGBOX_DEFAULT
	releaseall
	end

@ The shrine can be read from the left, the right or below; move the player
@ to the tile below it (32,37) so Celebi's loop goes round them.
AoL_EventScript_IlexPlayerBelowShrine:
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 31, AoL_EventScript_IlexFromLeft
	call_if_eq VAR_0x8004, 33, AoL_EventScript_IlexFromRight
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	return

AoL_EventScript_IlexFromLeft:
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_IlexFromLeft
	waitmovement 0
	return

AoL_EventScript_IlexFromRight:
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_IlexFromRight
	waitmovement 0
	return

AoL_Movement_IlexFromLeft:
	walk_down
	walk_right
	step_end

AoL_Movement_IlexFromRight:
	walk_down
	walk_left
	step_end

@ from the shrine (32,36) round the player at (32,37) and back
AoL_Movement_IlexCelebiLoop:
	face_down
	delay_16
	walk_left
	walk_down
	walk_down
	walk_right
	walk_right
	walk_up
	walk_up
	walk_left
	face_down
	step_end

@ the player turns to follow Celebi round the loop
AoL_Movement_IlexPlayerWatches:
	delay_16
	face_left
	delay_16
	delay_8
	delay_16
	face_down
	delay_16
	delay_16
	face_right
	delay_16
	delay_16
	face_up
	step_end

AoL_Movement_IlexCelebiRise:
	walk_in_place_faster_down
	walk_faster_up
	step_end

AoL_EventScript_IlexShrineQuiet:
	msgbox AoL_Text_IlexShrineQuiet, MSGBOX_DEFAULT
	releaseall
	end

AoL_Text_IlexShrine:
	.string "Ilex Forest Shrine\n"
	.string "In honor of the forest's protector.$"

AoL_Text_IlexCelebi:
	.string "Celebi: Biii! Bii-bii!$"

AoL_Text_IlexCelebiGone:
	.string "It feels like Celebi wants to be\n"
	.string "found again, somewhere out on\l"
	.string "Johto's routes.$"

AoL_Text_IlexShrineQuiet:
	.string "Ilex Forest Shrine\n"
	.string "In honor of the forest's protector.\p"
	.string "It's quiet now.$"

@ ---- Johto arrival: Elm meets you on New Bark's east shore, the first dry land after Route 27 ----
AoL_EventScript_ElmMeetsYouSetup::
	setflag FLAG_AOL_HIDE_NB_ELM
	goto_if_set FLAG_JOHTO_STARTER_RECEIVED, Common_EventScript_NopReturn
	specialvar VAR_RESULT, FourRegions_IsKantoChampionDefeated
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setvar VAR_TEMP_7, 1
	return

AoL_EventScript_ElmMeetsYou::
	lockall
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 23, AoL_EventScript_ElmMeetStepRight
	call_if_eq VAR_0x8005, 11, AoL_EventScript_ElmMeetStepDown
	call_if_eq VAR_0x8005, 13, AoL_EventScript_ElmMeetStepUp
	call_if_eq VAR_0x8005, 14, AoL_EventScript_ElmMeetStepUp2
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	addobject LOCALID_AOL_NB_ELM
	applymovement LOCALID_AOL_NB_ELM, AoL_Movement_ElmRunsOver
	waitmovement 0
	msgbox AoL_Text_GateElmIntro, MSGBOX_DEFAULT
	specialvar VAR_RESULT, FourRegions_CanDepositWholeParty
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_ElmMeetPCFull
	msgbox AoL_Text_GateElmFreshStart, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_ElmMeetNotReady
	call FourRegions_EventScript_ArrivalDeposit
	msgbox AoL_Text_ElmWalkToLab, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_NB_ELM, AoL_Movement_ElmLeadsWest
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_FollowElmWest
	waitmovement 0
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_AOL_NB_ELM
	setvar VAR_TEMP_7, 0
	call AoL_EventScript_KantoAfterYouLeave
	setvar VAR_FR_ARRIVAL_SCENE, FR_REGION_JOHTO
	setrespawn HEAL_LOCATION_JOHTO_NEW_BARK_TOWN
	warp MAP_NEW_BARK_TOWN_LAB, 6, 3
	waitstate
	releaseall
	end

AoL_EventScript_ElmMeetPCFull::
	msgbox AoL_Text_GateElmPCFull, MSGBOX_DEFAULT
	goto AoL_EventScript_ElmMeetLeaves

AoL_EventScript_ElmMeetNotReady::
	msgbox AoL_Text_GateElmNotReady, MSGBOX_DEFAULT
AoL_EventScript_ElmMeetLeaves::
	closemessage
	applymovement LOCALID_AOL_NB_ELM, AoL_Movement_ElmLeadsWest
	waitmovement 0
	removeobject LOCALID_AOL_NB_ELM
	releaseall
	end

AoL_EventScript_ElmMeetStepRight::
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_ElmMeetRight
	waitmovement 0
	return

AoL_EventScript_ElmMeetStepDown::
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_GateStepDown
	waitmovement 0
	return

AoL_EventScript_ElmMeetStepUp2::
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_GateStepUp
	waitmovement 0
AoL_EventScript_ElmMeetStepUp::
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_GateStepUp
	waitmovement 0
	return

AoL_Movement_ElmMeetRight:
	walk_right
	step_end

AoL_Movement_ElmRunsOver:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

AoL_Movement_ElmLeadsWest:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

AoL_Movement_FollowElmWest:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

AoL_Text_ElmWalkToLab:
	.string "Prof. Elm: Wonderful! My Lab is\n"
	.string "just over there. Come along, I'll\l"
	.string "walk you over.$"

@ ---- the gate's west door: MT. SILVER, open once OAK has told you RED is training there ----
AoL_EventScript_GateWest::
	lockall
	goto_if_set FLAG_AOL_OAK_CHAMPION_TALK, AoL_EventScript_GateWestOpen
	msgbox AoL_Text_GateWestClosed, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_GateStepUp
	waitmovement 0
	releaseall
	end

AoL_EventScript_GateWestOpen::
	setvar VAR_TEMP_4, 1
	releaseall
	end

AoL_Text_GateWestClosed::
	.string "The road west leads to Mt. Silver.\n"
	.string "It is far too dangerous. Only the\l"
	.string "very strongest may pass.$"
