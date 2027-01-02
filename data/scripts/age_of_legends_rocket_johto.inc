@ Age of Legends: Johto Rocket arc (master script J02).
@ Lake of Rage -> Mahogany hideout (tag battle with Gold) -> Radio Tower takeover.
@ Maps are edited by tools/four_regions/rocket_johto.py.

@ ---------------------------------------------------------------- Lake of Rage
AoL_EventScript_LakeGold::
	lock
	faceplayer
	@ Test 137: the second Suicune rises out of the
	@ fouled lake, purifies it and races off to roam Johto. No Rocket involved.
	msgbox AoL_Text_LakeGoldLook, MSGBOX_DEFAULT
	closemessage
	call_if_unset FLAG_AOL_SUICUNE_ROAMING, AoL_EventScript_LakeSuicune
	call_if_unset FLAG_AOL_MAHOGANY_DONE, AoL_EventScript_LakeGoldTip
	call_if_set FLAG_AOL_MAHOGANY_DONE, AoL_EventScript_LakeGoldAfter   @ test 225: saves that did the hideout before the lake
	closemessage
	setflag FLAG_AOL_MAHOGANY_TIP
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_AOL_HIDE_LAKE_GOLD
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

AoL_EventScript_LakeGoldTip:
	msgbox AoL_Text_LakeGold, MSGBOX_DEFAULT
	return

AoL_EventScript_LakeGoldAfter:
	msgbox AoL_Text_LakeGoldAfter, MSGBOX_DEFAULT
	return

@ test 225
AoL_Text_LakeGoldAfter:
	.string "Gold: Did you see that?\n"
	.string "Another Suicune!\p"
	.string "Rocket's signal fouled this whole\n"
	.string "lake. It came to clean the water.\p"
	.string "The transmitter's scrap now, so it\n"
	.string "should stay clean this time.\p"
	.string "I'm off to watch the Radio Tower.\n"
	.string "Come find me when you're ready.$"

AoL_Text_LakeGoldLook:
	.string "Gold: {PLAYER}. Look at the water.$"

AoL_Text_LakeGold:
	.string "Gold: Did you see that?\n"
	.string "Another Suicune!\p"
	.string "Rocket's signal has fouled this whole\n"
	.string "lake. It came to clean the water.\p"
	.string "Red Gyarados. Gold Magikarp.\n"
	.string "The lake's full of them again.\p"
	.string "I caught my own red Gyarados here\n"
	.string "years ago, back when Team Rocket first\l"
	.string "tested their signal.\p"
	.string "It forces Pokémon to evolve.\n"
	.string "And now it's running again.\p"
	.string "So that's what the dish on Sprout Tower\n"
	.string "was for. They want it all over Johto.\p"
	.string "Mine traced the signal the same way, to\n"
	.string "Mahogany. The souvenir shop, of all\l"
	.string "places.\p"
	.string "Meet me there.$"

@ ---------------------------------------------------------------- Mahogany shop
AoL_EventScript_MahoganyShopState::
	setflag FLAG_AOL_HIDE_SHOP_GOLD
	goto_if_unset FLAG_AOL_MAHOGANY_TIP, AoL_EventScript_RocketJohtoEnd
	goto_if_set FLAG_AOL_MAHOGANY_DONE, AoL_EventScript_RocketJohtoEnd
	clearflag FLAG_AOL_HIDE_SHOP_GOLD
AoL_EventScript_RocketJohtoEnd:
	end

AoL_EventScript_ShopGold::
	msgbox AoL_Text_ShopGold, MSGBOX_NPC
	end

AoL_Text_ShopGold:
	.string "Gold: The stairs are right there\n"
	.string "behind the counter. Subtle.\p"
	.string "The transmitter is on the lowest\n"
	.string "floor. I'll cover your back all\l"
	.string "the way down. Go.$"

