@ ================================================================ test 108: League homecomings
@ the author: no credits after the regional Leagues (only after the World Tournament).
@ "have kanto and johto take you home to pallet town. have hoen take you to professor birchs lab for him
@ to congratulate you (oak and you mom both call to congratulate you too), and sinnoh takes you to
@ proffesor rowans lab for him to congratulate you (again oak and your mom call to congratulate you)".
@ GameClear sets VAR_AOL_POST_LEAGUE (1 BIRCH, 2 ROWAN) the first time each League is won, and the Hall of
@ Fame warps you to (6,11) in that lab (src/four_regions.c FourRegions_WarpAfterLeague). Dialogue is mine.
@ Sinnoh: MOM rings first, then OAK, so OAK's war call outside follows on from his ("It's OAK again").

@ ---------------------------------------------------------------- Hoenn: BIRCH's lab, Littleroot
AoL_EventScript_BirchLabSetup::
	setflag FLAG_AOL_HIDE_LAB_BIRCH
	goto_if_ne VAR_AOL_POST_LEAGUE, 1, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_LAB_BIRCH
	return

AoL_EventScript_BirchLabLeague::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	applymovement LOCALID_PLAYER, AoL_Movement_LabPlayerToProf
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_AOL_LAB_BIRCH, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_LabBirchLeague1, MSGBOX_DEFAULT
	closemessage
	delay 20
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_LeagueOakHoenn
	call AoL_EventScript_PhoneHangUp
	delay 30
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_LeagueMomHoenn
	call AoL_EventScript_PhoneHangUp
	textcolor NPC_TEXT_COLOR_MALE
	msgbox AoL_Text_LabBirchLeague2, MSGBOX_DEFAULT
	closemessage
	@ BIRCH stays at his desk until you leave (he's back out in the field after that)
	setflag FLAG_AOL_BIRCH_LEAGUE_DONE
	setvar VAR_AOL_POST_LEAGUE, 0
	releaseall
	end

@ from the door (6,11) up to the desk (6,4). (The professor at (6,3) is too far up to be loaded when you
@ arrive, so you walk to him rather than him to you.)
AoL_Movement_LabPlayerToProf:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

AoL_EventScript_LabBirchTalk::
	msgbox AoL_Text_LabBirchLeague2, MSGBOX_NPC
	end

@ ---------------------------------------------------------------- Sinnoh: ROWAN's lab, Sandgem
@ Test 186: the war starts here. "after the league you end up in rowans lab about to say
@ goodbye to head back on the boat to kanto to head home. Rowans congratulating you at the lab when he receives a
@ call from Steven warning about the upcoming events about to happen at spear pillar." Then the cutaways
@ (age_of_legends_t181.inc: Gold and Ho-Oh, Red and Mew) and back here, where Rowan sends you (AoL_EventScript_CutHome).
AoL_EventScript_RowanLabLeague::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 30
	applymovement LOCALID_PLAYER, AoL_Movement_LabPlayerToProf
	waitmovement 0
	applymovement LOCALID_SANDGEM_LAB_ROWAN, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_LabRowanLeague1, MSGBOX_DEFAULT
	closemessage
	delay 20
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_LeagueMomSinnoh
	call AoL_EventScript_PhoneHangUp
	@ test 188: Oak's call came here too (three calls in a row with Steven's). He congratulates you in Pallet after
	@ the war instead (AoL_Text_OakTip2).
	textcolor NPC_TEXT_COLOR_MALE
	delay 20
	msgbox AoL_Text_RowanWar1, MSGBOX_DEFAULT
	closemessage
	delay 30
	@ and then his own phone rings
	playse SE_POKENAV_CALL
	applymovement LOCALID_SANDGEM_LAB_ROWAN, Common_Movement_ExclamationMark
	waitmovement 0
	waitse
	playse SE_POKENAV_CALL
	waitse
	msgbox AoL_Text_RowanWar2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SANDGEM_LAB_ROWAN, Common_Movement_FaceUp
	waitmovement 0
	delay 20
	msgbox AoL_Text_RowanWar3, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_SANDGEM_LAB_ROWAN, Common_Movement_FaceDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	@ Steven, on the speaker
	pokenavcall AoL_Text_StevenWarning
	call AoL_EventScript_PhoneHangUp
	textcolor NPC_TEXT_COLOR_MALE
	delay 40
	msgbox AoL_Text_RowanWar4, MSGBOX_DEFAULT
	closemessage
	delay 30
	@ the cutaways; they come back here (VAR_AOL_CUTAWAY 4)
	msgbox AoL_Text_CutMeanwhileLake, MSGBOX_DEFAULT
	closemessage
	setvar VAR_AOL_POST_LEAGUE, 0
	setvar VAR_AOL_CUTAWAY, 1
	warp MAP_LAKE_OF_RAGE, 30, 42
	waitstate
	releaseall
	end

