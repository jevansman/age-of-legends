VioletCity_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, VioletCity_Gym_OnFrameGate
	.byte 0

@ test 223: scene gate (Sprout Tower's roof)
VioletCity_Gym_OnFrameGate:
	map_script_2 VAR_TEMP_9, 0, AoL_EventScript_SceneGateFrame_Violet
	.2byte 0

@ Four Regions: FALKNER, Johto's gym leader no. 1. STORY: the author's story can add to this.
VioletCity_Gym_EventScript_Leader1::
	aol_rematch_check 1, AoL_EventScript_RM_FALKNER @ Age of Legends test 152
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_BADGE01_GET, VioletCity_Gym_EventScript_Leader1_Defeated
	call_if_set FLAG_AOL_SPROUT_DONE, VioletCity_Gym_EventScript_FalknerSprout
	msgbox Johto_VioletGym_Text_Falkner_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_FALKNER_1, Johto_VioletGym_Text_Falkner_WinLoss
	message VioletCity_Gym_EventScript_Leader1_Text_GotBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_JOHTO_BADGE01_GET
	giveitem ITEM_TM_ROOST @ test 131: no ROCK SMASH (BROCK's) or FLASH (Kanto's HM05) here any more
	msgbox VioletCity_Gym_EventScript_Leader1_Text_AfterBadge, MSGBOX_DEFAULT
	msgbox AoL_Text_JohtoBlock_FalknerWayOpen, MSGBOX_DEFAULT
	release
	end

VioletCity_Gym_EventScript_FalknerSprout:
	msgbox AoL_Text_FalknerSprout, MSGBOX_DEFAULT
	return

VioletCity_Gym_EventScript_Leader1_Defeated:
	msgbox Johto_VioletGym_Text_Falkner_AfterFight, MSGBOX_DEFAULT
	release
	end

VioletCity_Gym_EventScript_Leader1_Text_GotBadge:
	.string "{PLAYER} received the Zephyr Badge\n"
	.string "from Falkner.$"

VioletCity_Gym_EventScript_Leader1_Text_AfterBadge:
	.string "Falkner: That TM is Roost.\n"
	.string "Rest up, then fly high again!$"

VioletCity_Gym_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_ABE, Johto_VioletGym_Text_BirdKeeperAbe_Seen, Johto_VioletGym_Text_BirdKeeperAbe_Beaten
	msgbox Johto_VioletGym_Text_BirdKeeperAbe_After, MSGBOX_AUTOCLOSE
	end

VioletCity_Gym_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_ROD, Johto_VioletGym_Text_BirdKeeperRod_Seen, Johto_VioletGym_Text_BirdKeeperRod_Beaten
	msgbox Johto_VioletGym_Text_BirdKeeperRod_After, MSGBOX_AUTOCLOSE
	end

VioletCity_Gym_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_VioletGym_Text_GymGuide_Intro, MSGBOX_DEFAULT
	release
	end

Johto_VioletGym_Text_Falkner_AfterFight:
	.string "There are Pokémon Gyms in cities\n"
	.string "and towns ahead.\p"
	.string "You should test your skills at\n"
	.string "these Gyms.\p"
	.string "I'm going to train harder to\n"
	.string "become the greatest bird master!$"

Johto_VioletGym_Text_Falkner_Intro:
	.string "I'm Falkner, the Violet Pokémon\n"
	.string "Gym leader!\p"
	.string "People say you can clip\n"
	.string "Flying-type Pokémon's wings\p"
	.string "with a jolt of electricity…\n"
	.string "I won't allow such insults to bird\l"
	.string "Pokémon!\p"
	.string "I'll show you the real power\n"
	.string "of the magnificent bird Pokémon!$"

Johto_VioletGym_Text_Falkner_WinLoss:
	.string "…Darn! My dad's cherished bird\n"
	.string "Pokémon…\p"
	.string "All right. Take this.\p"
	.string "It's the official Pokémon League\n"
	.string "Zephyr Badge.$"

Johto_VioletGym_Text_BirdKeeperAbe_After:
	.string "This is pathetic, losing to some\n"
	.string "rookie Trainer…$"

Johto_VioletGym_Text_BirdKeeperAbe_Seen:
	.string "Let me see if you are good\n"
	.string "enough to face Falkner!$"

Johto_VioletGym_Text_BirdKeeperAbe_Beaten:
	.string "This can't be true!$"

Johto_VioletGym_Text_BirdKeeperRod_After:
	.string "Falkner's skills are for real!\p"
	.string "Don't get cocky just because\n"
	.string "you beat me!$"

Johto_VioletGym_Text_BirdKeeperRod_Seen:
	.string "The keyword is guts!\p"
	.string "Those here are training night and\n"
	.string "day to become bird Pokémon masters.\p"
	.string "Come on!$"

Johto_VioletGym_Text_BirdKeeperRod_Beaten:
	.string "Gaaah!$"

Johto_VioletGym_Text_GymGuide_Intro:
	.string "Hey! What's up? I'm no Trainer,\n"
	.string "but I can give some advice!\p"
	.string "Believe me! If you believe, a\n"
	.string "championship dream can come true.\p"
	.string "You believe? Then listen.\p"
	.string "Falkner's birds are light, but they\n"
	.string "hit fast and they hit hard.\p"
	.string "Electric and Rock-type moves bring\n"
	.string "them down.\p"
	.string "Watch out for his Farfetch'd. It has\n"
	.string "an answer for Rock-types!\p"
	.string "If you want more help, go visit the\n"
	.string "Pokémon Academy.\p"
	.string "The students there really know\n"
	.string "their stuff!$"

