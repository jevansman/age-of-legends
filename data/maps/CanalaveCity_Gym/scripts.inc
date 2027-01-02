CanalaveCity_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CanalaveCity_Gym_OnFrameAoLGymOrder
	.byte 0

CanalaveCity_Gym_OnFrameAoLGymOrder:
	map_script_2 VAR_TEMP_9, 0, AoL_EventScript_SinnohGymOrder_Canalave
	.2byte 0



CanalaveCity_Gym_EventScript_David::
	trainerbattle_single TRAINER_JERRY_3, CanalaveCity_Gym_Text_DavidIntro, CanalaveCity_Gym_Text_DavidDefeat
	msgbox CanalaveCity_Gym_Text_DavidPost, MSGBOX_AUTOCLOSE
	end

CanalaveCity_Gym_Text_DavidIntro:
	.string "Aiyaah! We’re coming out swinging with\n"
	.string "super-heavy judo chops!$"

CanalaveCity_Gym_Text_DavidDefeat:
	.string "That was... A complete trashing!$"

CanalaveCity_Gym_Text_DavidPost:
	.string "I must rededicate myself to training.\n"
	.string "The road extends into infinity...$"

CanalaveCity_Gym_EventScript_Jackson::
	trainerbattle_single TRAINER_JERRY_4, CanalaveCity_Gym_Text_JacksonIntro, CanalaveCity_Gym_Text_JacksonDefeat
	msgbox CanalaveCity_Gym_Text_JacksonPost, MSGBOX_AUTOCLOSE
	end

CanalaveCity_Gym_Text_JacksonIntro:
	.string "Round and round you go on the arrow\n"
	.string "panels. Me? I like to battle!$"

CanalaveCity_Gym_Text_JacksonDefeat:
	.string "You’ve got me feeling down!$"

CanalaveCity_Gym_Text_JacksonPost:
	.string "I can’t keep this up! I’ll go back to\n"
	.string "spinning on the panels.$"

CanalaveCity_Gym_EventScript_Gary::
	trainerbattle_single TRAINER_JERRY_5, CanalaveCity_Gym_Text_GaryIntro, CanalaveCity_Gym_Text_GaryDefeat
	msgbox CanalaveCity_Gym_Text_GaryPost, MSGBOX_AUTOCLOSE
	end

CanalaveCity_Gym_Text_GaryIntro:
	.string "A Pokémon Gym isn’t only about seeing\n"
	.string "how tough your Pokémon happen to be.\p"
	.string "It’s so much deeper than just that.\n"
	.string "It’s a test of you as a person.$"

CanalaveCity_Gym_Text_GaryDefeat:
	.string "That move was devastating!$"

CanalaveCity_Gym_Text_GaryPost:
	.string "I get to work all day with my Pokémon,\n"
	.string "and even battle sometimes.\p"
	.string "I get all the fun I need every day!$"

CanalaveCity_Gym_EventScript_Ricky::
	trainerbattle_single TRAINER_KAREN_1, CanalaveCity_Gym_Text_RickyIntro, CanalaveCity_Gym_Text_RickyDefeat
	msgbox CanalaveCity_Gym_Text_RickyPost, MSGBOX_AUTOCLOSE
	end

CanalaveCity_Gym_Text_RickyIntro:
	.string "Steel represents an unbending spirit!\p"
	.string "If one refuses to accept defeat, the\n"
	.string "path to victory reveals itself!$"

CanalaveCity_Gym_Text_RickyDefeat:
	.string "I never gave up, but still I failed to\n"
	.string "win...$"

CanalaveCity_Gym_Text_RickyPost:
	.string "If you give up, well, that’s when\n"
	.string "everything ends for you!$"

CanalaveCity_Gym_EventScript_Cesar::
	trainerbattle_single TRAINER_KAREN_2, CanalaveCity_Gym_Text_CesarIntro, CanalaveCity_Gym_Text_CesarDefeat
	msgbox CanalaveCity_Gym_Text_CesarPost, MSGBOX_AUTOCLOSE
	end

CanalaveCity_Gym_Text_CesarIntro:
	.string "An ace has the knowledge and\n"
	.string "experience of battling at high levels.\p"
	.string "I’ll demonstrate what that means to a\n"
	.string "noob like you!$"

