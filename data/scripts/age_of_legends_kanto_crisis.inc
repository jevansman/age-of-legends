@ Age of Legends: once Mewtwo is revealed after Kanto's 8th
@ badge, Giovanni always has armoured Mewtwo at his side. Every scene with
@ Giovanni from the Pokemon Mansion on spawns a Mewtwo object next to him.
@ Age of Legends K03-K04: the Giovanni crisis after gym 8 and the Mew rescue
@ in Giovanni's lab at the Pokemon Mansion (moved from Cerulean Cave, 27 Nov). VAR_AOL_KANTO_STORY: 1 Giovanni fled his gym, 2 Red briefed
@ you outside, 3 Mew rescued (League road opens). Dialogue is placeholder.

@ Viridian Gym, after the Earth Badge and TM26.
@ Test 121: "this is meant to be a ground breaking discovery, make sure it has the weight
@ and dialogue that this scene deserves. After Giovani is revealed persian should come to his side in the
@ overworld and always be at his side from this point onwards." A ROCKET grunt bursts in and calls him BOSS in
@ front of you; GIOVANNI drops the act, PERSIAN comes to his side and he owns up to everything you've seen.
@ Note 35: RED then flies off on CHARIZARD after his briefing outside.
AoL_EventScript_GiovanniFlees::
	delay 30
	msgbox AoL_Text_GiovanniLongWay, MSGBOX_DEFAULT
	closemessage
	playse SE_DOOR
	delay 20
	textcolor NPC_TEXT_COLOR_MALE
	msgbox AoL_Text_ViridianGruntShout, MSGBOX_DEFAULT
	closemessage
	@ he comes running up the corridor into GIOVANNI's corner (3,4), from off screen (test 127)
	aol_walk_in LOCALID_AOL_VIRIDIAN_GRUNT, 3, 4, DIR_NORTH, 4
	applymovement LOCALID_VIRIDIAN_GIOVANNI, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_ViridianGruntNews, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_VIRIDIAN_GRUNT, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_ViridianGruntOhNo, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox AoL_Text_GiovanniImbecile, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_VIRIDIAN_GRUNT, AoL_Movement_ViridianGruntCowers
	waitmovement 0
	playbgm MUS_RG_ROCKET_HIDEOUT, FALSE
	getplayerxy VAR_0x8004, VAR_0x8005
	applymovement LOCALID_VIRIDIAN_GIOVANNI, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AoL_Text_GiovanniExposed, MSGBOX_DEFAULT
	closemessage
	@ PERSIAN pads out of the shadows to his side, and stays there from now on
	call_if_eq VAR_0x8004, 1, AoL_EventScript_ViridianPersianRight
	call_if_ne VAR_0x8004, 1, AoL_EventScript_ViridianPersianLeft
	playmoncry SPECIES_PERSIAN, CRY_MODE_NORMAL
	waitmoncry
	msgbox AoL_Text_GiovanniEverything, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_VIRIDIAN_GIOVANNI
	removeobject LOCALID_AOL_VIRIDIAN_PERSIAN
	removeobject LOCALID_AOL_VIRIDIAN_GRUNT
	setflag FLAG_AOL_HIDE_SCOUTS
	fadescreenswapbuffers FADE_FROM_BLACK
	fadedefaultbgm
	setvar VAR_AOL_KANTO_STORY, 1
	release
	end

@ test 127: PERSIAN walks in from off screen, through the maze to GIOVANNI's side
AoL_EventScript_ViridianPersianLeft:
	aol_walk_in LOCALID_AOL_VIRIDIAN_PERSIAN, 1, 2, DIR_SOUTH
	return

AoL_EventScript_ViridianPersianRight:
	aol_walk_in LOCALID_AOL_VIRIDIAN_PERSIAN, 3, 2, DIR_SOUTH
	return

@ out of the shadows at the back of his corner, up to his side
AoL_Movement_RedHopOn:
	jump_in_place_up
	step_end

AoL_Movement_ViridianGruntCowers:
	walk_in_place_fast_up
	walk_in_place_fast_up
	face_down
	step_end

AoL_Text_GiovanniLongWay::
	.string "Giovanni: …You've come a long way\n"
	.string "since that road outside Mt. Moon.$"

AoL_Text_ViridianGruntShout::
	.string "???: Boss! Boss!$"

AoL_Text_ViridianGruntNews::
	.string "Grunt: Boss, the police are all over\n"
	.string "Silph Co.!\p"
	.string "They found the Master Ball order,\n"
	.string "and it's got your name on it!\p"
	.string "They're on their way here right…$"

AoL_Text_ViridianGruntOhNo::
	.string "Grunt: …Oh.\n"
	.string "You've got a… a visitor.\p"
	.string "Oh no.$"

AoL_Text_GiovanniImbecile::
	.string "Giovanni: … … …\p"
	.string "You imbecile.$"

AoL_Text_GiovanniExposed::
	.string "Giovanni: Well. It seems the\n"
	.string "curtain falls early.\p"
	.string "Yes, {PLAYER}.\p"
	.string "I am Giovanni. Leader of the\n"
	.string "Viridian City Gym…\p"
	.string "…and Boss of Team Rocket.$"

AoL_Text_GiovanniEverything::
	.string "Giovanni: The Pixie Plate in\n"
	.string "Mt. Moon. The Game Corner.\l"
	.string "Pokémon Tower. Silph Co.\p"
	.string "Every one of them was mine.\p"
	.string "I asked your names on the road\n"
	.string "outside Mt. Moon, and I have been\l"
	.string "watching you and that boy ever since.\p"
	.string "And every time, there you were.\n"
	.string "Getting in my way.\p"
	.string "Do you know what makes a man great?\n"
	.string "It isn't money. It isn't a Gym.\p"
	.string "It's POWER. The power to command\n"
	.string "the strongest Pokémon in the world.\p"
	.string "And I have built that power, child.\n"
	.string "In a laboratory you will never find.\p"
	.string "Keep the badge. You earned it, and\n"
	.string "it changes nothing.\p"
	.string "When we meet again, I won't be a\n"
	.string "Gym Leader holding back.\p"
	.string "Come, Persian.$"

@ Viridian City: Red is waiting when you come out of the gym. Test 121: he flies off on CHARIZARD.
AoL_EventScript_RedAtViridianGym::
	lockall
	aol_crew_in LOCALID_AOL_RED_VIRIDIAN, side=DIR_EAST, flags=1  @ test 127: walks in from off screen
	msgbox AoL_Text_RedViridian, MSGBOX_DEFAULT
	closemessage
	@ CHARIZARD out, and away
	getobjectxy LOCALID_AOL_RED_VIRIDIAN, CURRENT_POSITION, VAR_0x8004, VAR_0x8005
	copyvar VAR_TEMP_C, VAR_0x8004
	copyvar VAR_TEMP_D, VAR_0x8005
	applymovement LOCALID_AOL_RED_VIRIDIAN, Common_Movement_FaceDown
	waitmovement 0
	playse SE_BALL_OPEN
	addobject LOCALID_AOL_RED_CHARIZARD_VIRIDIAN
	setobjectxy LOCALID_AOL_RED_CHARIZARD_VIRIDIAN, VAR_0x8004, VAR_0x8005
	playmoncry SPECIES_CHARIZARD, CRY_MODE_ENCOUNTER
	waitmoncry
	@ RED hops on (drawn over CHARIZARD) and they're off
	setobjectsubpriority LOCALID_AOL_RED_VIRIDIAN, MAP_VIRIDIAN_CITY, 0
	applymovement LOCALID_AOL_RED_VIRIDIAN, AoL_Movement_RedHopOn
	waitmovement 0
	delay 16
	@ test 185:
	@ CHARIZARD spreads its wings, lifts off with RED on its back and climbs away (the new flying sprite)
	removeobject LOCALID_AOL_RED_VIRIDIAN
	removeobject LOCALID_AOL_RED_CHARIZARD_VIRIDIAN
	aol_cameo_vars OBJ_EVENT_GFX_AOL_RED_CHARIZARD_FLY, LOCALID_CAMEO_RED, VAR_TEMP_C, VAR_TEMP_D, DIR_EAST, 5
	playmoncry SPECIES_CHARIZARD, CRY_MODE_NORMAL
	aol_fly LOCALID_CAMEO_RED, 0, 16, 0, -14, 30, 3
	aol_fly LOCALID_CAMEO_RED, 0, -14, 240, -104, 64, 2
	aol_cameo_out LOCALID_CAMEO_RED
	waitmoncry
	setflag FLAG_AOL_HIDE_SCOUTS
	setvar VAR_AOL_KANTO_STORY, 2
	releaseall
	end

@ Test 121: "We should encounter mew locked up deep in the mansion and have to fight our
@ way through some grunts like jessie and james to get there." While MEW is locked up (VAR_AOL_KANTO_STORY 2)
@ there are ROCKET grunts on every floor, JESSIE, JAMES and MEOWTH guard the corridor to the B1F lab (the room
@ the SECRET KEY was in), and the scene plays in the lab itself. It used to play just inside the front door.
AoL_EventScript_MansionRocketsSetup::
	setflag FLAG_AOL_HIDE_MANSION_ROCKETS
	setflag FLAG_AOL_HIDE_MANSION_JJ
	goto_if_ne VAR_AOL_KANTO_STORY, 2, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_MANSION_ROCKETS
	goto_if_set FLAG_AOL_MANSION_JJ_DONE, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_MANSION_JJ
	return

AoL_EventScript_MansionGrunt1::
	trainerbattle_single TRAINER_JOHTO_AOL_MANSION_GRUNT_1, AoL_Text_MansionGrunt1Intro, AoL_Text_MansionGrunt1Defeat
	msgbox AoL_Text_MansionGrunt1After, MSGBOX_AUTOCLOSE
	end

AoL_EventScript_MansionGrunt2::
	trainerbattle_single TRAINER_JOHTO_AOL_MANSION_GRUNT_2, AoL_Text_MansionGrunt2Intro, AoL_Text_MansionGrunt2Defeat
	msgbox AoL_Text_MansionGrunt2After, MSGBOX_AUTOCLOSE
	end