@ ---------------------------------------------------------------- text
AoL_Text_LabBirchLeague1:
	.string "Prof. Birch: There's the new\n"
	.string "Champion of Hoenn!\p"
	.string "I only just got back from Ever\n"
	.string "Grande myself. Ran the whole way!\p"
	.string "When I met you at the dock, you'd\n"
	.string "only just set foot in Hoenn.\p"
	.string "And look at you now. Every Gym,\n"
	.string "the open sea, and the League.\p"
	.string "Hoenn owes you a great deal,\n"
	.string "{PLAYER}. Congratulations!$"

AoL_Text_LabBirchLeague2:
	.string "Prof. Birch: Ha! Everybody wants a\n"
	.string "word with the Champion today.\p"
	.string "Oh, and Steven asked after you.\n"
	.string "He's training in Meteor Falls and\l"
	.string "wants a battle with the Champion.\p"
	.string "Well, my fieldwork won't do itself.\n"
	.string "Rest up, {PLAYER}. You've earned it!$"

AoL_Text_LeagueOakHoenn:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "Phone: Prof. Oak\p"
	.string "Oak: {PLAYER}! Birch rang me the\n"
	.string "moment you left the Hall of Fame!\p"
	.string "Kanto, Johto, and now Hoenn.\n"
	.string "Three regions' Champion!\p"
	.string "When you left Pallet Town with your\n"
	.string "first Pokémon, I hoped… but this!\p"
	.string "Ho ho! Congratulations, {PLAYER}.\n"
	.string "I'm very proud of you.\p"
	.string "Click!$"

AoL_Text_LeagueMomHoenn:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "Phone: Mom\p"
	.string "Mom: {PLAYER}! Prof. Oak just\n"
	.string "told me the news!\p"
	.string "The Champion of Hoenn!\n"
	.string "That's my {PLAYER}!\p"
	.string "I've told the whole street.\n"
	.string "Twice!\p"
	.string "Make sure you're eating properly,\n"
	.string "okay? Love you!\p"
	.string "Click!$"

AoL_Text_LabRowanLeague1:
	.string "Prof. Rowan: … … …\p"
	.string "So. The Champion of Sinnoh returns\n"
	.string "to where it began in this region.\p"
	.string "When Oak first told me about you,\n"
	.string "I expected one more hopeful.\p"
	.string "I was wrong. I am rarely wrong.\p"
	.string "Well done, {PLAYER}.\n"
	.string "Well done indeed.$"

AoL_Text_RowanWar1:
	.string "Prof. Rowan: Your mother is right. Four\n"
	.string "regions, and you have barely seen your\l"
	.string "own front door.\p"
	.string "The ferry for Kanto leaves on the\n"
	.string "evening tide. You will be home in Pallet\l"
	.string "Town by morning.\p"
	.string "Before you go… Lucas talks about\n"
	.string "nothing but you. You have given this old\l"
	.string "man's research more than you know.\p"
	.string "Thank you, {PLAYER}.\p"
	.string "Now. Off with you, before I say\n"
	.string "something sentimental.$"
AoL_Text_RowanWar2:
	.string "Prof. Rowan: Hm? Now mine.\p"
	.string "…Steven Stone? He was Champion of\n"
	.string "Hoenn, once.\p"
	.string "Excuse me a moment, {PLAYER}.$"
AoL_Text_RowanWar3:
	.string "Prof. Rowan: Rowan speaking.\p"
	.string "… … …\p"
	.string "Slow down, man. Where are you?\p"
	.string "… … … Mt. Coronet?\p"
	.string "… … … All four of them? Together?\p"
	.string "…{PLAYER} is standing right in front of\n"
	.string "me.\p"
	.string "I am putting you on the speaker. Say all\n"
	.string "of that again.$"