CanalaveCity_Gym_Text_CesarDefeat:
	.string "Wow... I’m in the mood to sing a lullaby...$"

CanalaveCity_Gym_Text_CesarPost:
	.string "Your earnest enthusiasm... I guess\n"
	.string "that kinda makes you an ace.\p"
	.string "Maybe you’re a Trainer who has the\n"
	.string "potential to surpass aces!$"

CanalaveCity_Gym_EventScript_Gerardo::
	trainerbattle_single TRAINER_KAREN_3, CanalaveCity_Gym_Text_GerardoIntro, CanalaveCity_Gym_Text_GerardoDefeat
	msgbox CanalaveCity_Gym_Text_GerardoPost, MSGBOX_AUTOCLOSE
	end

CanalaveCity_Gym_Text_GerardoIntro:
	.string "Pokémon and people have worked\n"
	.string "together for many years.\p"
	.string "Let us show you an example of that\n"
	.string "history!$"

CanalaveCity_Gym_Text_GerardoDefeat:
	.string "A spectacular loss! But it’s still a\n"
	.string "loss!$"

CanalaveCity_Gym_Text_GerardoPost:
	.string "The way you helped each other... That\n"
	.string "is what made you prevail!$"

CanalaveCity_Gym_EventScript_Breanna::
	trainerbattle_single TRAINER_KAREN_4, CanalaveCity_Gym_Text_BreannaIntro, CanalaveCity_Gym_Text_BreannaDefeat
	msgbox CanalaveCity_Gym_Text_BreannaPost, MSGBOX_AUTOCLOSE
	end

CanalaveCity_Gym_Text_BreannaIntro:
	.string "By focusing on only one type, you can\n"
	.string "really see the strengths and\p"
	.string "weaknesses of that Pokémon.$"

CanalaveCity_Gym_Text_BreannaDefeat:
	.string "My focus was too narrow minded...$"

CanalaveCity_Gym_Text_BreannaPost:
	.string "Start by becoming friendly with your\n"
	.string "Pokémon. I mean really friendly.\p"
	.string "If you do that, you’ll learn naturally\n"
	.string "how you should battle with it.$"

CanalaveCity_Gym_EventScript_Leader::
	aol_rematch_check 3, AoL_EventScript_RM_BYRON @ Age of Legends test 152
	goto_if_set FLAG_SN_GAME_CLEAR, CanalaveCity_Gym_EventScript_SNRematch
	trainerbattle_single TRAINER_JERRY_2, CanalaveCity_Gym_Text_LeaderIntro, CanalaveCity_Gym_Text_LeaderDefeat, CanalaveCity_Gym_EventScript_LeaderDefeated, NO_MUSIC
	goto_if_unset FLAG_RECEIVED_ITEM_TM91_FROM_BYRON, CanalaveCity_Gym_EventScript_GiveTM
	call AoL_EventScript_ByronRockClimbIfMissing
	msgbox CanalaveCity_Gym_Text_LeaderPostBattle, MSGBOX_DEFAULT
	call AoL_EventScript_ByronRowanHint
	release
	end

CanalaveCity_Gym_EventScript_LeaderDefeated::
	message CanalaveCity_Gym_Text_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox CanalaveCity_Gym_Text_ExplainBadge, MSGBOX_DEFAULT
	setflag FLAG_BADGE06_GET
	settrainerflag TRAINER_JERRY_3
	settrainerflag TRAINER_JERRY_4
	settrainerflag TRAINER_JERRY_5
	settrainerflag TRAINER_KAREN_1
	settrainerflag TRAINER_KAREN_2
	settrainerflag TRAINER_KAREN_3
	settrainerflag TRAINER_KAREN_4
	goto CanalaveCity_Gym_EventScript_GiveTM

CanalaveCity_Gym_EventScript_GiveTM::
	giveitem ITEM_TM_HEAVY_SLAM
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_ITEM_TM91_FROM_BYRON
	msgbox CanalaveCity_Gym_Text_ExplainTM, MSGBOX_DEFAULT
	call AoL_EventScript_ByronRockClimbIfMissing
	call AoL_EventScript_ByronRowanHint
	release
	end