@ ---------------------------------------------------------------- Hideout B3F
AoL_EventScript_HideoutFinale::
	lockall
	goto_if_set FLAG_AOL_MAHOGANY_DONE, AoL_EventScript_HideoutFinaleSkip
	setvar VAR_TEMP_1, 1
	@ test 127: everyone comes in from off screen. GOLD catches up from behind
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_HideoutUp1
	waitmovement 0
	aol_crew_in LOCALID_AOL_HIDEOUT_GOLD, side=DIR_SOUTH, flags=5
	msgbox AoL_Text_HideoutGold1, MSGBOX_DEFAULT
	closemessage
	@ Petrel
	aol_crew_in LOCALID_AOL_HIDEOUT_PETREL, side=DIR_EAST, flags=1
	call AoL_EventScript_HideoutPetrelHello
	closemessage
	trainerbattle_no_intro TRAINER_JOHTO_AOL_PETREL_HIDEOUT, AoL_Text_HideoutPetrelDefeat
	msgbox AoL_Text_HideoutPetrel2, MSGBOX_DEFAULT
	closemessage
	aol_crew_out LOCALID_AOL_HIDEOUT_PETREL
	@ Ariana and a grunt
	aol_crew_in LOCALID_AOL_HIDEOUT_ARIANA, LOCALID_AOL_HIDEOUT_GRUNT, side=DIR_EAST, flags=1
	msgbox AoL_Text_HideoutAriana1, MSGBOX_DEFAULT
	msgbox AoL_Text_HideoutGold2, MSGBOX_DEFAULT
	closemessage
	special AoL_HealBetweenBattles
	setfollowernpc LOCALID_AOL_HIDEOUT_GOLD, FNPC_ALL_LAND, 0, PARTNER_AOL_GOLD
	trainerbattle_two_trainers_sn TRAINER_JOHTO_AOL_ARIANA_HIDEOUT, AoL_Text_HideoutArianaDefeat, TRAINER_JOHTO_AOL_GRUNT_HIDEOUT, AoL_Text_HideoutGruntDefeat
	destroyfollowernpc
	msgbox AoL_Text_HideoutAriana2, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_AOL_HIDEOUT_ARIANA
	removeobject LOCALID_AOL_HIDEOUT_GRUNT
	getplayerxy VAR_0x8004, VAR_0x8005
	addvar VAR_0x8005, 1
	addobject LOCALID_AOL_HIDEOUT_GOLD
	setobjectxy LOCALID_AOL_HIDEOUT_GOLD, VAR_0x8004, VAR_0x8005
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	applymovement LOCALID_AOL_HIDEOUT_GOLD, Common_Movement_FaceUp
	waitmovement 0
	fadescreenswapbuffers FADE_FROM_BLACK
	playse SE_BANG
	waitse
	msgbox AoL_Text_HideoutGold3, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_AOL_MAHOGANY_DONE
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_AOL_HIDEOUT_GOLD
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

AoL_EventScript_HideoutFinaleSkip:
	setvar VAR_TEMP_1, 1
	releaseall
	end

AoL_Movement_HideoutUp1:
	walk_up
	step_end

AoL_Movement_HideoutUp2:
	walk_up
	walk_up
	step_end

AoL_Text_HideoutGold1:
	.string "Gold: That hum… the transmitter's\n"
	.string "in this room.\p"
	.string "Heads up. We've got company.$"

@ Test 122: you've met PETREL at the WHIRL ISLANDS by now (unless you came here first)
AoL_EventScript_HideoutPetrelHello:
	goto_if_set FLAG_AOL_WHIRL_DONE, AoL_EventScript_HideoutPetrelHelloAgain
	msgbox AoL_Text_HideoutPetrel1, MSGBOX_DEFAULT
	return
AoL_EventScript_HideoutPetrelHelloAgain:
	msgbox AoL_Text_HideoutPetrel1Again, MSGBOX_DEFAULT
	return