AoL_EventScript_MansionGrunt3::
	trainerbattle_single TRAINER_JOHTO_AOL_MANSION_GRUNT_3, AoL_Text_MansionGrunt3Intro, AoL_Text_MansionGrunt3Defeat
	msgbox AoL_Text_MansionGrunt3After, MSGBOX_AUTOCLOSE
	end

AoL_EventScript_MansionGrunt4::
	trainerbattle_single TRAINER_JOHTO_AOL_MANSION_GRUNT_4, AoL_Text_MansionGrunt4Intro, AoL_Text_MansionGrunt4Defeat
	msgbox AoL_Text_MansionGrunt4After, MSGBOX_AUTOCLOSE
	end

AoL_Text_MansionGrunt1Intro:
	.string "Hey! Nobody gets into the Boss's\n"
	.string "lab! Not today!$"
AoL_Text_MansionGrunt1Defeat:
	.string "Urgh!$"
AoL_Text_MansionGrunt1After:
	.string "That red-capped guy came through\n"
	.string "here like a hurricane. Now you?$"

AoL_Text_MansionGrunt2Intro:
	.string "We're moving the Boss's work out of\n"
	.string "here tonight. You're not stopping it!$"
AoL_Text_MansionGrunt2Defeat:
	.string "Not fair!$"
AoL_Text_MansionGrunt2After:
	.string "Go on, then. Jessie and James are\n"
	.string "down in the basement. They'll sort\l"
	.string "you out.$"

AoL_Text_MansionGrunt3Intro:
	.string "So you're the kid the Boss keeps\n"
	.string "talking about!$"
AoL_Text_MansionGrunt3Defeat:
	.string "He wasn't kidding…$"
AoL_Text_MansionGrunt3After:
	.string "You'll never find the way down.\n"
	.string "This place is a maze!$"

AoL_Text_MansionGrunt4Intro:
	.string "The lab's just through there.\n"
	.string "And you're not going in!$"
AoL_Text_MansionGrunt4Defeat:
	.string "Ugh!$"
AoL_Text_MansionGrunt4After:
	.string "That little pink thing in the cage\n"
	.string "hasn't stopped crying since we\l"
	.string "brought it here…$"