@ test 136 (play-test hint gap): nothing pointed you to Rowan's Library scene after the Mine Badge, and Route 222
@ stays shut until the lakes are done. Byron now passes the message on until you've seen Rowan.
AoL_EventScript_ByronRowanHint::
	goto_if_set FLAG_SN_HIDE_LIB_ROWAN, Common_EventScript_NopReturn
	msgbox AoL_Text_ByronRowanHint, MSGBOX_DEFAULT
	return

AoL_Text_ByronRowanHint:
	.string "Byron: Oh, and Prof. Rowan came\n"
	.string "by looking for you.\p"
	.string "He's waiting on the top floor of\n"
	.string "the Library, just north of here.$"

@ Age of Legends test 131: BYRON gives ROCK CLIMB (HM11), the only copy in the game. His MINE
@ BADGE switches it on; MT. CORONET's climb to ROUTE 216 needs it. Older saves get it next time you talk to him.
AoL_EventScript_ByronRockClimbIfMissing::
	checkitem ITEM_HM_ROCK_CLIMB
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_NopReturn
	msgbox AoL_Text_ByronRockClimb, MSGBOX_DEFAULT
	giveitem ITEM_HM_ROCK_CLIMB
	msgbox AoL_Text_ByronExplainRockClimb, MSGBOX_DEFAULT
	return

AoL_Text_ByronRockClimb:
	.string "Byron: Gahahah! And take this, too.\p"
	.string "A miner has to get up a rock face\n"
	.string "now and then!$"

@ Chapter 4 notes (row 6): no "with my MINE BADGE" here, it clashed with his badge speech.
AoL_Text_ByronExplainRockClimb:
	.string "That TM is Rock Climb.\p"
	.string "With it, your Pokémon can scale the\n"
	.string "craggy walls up on Mt. Coronet.\p"
	.string "The way north to Snowpoint is up\n"
	.string "one of those!$"

CanalaveCity_Gym_EventScript_PtGymGuide::
	lock
	faceplayer
	goto_if_set FLAG_BADGE06_GET, CanalaveCity_Gym_EventScript_PtGymGuideAfter
	msgbox CanalaveCity_Gym_Text_PtGymGuide, MSGBOX_DEFAULT
	msgbox CanalaveCity_Gym_Text_SNGuideInfo, MSGBOX_DEFAULT
	release
	end

CanalaveCity_Gym_EventScript_PtGymGuideAfter::
	msgbox CanalaveCity_Gym_Text_PtGymGuideAfter, MSGBOX_DEFAULT
	release
	end

CanalaveCity_Gym_EventScript_PtGymStatue::
	lockall
	goto_if_set FLAG_BADGE06_GET, CanalaveCity_Gym_EventScript_PtGymStatueWon
	msgbox CanalaveCity_Gym_Text_PtGymStatue, MSGBOX_DEFAULT
	releaseall
	end

CanalaveCity_Gym_EventScript_PtGymStatueWon::
	msgbox CanalaveCity_Gym_Text_PtGymStatueWon, MSGBOX_DEFAULT
	releaseall
	end


@ Chapter 4 notes: you met Byron on Iron Island first.
CanalaveCity_Gym_Text_LeaderIntro:
	.string "Byron: Gahahah! There you are!\p"
	.string "Thanks for your help on Iron Island.\n"
	.string "Galactic won't dig there again.\p"
	.string "And I hear you beat my son Roark.\n"
	.string "He still has much to learn!\p"
	.string "Now then. I, Byron, will take your\n"
	.string "challenge!$"

CanalaveCity_Gym_Text_LeaderDefeat:
	.string "You were strong enough to take down\n"
	.string "my prized team of Pokémon.\p"
	.string "In recognition of that power, I give\n"
	.string "you this: the Mine Badge!$"

@ Chapter 4 notes: this was the base game's tag-battle text ("Trainers like you and {PLAYER}"), and it said "young".
CanalaveCity_Gym_Text_LeaderPostBattle:
	.string "Gwahahahaha! The Sinnoh region is\n"
	.string "vast!\p"
	.string "Tough Trainers like you crop up\n"
	.string "constantly to challenge the old guard!\p"
	.string "With Trainers like you and my son\n"
	.string "taking charge, the future of Pokémon\l"
	.string "is bright!\p"
	.string "But I’m not stepping aside just yet!\p"
	.string "I merely need to rededicate myself to\n"
	.string "training on Iron Island.$"