AoL_Text_HideoutPetrel1Again:
	.string "Petrel: You again?! First the Whirl\n"
	.string "Islands, and now my hideout!\p"
	.string "And you brought the retired\n"
	.string "Champion along this time.\p"
	.string "The Boss isn't taking visitors.\n"
	.string "But I do a very good impression of\l"
	.string "him. Ahem.\p"
	.string "“Get out of my hideout.”$"

AoL_Text_HideoutPetrel1:
	.string "Petrel: Well, well. You!\n"
	.string "The brat from the Game Corner!\p"
	.string "And this time you've brought the\n"
	.string "retired Champion along.\p"
	.string "The Boss isn't taking visitors.\n"
	.string "But I do a very good impression of him.\l"
	.string "Ahem.\p"
	.string "“Get out of my hideout.”$"

AoL_Text_HideoutPetrelDefeat:
	.string "OK, OK. My battling impression\n"
	.string "needs work.$"

AoL_Text_HideoutPetrel2:
	.string "Petrel: You're too late anyway.\n"
	.string "The test is over. It worked.\p"
	.string "Ariana! They're all yours!$"

AoL_Text_HideoutAriana1:
	.string "Ariana: You.\n"
	.string "Silph Co. wasn't enough for you?\p"
	.string "Two children against all of Team Rocket.\n"
	.string "How brave.\p"
	.string "I don't do fair fights. You, grunt.\n"
	.string "With me.$"

AoL_Text_HideoutGold2:
	.string "Gold: Two on two, then. Here,\n"
	.string "{PLAYER}. Patch your team up.\p"
	.string "Your Pokémon were healed!\p"
	.string "Gold: I've got your left side.\n"
	.string "Let's go!$"

AoL_Text_HideoutArianaDefeat:
	.string "Tch. So the stories about you\n"
	.string "weren't exaggerated.$"

AoL_Text_HideoutGruntDefeat:
	.string "I didn't sign up for Champions!$"

AoL_Text_HideoutAriana2:
	.string "Ariana: Smash the machine if it\n"
	.string "makes you feel better.\p"
	.string "The data already left for\n"
	.string "Goldenrod. A bigger antenna is\l"
	.string "waiting for it.\p"
	.string "We're done here.$"

AoL_Text_HideoutGold3:
	.string "Gold's Typhlosion tore the\n"
	.string "transmitter apart!\p"
	.string "Gold: That's the lake safe. But\n"
	.string "you heard her. Goldenrod.\p"
	.string "Sprout Tower was only their first try.\n"
	.string "The biggest antenna in Johto is the\l"
	.string "Radio Tower.\p"
	.string "Get Pryce's Badge while you're in\n"
	.string "town. You'll need the strength.\p"
	.string "I'll watch the tower. Come find\n"
	.string "me when you're ready.$"

@ ---------------------------------------------------------------- Radio Tower state
AoL_EventScript_RadioTowerState::
	setflag FLAG_AOL_HIDE_RADIO_ROCKETS
	setflag FLAG_AOL_HIDE_RADIO_FAKE
	setflag FLAG_AOL_HIDE_RADIO_DIRECTOR
	setflag FLAG_AOL_HIDE_RADIO_GOLD_1F
	goto_if_ge VAR_AOL_SILVER, 4, AoL_EventScript_RadioTowerStateDone
	goto_if_ne VAR_AOL_SILVER, 3, AoL_EventScript_RocketJohtoEnd
	clearflag FLAG_AOL_HIDE_RADIO_ROCKETS
	goto_if_set FLAG_AOL_RADIO_FAKE_DIRECTOR, AoL_EventScript_RocketJohtoEnd
	clearflag FLAG_AOL_HIDE_RADIO_FAKE
	end

AoL_EventScript_RadioTowerStateDone:
	clearflag FLAG_AOL_HIDE_RADIO_DIRECTOR
	goto_if_set FLAG_AOL_GOLD_EXHIBITION_DONE, AoL_EventScript_RocketJohtoEnd
	clearflag FLAG_AOL_HIDE_RADIO_GOLD_1F
	end

