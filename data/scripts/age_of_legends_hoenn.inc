@ Age of Legends, Hoenn.

@ Mt. Pyre visit.
@ Steven and Brendan are at the summit checking the empty orb altar. Steven sends
@ you to Seafloor Cavern; the Aqua grunt at its entrance stays put until this
@ scene is done (FLAG_AOL_PYRE_VISIT). Steven's quiet lines about the mountain
@ are light set-up for his funeral here later. Dialogue is a draft for the author.
@ VAR_TEMP_5 = 1 while the two are waiting (set in the summit's ON_TRANSITION).
AoL_EventScript_PyreVisitSetup::
	setflag FLAG_AOL_HIDE_PYRE_VISITORS
	@ test 163 (pacing fix 1C): STEVEN and BRENDAN now come up after ARCHIE takes the BLUE ORB (after Fortree,
	@ AoL_EventScript_PyreQuietBeat), so this after-Juan visit only plays on a save that missed that.
	goto_if_set FLAG_AOL_PYRE_VISIT, Common_EventScript_NopReturn
	goto_if_unset FLAG_HOENN_BADGE08_GET, Common_EventScript_NopReturn
	goto_if_set FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN, Common_EventScript_NopReturn
	goto_if_eq VAR_MT_PYRE_STATE, 0, Common_EventScript_NopReturn  @ Aqua's orb theft hasn't played yet
	clearflag FLAG_AOL_HIDE_PYRE_VISITORS
	setvar VAR_TEMP_5, 1
	return

AoL_EventScript_PyreVisit::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox AoL_Text_PyreSteven1, MSGBOX_DEFAULT
	msgbox AoL_Text_PyreBrendan1, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_AOL_PYRE_BRENDAN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_AOL_PYRE_BRENDAN, Common_Movement_FaceDown
	applymovement LOCALID_AOL_PYRE_STEVEN, Common_Movement_FaceDown
	waitmovement 0
	applymovement LOCALID_PLAYER, AoL_Movement_PyrePlayerApproach
	waitmovement 0
	call AoL_EventScript_PyreGreeting
	msgbox AoL_Text_PyreOrbs, MSGBOX_DEFAULT
	call_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, AoL_EventScript_PyreGroudonTaken
	msgbox AoL_Text_PyreSeafloor, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_PYRE_STEVEN, Common_Movement_FaceUp
	waitmovement 0
	delay 90
	msgbox AoL_Text_PyreStevenQuiet, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_PYRE_STEVEN, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_PyreGoodbye, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_AOL_PYRE_STEVEN
	removeobject LOCALID_AOL_PYRE_BRENDAN
	setflag FLAG_AOL_HIDE_PYRE_VISITORS
	setflag FLAG_AOL_PYRE_VISIT
	setvar VAR_TEMP_5, 0
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

@ Brendan has usually met you already, on Route 118 with his Latias (28 Nov), or in Johto.
AoL_EventScript_PyreGreeting::
	goto_if_set FLAG_AOL_BRENDAN_LATIAS_SEEN, AoL_EventScript_PyreMetLatias
	goto_if_ge VAR_AOL_JOHTO_STORY, 1, AoL_EventScript_PyreMetBefore
	goto AoL_EventScript_PyreFirstMeeting

AoL_EventScript_PyreMetLatias::
	msgbox AoL_Text_PyreMetLatias, MSGBOX_DEFAULT
	return

AoL_EventScript_PyreMetBefore::
	msgbox AoL_Text_PyreMetBefore, MSGBOX_DEFAULT
	return

AoL_EventScript_PyreFirstMeeting::
	msgbox AoL_Text_PyreFirstMeeting, MSGBOX_DEFAULT
	return

AoL_EventScript_PyreGroudonTaken::
	msgbox AoL_Text_PyreGroudonTaken, MSGBOX_DEFAULT
	return

AoL_Movement_PyrePlayerApproach:
	walk_up
	walk_up
	step_end

@ Juan, right after the Rain Badge and whenever you talk to him before the visit.
AoL_EventScript_JuanPyreHint::
	goto_if_set FLAG_AOL_PYRE_VISIT, Common_EventScript_NopReturn
	goto_if_set FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN, Common_EventScript_NopReturn
	msgbox AoL_Text_JuanPyreHint, MSGBOX_DEFAULT
	return

AoL_Text_PyreSteven1::
	.string "Steven: The Red Orb and the Blue\n"
	.string "Orb rested on this altar for\l"
	.string "longer than Hoenn has had a name.\p"
	.string "And now it is bare.$"

AoL_Text_PyreBrendan1::
	.string "Brendan: Magma took one and Aqua took\n"
	.string "the other.\p"
	.string "Those two can't share a boat ride.\n"
	.string "Giovanni is making them cooperate.$"

AoL_Text_PyreMetBefore::
	.string "Brendan: {PLAYER}! You made it\n"
	.string "to Hoenn!\p"
	.string "Steven: And with eight Badges,\n"
	.string "I hear. Juan passed on my message.\l"
	.string "Thank you for coming.$"

AoL_Text_PyreMetLatias::
	.string "Brendan: {PLAYER}! Good to see\n"
	.string "you again. On foot, this time.\p"
	.string "Steven: And with eight Badges,\n"
	.string "I hear. Juan passed on my message.\l"
	.string "Thank you for coming.$"

AoL_Text_PyreFirstMeeting::
	.string "Steven: Good to see you again, {PLAYER}.\n"
	.string "This is Brendan.\p"
	.string "Brendan: So you're the one Steven keeps\n"
	.string "talking about!\p"
	.string "Steven: Juan passed on my message,\n"
	.string "then. Thank you for coming.$"

AoL_Text_PyreOrbs::
	.string "Steven: The Orbs can calm the\n"
	.string "Pokémon of land and sea.\p"
	.string "In the wrong hands, they can\n"
	.string "command them.\p"
	.string "Brendan: And Maxie's already used his.\n"
	.string "We all heard about Mt. Chimney.\p"
	.string "This is Giovanni's plan, not theirs.$"

AoL_Text_PyreGroudonTaken::
	.string "Steven: Maxie already holds\n"
	.string "Groudon. We were too late for it.$"

AoL_Text_PyreSeafloor::
	.string "Steven: Kyogre is next.\p"
	.string "Team Aqua's submarine was seen\n"
	.string "diving off Route 128, towards the\l"
	.string "Seafloor Cavern.\p"
	.string "{PLAYER}, you hold the Rain Badge.\n"
	.string "You can follow them down.\p"
	.string "Brendan: We'll warn Wallace and\n"
	.string "get Sootopolis ready.$"

AoL_Text_PyreStevenQuiet::
	.string "Steven: My family has a stone\n"
	.string "here. I came often as a boy.\p"
	.string "It is the one place in Hoenn\n"
	.string "where nobody is in a hurry.\p"
	.string "When this is over, I would like\n"
	.string "to come back with flowers\l"
	.string "instead of questions.$"

AoL_Text_PyreGoodbye::
	.string "Brendan: You can get sentimental\n"
	.string "later, Steven. Come on.\p"
	.string "{PLAYER}, good luck down there!$"

AoL_Text_JuanPyreHint::
	.string "Juan: Ah, one more thing.\p"
	.string "Steven came through Sootopolis\n"
	.string "with young Brendan.\p"
	.string "He asked that the Trainer who\n"
	.string "earns my Badge meet him at the\l"
	.string "summit of Mt. Pyre.\p"
	.string "It sounded urgent.$"

AoL_Text_SeafloorGruntPyre::
	.string "Our Boss is busy down there, and\n"
	.string "I'm not moving for anybody.\p"
	.string "A Rain Badge? So what?\p"
	.string "Go and bother those two old Champions\n"
	.string "snooping around Mt. Pyre instead!$"

@ ---------------------------------------------------------------------------
@ Phone calls: every call in the story should plainly be a
@ phone call. Use these three steps for any new call:
@	call AoL_EventScript_PhoneRing     (ring, "!" over the player, ring again)
@	pokenavcall <text>                 (the game's phone window, not a normal box)
@	call AoL_EventScript_PhoneHangUp   (hang-up click)
@ Start the text with the caller ("PHONE: PROF. OAK") and end it with "Click!".
AoL_EventScript_PhoneRing::
	playse SE_POKENAV_CALL
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	waitse
	playse SE_POKENAV_CALL
	waitse
	delay 10
	return

AoL_EventScript_PhoneHangUp::
	waitmessage
	playse SE_POKENAV_HANG_UP
	waitse
	delay 20
	return

@ Oak rings about Rowan once you have beaten Steven and left Meteor Falls
@ altogether, whether you walk out, Fly or use an Escape Rope.
@ This is the nudge to go and sail for Sinnoh. It is started from C
@ (FourRegions_GetPendingStoryScript, checked wherever map ON_FRAME scenes are),
@ so it works on any map. The same call plays as you board for Sinnoh if it
@ somehow hasn't happened by then.
AoL_EventScript_OakCallAfterSteven::
	lockall
	delay 30
	call AoL_EventScript_OakCallsAboutRowan
	releaseall
	end

AoL_EventScript_OakCallsAboutRowan::
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_OakCallsAboutRowan
	call AoL_EventScript_PhoneHangUp
	setflag FLAG_AOL_OAK_CALLED_SINNOH
	return

AoL_Text_OakCallsAboutRowan::
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "Phone: Prof. Oak\p"
	.string "Oak: {PLAYER}! It's Oak.\n"
	.string "Can you hear me?\p"
	.string "Steven tells me you're ready\n"
	.string "for Sinnoh.\p"
	.string "My old colleague Prof. Rowan will\n"
	.string "be waiting for you at the dock in\l"
	.string "Sandgem Town.\p"
	.string "Take the ferry from Slateport\n"
	.string "whenever you're ready.\p"
	.string "He can seem stern, but there is\n"
	.string "no finer researcher. Listen to him.\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

@ ---- World Champion epilogue ----
AoL_EventScript_OakCallChampion::
	lockall
	delay 30
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_OakCallChampion
	call AoL_EventScript_PhoneHangUp
	setflag FLAG_AOL_OAK_CALLED_CHAMPION
	clearflag FLAG_HIDE_OAK_IN_HIS_LAB
	releaseall
	end

AoL_Text_OakCallChampion::
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "Phone: Prof. Oak\p"
	.string "Oak: {PLAYER}! You're awake at\n"
	.string "last! Our World Champion!\p"
	.string "Come over to my Lab, would you?\n"
	.string "I have something to tell you.\p"
	.string "Click!$"

AoL_EventScript_OakChampionLab::
	lockall
	setflag FLAG_AOL_OAK_CHAMPION_TALK
	setflag FLAG_AOL_OAK_CALLED_CHAMPION
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 5, AoL_EventScript_FuneralStepRight
	call_if_eq VAR_0x8004, 7, AoL_EventScript_FuneralStepLeft
	applymovement LOCALID_PLAYER, AoL_Movement_OakChampionWalk
	waitmovement 0
	applymovement LOCALID_OAKS_LAB_PROF_OAK, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_OAKS_LAB_PROF_OAK, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_OakChampionLab, MSGBOX_DEFAULT
	releaseall
	end

AoL_Movement_OakChampionWalk:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

AoL_Text_OakChampionLab::
	.string "Oak: {PLAYER}! The first World\n"
	.string "Champion, standing in my Lab!\p"
	.string "You left this town with one Pokémon\n"
	.string "and a Pokédex. Look at you now.\p"
	.string "Congratulations. Truly.\p"
	.string "Now, about that Pokédex. Catch\n"
	.string "every Pokémon there is to catch and\l"
	.string "bring it to me complete.\p"
	.string "I have a gift set aside for the\n"
	.string "Trainer who manages it.\p"
	.string "One more thing. After the tournament\n"
	.string "Red went back into the mountains to\l"
	.string "train. Mt. Silver, as always.\p"
	.string "If you ever want a rematch, take\n"
	.string "the west door of the League gate\l"
	.string "on Route 22. He will be at the top.$"

@ Talking to OAK once you are WORLD CHAMPION: the SHINY CHARM for a complete POKéDEX.
AoL_EventScript_OakDexReward::
	goto_if_set FLAG_AOL_SHINY_CHARM_GIVEN, AoL_EventScript_OakDexRewardDone
	specialvar VAR_RESULT, AoL_HasAllCatchableMons
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_OakDexRewardNotYet
AoL_EventScript_OakDexRewardGive::
	msgbox AoL_Text_OakDexComplete, MSGBOX_DEFAULT
	giveitem ITEM_SHINY_CHARM
	setflag FLAG_AOL_SHINY_CHARM_GIVEN
	setflag FLAG_DEXNAV_GET
	msgbox AoL_Text_OakShinyCharm, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_OakDexRewardNotYet::
	msgbox AoL_Text_OakDexNotYet, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_OakDexRewardDone::
	msgbox AoL_Text_OakDexDone, MSGBOX_DEFAULT
	release
	end

AoL_Text_OakDexNotYet::
	.string "Oak: How is the Pokédex coming\n"
	.string "along, Champion?\p"
	.string "Catch them all and my gift is\n"
	.string "yours. Keep at it!$"

AoL_Text_OakDexComplete::
	.string "Oak: Let me see that Pokédex…\p"
	.string "… … …\p"
	.string "Every last one! {PLAYER}, this is\n"
	.string "the work of a lifetime, and you\l"
	.string "have done it!\p"
	.string "Congratulations! As promised,\n"
	.string "this is for you.$"

AoL_Text_OakShinyCharm::
	.string "Oak: That is a Shiny Charm. Carry\n"
	.string "it and you are ten times more likely\l"
	.string "to meet a Shiny Pokémon.\p"
	.string "And take this DexNav too. It will\n"
	.string "help you track down the rare ones.\p"
	.string "There is always more to find!$"

AoL_Text_OakDexDone::
	.string "Oak: A complete Pokédex and a World\n"
	.string "Champion. I could not be prouder.$"

@ ---- Oak sends you to Hoenn: Birch is meant to meet the boat ----
AoL_EventScript_OakCallHoenn::
	lockall
	delay 30
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_OakCallHoenn
	call AoL_EventScript_PhoneHangUp
	setflag FLAG_AOL_OAK_CALLED_HOENN
	releaseall
	end

AoL_Text_OakCallHoenn::
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "Phone: Prof. Oak\p"
	.string "Oak: {PLAYER}! The Johto League too!\n"
	.string "Splendid work!\p"
	.string "Brendan and Steven could use you in\n"
	.string "Hoenn. The ferries at Vermilion and\l"
	.string "Olivine sail there whenever you are\l"
	.string "ready.\p"
	.string "My friend Prof. Birch will pick you\n"
	.string "up from the dock. He's very\l"
	.string "reliable. You can't miss him!\p"
	.string "Click!$"