CanalaveCity_Gym_Text_ReceivedBadge:
	.string "{PLAYER} received the Mine Badge from\n"
	.string "Byron!$"

@ Chapter 4 notes: HMs work off any badge and there are level caps, so no HM or trade-obedience talk.
CanalaveCity_Gym_Text_ExplainBadge:
	.string "That Mine Badge means you’ve beaten\n"
	.string "a father and his son. Gahahah!\p"
	.string "Here! Take this, too!$"

CanalaveCity_Gym_Text_ExplainTM:
	.string "That TM contains the move Heavy Slam.\p"
	.string "The heavier the user is than its target,\n"
	.string "the harder it hits.$"

CanalaveCity_Gym_Text_PtGymGuide:
	.string "Hey, there! Champ-to-be!\p"
	.string "The Gym Leader here uses Steel-type\n"
	.string "Pokémon.\p"
	.string "Steel-type Pokémon have high Defense,\n"
	.string "so you’d have to hit them hard!$"

CanalaveCity_Gym_Text_PtGymGuideAfter:
	.string "Oh! {PLAYER}! You’ve beaten the Gym\n"
	.string "Leader!\p"
	.string "Good going! That makes it six Gym\n"
	.string "Badges!\p"
	.string "I tell you what, you’re really turning\n"
	.string "into one fine Trainer.\p"
	.string "If you were to say you’re going to try\n"
	.string "to become the Pokémon Champ...\p"
	.string "No one’d laugh at you now! I’m in your\n"
	.string "corner, kiddo!$"

CanalaveCity_Gym_Text_PtGymStatue:
	.string "Canalave City Pokémon Gym\n"
	.string "Leader: Byron\p"
	.string "Certified Trainers:\n"
	.string "Ash$"

CanalaveCity_Gym_Text_PtGymStatueWon:
	.string "Canalave City Pokémon Gym\n"
	.string "Leader: Byron\p"
	.string "Certified Trainers:\n"
	.string "Ash\n"
	.string "{PLAYER}$"

CanalaveCity_Gym_EventScript_SNRematch::
	lock
	faceplayer
	msgbox CanalaveCity_Gym_EventScript_SNRematch_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanalaveCity_Gym_EventScript_SNRematch_No
	msgbox CanalaveCity_Gym_EventScript_SNRematch_Go, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_KATELYN_4, CanalaveCity_Gym_EventScript_SNRematch_Defeat
	msgbox CanalaveCity_Gym_EventScript_SNRematch_After, MSGBOX_DEFAULT
	release
	end
CanalaveCity_Gym_EventScript_SNRematch_No:
	msgbox CanalaveCity_Gym_EventScript_SNRematch_NoT, MSGBOX_DEFAULT
	release
	end
CanalaveCity_Gym_EventScript_SNRematch_Ask:
	.string "Byron: You became the Champion!\n"
	.string "Welcome back!\p"
	.string "I’ve been training even harder since\n"
	.string "our last battle.\p"
	.string "Will you battle me again?$"

CanalaveCity_Gym_EventScript_SNRematch_Go:
	.string "Then I won’t hold back this time!$"

CanalaveCity_Gym_EventScript_SNRematch_Defeat:
	.string "Amazing... You really are the Champion!$"

CanalaveCity_Gym_EventScript_SNRematch_After:
	.string "That was a great battle! Come back\n"
	.string "anytime for another match!$"

CanalaveCity_Gym_EventScript_SNRematch_NoT:
	.string "Come back whenever you’re ready!$"

CanalaveCity_Gym_Text_SNGuideInfo:
	.string "Let me tell you about this Gym!\p"
	.string "The Gym Leader is Byron, the\n"
	.string "Solid-Rock Father of Roark from\l"
	.string "Oreburgh.\p"
	.string "He uses Steel-type Pokémon like\n"
	.string "Magneton, Steelix and Bastiodon.\p"
	.string "Steel types are weak to Fire, Fighting\n"
	.string "and Ground moves!\p"
	.string "The floor is full of arrow panels that\n"
	.string "spin you around and send you sliding.\l"
	.string "The yellow panels stop you.\p"
	.string "Check where each arrow points to find\n"
	.string "the way through the maze to Byron!$"