@ Test 122: JESSIE and JAMES (and MEOWTH) guard the DIRECTOR (AoL_EventScript_UG_JJ, coord events
@ on VAR_TEMP_2 0).
AoL_EventScript_UndergroundStorageState::
	setflag FLAG_AOL_HIDE_UNDERGROUND_DIRECTOR
	setflag FLAG_AOL_HIDE_UG_JJ
	setvar VAR_TEMP_2, 1
	goto_if_ne VAR_AOL_SILVER, 3, AoL_EventScript_RocketJohtoEnd
	goto_if_unset FLAG_AOL_RADIO_FAKE_DIRECTOR, AoL_EventScript_RocketJohtoEnd
	goto_if_set FLAG_AOL_RADIO_CARD_KEY, AoL_EventScript_RocketJohtoEnd
	clearflag FLAG_AOL_HIDE_UNDERGROUND_DIRECTOR
	goto_if_set FLAG_AOL_UG_JJ_DONE, AoL_EventScript_RocketJohtoEnd
	clearflag FLAG_AOL_HIDE_UG_JJ
	setvar VAR_TEMP_2, 0
	end

@ ---------------------------------------------------------------- 3F shutter
AoL_EventScript_RadioShutterLoad::
	goto_if_set FLAG_AOL_RADIO_SHUTTER_OPEN, AoL_EventScript_RadioShutterLoadOpen
	setmetatile 25, 8, 0x3D5, TRUE
	setmetatile 26, 8, 0x3D6, TRUE
	setmetatile 27, 8, 0x3D6, TRUE
	setmetatile 28, 8, 0x3D6, TRUE
	setmetatile 29, 8, 0x3D6, TRUE
	setmetatile 30, 8, 0x3D6, TRUE
	setmetatile 31, 8, 0x3D7, TRUE
	setmetatile 25, 9, 0x3DD, TRUE
	setmetatile 26, 9, 0x3DE, TRUE
	setmetatile 27, 9, 0x3DE, TRUE
	setmetatile 28, 9, 0x3DE, TRUE
	setmetatile 29, 9, 0x3DE, TRUE
	setmetatile 30, 9, 0x3DE, TRUE
	setmetatile 31, 9, 0x3DF, TRUE
	end

AoL_EventScript_RadioShutterLoadOpen:
	call AoL_EventScript_RadioShutterSetOpen
	end

AoL_EventScript_RadioShutterSetOpen:
	setmetatile 25, 8, 0x335, FALSE
	setmetatile 26, 8, 0x334, FALSE
	setmetatile 27, 8, 0x334, FALSE
	setmetatile 28, 8, 0x334, FALSE
	setmetatile 29, 8, 0x334, FALSE
	setmetatile 30, 8, 0x334, FALSE
	setmetatile 31, 8, 0x334, FALSE
	setmetatile 25, 9, 0x335, FALSE
	setmetatile 26, 9, 0x334, FALSE
	setmetatile 27, 9, 0x334, FALSE
	setmetatile 28, 9, 0x334, FALSE
	setmetatile 29, 9, 0x334, FALSE
	setmetatile 30, 9, 0x334, FALSE
	setmetatile 31, 9, 0x334, FALSE
	return

AoL_EventScript_RadioShutter::
	lockall
	goto_if_set FLAG_AOL_RADIO_SHUTTER_OPEN, AoL_EventScript_RadioShutterDone
	goto_if_unset FLAG_AOL_RADIO_CARD_KEY, AoL_EventScript_RadioShutterLocked
	playse SE_PIN
	msgbox AoL_Text_RadioShutterOpen, MSGBOX_DEFAULT
	closemessage
	call AoL_EventScript_RadioShutterSetOpen
	special DrawWholeMapView
	playse SE_UNLOCK
	waitse
	setflag FLAG_AOL_RADIO_SHUTTER_OPEN