@ B1F lab (the SECRET KEY room): stepping in from the corridor (row 13). RED, GIOVANNI and PERSIAN are already
@ there (shown on map load while MEW is locked up).
AoL_EventScript_MansionRescue::
	@ 27 Nov: restaged so the scene is shown, not narrated (the author's "show, don't
	@ narrate"). Same beats as before: Mew caged, Mewtwo revealed, Red's three
	@ fall one after another, you break the cage, Mew flies, Giovanni leaves.
	lockall
	call AoL_EventScript_MansionPlayerToSpot
	playmoncry SPECIES_MEW, CRY_MODE_WEAK
	waitmoncry
	msgbox AoL_Text_MansionArrive, MSGBOX_DEFAULT
	msgbox AoL_Text_MansionGiovanni, MSGBOX_DEFAULT
	closemessage
	@ Mewtwo arrives in a burst of light at Giovanni's side
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	fadescreenswapbuffers FADE_TO_WHITE
	addobject LOCALID_AOL_MANSION_MEWTWO
	fadescreenswapbuffers FADE_FROM_WHITE
	waitmoncry
	applymovement LOCALID_AOL_MANSION_RED, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_MansionMewtwo, MSGBOX_DEFAULT
	closemessage
	call AoL_EventScript_MansionTakeZap  @ test 163: the Zap Plate you picked up at the Power Plant
	msgbox AoL_Text_MansionRedFights, MSGBOX_DEFAULT
	closemessage
	@ Charizard, Venusaur, Blastoise: each is sent out and struck down in turn
	playse SE_BALL_OPEN
	addobject LOCALID_AOL_MANSION_CHARIZARD
	playmoncry SPECIES_CHARIZARD, CRY_MODE_NORMAL
	waitmoncry
	call AoL_EventScript_MansionMewtwoStrikes
	removeobject LOCALID_AOL_MANSION_CHARIZARD
	delay 30
	playse SE_BALL_OPEN
	addobject LOCALID_AOL_MANSION_VENUSAUR
	playmoncry SPECIES_VENUSAUR, CRY_MODE_NORMAL
	waitmoncry
	call AoL_EventScript_MansionMewtwoStrikes
	removeobject LOCALID_AOL_MANSION_VENUSAUR
	delay 30
	playse SE_BALL_OPEN
	addobject LOCALID_AOL_MANSION_BLASTOISE
	playmoncry SPECIES_BLASTOISE, CRY_MODE_NORMAL
	waitmoncry
	call AoL_EventScript_MansionMewtwoStrikes
	removeobject LOCALID_AOL_MANSION_BLASTOISE
	delay 30
	applymovement LOCALID_AOL_MANSION_RED, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_MansionRedOverwhelmed, MSGBOX_DEFAULT
	closemessage
	@ you run to the cage and break it open
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_MansionPlayerToCage
	waitmovement 0
	playse SE_BANG
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 6
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_MANSION_CAGE
	addobject LOCALID_AOL_MANSION_MEW
	fadescreenswapbuffers FADE_FROM_WHITE
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	applymovement LOCALID_AOL_MANSION_MEW, AoL_Movement_MewEscape
	waitmovement 0
	waitmoncry
	removeobject LOCALID_AOL_MANSION_MEW
	applymovement LOCALID_AOL_MANSION_GIOVANNI, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_MansionGiovanniEscapes, MSGBOX_DEFAULT
	closemessage
	@ Mewtwo teleports the three of them out
	playse SE_M_TELEPORT
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_MANSION_GIOVANNI
	removeobject LOCALID_AOL_MANSION_PERSIAN
	removeobject LOCALID_AOL_MANSION_MEWTWO
	fadescreenswapbuffers FADE_FROM_WHITE
	waitse
	applymovement LOCALID_AOL_MANSION_RED, AoL_Movement_MansionRedToPlayer
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_MansionRedAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_MANSION_RED, AoL_Movement_MansionRedLeaves
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_AOL_MANSION_RED
	waitse
	setflag FLAG_AOL_HIDE_MANSION_ROCKETS
	setflag FLAG_AOL_MEW_RESCUED
	setflag FLAG_AOL_ROCKET_ESCAPED
	setvar VAR_AOL_KANTO_STORY, 3
	releaseall
	end

@ A psychic blast: sound, a white flash, the room shakes, and the Pokémon in
@ front of Red goes down. The caller removes it.
AoL_EventScript_MansionMewtwoStrikes:
	playse SE_M_PSYBEAM2
	fadescreenswapbuffers FADE_TO_WHITE
	fadescreenswapbuffers FADE_FROM_WHITE
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 6
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	waitse
	playse SE_FAINT
	waitse
	return

@ Walk the player from whichever trigger tile they stepped on (5..7,13) to (4,13), facing up.
AoL_EventScript_MansionPlayerToSpot:
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 5, AoL_EventScript_MansionPlayerLeft1
	call_if_eq VAR_0x8004, 6, AoL_EventScript_MansionPlayerLeft2
	call_if_eq VAR_0x8004, 7, AoL_EventScript_MansionPlayerLeft3
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	return

AoL_EventScript_MansionPlayerLeft1:
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_MansionLeft1
	waitmovement 0
	return

AoL_EventScript_MansionPlayerLeft2:
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_MansionLeft2
	waitmovement 0
	return

AoL_EventScript_MansionPlayerLeft3:
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_MansionLeft3
	waitmovement 0
	return

AoL_Movement_MansionLeft1:
	walk_left
	step_end

AoL_Movement_MansionLeft2:
	walk_left
	walk_left
	step_end

AoL_Movement_MansionLeft3:
	walk_left
	walk_left
	walk_left
	step_end

AoL_Movement_MansionPlayerToCage:
	walk_fast_up
	walk_fast_up
	face_up
	step_end

AoL_Movement_MansionRedToPlayer:
	walk_up
	face_left
	step_end

AoL_Movement_MansionRedLeaves:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

@ Route 22 League gate: the road to Victory Road stays shut until Mew is free
AoL_EventScript_LeagueGateMewCheck::
	lockall
	goto_if_unset FLAG_KANTO_BADGE08_GET, AoL_EventScript_LeagueGateRelease
	goto_if_eq VAR_AOL_KANTO_STORY, 2, AoL_EventScript_LeagueGateRedMessage
	msgbox AoL_Text_LeagueGateClosed, MSGBOX_DEFAULT
	goto AoL_EventScript_LeagueGatePushBack
	end

AoL_EventScript_LeagueGateRedMessage::
	msgbox AoL_Text_LeagueGateRed, MSGBOX_DEFAULT
AoL_EventScript_LeagueGatePushBack::
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_PushDown
	waitmovement 0
	releaseall
	end

AoL_EventScript_LeagueGateRelease::
	releaseall
	end

AoL_Movement_MewEscape:
	walk_in_place_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	step_end

AoL_Movement_PushDown:
	walk_down
	step_end

AoL_Text_RedViridian::
	.string "Red: …I saw them run out the back.\n"
	.string "So it was Giovanni all along.\p"
	.string "…These were in his office.\n"
	.string "Rocket papers.\p"
	.string "He has a lab under the Pokémon\n"
	.string "Mansion on Cinnabar.\p"
	.string "…They're keeping Mew there.\n"
	.string "Locked up. Deep in the basement.\p"
	.string "I'm going in. Meet me inside.$"

AoL_Text_MansionArrive::
	.string "Red: …There.\p"
	.string "Mew.$"

AoL_Text_MansionGiovanni::
	.string "Giovanni: So. You found my laboratory\n"
	.string "after all, {PLAYER}.\p"
	.string "It seems I underestimated you.\p"
	.string "And the former Champion brings a child\n"
	.string "to my door. How touching.\p"
	.string "You're too late, Red. Years of work, and\n"
	.string "its armour is finally finished.\p"
	.string "Built from Mew's own DNA. Behold…\n"
	.string "Mewtwo!$"

AoL_Text_MansionMewtwo::
	.string "Giovanni: The armour holds its mind and\n"
	.string "keeps its power in check.\p"
	.string "It obeys me, and only me.$"

AoL_Text_MansionRedFights::
	.string "Red: …Go!$"

AoL_Text_MansionRedOverwhelmed::
	.string "Red: {PLAYER}! The cage!\n"
	.string "Free Mew! Now!$"

AoL_Text_MansionGiovanniEscapes::
	.string "Giovanni: Tch… Let it go.\p"
	.string "Mewtwo is all I need.\p"
	.string "Enjoy your little victory, child.\n"
	.string "Team Rocket is only getting\l"
	.string "started!$"

AoL_Text_MansionRedAfter::
	.string "Red: …\p"
	.string "They'll be all right.\p"
	.string "You did well.\p"
	.string "I'll find where he went.\n"
	.string "You take on the League.\p"
	.string "Tell Oak what we saw.$"

AoL_Text_LeagueGateClosed::
	.string "Sorry! The road to the League is\n"
	.string "closed for now.\p"
	.string "Something's going on over at\n"
	.string "Viridian's Gym…$"

AoL_Text_LeagueGateRed::
	.string "Hold on! There's a message for you from\n"
	.string "Red. Yes, THE Red.\p"
	.string "It just says: “Cinnabar Mansion. Hurry.”\p"
	.string "Whatever it is, the League can wait\n"
	.string "until you've helped him!$"

@ K01 Pallet Town: Red, the retired Champion, waits outside Oak's lab after your
@ first battle and stays until you have the Pokedex.
AoL_EventScript_PalletRedIntro::
	setflag FLAG_AOL_HIDE_RED_PALLET
	return  @ Age of Legends test 121: no Red in Pallet; you first meet him at Lavender
	goto_if_set FLAG_SYS_POKEDEX_GET, Common_EventScript_NopReturn
	goto_if_lt VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB, 4, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_RED_PALLET
	return

AoL_EventScript_RedPallet::
	lock
	faceplayer
	msgbox AoL_Text_RedPallet, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, AoL_Movement_RedLooksAtBall
	waitmovement 0
	msgbox AoL_Text_RedPallet2, MSGBOX_DEFAULT
	release
	end

AoL_Movement_RedLooksAtBall:
	face_down
	delay_16
	delay_16
	delay_16
	face_player
	step_end

AoL_Text_RedPallet::
	.string "Red: …\p"
	.string "This quiet Trainer is Red, who\n"
	.string "was once Kanto's Champion.$"

AoL_Text_RedPallet2::
	.string "Red: …Good partner.\n"
	.string "Look after each other.$"

@ K05 aftermath: after the Kanto Hall of
@ Fame (VAR_AOL_KANTO_STORY 3 -> 4), Oak walks to your door the first time you
@ step out in Pallet and takes you to his lab, where Red is waiting. Oak explains
@ what Red's files show, Red says a few words and leaves, and Oak points you to
@ the Route 22 gate (-> 5). No ship ticket. Dialogue is a draft.
@ FireRed's own door-step Pokedex check is skipped when this plays; Oak still
@ does it when you talk to him in the lab.
AoL_EventScript_SetKantoAftermathReady::
	setvar VAR_AOL_KANTO_STORY, 4
	return

@ Test 121: "have your mom say congratulations to you instead and make oak call you once
@ your moms spoken to you to tell you to come to the lab". After the Kanto Hall of Fame you wake up at home; MOM
@ congratulates you downstairs, then OAK phones. The lab scene still plays when you walk in (VAR_AOL_KANTO_STORY 4).
@ The old OAK-at-the-door scene below is no longer used.
AoL_EventScript_MomCongratsKantoSetup::
	goto_if_ne VAR_AOL_KANTO_STORY, 4, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_KANTO_MOM_CONGRATS, Common_EventScript_NopReturn
	setvar VAR_TEMP_3, 1
	return

AoL_EventScript_MomCongratsKanto::
	lockall
	setvar VAR_TEMP_3, 2
	setflag FLAG_AOL_KANTO_MOM_CONGRATS
	textcolor NPC_TEXT_COLOR_FEMALE
	delay 20
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, Common_Movement_FacePlayer
	waitmovement 0
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_MomKantoChamp1, MSGBOX_DEFAULT
	closemessage
	sn_walktoplayer LOCALID_PLAYERS_HOUSE_1F_MOM, SN_SPEED_FAST
	waitmovement LOCALID_PLAYERS_HOUSE_1F_MOM
	sn_playerface LOCALID_PLAYERS_HOUSE_1F_MOM
	waitmovement OBJ_EVENT_ID_PLAYER
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, Common_Movement_FacePlayer
	waitmovement 0
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, AoL_Movement_MomHug
	waitmovement 0
	delay 30
	msgbox AoL_Text_MomKantoChamp2, MSGBOX_DEFAULT
	closemessage
	delay 20
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_OakCallKantoChamp
	call AoL_EventScript_PhoneHangUp
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox AoL_Text_MomKantoChamp3, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HIDE_OAK_IN_PALLET_TOWN
	releaseall
	end

AoL_Text_MomKantoChamp1:
	.string "Mom: {PLAYER}! You're up!$"

AoL_Text_MomKantoChamp2:
	.string "Mom: The new Pokémon League\n"
	.string "Champion! My {PLAYER}!\p"
	.string "I watched the whole thing on TV.\n"
	.string "I don't think I sat down once!\p"
	.string "Congratulations, sweetheart.\n"
	.string "I'm so proud of you.$"

AoL_Text_OakCallKantoChamp:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "Phone: Prof. Oak\p"
	.string "Oak: {PLAYER}! Our new Champion!\n"
	.string "I hope you got some rest.\p"
	.string "Could you come over to my Lab?\n"
	.string "Red is here.\p"
	.string "There's something you both need to\n"
	.string "hear, and not over the phone.\p"
	.string "Click!$"

AoL_Text_MomKantoChamp3:
	.string "Mom: Professor Oak? Go on, then.\p"
	.string "Just… be careful out there,\n"
	.string "all right?$"

@ Oak's lab ON_TRANSITION: Red only stands in the lab for this scene.
AoL_EventScript_LabAftermathSetup::
	setflag FLAG_AOL_HIDE_LAB_RED
	goto_if_ne VAR_AOL_KANTO_STORY, 4, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_LAB_RED
	clearflag FLAG_HIDE_OAK_IN_HIS_LAB
	setobjectxyperm LOCALID_OAKS_LAB_PROF_OAK, 6, 11
	setobjectmovementtype LOCALID_OAKS_LAB_PROF_OAK, MOVEMENT_TYPE_FACE_UP
	return

AoL_EventScript_LabAftermath::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	applymovement LOCALID_OAKS_LAB_PROF_OAK, AoL_Movement_LabOakToDesk
	applymovement LOCALID_PLAYER, AoL_Movement_LabPlayerToDesk
	waitmovement 0
	fadedefaultbgm
	@ 27 Nov: Red's gestures are movements now, not narration boxes
	msgbox AoL_Text_LabAftermathOak0, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_LAB_RED, AoL_Movement_LabRedNod
	waitmovement 0
	msgbox AoL_Text_LabAftermathOak1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox AoL_Text_LabAftermathRed1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_LAB_RED, AoL_Movement_LabRedLooksDown
	waitmovement 0
	msgbox AoL_Text_LabAftermathRed1b, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AoL_Text_LabAftermathOak2, MSGBOX_DEFAULT
	@ Test 122: Oak's PASSPORT gets you through the Johto gate.
	checkitem ITEM_PASSPORT
	goto_if_eq VAR_RESULT, TRUE, AoL_EventScript_LabAftermathHavePassport
	giveitem_msg AoL_Text_ReceivedPassportFromOak, ITEM_PASSPORT, 1, MUS_RG_OBTAIN_KEY_ITEM
	msgbox AoL_Text_LabOakPassport2, MSGBOX_DEFAULT
AoL_EventScript_LabAftermathHavePassport:
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	call_if_unset FLAG_AOL_SIGHTINGS, AoL_EventScript_LabSightingsFallback
	msgbox AoL_Text_LabAftermathRed2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_LAB_RED, AoL_Movement_LabRedLeave
	applymovement LOCALID_PLAYER, AoL_Movement_LabPlayerWatchRed
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_AOL_LAB_RED
	setflag FLAG_AOL_HIDE_LAB_RED
	delay 30
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AoL_Text_LabAftermathOak3, MSGBOX_DEFAULT
	closemessage
	setobjectxyperm LOCALID_OAKS_LAB_PROF_OAK, 6, 3
	setobjectmovementtype LOCALID_OAKS_LAB_PROF_OAK, MOVEMENT_TYPE_FACE_DOWN
	setvar VAR_AOL_KANTO_STORY, 5
	call_if_eq VAR_MAP_SCENE_PALLET_TOWN_OAK, 2, AoL_EventScript_LabAftermathSkipDoorRating
	releaseall
	end

AoL_EventScript_LabAftermathSkipDoorRating::
	setvar VAR_MAP_SCENE_PALLET_TOWN_OAK, 3
	return

AoL_Movement_LabRedNod:
	walk_in_place_faster_left
	delay_8
	walk_in_place_down
	face_left
	step_end

AoL_Movement_LabRedLooksDown:
	face_down
	delay_16
	delay_16
	delay_16
	face_left
	delay_16
	step_end

AoL_Movement_LabOakToDesk:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

AoL_Movement_LabPlayerToDesk:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

AoL_Movement_LabRedLeave:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

AoL_Movement_LabPlayerWatchRed:
	delay_16
	delay_16
	walk_in_place_faster_down
	step_end

AoL_Text_LabAftermathOak0::
	.string "Oak: Red, {PLAYER} is here.$"

AoL_Text_LabAftermathOak1::
	.string "Oak: I've been reading the files\n"
	.string "Red brought back from the Mansion.\p"
	.string "Giovanni's plans don't stop at\n"
	.string "Mewtwo.\p"
	.string "Team Rocket is moving its operations\n"
	.string "into Johto. Bases, money, men…\l"
	.string "all of it heading west.\p"
	.string "Whatever Giovanni is planning next,\n"
	.string "it starts there.$"

AoL_Text_LabAftermathRed1::
	.string "Red: …I lost.$"

AoL_Text_LabAftermathRed1b::
	.string "Red: Strength wasn't enough.\n"
	.string "…Find another way.$"

AoL_Text_LabAftermathOak2::
	.string "Oak: My old friend Prof. Elm in\n"
	.string "New Bark Town is expecting you.\p"
	.string "Johto starts at the Pokémon League\n"
	.string "Reception Gate, at the west end of\l"
	.string "Route 22, past Viridian.\p"
	.string "You'll need this to cross the\n"
	.string "border. I signed it this morning.$"

AoL_Text_ReceivedPassportFromOak::
	.string "{PLAYER} received a Passport\n"
	.string "from Prof. Oak!$"

AoL_Text_LabOakPassport2::
	.string "Oak: Show it at the south door and\n"
	.string "follow the coast.\p"
	.string "Elm will meet you when you reach\n"
	.string "New Bark Town.$"

AoL_Text_LabAftermathRed2::
	.string "Red: …Gold is in Johto.\n"
	.string "He knows you're coming.$"

AoL_Text_LabAftermathOak3::
	.string "Oak: He never says much.\p"
	.string "But he waited here all morning\n"
	.string "to see you off.\p"
	.string "Go whenever you're ready,\n"
	.string "{PLAYER}.\p"
	.string "Kanto will still be here when\n"
	.string "you get back.$"

@ Age of Legends: once you leave for Johto (FLAG_AOL_KANTO_NEW_ERA),
@ Blue leads Viridian Gym, Janine takes Fuchsia Gym from Koga (who joins the
@ Johto Elite Four) and Lance becomes Kanto's Champion. Each map's ON_TRANSITION picks who is there. Teams are design
@ candidates; Janine uses stand-in sprites until the author picks hers.
AoL_EventScript_KantoNewEraObjects::
	goto_if_set FLAG_AOL_KANTO_NEW_ERA, AoL_EventScript_KantoNewEraOn
	@ 27 Nov: Blue takes Viridian Gym (and Janine Fuchsia) the moment you beat him as Champion
	specialvar VAR_RESULT, FourRegions_IsKantoChampionDefeated
	goto_if_eq VAR_RESULT, TRUE, AoL_EventScript_KantoNewEraOn
	setflag FLAG_AOL_HIDE_VIRIDIAN_BLUE
	clearflag FLAG_AOL_HIDE_FUCHSIA_KOGA
	setflag FLAG_AOL_HIDE_FUCHSIA_JANINE
	clearflag FLAG_AOL_HIDE_CHAMP_BLUE
	setflag FLAG_AOL_HIDE_CHAMP_LANCE
	end

AoL_EventScript_KantoNewEraOn:
	clearflag FLAG_AOL_HIDE_VIRIDIAN_BLUE
	setflag FLAG_AOL_HIDE_FUCHSIA_KOGA
	clearflag FLAG_AOL_HIDE_FUCHSIA_JANINE
	setflag FLAG_AOL_HIDE_CHAMP_BLUE
	clearflag FLAG_AOL_HIDE_CHAMP_LANCE
	end

AoL_EventScript_BlueLeader::
	lock
	faceplayer
	goto_if_defeated TRAINER_JOHTO_AOL_K_BLUE_LEADER, AoL_EventScript_BlueLeaderAgain
	msgbox AoL_Text_BlueLeaderIntro, MSGBOX_DEFAULT
	call AoL_EventScript_BlueLeaderBattle
	msgbox AoL_Text_BlueLeaderAfter, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_BlueLeaderAgain:
	msgbox AoL_Text_BlueLeaderAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_BlueLeaderNo
	call AoL_EventScript_BlueLeaderBattle
	msgbox AoL_Text_BlueLeaderAfter, MSGBOX_DEFAULT
	release
	end

@ Test 152: Blue's Viridian battle is his rematch pool (six of everything he owns, Blastoise last). The old
@ set team's trainer flag still marks him as beaten.
AoL_EventScript_BlueLeaderBattle:
	@ test 152: Blue is the Viridian rematch, drawn from everything he owns at the rematch level
	cleartrainerflag TRAINER_JOHTO_AOL_RM_BLUE
	trainerbattle_no_intro TRAINER_JOHTO_AOL_RM_BLUE, AoL_Text_BlueLeaderDefeat
	settrainerflag TRAINER_JOHTO_AOL_K_BLUE_LEADER
	return

AoL_EventScript_BlueLeaderNo:
	msgbox AoL_Text_BlueLeaderNo, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_JanineLeader::
	lock
	faceplayer
	goto_if_defeated TRAINER_JOHTO_AOL_K_JANINE, AoL_EventScript_JanineAgain
	msgbox AoL_Text_JanineIntro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_AOL_RM_JANINE @ test 152: her rematch pool, every time
	trainerbattle_no_intro TRAINER_JOHTO_AOL_RM_JANINE, AoL_Text_JanineDefeat
	settrainerflag TRAINER_JOHTO_AOL_K_JANINE
	msgbox AoL_Text_JanineAfter, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_JanineAgain:
	msgbox AoL_Text_JanineAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_JanineNo
	cleartrainerflag TRAINER_JOHTO_AOL_RM_JANINE @ test 152: her rematch pool, every time
	trainerbattle_no_intro TRAINER_JOHTO_AOL_RM_JANINE, AoL_Text_JanineDefeat
	settrainerflag TRAINER_JOHTO_AOL_K_JANINE
	msgbox AoL_Text_JanineAfter, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_JanineNo:
	msgbox AoL_Text_JanineNo, MSGBOX_DEFAULT
	release
	end

@ Kanto's Champion room once Lance holds the title.
AoL_EventScript_ChampionLance::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	setflag FLAG_TEMP_2
	applymovement LOCALID_PLAYER, PokemonLeague_ChampionsRoom_Movement_PlayerEnter
	waitmovement 0
	delay 20
	msgbox AoL_Text_ChampionLanceIntro, MSGBOX_DEFAULT
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	savebgm MUS_VICTORY_GYM_LEADER
	aol_rematch_league 1, TRAINER_JOHTO_LANCE_1, TRAINER_JOHTO_AOL_RM_LANCE, AoL_Text_ChampionLanceDefeat @ test 152
	setflag FLAG_TEMP_4
	clearflag FLAG_TEMP_5
	setflag FLAG_DEFEATED_CHAMP
	msgbox AoL_Text_ChampionLanceAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, PokemonLeague_ChampionsRoom_Movement_PlayerExit
	waitmovement 0
	setvar VAR_TEMP_1, 1
	warp MAP_POKEMON_LEAGUE_HALL_OF_FAME, 5, 12
	waitstate
	releaseall
	end

AoL_Text_BlueLeaderIntro:
	.string "Blue: Well, look who it is. The\n"
	.string "new Champion.\p"
	.string "You took my title, so I took a\n"
	.string "Gym. Kanto needed a real Leader\l"
	.string "after Giovanni ran.\p"
	.string "Red could have had this place.\n"
	.string "He'd sooner wander off and say\l"
	.string "nothing to anyone. Typical.\p"
	.string "Viridian's mine now. And I've\n"
	.string "been training every single day.\p"
	.string "Let's see if the title's made\n"
	.string "you soft!$"

AoL_Text_BlueLeaderDefeat:
	.string "Tch! You're still the best,\n"
	.string "huh?$"

AoL_Text_BlueLeaderAfter:
	.string "Blue: Don't get comfy, Champion.\n"
	.string "I'll be right here, getting\l"
	.string "stronger.\p"
	.string "Come back any time you want\n"
	.string "another round.\p"
	.string "And if you see Red, tell him the\n"
	.string "Gym looks better with me in it.$"

AoL_Text_BlueLeaderAgain:
	.string "Blue: Back for another beating?\n"
	.string "…Mine or yours?\p"
	.string "Want to battle?$"

AoL_Text_BlueLeaderNo:
	.string "Blue: Chicken. Smell ya later!$"

AoL_Text_JanineIntro:
	.string "Janine: Hiyah! I'm Janine, Koga's\n"
	.string "daughter.\p"
	.string "Father joined Johto's Elite Four,\n"
	.string "so I'm Fuchsia's Gym Leader now!\p"
	.string "My poison is every bit as sharp\n"
	.string "as his. Prepare yourself!$"

AoL_Text_JanineDefeat:
	.string "Ugh… You're as strong as Father\n"
	.string "said!$"

AoL_Text_JanineAfter:
	.string "Janine: I'll keep training until\n"
	.string "even Father can't beat me!$"

AoL_Text_JanineAgain:
	.string "Janine: A rematch? My ninja\n"
	.string "techniques are even sharper now!\p"
	.string "Will you battle?$"

AoL_Text_JanineNo:
	.string "Janine: Then I'll keep sharpening\n"
	.string "them!$"

AoL_Text_ChampionLanceIntro:
	.string "Lance: Welcome back, {PLAYER}.\p"
	.string "When Blue left for his Gym, I took\n"
	.string "the Champion's seat.\p"
	.string "Kanto and Johto share this League.\n"
	.string "You hold Kanto's title already.\p"
	.string "Beat me, and Johto's is yours\n"
	.string "too. My dragons are ready!$"

AoL_Text_ChampionLanceDefeat:
	.string "That's it… I hate to admit it,\n"
	.string "but you're the best there is.$"

AoL_Text_ChampionLanceAfter:
	.string "Lance: Magnificent. Champion of\n"
	.string "Kanto, and now of Johto.\p"
	.string "The Hall of Fame is waiting.\n"
	.string "Come. This way.$"

@ Age of Legends: with Lance as Champion, Kanto's Elite Four
@ are HeartGold/SoulSilver's: Will, Koga, Bruno and Karen. Bruno keeps his
@ own room (2nd) and Koga takes Agatha's (3rd), so the order is Will, Bruno,
@ Koga, Karen. Teams are their Johto League ones, re-levelled (Lv 63-68).
AoL_EventScript_KantoE4Gfx_Loreleis::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_LORELEI
	goto_if_unset FLAG_AOL_KANTO_NEW_ERA, Common_EventScript_NopReturn
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_HG_WILL
	return

AoL_EventScript_KantoE4_WILL::
	goto_if_set FLAG_DEFEATED_LORELEI, AoL_EventScript_KantoE4_WILL_After
	msgbox AoL_Text_KantoE4_WILL_Intro, MSGBOX_DEFAULT
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	aol_rematch_league 1, TRAINER_JOHTO_WILL_1, TRAINER_JOHTO_AOL_RM_WILL, AoL_Text_KantoE4_WILL_Defeat @ test 152
	clearflag FLAG_TEMP_5
	setflag FLAG_DEFEATED_LORELEI
	call PokemonLeague_EventScript_OpenDoor
AoL_EventScript_KantoE4_WILL_After:
	msgbox AoL_Text_KantoE4_WILL_After, MSGBOX_DEFAULT
	release
	end

AoL_Text_KantoE4_WILL_Intro:
	.string "Will: Welcome back to the Pokémon\n"
	.string "League, {PLAYER}.\p"
	.string "I am Will. Lorelei went home to the Sevii\n"
	.string "Islands, so this room is mine.\p"
	.string "My Psychic-type Pokémon have trained\n"
	.string "all around the world. Begin!$"

AoL_Text_KantoE4_WILL_Defeat:
	.string "I… I can't believe it…$"

AoL_Text_KantoE4_WILL_After:
	.string "Will: Even I couldn't foresee\nthis. Go on to the next room.$"

AoL_EventScript_KantoE4Gfx_Brunos::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_BRUNO
	goto_if_unset FLAG_AOL_KANTO_NEW_ERA, Common_EventScript_NopReturn
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_BRUNO
	return

AoL_EventScript_KantoE4Trans_Brunos::
	call AoL_EventScript_KantoE4Gfx_Brunos
	end

AoL_EventScript_KantoE4_BRUNO::
	goto_if_set FLAG_DEFEATED_BRUNO, AoL_EventScript_KantoE4_BRUNO_After
	msgbox AoL_Text_KantoE4_BRUNO_Intro, MSGBOX_DEFAULT
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	aol_rematch_league 1, TRAINER_JOHTO_BRUNO_1, TRAINER_JOHTO_AOL_RM_BRUNO, AoL_Text_KantoE4_BRUNO_Defeat @ test 152
	clearflag FLAG_TEMP_5
	setflag FLAG_DEFEATED_BRUNO
	call PokemonLeague_EventScript_OpenDoor
AoL_EventScript_KantoE4_BRUNO_After:
	msgbox AoL_Text_KantoE4_BRUNO_After, MSGBOX_DEFAULT
	release
	end

AoL_Text_KantoE4_BRUNO_Intro:
	.string "Bruno: {PLAYER}! So you've come\nback!\p"
	.string "The faces here have changed, but\nmy training never stops.\p"
	.string "Hoo hah! Show me how much\nstronger you've become!$"

AoL_Text_KantoE4_BRUNO_Defeat:
	.string "Why?! How could I lose again?!$"

AoL_Text_KantoE4_BRUNO_After:
	.string "Bruno: My job here is done.\nGo face your next challenge!$"

AoL_EventScript_KantoE4Gfx_Agathas::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_AGATHA
	goto_if_unset FLAG_AOL_KANTO_NEW_ERA, Common_EventScript_NopReturn
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_KOGA
	return

AoL_EventScript_KantoE4Trans_Agathas::
	call AoL_EventScript_KantoE4Gfx_Agathas
	end

AoL_EventScript_KantoE4_KOGA::
	goto_if_set FLAG_DEFEATED_AGATHA, AoL_EventScript_KantoE4_KOGA_After
	msgbox AoL_Text_KantoE4_KOGA_Intro, MSGBOX_DEFAULT
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	aol_rematch_league 1, TRAINER_JOHTO_KOGA_1, TRAINER_JOHTO_AOL_RM_KOGA, AoL_Text_KantoE4_KOGA_Defeat @ test 152
	clearflag FLAG_TEMP_5
	setflag FLAG_DEFEATED_AGATHA
	call PokemonLeague_EventScript_OpenDoor
AoL_EventScript_KantoE4_KOGA_After:
	msgbox AoL_Text_KantoE4_KOGA_After, MSGBOX_DEFAULT
	release
	end

AoL_Text_KantoE4_KOGA_Intro:
	.string "Koga: Fwahahaha!\p"
	.string "So we meet again. I left my Gym to\nmy daughter Janine and took old\lAgatha's place.\p"
	.string "Poison, sleep, confusion…\nDespair before a true ninja!$"

AoL_Text_KantoE4_KOGA_Defeat:
	.string "Ah! You have proven your worth\nonce more!$"

AoL_Text_KantoE4_KOGA_After:
	.string "Koga: I must hone my skills further.\nGo on to the next room!$"

AoL_EventScript_KantoE4Gfx_Lances::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_LANCE
	goto_if_unset FLAG_AOL_KANTO_NEW_ERA, Common_EventScript_NopReturn
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_HG_KAREN
	return

AoL_EventScript_KantoE4Trans_Lances::
	call AoL_EventScript_KantoE4Gfx_Lances
	end

AoL_EventScript_KantoE4_KAREN::
	goto_if_set FLAG_DEFEATED_LANCE, AoL_EventScript_KantoE4_KAREN_After
	msgbox AoL_Text_KantoE4_KAREN_Intro, MSGBOX_DEFAULT
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	aol_rematch_league 1, TRAINER_JOHTO_KAREN_1, TRAINER_JOHTO_AOL_RM_KAREN, AoL_Text_KantoE4_KAREN_Defeat @ test 152
	clearflag FLAG_TEMP_5
	setflag FLAG_DEFEATED_LANCE
	call PokemonLeague_EventScript_OpenDoorLance
AoL_EventScript_KantoE4_KAREN_After:
	msgbox AoL_Text_KantoE4_KAREN_After, MSGBOX_DEFAULT
	release
	end

AoL_Text_KantoE4_KAREN_Intro:
	.string "Karen: So you're {PLAYER}, the one Lance\n"
	.string "keeps talking about.\p"
	.string "I am Karen. I took this room when Lance\n"
	.string "became Champion.\p"
	.string "I love Dark-type Pokémon. Think you can\n"
	.string "take them? Entertain me!$"

AoL_Text_KantoE4_KAREN_Defeat:
	.string "Well, aren't you good.\nI like that in a Trainer.$"

AoL_Text_KantoE4_KAREN_After:
	.string "Karen: Strong Pokémon, weak\nPokémon… That's only the selfish\lview of people.\p"
	.string "Go on. The Champion is waiting.$"


AoL_Text_KantoLeagueClosed::
	.string "A voice comes over the speaker.\p"
	.string "“The Elite Four is changing. The\n"
	.string "League is closed until it's done.\p"
	.string "Come back when you hold all\n"
	.string "eight Johto Badges!”$"

@ Sightings Reporter: no guardian trials. Once you have the 4th
@ Kanto badge and have rescued Mr. Fuji, the next time you step into Lavender
@ Town a shadow passes over and Red glides down on his Charizard in front of you (shadow first, no narration). He has
@ come to visit a grave in Pokemon Tower. He fits a Sightings Reporter to your
@ Pokedex: every roaming Pokemon's route is highlighted on its Pokedex Area page.
@ Test 137: Red lands on Charizard now, and says nothing about the birds; each bird gets loose
@ in its own Plate scene (Seafoam, the Power Plant, Cinnabar's volcano). If this
@ was missed (older saves), Red hands it over in Oak's lab after the League.
@ The bird lands two tiles ahead of you and Red steps off towards you, so it
@ works from any way into town.
@ Dialogue is a draft.
AoL_EventScript_RedSightingsSetup::
	setflag FLAG_AOL_HIDE_SIGHTINGS_RED
	goto_if_set FLAG_AOL_SIGHTINGS, Common_EventScript_NopReturn
	goto_if_unset FLAG_KANTO_BADGE04_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_RESCUED_MR_FUJI, Common_EventScript_NopReturn
	setvar VAR_TEMP_5, 1
	return

AoL_EventScript_RedSightings::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	delay 20
	@ the bird lands two tiles in front of you; Red then steps off it towards you
	getplayerxy VAR_0x8004, VAR_0x8005
	specialvar VAR_0x8006, GetPlayerFacingDirection
	call_if_eq VAR_0x8006, DIR_SOUTH, AoL_EventScript_SightingsFrontSouth
	call_if_eq VAR_0x8006, DIR_NORTH, AoL_EventScript_SightingsFrontNorth
	call_if_eq VAR_0x8006, DIR_WEST, AoL_EventScript_SightingsFrontWest
	call_if_eq VAR_0x8006, DIR_EAST, AoL_EventScript_SightingsFrontEast
	setobjectxyperm LOCALID_AOL_SIGHTINGS_BIRD, VAR_0x8004, VAR_0x8005
	setobjectxyperm LOCALID_AOL_SIGHTINGS_RED, VAR_0x8004, VAR_0x8005
	@ test 185: the new flight. CHARIZARD passes high over the town, wheels round, swoops down and lands there
	@ in a puff of dust; then it's the standing CHARIZARD with RED on it, and he steps off as before.
	copyvar VAR_TEMP_C, VAR_0x8004
	copyvar VAR_TEMP_D, VAR_0x8005
	copyvar VAR_TEMP_E, VAR_0x8006
	playmoncry SPECIES_CHARIZARD, CRY_MODE_ENCOUNTER
	aol_cameo_vars OBJ_EVENT_GFX_AOL_RED_CHARIZARD_FLY, LOCALID_CAMEO_RED, VAR_TEMP_C, VAR_TEMP_D, DIR_WEST, 7
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	aol_fly LOCALID_CAMEO_RED, 200, -84, -200, -70, 60
	delay 20
	aol_fly LOCALID_CAMEO_RED, -200, -76, 0, 16, 76, 1
	playse SE_M_DOUBLE_TEAM
	aol_cameo_burst LOCALID_CAMEO_RED, 8, 12, 7
	aol_cameo_out LOCALID_CAMEO_RED
	addobject LOCALID_AOL_SIGHTINGS_BIRD
	addobject LOCALID_AOL_SIGHTINGS_RED
	setobjectsubpriority LOCALID_AOL_SIGHTINGS_RED, MAP_LAVENDER_TOWN, 0
	waitmoncry
	delay 20
	copyvar VAR_0x8004, VAR_TEMP_C
	copyvar VAR_0x8005, VAR_TEMP_D
	copyvar VAR_0x8006, VAR_TEMP_E
	call_if_eq VAR_0x8006, DIR_SOUTH, AoL_EventScript_SightingsRedStepNorth
	call_if_eq VAR_0x8006, DIR_NORTH, AoL_EventScript_SightingsRedStepSouth
	call_if_eq VAR_0x8006, DIR_WEST, AoL_EventScript_SightingsRedStepEast
	call_if_eq VAR_0x8006, DIR_EAST, AoL_EventScript_SightingsRedStepWest
	resetobjectsubpriority LOCALID_AOL_SIGHTINGS_RED, MAP_LAVENDER_TOWN
	@ Pokemon Tower is in the town's north-east corner (door at x=18): Red turns
	@ east towards it when he is west of the tower, north when he is below it
	call_if_lt VAR_0x8004, 16, AoL_EventScript_SightingsRedLooksEast
	call_if_ge VAR_0x8004, 16, AoL_EventScript_SightingsRedLooksNorth
	msgbox AoL_Text_SightingsRed1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SIGHTINGS_RED, AoL_Movement_SightingsRedFacePlayer
	waitmovement 0
	msgbox AoL_Text_SightingsRed1b, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SIGHTINGS_RED, Common_Movement_WalkInPlaceFasterDown
	playse SE_SELECT
	waitmovement 0
	waitse
	call AoL_EventScript_GiveSightings
	msgbox AoL_Text_SightingsRed2, MSGBOX_DEFAULT
	closemessage
	setobjectsubpriority LOCALID_AOL_SIGHTINGS_RED, MAP_LAVENDER_TOWN, 0   @ he climbs back on in front of it, not behind
	call_if_eq VAR_0x8006, DIR_SOUTH, AoL_EventScript_SightingsRedStepSouth
	call_if_eq VAR_0x8006, DIR_NORTH, AoL_EventScript_SightingsRedStepNorth
	call_if_eq VAR_0x8006, DIR_WEST, AoL_EventScript_SightingsRedStepWest
	call_if_eq VAR_0x8006, DIR_EAST, AoL_EventScript_SightingsRedStepEast
	@ test 185: back on, and CHARIZARD lifts off and climbs away (the new flying sprite)
	playmoncry SPECIES_CHARIZARD, CRY_MODE_NORMAL
	removeobject LOCALID_AOL_SIGHTINGS_RED
	removeobject LOCALID_AOL_SIGHTINGS_BIRD
	aol_cameo_vars OBJ_EVENT_GFX_AOL_RED_CHARIZARD_FLY, LOCALID_CAMEO_RED, VAR_TEMP_C, VAR_TEMP_D, DIR_EAST, 5
	aol_fly LOCALID_CAMEO_RED, 0, 16, 0, -14, 30, 3
	aol_fly LOCALID_CAMEO_RED, 0, -14, 240, -104, 64, 2
	aol_cameo_out LOCALID_CAMEO_RED
	waitmoncry
	setvar VAR_TEMP_5, 0
	releaseall
	end

@ two tiles ahead of the player
AoL_EventScript_SightingsFrontSouth::
	addvar VAR_0x8005, 2
	return

AoL_EventScript_SightingsFrontNorth::
	subvar VAR_0x8005, 2
	return

AoL_EventScript_SightingsFrontWest::
	subvar VAR_0x8004, 2
	return

AoL_EventScript_SightingsFrontEast::
	addvar VAR_0x8004, 2
	return

AoL_EventScript_SightingsRedStepNorth::
	applymovement LOCALID_AOL_SIGHTINGS_RED, AoL_Movement_SightingsStepUp
	waitmovement 0
	return

AoL_EventScript_SightingsRedStepSouth::
	applymovement LOCALID_AOL_SIGHTINGS_RED, AoL_Movement_SightingsStepDown
	waitmovement 0
	return

AoL_EventScript_SightingsRedStepWest::
	applymovement LOCALID_AOL_SIGHTINGS_RED, AoL_Movement_SightingsStepLeft
	waitmovement 0
	return

AoL_EventScript_SightingsRedStepEast::
	applymovement LOCALID_AOL_SIGHTINGS_RED, AoL_Movement_SightingsStepRight
	waitmovement 0
	return

AoL_Movement_SightingsFlyDown:
	fly_down_slow
	step_end

AoL_Movement_SightingsFlyUp:
	fly_up
	step_end

AoL_Movement_SightingsStepUp:
	walk_up
	step_end

AoL_Movement_SightingsStepDown:
	walk_down
	step_end

AoL_Movement_SightingsStepLeft:
	walk_left
	step_end

AoL_Movement_SightingsStepRight:
	walk_right
	step_end

@ Shared with the Oak's lab fallback.
AoL_EventScript_GiveSightings::
	textcolor NPC_TEXT_COLOR_NEUTRAL
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message AoL_Text_SightingsReceived
	waitmessage
	waitfanfare
	msgbox AoL_Text_SightingsExplain, MSGBOX_DEFAULT
	textcolor NPC_TEXT_COLOR_MALE
	setflag FLAG_AOL_SIGHTINGS
	@ test 137: no birds are loose yet (each one's scene marks it seen when it flies off)
	return

AoL_Text_SightingsRed1::
	.string "Red: …An old friend rests here.$"

AoL_Text_SightingsRed1b::
	.string "Red: …You're {PLAYER}. From Pallet Town.\p"
	.string "Professor Oak told me about you.\n"
	.string "…I'm Red.\p"
	.string "Four Badges. …Good.\p"
	.string "Team Rocket held Mr. Fuji up in that\n"
	.string "Tower. …You got him out.\p"
	.string "I've been following them. Mt. Moon.\n"
	.string "The Game Corner. Now this.\p"
	.string "…They're after something big.\p"
	.string "There are rare Pokémon on the move all\n"
	.string "over Kanto. …This will help you find\l"
	.string "them.\p"
	.string "Your Pokédex. …Here.$"

AoL_EventScript_SightingsRedLooksEast:
	applymovement LOCALID_AOL_SIGHTINGS_RED, AoL_Movement_SightingsRedLooksRight
	waitmovement 0
	return

AoL_EventScript_SightingsRedLooksNorth:
	applymovement LOCALID_AOL_SIGHTINGS_RED, AoL_Movement_SightingsRedLooksUp
	waitmovement 0
	return

AoL_Movement_SightingsRedLooksRight:
	face_right
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	step_end

AoL_Movement_SightingsRedLooksUp:
	face_up
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	step_end

AoL_Movement_SightingsRedFacePlayer:
	face_player
	step_end

AoL_Text_SightingsReceived::
	.string "{PLAYER}'s Pokédex was fitted with\n"
	.string "the Sightings Reporter!$"

AoL_Text_SightingsExplain::
	.string "The Sightings Reporter tracks rare\n"
	.string "Pokémon that roam from route to\l"
	.string "route.\p"
	.string "Open a roaming Pokémon's Area page\n"
	.string "in the Pokédex to see the route\l"
	.string "where it was last sighted.$"

AoL_Text_SightingsRed2::
	.string "Red: …If you find one, be ready.\p"
	.string "And watch your back.\n"
	.string "…Team Rocket knows your name.$"

AoL_Text_SightingsLab::
	.string "Red holds out his hand for your\n"
	.string "Pokédex and clips something\l"
	.string "onto it.$"

AoL_EventScript_LabSightingsFallback::
	msgbox AoL_Text_SightingsLab, MSGBOX_DEFAULT
	call AoL_EventScript_GiveSightings
	return

@ ================================================================ test 108: no Sevii Islands
@ (design note)
@ use it or not". BLAINE's badge no longer sends BILL to the Cinnabar dock. On saves where BILL is already
@ waiting (outside, or in the POKéMON CENTER after you said no) and you've never reached ONE ISLAND, he's
@ sent home. Saves that have been to the islands are left as they are.
AoL_EventScript_CancelSeviiInvite::
	goto_if_ne VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 0, Common_EventScript_NopReturn
	goto_if_eq VAR_MAP_SCENE_CINNABAR_ISLAND, 1, AoL_EventScript_CancelSeviiInviteNow
	goto_if_eq VAR_MAP_SCENE_CINNABAR_ISLAND, 2, AoL_EventScript_CancelSeviiInviteNow
	return

AoL_EventScript_CancelSeviiInviteNow::
	setvar VAR_MAP_SCENE_CINNABAR_ISLAND, 0
	setvar VAR_MAP_SCENE_CINNABAR_ISLAND_2, 0
	setflag FLAG_HIDE_CINNABAR_BILL
	setflag FLAG_HIDE_CINNABAR_POKECENTER_BILL
	return

@ ================================================================ test 109: POKéNAV and POKéDEX
@ (design note)
@ can call you throughout the whole game calls you through the pokenav. on another note the only pokedex you
@ are given is by proffesor oak when he gives you your first start and his pokenav number too. all other
@ proffessors simply upgrade your pokedex for the new region, give you a starter and add themselves onto your
@ pokenav too." (The PokeNav's Match Call list has been off since 27 Nov, so "registered" is the message only.)

@ MOM, the first time you come downstairs on a new game.
AoL_EventScript_MomPokenavSetup::
	goto_if_set FLAG_SYS_POKENAV_GET, Common_EventScript_NopReturn
	goto_if_set FLAG_SYS_POKEMON_GET, Common_EventScript_NopReturn
	setvar VAR_TEMP_2, 1
	return

AoL_Text_MomRunningShoes::
	.string "Mom: And one more thing. A Trainer\n"
	.string "needs good shoes!\p"
	.string "I bought you these Running Shoes.\n"
	.string "You'll be across Kanto in no time.$"

AoL_Text_ReceivedRunningShoesFromMom::
	.string "{PLAYER} received the\n"
	.string "Running Shoes from Mom.$"

AoL_EventScript_MomGivesPokenav::
	lockall
	setvar VAR_TEMP_2, 2
	textcolor NPC_TEXT_COLOR_FEMALE
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox AoL_Text_MomWaitAMoment, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, AoL_Movement_PlayerToMomTable
	waitmovement 0
	msgbox AoL_Text_MomHereTakeThis, MSGBOX_DEFAULT
	textcolor NPC_TEXT_COLOR_NEUTRAL
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message AoL_Text_ReceivedPokenavFromMom
	waitmessage
	waitfanfare
	setflag FLAG_SYS_POKENAV_GET
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox AoL_Text_MomPutMyNumberIn, MSGBOX_DEFAULT
	call AoL_EventScript_RegisterMom
	@ Age of Legends test 121: MOM gives the RUNNING SHOES before you leave.
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox AoL_Text_MomRunningShoes, MSGBOX_DEFAULT
	textcolor NPC_TEXT_COLOR_NEUTRAL
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message AoL_Text_ReceivedRunningShoesFromMom
	waitmessage
	waitfanfare
	msgbox PewterCity_Text_SwitchedShoesWithRunningShoes
	special DisableMsgBoxWalkaway
	signmsg
	msgbox PewterCity_Text_ExplainRunningShoes
	normalmsg
	setflag FLAG_SYS_B_DASH
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox AoL_Text_MomOffYouGo, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

AoL_Movement_PlayerToMomTable:
	walk_down
	walk_down
	walk_left
	walk_in_place_faster_left
	step_end

AoL_EventScript_RegisterMom::
	textcolor NPC_TEXT_COLOR_NEUTRAL
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox AoL_Text_RegisteredMom, MSGBOX_DEFAULT
	waitfanfare
	return

@ OAK, straight after your first POKéMON (called from Oak's lab).
AoL_Text_OakTakeTheseBalls::
	.string "Oak: And you can't fill a Pokédex\n"
	.string "without these. Take them!$"

AoL_EventScript_OakDexAndNumber::
	textcolor NPC_TEXT_COLOR_MALE
	msgbox AoL_Text_OakTakeThisDex, MSGBOX_DEFAULT
	textcolor NPC_TEXT_COLOR_NEUTRAL
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message PalletTown_ProfessorOaksLab_Text_ReceivedPokedexFromOakAtStart
	waitmessage
	waitfanfare
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	setvar VAR_MAP_SCENE_POKEMON_CENTER_TEALA, 1
	textcolor NPC_TEXT_COLOR_MALE
	msgbox AoL_Text_OakTakeTheseBalls, MSGBOX_DEFAULT
	giveitem_msg PalletTown_ProfessorOaksLab_Text_ReceivedFivePokeBalls, ITEM_POKE_BALL, 5
	textcolor NPC_TEXT_COLOR_MALE
	msgbox AoL_Text_OakMyNumberToo, MSGBOX_DEFAULT
	textcolor NPC_TEXT_COLOR_NEUTRAL
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox AoL_Text_RegisteredOak, MSGBOX_DEFAULT
	waitfanfare
	textcolor NPC_TEXT_COLOR_MALE
	return

@ ELM, BIRCH and ROWAN: they upgrade the POKéDEX for their region and add their number.
@ VAR_0x8008 = FR_REGION_JOHTO / _HOENN / _SINNOH.
AoL_EventScript_ProfUpgradeDex::
	playfanfare MUS_OBTAIN_ITEM
	call_if_eq VAR_0x8008, FR_REGION_JOHTO, AoL_EventScript_DexUpgradedJohto
	call_if_eq VAR_0x8008, FR_REGION_HOENN, AoL_EventScript_DexUpgradedHoenn
	call_if_eq VAR_0x8008, FR_REGION_SINNOH, AoL_EventScript_DexUpgradedSinnoh
	waitmessage
	waitfanfare
	return

AoL_EventScript_DexUpgradedJohto::
	message AoL_Text_DexUpgradedJohto
	return

AoL_EventScript_DexUpgradedHoenn::
	message AoL_Text_DexUpgradedHoenn
	return

AoL_EventScript_DexUpgradedSinnoh::
	message AoL_Text_DexUpgradedSinnoh
	return

AoL_EventScript_RegisterProf::
	playfanfare MUS_REGISTER_MATCH_CALL
	call_if_eq VAR_0x8008, FR_REGION_JOHTO, AoL_EventScript_RegisteredElm
	call_if_eq VAR_0x8008, FR_REGION_HOENN, AoL_EventScript_RegisteredBirch
	call_if_eq VAR_0x8008, FR_REGION_SINNOH, AoL_EventScript_RegisteredRowan
	waitmessage
	waitfanfare
	return

AoL_EventScript_RegisteredElm::
	message AoL_Text_RegisteredElm
	return

AoL_EventScript_RegisteredBirch::
	message AoL_Text_RegisteredBirch
	setflag FLAG_ENABLE_PROF_BIRCH_MATCH_CALL
	setvar VAR_REGISTER_BIRCH_STATE, 2
	return

AoL_EventScript_RegisteredRowan::
	message AoL_Text_RegisteredRowan
	return

AoL_EventScript_ElmDexAndNumber::
	msgbox AoL_Text_ElmUpgrade, MSGBOX_DEFAULT
	setvar VAR_0x8008, FR_REGION_JOHTO
	call AoL_EventScript_ProfUpgradeDex
	msgbox AoL_Text_ElmNumber, MSGBOX_DEFAULT
	call AoL_EventScript_RegisterProf
	return

AoL_EventScript_BirchDexAndNumber::
	msgbox AoL_Text_BirchUpgrade, MSGBOX_DEFAULT
	setvar VAR_0x8008, FR_REGION_HOENN
	call AoL_EventScript_ProfUpgradeDex
	msgbox AoL_Text_BirchNumber, MSGBOX_DEFAULT
	call AoL_EventScript_RegisterProf
	return

AoL_EventScript_RowanDexAndNumber::
	msgbox AoL_Text_RowanUpgrade, MSGBOX_DEFAULT
	setvar VAR_0x8008, FR_REGION_SINNOH
	call AoL_EventScript_ProfUpgradeDex
	msgbox AoL_Text_RowanNumber, MSGBOX_DEFAULT
	call AoL_EventScript_RegisterProf
	return

AoL_Text_MomWaitAMoment::
	.string "Mom: {PLAYER}! Wait a moment!$"

AoL_Text_MomHereTakeThis::
	.string "Mom: So today's the day.\n"
	.string "Prof. Oak is waiting for you.\p"
	.string "Here, take this with you.\n"
	.string "It's a PokéNav!$"

AoL_Text_ReceivedPokenavFromMom::
	.string "{PLAYER} received the PokéNav\n"
	.string "from Mom!$"

AoL_Text_MomPutMyNumberIn::
	.string "Mom: It has a map, and it's a\n"
	.string "phone too.\p"
	.string "I've put my number in it, so I can\n"
	.string "call you wherever you are.$"

AoL_Text_RegisteredMom::
	.string "Registered Mom\n"
	.string "in the PokéNav.$"

AoL_Text_MomOffYouGo::
	.string "Mom: Now, off you go.\n"
	.string "Prof. Oak is right next door!$"

AoL_Text_OakTakeThisDex::
	.string "Oak: Oh, and {PLAYER}, take this.\p"
	.string "My invention, the Pokédex!\p"
	.string "It records every Pokémon you see\n"
	.string "or catch. A high-tech encyclopedia!$"

PalletTown_ProfessorOaksLab_Text_ReceivedPokedexFromOakAtStart::
	.string "{PLAYER} received the Pokédex\n"
	.string "from Prof. Oak.$"

AoL_Text_OakMyNumberToo::
	.string "Oak: And let me put my number in\n"
	.string "your PokéNav. Your mother told me\l"
	.string "she gave you one!$"

AoL_Text_RegisteredOak::
	.string "Registered Prof. Oak\n"
	.string "in the PokéNav.$"

AoL_Text_DexUpgradedJohto::
	.string "{PLAYER}'s Pokédex was upgraded\n"
	.string "with Johto's data!$"

AoL_Text_DexUpgradedHoenn::
	.string "{PLAYER}'s Pokédex was upgraded\n"
	.string "with Hoenn's data!$"

AoL_Text_DexUpgradedSinnoh::
	.string "{PLAYER}'s Pokédex was upgraded\n"
	.string "with Sinnoh's data!$"

AoL_Text_RegisteredElm::
	.string "Registered Prof. Elm\n"
	.string "in the PokéNav.$"

AoL_Text_RegisteredBirch::
	.string "Registered Prof. Birch\n"
	.string "in the PokéNav.$"

AoL_Text_RegisteredRowan::
	.string "Registered Prof. Rowan\n"
	.string "in the PokéNav.$"

AoL_Text_ElmUpgrade::
	.string "Prof. Elm: Oak's Pokédex!\n"
	.string "Let me add Johto's data to it.$"

AoL_Text_ElmNumber::
	.string "Prof. Elm: And here's my number\n"
	.string "for your PokéNav!$"

AoL_Text_BirchUpgrade::
	.string "Prof. Birch: Oh! That's Oak's\n"
	.string "Pokédex. Let me add Hoenn's data.$"

AoL_Text_BirchNumber::
	.string "Prof. Birch: And I'll put my number\n"
	.string "in your PokéNav. I want to hear how\l"
	.string "your Pokédex is coming along!$"

AoL_Text_RowanUpgrade::
	.string "Prof. Rowan: Your Pokédex.\n"
	.string "I will add Sinnoh's data to it.$"

AoL_Text_RowanNumber::
	.string "Prof. Rowan: And my number, for\n"
	.string "your PokéNav.$"

@ ===================================================================== GIOVANNI's cameos (test 121)
@ (design note)
@ Maybe make Giovani bump into you earlier in the story near a team rocket base an say hi to you acting as if hes
@ the sweet kind viridian gym leader out and about on travels." His pick: all four. Route 4 (right after JESSIE
@ and JAMES blast off with the PIXIE PLATE), the CELADON GAME CORNER, the VERMILION docks and outside SILPH CO.
@ His objects use FLAG_AOL_HIDE_SCOUTS (set on every map load) and only appear through addobject.

@ ROUTE 4: called from AoL_EventScript_AshMTMOON with the player at (36,7), ASH (36,6), PIKACHU (37,6), BROCK (37,8)
AoL_EventScript_GiovanniCameoRoute4::
	addobject LOCALID_AOL_GIOVANNI_R4
	setobjectxy LOCALID_AOL_GIOVANNI_R4, 44, 7
	applymovement LOCALID_AOL_GIOVANNI_R4, AoL_Movement_GioR4In
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	applymovement LOCALID_AOL_ASH_MTMOON, Common_Movement_FaceRight
	applymovement LOCALID_AOL_PIKACHU_KMTMOON, Common_Movement_FaceRight
	applymovement LOCALID_AOL_BROCK_MTMOON, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_GioR4, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_GIOVANNI_R4, AoL_Movement_GioR4Out
	waitmovement 0
	removeobject LOCALID_AOL_GIOVANNI_R4
	return

AoL_Movement_GioR4In:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

AoL_Movement_GioR4Out:
	face_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

AoL_Text_GioR4:
	.string "???: My, my. What was all that\n"
	.string "noise?\p"
	.string "I heard thunder on a clear day and\n"
	.string "came to see what was going on.\p"
	.string "Brock: Wait… you're Giovanni!\n"
	.string "The Viridian City Gym Leader!\p"
	.string "Giovanni: The very same. My Gym is\n"
	.string "closed while I see to some business\l"
	.string "out on the road.\p"
	.string "Is everyone all right?\p"
	.string "Ash: Team Rocket stole a Plate from\n"
	.string "the Clefairy in Mt. Moon!\p"
	.string "We beat them, but they got away\n"
	.string "with it!\p"
	.string "Giovanni: Team Rocket…\n"
	.string "… … …\p"
	.string "A dreadful bunch.\p"
	.string "And you two stood up to them?\n"
	.string "Remarkable. What are your names?\p"
	.string "Ash: I'm Ash, from Pallet Town!\n"
	.string "And this is {PLAYER}!\p"
	.string "Giovanni: Ash and {PLAYER}.\n"
	.string "I'll be sure to remember them.\p"
	.string "Leave Team Rocket to the grown-ups.\n"
	.string "I'll make sure the right people\l"
	.string "hear about this.\p"
	.string "When my Gym opens its doors again,\n"
	.string "I hope you'll both come and see me.\p"
	.string "Good day.$"

@ VERMILION docks: right after the S.S. ANNE sails (VermilionCity_EventScript_ExitSSAnne; you're at (23,32))
AoL_EventScript_GiovanniCameoVermilion::
	@ test 127: he walks in from off screen and back out the same way
	aol_walk_in LOCALID_AOL_GIOVANNI_VERMILION, 23, 31, DIR_SOUTH, 1
	msgbox AoL_Text_GioVermilion, MSGBOX_DEFAULT
	closemessage
	aol_crew_out LOCALID_AOL_GIOVANNI_VERMILION
	return

AoL_Text_GioVermilion:
	.string "Giovanni: Ah. We meet again.\n"
	.string "{PLAYER}, wasn't it?\p"
	.string "Seeing off the S.S. Anne? So was I.\n"
	.string "An old associate of mine sails with her\l"
	.string "tonight. Business.\p"
	.string "And Misty's Badge already.\n"
	.string "You're climbing quickly.\p"
	.string "Tell me, how is young Ash?\n"
	.string "Still getting in Team Rocket's way?\p"
	.string "… … …\p"
	.string "Ha ha. Do keep it up, both of you.\n"
	.string "I'll be watching your progress with\l"
	.string "great interest.$"

@ CELADON: walking out of the GAME CORNER (TEAM ROCKET's bank) as you get to its street. You're at (40,22).
AoL_EventScript_GiovanniCameoCeladon::
	goto_if_set FLAG_AOL_GIO_CELADON_SEEN, AoL_EventScript_GiovanniCameoEnd
	lockall
	setflag FLAG_AOL_GIO_CELADON_SEEN
	@ test 127: the GAME CORNER door opens and he steps out
	opendoor 34, 21
	waitdooranim
	addobject LOCALID_AOL_GIOVANNI_CELADON
	setobjectxy LOCALID_AOL_GIOVANNI_CELADON, 34, 21
	applymovement LOCALID_AOL_GIOVANNI_CELADON, AoL_Movement_GioCeladonStepOut
	waitmovement 0
	closedoor 34, 21
	waitdooranim
	applymovement LOCALID_AOL_GIOVANNI_CELADON, AoL_Movement_GioCeladonWalkOver
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_GioCeladon, MSGBOX_DEFAULT
	closemessage
	@ you step aside into the passage to let him by
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_PlayerStepAsideCeladon
	waitmovement 0
	applymovement LOCALID_AOL_GIOVANNI_CELADON, AoL_Movement_GioCeladonOut
	waitmovement 0
	removeobject LOCALID_AOL_GIOVANNI_CELADON
	releaseall
AoL_EventScript_GiovanniCameoEnd:
	end

AoL_Movement_GioCeladonStepOut:
	walk_down
	step_end

AoL_Movement_GioCeladonWalkOver:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

AoL_Movement_PlayerStepAsideCeladon:
	walk_right
	walk_up
	face_down
	step_end

AoL_Movement_GioCeladonOut:
	delay_16
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

AoL_Text_GioCeladon:
	.string "Giovanni: Oh! Pardon me. Ah…\n"
	.string "{PLAYER}. We keep running into\l"
	.string "each other.\p"
	.string "Don't look so surprised. Even a Gym\n"
	.string "Leader needs to unwind now and then.\p"
	.string "Though I'd steer clear of this place,\n"
	.string "if I were you.\p"
	.string "The machines are rigged. And the\n"
	.string "people who run it… are not the kind\l"
	.string "you want to owe money to.\p"
	.string "Ha ha. Run along now. And do give\n"
	.string "my regards to Ash.$"

@ SAFFRON: outside SILPH CO., chatting to the "security guard" (a ROCKET grunt) at the door. Before MR. FUJI is
@ rescued the guard stands in front of the door (33,31); after, he's dozing beside it (34,31). Triggers along row 32.
AoL_EventScript_GiovanniCameoSilph::
	goto_if_set FLAG_AOL_GIO_SILPH_SEEN, AoL_EventScript_GiovanniCameoSilphEnd
	goto_if_set FLAG_HIDE_SAFFRON_ROCKETS, AoL_EventScript_GiovanniCameoSilphEnd
	lockall
	setflag FLAG_AOL_GIO_SILPH_SEEN
	setvar VAR_TEMP_6, 1
	@ test 127: he's already there (SaffronCity_OnTransition), not added in front of you
	applymovement LOCALID_AOL_GIOVANNI_SILPH, Common_Movement_FaceLeft
	applymovement LOCALID_SAFFRON_DOOR_GUARD_GRUNT, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_GioSilph1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_GIOVANNI_SILPH, Common_Movement_FaceDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_AOL_GIOVANNI_SILPH, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_GioSilph2, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_AOL_GIOVANNI_SILPH, 50, 33, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_AOL_GIOVANNI_SILPH
	removeobject LOCALID_AOL_GIOVANNI_SILPH
	call_if_set FLAG_RESCUED_MR_FUJI, AoL_EventScript_GioSilphGuardDozes
	releaseall
AoL_EventScript_GiovanniCameoSilphEnd:
	end

@ test 127 (SaffronCity_OnTransition): GIOVANNI stands talking to the SILPH door guard until you've seen him
AoL_EventScript_GioSilphSetup::
	goto_if_set FLAG_HIDE_SAFFRON_ROCKETS, AoL_EventScript_GioSilphGone
	goto_if_set FLAG_RESCUED_MR_FUJI, Common_EventScript_NopReturn
	setobjectxyperm LOCALID_AOL_GIOVANNI_SILPH, 34, 31
	return
AoL_EventScript_GioSilphGone:
	setflag FLAG_AOL_GIO_SILPH_SEEN
	return

AoL_EventScript_GioSilphGuardDozes:
	applymovement LOCALID_SAFFRON_DOOR_GUARD_GRUNT, Common_Movement_FaceDown
	waitmovement 0
	return

AoL_Text_GioSilph1:
	.string "Giovanni: …and nobody goes in or\n"
	.string "out until the President signs.\l"
	.string "Is that understood?\p"
	.string "Guard: Yes, s… Er, yes, mister!$"

AoL_Text_GioSilph2:
	.string "Giovanni: …Hm? Ah, {PLAYER}.\n"
	.string "Fancy meeting you here.\p"
	.string "I was just asking this security\n"
	.string "guard what all the fuss is about.\p"
	.string "Some sort of… corporate inspection,\n"
	.string "it seems.\p"
	.string "Saffron isn't a safe place for\n"
	.string "children today.\p"
	.string "If I were you, I'd go home.$"
