@ Age of Legends test 241: VICTORY ROAD has two sets of Trainers, one for each League, and the INDIGO PLATEAU can't be
@ reached by FLY until JOHTO's League is won, so you walk it for each region.
@ Kanto and Johto share one VICTORY ROAD (VictoryRoadKanto_B2F, B1F, 1F). FireRed's thirteen Trainers (their scripts are in
@ VictoryRoad_1F/2F/3F_Frlg) are here until CLAIR's badge, then these twelve battles.

AoL_EventScript_VictoryRoadTrainers::
	setflag FLAG_AOL_HIDE_VR_KANTO
	setflag FLAG_AOL_HIDE_VR_JOHTO
	goto_if_set FLAG_JOHTO_BADGE08_GET, AoL_EventScript_VictoryRoadJohtoSet
	clearflag FLAG_AOL_HIDE_VR_KANTO
	end
AoL_EventScript_VictoryRoadJohtoSet:
	clearflag FLAG_AOL_HIDE_VR_JOHTO
	end

AoL_EventScript_VRJohtoDorian::
	trainerbattle_single TRAINER_JOHTO_AOL_VR_DORIAN, AoL_Text_VRDorianIntro, AoL_Text_VRDorianDefeat
	msgbox AoL_Text_VRDorianPost, MSGBOX_AUTOCLOSE
	end

AoL_Text_VRDorianIntro:
	.string "Eight badges, right?\n"
	.string "Same here. Show me yours are real!$"

AoL_Text_VRDorianDefeat:
	.string "So that's what eight badges look\n"
	.string "like…$"

AoL_Text_VRDorianPost:
	.string "This cave goes on for ages.\n"
	.string "Don't use everything up down here.$"

AoL_EventScript_VRJohtoWes::
	trainerbattle_single TRAINER_JOHTO_AOL_VR_WES, AoL_Text_VRWesIntro, AoL_Text_VRWesDefeat
	msgbox AoL_Text_VRWesPost, MSGBOX_AUTOCLOSE
	end

AoL_Text_VRWesIntro:
	.string "My birds hate being underground.\n"
	.string "This had better be quick!$"

AoL_Text_VRWesDefeat:
	.string "That was quick, all right.$"

AoL_Text_VRWesPost:
	.string "There's no sky in here, but they\n"
	.string "can smell the Plateau. So can I.$"

AoL_EventScript_VRJohtoKanji::
	trainerbattle_single TRAINER_JOHTO_AOL_VR_KANJI, AoL_Text_VRKanjiIntro, AoL_Text_VRKanjiDefeat
	msgbox AoL_Text_VRKanjiPost, MSGBOX_AUTOCLOSE
	end

AoL_Text_VRKanjiIntro:
	.string "I've been pushing boulders in here\n"
	.string "all week. You're next!$"

AoL_Text_VRKanjiDefeat:
	.string "Heavier than you look…$"

AoL_Text_VRKanjiPost:
	.string "Boulders only go the way you push\n"
	.string "them. Think first.$"

AoL_EventScript_VRJohtoEllis::
	trainerbattle_single TRAINER_JOHTO_AOL_VR_ELLIS, AoL_Text_VREllisIntro, AoL_Text_VREllisDefeat
	msgbox AoL_Text_VREllisPost, MSGBOX_AUTOCLOSE
	end

AoL_Text_VREllisIntro:
	.string "I saw you coming. I just didn't see\n"
	.string "how it ends.$"

AoL_Text_VREllisDefeat:
	.string "Ah. So that's how.$"

AoL_Text_VREllisPost:
	.string "I can see a door at the top, and\n"
	.string "you walking through it.$"

AoL_EventScript_VRJohtoBram::
	trainerbattle_single TRAINER_JOHTO_AOL_VR_BRAM, AoL_Text_VRBramIntro, AoL_Text_VRBramDefeat
	msgbox AoL_Text_VRBramPost, MSGBOX_AUTOCLOSE
	end

AoL_Text_VRBramIntro:
	.string "Mind the rocks!\n"
	.string "Some of them are mine!$"

AoL_Text_VRBramDefeat:
	.string "Crumbled like gravel…$"

AoL_Text_VRBramPost:
	.string "I dug half my team out of caves\n"
	.string "like this one.$"

AoL_EventScript_VRJohtoImogen::
	trainerbattle_single TRAINER_JOHTO_AOL_VR_IMOGEN, AoL_Text_VRImogenIntro, AoL_Text_VRImogenDefeat
	msgbox AoL_Text_VRImogenPost, MSGBOX_AUTOCLOSE
	end

AoL_Text_VRImogenIntro:
	.string "I've lost to Lance twice.\n"
	.string "I'm not losing to you as well!$"

AoL_Text_VRImogenDefeat:
	.string "Twice to Lance, once to you…$"

AoL_Text_VRImogenPost:
	.string "He's worth it, you know. Just don't\n"
	.string "let his dragons get going.$"