AoL_EventScript_RadioShutterDone:
	releaseall
	end

AoL_EventScript_RadioShutterLocked:
	msgbox AoL_Text_RadioShutterLocked, MSGBOX_DEFAULT
	releaseall
	end

AoL_Text_RadioShutterOpen:
	.string "{PLAYER} slid the Card Key through\n"
	.string "the slot.\p"
	.string "The shutter rolled up!$"

AoL_Text_RadioShutterLocked:
	.string "A steel shutter blocks the way.\n"
	.string "There's a slot for a Card Key.$"

@ ---------------------------------------------------------------- tower grunts
AoL_EventScript_RadioGrunt1::
	trainerbattle_single TRAINER_JOHTO_AOL_GRUNT_RADIO_1, AoL_Text_RadioGrunt1Intro, AoL_Text_RadioGrunt1Defeat
	msgbox AoL_Text_RadioGrunt1After, MSGBOX_AUTOCLOSE
	end

AoL_EventScript_RadioGrunt2::
	trainerbattle_single TRAINER_JOHTO_AOL_GRUNT_RADIO_2, AoL_Text_RadioGrunt2Intro, AoL_Text_RadioGrunt2Defeat
	msgbox AoL_Text_RadioGrunt2After, MSGBOX_AUTOCLOSE
	end

AoL_EventScript_RadioGrunt3::
	trainerbattle_single TRAINER_JOHTO_AOL_GRUNT_RADIO_3, AoL_Text_RadioGrunt3Intro, AoL_Text_RadioGrunt3Defeat
	msgbox AoL_Text_RadioGrunt3After, MSGBOX_AUTOCLOSE
	end

AoL_EventScript_RadioProton::
	trainerbattle_single TRAINER_JOHTO_AOL_PROTON_RADIO, AoL_Text_RadioProtonIntro, AoL_Text_RadioProtonDefeat
	call AoL_EventScript_ProtonTakesFist  @ test 163: the Fist Plate you carry for Kiyo
	msgbox AoL_Text_RadioProtonAfter, MSGBOX_AUTOCLOSE
	end

AoL_Text_RadioGrunt1Intro:
	.string "This floor is closed for a\n"
	.string "special Team Rocket broadcast!$"

AoL_Text_RadioGrunt1Defeat:
	.string "We interrupt this program…$"

AoL_Text_RadioGrunt1After:
	.string "The Director's up on 5F. He's been\n"
	.string "very… cooperative. Heh.$"

AoL_Text_RadioGrunt2Intro:
	.string "Do you know how long I waited to\n"
	.string "wear this uniform again?$"

AoL_Text_RadioGrunt2Defeat:
	.string "All that planning, for this?$"

AoL_Text_RadioGrunt2After:
	.string "The Boss is watching. Don't let him down.$"

AoL_Text_RadioGrunt3Intro:
	.string "Nobody gets past the shutter\n"
	.string "without a Card Key. And nobody\l"
	.string "gets past me!$"

AoL_Text_RadioGrunt3Defeat:
	.string "Fine. But you still don't have\n"
	.string "the key!$"

AoL_Text_RadioGrunt3After:
	.string "Only the Director carries a Card\n"
	.string "Key. Good luck asking him.$"

AoL_Text_RadioProtonIntro:
	.string "Proton: You. The brat from the\n"
	.string "Slowpoke Well.\p"
	.string "I told you I'd remember your\n"
	.string "face. This time I won't hold back.$"

AoL_Text_RadioProtonDefeat:
	.string "Again?! How do you keep getting\n"
	.string "stronger?!$"

AoL_Text_RadioProtonAfter:
	.string "Proton: Go on up. Ariana and\n"
	.string "Archer are nothing like me.$"

@ ---------------------------------------------------------------- 5F office
@ Test 122: the fake DIRECTOR is MEOWTH (age_of_legends_johto_t122.inc)
AoL_EventScript_RadioFakeDirector::
	goto AoL_EventScript_RJ_MeowthDirector