AoL_Text_StevenWarning:
	.string "Steven: {PLAYER}? Good. Listen\n"
	.string "carefully. I don't have long.\p"
	.string "Brendan and I followed what's left\n"
	.string "of Magma and Aqua across the sea.\l"
	.string "They led us here, to Sinnoh.\p"
	.string "They aren't alone. Rocket and\n"
	.string "Galactic are with them.\p"
	.string "All four teams are climbing Mt.\n"
	.string "Coronet together, and Giovanni is\l"
	.string "at the head of them.\p"
	.string "He has all eighteen Plates. He has\n"
	.string "the three relics Galactic secured.\p"
	.string "Cynthia has read the oldest\n"
	.string "records in Celestic Town. Bring the\l"
	.string "Plates and the relics together at\l"
	.string "Spear Pillar, and they call the one\l"
	.string "who made this world.\p"
	.string "That is what he has wanted from the\n"
	.string "start. Not the birds. Not the\l"
	.string "beasts. The Pokémon above all of\l"
	.string "them.\p"
	.string "Every legendary Pokémon in the\n"
	.string "four regions has gone quiet. They\l"
	.string "can feel it coming.\p"
	.string "Their grunts are raiding the cities\n"
	.string "to keep the Champions and Gym\l"
	.string "Leaders tied down. Cynthia is\l"
	.string "holding Sinnoh together as best\l"
	.string "she can.\p"
	.string "Brendan and Lucas are with me.\n"
	.string "We're going up now. We'll hold them\l"
	.string "for as long as we're able.\p"
	.string "But we can't finish this alone.\n"
	.string "You've beaten every one of them,\l"
	.string "{PLAYER}.\p"
	.string "Come to Spear Pillar. The very top\n"
	.string "of Mt. Coronet.\p"
	.string "…And {PLAYER}. If I'm not there when\n"
	.string "you arrive…\p"
	.string "…look after Brendan for me.\p"
	.string "Click!$"
AoL_Text_RowanWar4:
	.string "Prof. Rowan: … … …\p"
	.string "Spear Pillar.\p"
	.string "I have studied the legends of this\n"
	.string "region all my life, {PLAYER}.\p"
	.string "I hoped never to see this one put to\n"
	.string "the test.$"
AoL_Text_RowanWar5:
	.string "Prof. Rowan: The ferry will have to wait,\n"
	.string "{PLAYER}. I am sorry.\p"
	.string "You have earned your rest ten times\n"
	.string "over, and I am sending you up a mountain\l"
	.string "instead.\p"
	.string "Mt. Coronet stands in the middle of\n"
	.string "Sinnoh. Climb through it, all the way to\l"
	.string "the top. That is Spear Pillar.\p"
	.string "Lucas went without a word to me. That\n"
	.string "boy…\p"
	.string "Your Pokémon have only just come\n"
	.string "through the Pokémon League. Let my\l"
	.string "aides see to them before you go.$"
AoL_Text_RowanWar6:
	.string "Prof. Rowan: There. They are ready. So\n"
	.string "are you.\p"
	.string "Go, {PLAYER}. Stop them.\p"
	.string "And then go home.$"
AoL_Text_WarOldSaveCall:
	.string "… … … … … … … … … … … Beep!\p"
	.string "Phone: Prof. Rowan\p"
	.string "Prof. Rowan: {PLAYER}! Steven Stone\n"
	.string "has just rung me from Mt. Coronet.\p"
	.string "Rocket, Galactic, Magma and Aqua\n"
	.string "are climbing it together, and\l"
	.string "Giovanni leads them.\p"
	.string "He has the eighteen Plates and the\n"
	.string "three relics. At Spear Pillar they\l"
	.string "will call the one who made this\l"
	.string "world.\p"
	.string "Steven, Brendan and Lucas have\n"
	.string "gone up after them.\p"
	.string "Get to Spear Pillar, {PLAYER}. The\n"
	.string "very top of Mt. Coronet. Hurry!\p"
	.string "Click!$"