AoL_EventScript_VRJohtoPercy::
	trainerbattle_single TRAINER_JOHTO_AOL_VR_PERCY, AoL_Text_VRPercyIntro, AoL_Text_VRPercyDefeat
	msgbox AoL_Text_VRPercyPost, MSGBOX_AUTOCLOSE
	end

AoL_Text_VRPercyIntro:
	.string "I raised this one from a Larvitar.\n"
	.string "Say hello!$"

AoL_Text_VRPercyDefeat:
	.string "He's still my favorite.$"

AoL_Text_VRPercyPost:
	.string "It took me two years to raise him.\n"
	.string "I'd do it all over again.$"

AoL_EventScript_VRJohtoAngus::
	trainerbattle_single TRAINER_JOHTO_AOL_VR_ANGUS, AoL_Text_VRAngusIntro, AoL_Text_VRAngusDefeat
	msgbox AoL_Text_VRAngusPost, MSGBOX_AUTOCLOSE
	end

AoL_Text_VRAngusIntro:
	.string "Best fishing in the region, down\n"
	.string "here. Nobody ever believes me!$"

AoL_Text_VRAngusDefeat:
	.string "The big ones got away again.$"

AoL_Text_VRAngusPost:
	.string "You can hear the water from the\n"
	.string "stairs. That's how I found it.$"

AoL_EventScript_VRJohtoRufus::
	trainerbattle_single TRAINER_JOHTO_AOL_VR_RUFUS, AoL_Text_VRRufusIntro, AoL_Text_VRRufusDefeat
	msgbox AoL_Text_VRRufusPost, MSGBOX_AUTOCLOSE
	end

AoL_Text_VRRufusIntro:
	.string "It's cold down here.\n"
	.string "Let's warm it up!$"

AoL_Text_VRRufusDefeat:
	.string "Phew… I'm all out of puff.$"

AoL_Text_VRRufusPost:
	.string "Go on ahead. I need to get my\n"
	.string "breath back.$"

AoL_EventScript_VRJohtoKasimir::
	trainerbattle_single TRAINER_JOHTO_AOL_VR_KASIMIR, AoL_Text_VRKasimirIntro, AoL_Text_VRKasimirDefeat
	msgbox AoL_Text_VRKasimirPost, MSGBOX_AUTOCLOSE
	end

AoL_Text_VRKasimirIntro:
	.string "I trained in the Dragon's Den.\n"
	.string "Lance is where that road ends!$"

AoL_Text_VRKasimirDefeat:
	.string "Then I've more training to do…$"

AoL_Text_VRKasimirPost:
	.string "Beat Lance and the whole Den will\n"
	.string "hear about it.$"

AoL_EventScript_VRJohtoLysander::
	trainerbattle_single TRAINER_JOHTO_AOL_VR_LYSANDER, AoL_Text_VRLysanderIntro, AoL_Text_VRLysanderDefeat
	msgbox AoL_Text_VRLysanderPost, MSGBOX_AUTOCLOSE
	end

AoL_Text_VRLysanderIntro:
	.string "Careful! Two people in black shoved\n"
	.string "right past me up here.\p"
	.string "They weren't here to battle. I've no\n"
	.string "idea what they want at the League.\p"
	.string "But you look like the real thing!$"

AoL_Text_VRLysanderDefeat:
	.string "You are the real thing.$"

AoL_Text_VRLysanderPost:
	.string "The door's just up there.\p"
	.string "Whoever those two were, they were\n"
	.string "in a hurry.$"

AoL_EventScript_VRJohtoOwen::
	trainerbattle_double TRAINER_JOHTO_AOL_VR_OWEN_AND_IVY, AoL_Text_VROwenIntro, AoL_Text_VROwenDefeat, AoL_Text_VROwenNeedTwo
	msgbox AoL_Text_VROwenPost, MSGBOX_AUTOCLOSE
	end

AoL_Text_VROwenIntro:
	.string "Owen: We do everything together.\n"
	.string "The League's no different!$"

AoL_Text_VROwenDefeat:
	.string "Owen: We lost together, too.$"

AoL_Text_VROwenPost:
	.string "Owen: One of us will be Champion.\n"
	.string "We haven't agreed which.$"

AoL_Text_VROwenNeedTwo:
	.string "Owen: You'll need two Pokémon to\n"
	.string "take on the both of us.$"

AoL_EventScript_VRJohtoIvy::
	trainerbattle_double TRAINER_JOHTO_AOL_VR_OWEN_AND_IVY, AoL_Text_VRIvyIntro, AoL_Text_VRIvyDefeat, AoL_Text_VRIvyNeedTwo
	msgbox AoL_Text_VRIvyPost, MSGBOX_AUTOCLOSE
	end

AoL_Text_VRIvyIntro:
	.string "Ivy: He goes left, I go right.\n"
	.string "Ready?$"

AoL_Text_VRIvyDefeat:
	.string "Ivy: He went right…$"

AoL_Text_VRIvyPost:
	.string "Ivy: He always goes right.$"

AoL_Text_VRIvyNeedTwo:
	.string "Ivy: You'll need two Pokémon to\n"
	.string "take on the both of us.$"