AoL_EventScript_RadioDirector::
	lock
	faceplayer
	goto_if_set FLAG_AOL_RADIO_DIRECTOR_REWARD, AoL_EventScript_RadioDirectorAgain
	msgbox AoL_Text_RadioDirectorThanks, MSGBOX_DEFAULT
	giveitem ITEM_MASTER_BALL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_AOL_RADIO_DIRECTOR_REWARD
	release
	end

AoL_EventScript_RadioDirectorAgain:
	msgbox AoL_Text_RadioDirectorAgain, MSGBOX_DEFAULT
	release
	end

AoL_Text_RadioDirectorThanks:
	.string "Director: {PLAYER}! The tower is\n"
	.string "ours again, thanks to you.\p"
	.string "Team Rocket left this behind in\n"
	.string "my office. I can't think of anyone\l"
	.string "who has earned it more.$"

AoL_Text_RadioDirectorAgain:
	.string "Director: We're back on the air.\n"
	.string "All of Johto is listening, and\l"
	.string "this time it's only music.$"

@ ---------------------------------------------------------------- Underground warehouse
AoL_EventScript_UndergroundDirector::
	lock
	faceplayer
	msgbox AoL_Text_UndergroundDirector1, MSGBOX_DEFAULT
	giveitem ITEM_CARD_KEY
	setflag FLAG_AOL_RADIO_CARD_KEY
	msgbox AoL_Text_UndergroundDirector2, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

AoL_Text_UndergroundDirector1:
	.string "Director: Oh, thank goodness!\p"
	.string "Those three dragged me down here,\n"
	.string "and that talking Meowth put on my\l"
	.string "suit and took my chair!\p"
	.string "They're turning my antenna into a\n"
	.string "weapon. Please, take my Card Key.$"

AoL_Text_UndergroundDirector2:
	.string "Director: It opens the shutter on\n"
	.string "3F. Their leader is in the studio\l"
	.string "at the very top.\p"
	.string "I'll find my own way back. Hurry!$"

@ ---------------------------------------------------------------- lobby exhibition
AoL_EventScript_RadioGoldExhibition::
	lock
	faceplayer
	goto_if_set FLAG_AOL_GOLD_EXHIBITION_DONE, AoL_EventScript_RadioGoldExhibitionDone
	msgbox AoL_Text_GoldExhibitionAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_RadioGoldExhibitionNo
	msgbox AoL_Text_GoldExhibitionStart, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_JOHTO_AOL_GOLD_EXHIBITION, AoL_Text_GoldExhibitionDefeat
	msgbox AoL_Text_GoldExhibitionAfter, MSGBOX_DEFAULT
	giveitem ITEM_EXPERT_BELT
	setflag FLAG_AOL_GOLD_EXHIBITION_DONE
	release
	end

AoL_EventScript_RadioGoldExhibitionDone:
	msgbox AoL_Text_GoldExhibitionDone, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_RadioGoldExhibitionNo:
	msgbox AoL_Text_GoldExhibitionNo, MSGBOX_DEFAULT
	release
	end

AoL_Text_GoldExhibitionAsk:
	.string "Gold: Nice work up there.\p"
	.string "The station wants to celebrate\n"
	.string "with an exhibition match, live\l"
	.string "on air. Retired Champion against\l"
	.string "the Trainer who saved the tower.\p"
	.string "No holding back. You in?$"

AoL_Text_GoldExhibitionStart:
	.string "Gold: All of Johto's listening.\n"
	.string "Let's give them a show!$"

AoL_Text_GoldExhibitionDefeat:
	.string "Ha! I haven't lost like that\n"
	.string "since Red.$"

AoL_Text_GoldExhibitionAfter:
	.string "Gold: That's the best battle I've\n"
	.string "had in years.\p"
	.string "Take this. You've earned it.$"