AoL_Text_LabRowanLeague2:
	.string "Prof. Rowan: Hmph. Oak never could\n"
	.string "wait his turn.\p"
	.string "Go on. Get some air, {PLAYER}.\n"
	.string "You have earned it.$"

AoL_Text_LeagueMomSinnoh:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "Phone: Mom\p"
	.string "Mom: {PLAYER}! You did it again!\n"
	.string "The Champion of Sinnoh!\p"
	.string "That's four Leagues! Four!\n"
	.string "I'm going to need a bigger shelf.\p"
	.string "Come home soon, okay?\n"
	.string "I miss you. Love you!\p"
	.string "Click!$"

@ ---------------------------------------------------------------- Sinnoh: home to Pallet (9 Dec) -> moved, test 187
@ The 9 Dec scene (Hall of Fame puts you inside your front door; Mom's hug, Rowan's and Oak's calls, a night in your
@ own bed) stopped running in test 186, when the war start moved to Rowan's lab. the author: move Mom's scene to
@ when you get home after the war. Its lines now live in AoL_EventScript_Homecoming (age_of_legends_homecoming.inc).
@ Only this is left: a save written by an older build's Sinnoh Hall of Fame continues inside the Pallet house with
@ VAR_AOL_POST_LEAGUE still 2. Send it on to Rowan's lab, where the League scene (and the war start) now plays.
AoL_EventScript_OldLeagueSaveSetup::
	goto_if_ne VAR_AOL_POST_LEAGUE, 2, Common_EventScript_NopReturn
	setvar VAR_TEMP_4, 1
	return

AoL_EventScript_OldLeagueSaveToLab::
	lockall
	setvar VAR_TEMP_4, 2
	warpsilent MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 6, 11
	waitstate
	releaseall
	end

@ ---------------------------------------------------------------- test 136: the war starts in Oak's lab
@ the author (play-test review), picked "Lab scene starts it": walk into Oak's lab after the Sinnoh League, Rowan
@ rings Oak mid-chat about the villains massing on Mt. Coronet, and Oak's war call (AoL_EventScript_OakCallWar)
@ comes as you walk out. Run from FourRegions_GetPendingStoryScript when you enter the lab.
AoL_EventScript_OakWarLab::
	lockall
	setflag FLAG_AOL_WAR_READY
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 5, AoL_EventScript_FuneralStepRight
	call_if_eq VAR_0x8004, 7, AoL_EventScript_FuneralStepLeft
	applymovement LOCALID_PLAYER, AoL_Movement_OakChampionWalk
	waitmovement 0
	applymovement LOCALID_OAKS_LAB_PROF_OAK, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_OakWarLab1, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_POKENAV_CALL
	applymovement LOCALID_OAKS_LAB_PROF_OAK, Common_Movement_ExclamationMark
	waitmovement 0
	waitse
	playse SE_POKENAV_CALL
	waitse
	msgbox AoL_Text_OakWarLab2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_OAKS_LAB_PROF_OAK, Common_Movement_FaceUp
	waitmovement 0
	delay 20
	msgbox AoL_Text_OakWarLab3, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_OAKS_LAB_PROF_OAK, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_OakWarLab4, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

AoL_Text_OakWarLab1:
	.string "Oak: {PLAYER}! There you are.\p"
	.string "Four regions, four Leagues. I had\n"
	.string "to say it to your face this time.\p"
	.string "I'm proud of you. Truly.$"

AoL_Text_OakWarLab2:
	.string "Oak: Hm? My phone...\n"
	.string "It's Rowan. Excuse me a moment.$"

AoL_Text_OakWarLab3:
	.string "Oak: Rowan? You're up early.\p"
	.string "... ... Wait. Slow down.\p"
	.string "Grunts on Mt. Coronet? Galactic\n"
	.string "again?\p"
	.string "... ... Rocket, Magma and Aqua too?\n"
	.string "All of them, together?$"

AoL_Text_OakWarLab4:
	.string "Oak: That was Rowan. Something is\n"
	.string "happening on Mt. Coronet.\p"
	.string "Every villain we thought we'd seen\n"
	.string "the last of is climbing it.\p"
	.string "I need to make some calls. Rowan,\n"
	.string "Cynthia, everyone I can reach.\p"
	.string "Stay close to your phone, {PLAYER}.\n"
	.string "I'll call the moment I know more.$"