AoL_Text_GoldExhibitionDone:
	.string "Gold: They're replaying our match\n"
	.string "all over Johto. Not bad, huh?$"

AoL_Text_GoldExhibitionNo:
	.string "Gold: No rush. I'll be around.$"

@ ---------------------------------------------------------------- 5F studio: Ariana
AoL_Text_RadioAriana1::
	.string "Ariana: You again. You do make a\n"
	.string "habit of ruining things.\p"
	.string "No partner this time. Let's see\n"
	.string "how you manage alone.$"

AoL_Text_RadioArianaDefeat::
	.string "…Alone, and still this strong.$"

AoL_Text_RadioAriana2::
	.string "Ariana: Archer! The child is\n"
	.string "your problem now.$"

AoL_Text_RadioSilverHeal::
	.string "Silver tossed you a Full Restore\n"
	.string "for each of your Pokémon.\p"
	.string "Your Pokémon were healed!$"

@ ---------------------------------------------------------------- J03: Ruins of Alph
@ Fires the first time you enter the research lab after the Radio Tower. VAR_AOL_SILVER 4 -> 5.
AoL_EventScript_AlphFluteStolen::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_HideoutUp2
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_AOL_ALPH_SCIENTIST, AoL_Movement_AlphScientist
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox AoL_Text_AlphScientist1, MSGBOX_DEFAULT
	closemessage
	addobject LOCALID_AOL_ALPH_GOLD
	playse SE_EXIT
	applymovement LOCALID_AOL_ALPH_GOLD, AoL_Movement_HideoutUp1
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_AlphGold1, MSGBOX_DEFAULT
	msgbox AoL_Text_AlphScientist2, MSGBOX_DEFAULT
	msgbox AoL_Text_AlphGold2, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_AOL_ALPH_GOLD
	fadescreenswapbuffers FADE_FROM_BLACK
	setvar VAR_AOL_SILVER, 5
	releaseall
	end

AoL_Movement_AlphScientist:
	walk_fast_down
	walk_fast_down
	face_right
	step_end

AoL_Text_AlphScientist1:
	.string "You! Did you see them outside?\n"
	.string "Men in black, with a red “R”!\p"
	.string "We dug a flute out of the deepest\n"
	.string "chamber last week. Blue stone,\l"
	.string "older than the ruins themselves.\p"
	.string "They walked in, took it, and\n"
	.string "photographed every carving on\l"
	.string "our walls. Then they were gone!$"

AoL_Text_AlphGold1:
	.string "Gold: Too late again.\p"
	.string "First a signal that bends Pokémon\n"
	.string "to their will. Now a flute.\l"
	.string "What did the carvings show?$"

AoL_Text_AlphScientist2:
	.string "The guardians of Johto.\p"
	.string "Three birds that answer to a\n"
	.string "silver lord of the sea. Three\l"
	.string "beasts that answer to a rainbow\l"
	.string "lord of the sky.\p"
	.string "And far to the south, three\n"
	.string "greater ones. Land, sea and the\l"
	.string "sky above them both.\p"
	.string "We call the relic the Azure\n"
	.string "Flute. Nobody knows what it\l"
	.string "calls.$"

AoL_Text_AlphGold2:
	.string "Gold: Giovanni wants Pokémon no one can\n"
	.string "stand against.\p"
	.string "Not the birds. Not the beasts.\n"
	.string "They're guardians, and he's never cared\l"
	.string "about guardians.\p"
	.string "He wants the ones above them.\n"
	.string "The three in the south.\l"
	.string "And whatever that flute calls.\p"
	.string "I'll get word to the Sages at the Bell\n"
	.string "Tower and the Whirl Islands, just in\l"
	.string "case.\p"
	.string "You stay on Rocket. And that flute…\n"
	.string "find out what it calls before Giovanni\l"
	.string "plays it.$"

@ ---------------------------------------------------------------- Mew sightings
@ Kanto Route 1 (night), Ilex Forest, Petalburg Woods, Mt. Coronet below Spear Pillar. Each plays once.

@ Test 121: no Route 1 sighting (Mew is locked away by Team Rocket in Kanto).
@ The first sighting is now Route 29, the first route out of NEW BARK, any time of day.
AoL_EventScript_MewSighting_ROUTE29::
	lockall
	setvar VAR_TEMP_B, 1
	goto_if_set FLAG_AOL_MEW_SEEN_ROUTE29, AoL_EventScript_MewSightingSkip
	aol_walk_in LOCALID_AOL_MEW_ROUTE29, 52, 25, 0, 4  @ test 127: darts in from off screen
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	waitmoncry
	delay 30
	aol_crew_out LOCALID_AOL_MEW_ROUTE29, flags=4  @ ...and back out the way it came
	setflag FLAG_AOL_MEW_SEEN_ROUTE29
	goto AoL_EventScript_MewSightingEnd

AoL_EventScript_MewSighting_ILEX::
	lockall
	setvar VAR_TEMP_B, 1
	goto_if_set FLAG_AOL_MEW_SEEN_ILEX, AoL_EventScript_MewSightingSkip
	aol_walk_in LOCALID_AOL_MEW_ILEX, 23, 16, 0, 4  @ test 127: darts in from off screen
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	waitmoncry
	delay 30
	aol_crew_out LOCALID_AOL_MEW_ILEX, flags=4  @ ...and back out the way it came
	setflag FLAG_AOL_MEW_SEEN_ILEX
	goto AoL_EventScript_MewSightingEnd

AoL_EventScript_MewSighting_PETALBURG::
	lockall
	setvar VAR_TEMP_B, 1
	goto_if_set FLAG_AOL_MEW_SEEN_PETALBURG, AoL_EventScript_MewSightingSkip
	aol_walk_in LOCALID_AOL_MEW_PETALBURG, 18, 34, 0, 4  @ test 127: darts in from off screen
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	waitmoncry
	delay 30
	aol_crew_out LOCALID_AOL_MEW_PETALBURG, flags=4  @ ...and back out the way it came
	setflag FLAG_AOL_MEW_SEEN_PETALBURG
	goto AoL_EventScript_MewSightingEnd

AoL_EventScript_MewSighting_CORONET::
	lockall
	setvar VAR_TEMP_B, 1
	@ 28 Nov: on the way to the final war, Red is here and asks Mew for help instead
	goto_if_eq VAR_AOL_WAR, 1, AoL_EventScript_MewSighting_CORONET_War
	goto_if_ne VAR_AOL_WAR, 0, AoL_EventScript_MewSighting_CORONET_After
	goto AoL_EventScript_MewSighting_CORONET_Plain

AoL_EventScript_MewSighting_CORONET_War:
	@ Chapter 4 notes s8: no RED and MEW here on the way up any more; you climb on your own
	goto AoL_EventScript_MewSightingSkip

AoL_EventScript_MewSighting_CORONET_After:
	goto_if_unset FLAG_AOL_WAR_OVER, AoL_EventScript_MewSightingSkip
AoL_EventScript_MewSighting_CORONET_Plain:
	goto_if_set FLAG_AOL_MEW_SEEN_CORONET, AoL_EventScript_MewSightingSkip
	aol_walk_in LOCALID_AOL_MEW_CORONET, 6, 14, 0, 4  @ test 127: darts in from off screen
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	waitmoncry
	delay 30
	aol_crew_out LOCALID_AOL_MEW_CORONET, flags=4  @ ...and back out the way it came
	setflag FLAG_AOL_MEW_SEEN_CORONET
	goto AoL_EventScript_MewSightingEnd

@ 27 Nov: no closing text box; you have just watched Mew appear and flee.
AoL_EventScript_MewSightingEnd:
	delay 20
	releaseall
	end

AoL_EventScript_MewSightingSkip:
	releaseall
	end

