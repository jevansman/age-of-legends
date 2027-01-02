CelesticTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CelesticTown_OnTransitionSN
	.byte 0

CelesticTown_EventScript_PtNpc1::
	msgbox CelesticTown_Text_PtNpc1, MSGBOX_NPC
	end

CelesticTown_Text_PtNpc1:
	.string "Howdy! Studying up on local history?$"

CelesticTown_EventScript_PtNpc2::
	msgbox CelesticTown_Text_PtNpc2, MSGBOX_NPC
	end

CelesticTown_Text_PtNpc2:
	.string "Hey, do you know what they say?\p"
	.string "They say a Pokémon created the\n"
	.string "Sinnoh region.$"

CelesticTown_EventScript_PtNpc3::
	msgbox CelesticTown_Text_PtNpc3, MSGBOX_NPC
	end

CelesticTown_Text_PtNpc3:
	.string "There's no Pokémon Mart in this town...\p"
	.string "Instead, you can buy and sell items in\n"
	.string "this house here.$"

CelesticTown_EventScript_PtSign1::
	msgbox CelesticTown_Text_PtSign1, MSGBOX_SIGN
	end

CelesticTown_Text_PtSign1:
	.string "Celestic Town\p"
	.string "The Past Lives$"

CelesticTown_OnTransitionSN:
	call CelesticTown_EventScript_SNVis_CEL_CYNTHIA
	call CelesticTown_EventScript_SNVis_CEL_GRUNT
	end

CelesticTown_EventScript_SNVis_CEL_GRUNT:
	setflag FLAG_SN_HIDE_CEL_ELDER_OUT
	setflag FLAG_SN_HIDE_CEL_GRUNT
	@ Age of Legends test 116: no GALACTIC bomb, no CYRUS in the ruins. CYNTHIA's
	@ grandmother tells you the legend of the three relics instead (CelesticTown_Ruins).
	goto CelesticTown_EventScript_SNVis_CEL_GRUNT_End
	goto_if_unset FLAG_BADGE05_GET, CelesticTown_EventScript_SNVis_CEL_GRUNT_End
	goto_if_defeated TRAINER_ELLIOT_1, CelesticTown_EventScript_SNVis_CEL_GRUNT_End
	clearflag FLAG_SN_HIDE_CEL_GRUNT
	clearflag FLAG_SN_HIDE_CEL_ELDER_OUT
CelesticTown_EventScript_SNVis_CEL_GRUNT_End:
	return

CelesticTown_EventScript_SNCEL_GRUNT::
	lock
	faceplayer
	msgbox CelesticTown_Text_SNWillYouMess, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CelesticTown_EventScript_SNCEL_GRUNT_No
	msgbox CelesticTown_EventScript_SNCEL_GRUNT_Intro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ELLIOT_1, CelesticTown_EventScript_SNCEL_GRUNT_Defeat
	msgbox CelesticTown_EventScript_SNCEL_GRUNT_Post, MSGBOX_DEFAULT
	closemessage
	sn_walkto VAR_LAST_TALKED, 30, 27, SN_SPEED_FAST, 0, 0, 0
	waitmovement 0
	removeobject VAR_LAST_TALKED
	setflag FLAG_SN_HIDE_CEL_GRUNT
	sn_walkto LOCALID_SN_CEL_ELDER_OUT, 18, 13, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_SN_CEL_ELDER_OUT
	playse SE_EXIT
	removeobject LOCALID_SN_CEL_ELDER_OUT
	setflag FLAG_SN_HIDE_CEL_ELDER_OUT
	release
	end
CelesticTown_EventScript_SNCEL_GRUNT_No:
	msgbox CelesticTown_Text_SNVerySmart, MSGBOX_DEFAULT
	release
	end

CelesticTown_EventScript_SNCEL_GRUNT_Intro:
	.string "You dare to oppose Team Galactic?\p"
	.string "That means you’re taking on the world...\n"
	.string "No, the universe, even!$"

CelesticTown_EventScript_SNCEL_GRUNT_Defeat:
	.string "Too much to handle...$"

CelesticTown_EventScript_SNCEL_GRUNT_Post:
	.string "Too much to handle... I can’t do\n"
	.string "anything here...\p"
	.string "This place is nothing! I’ll be happily\n"
	.string "rid of this place!$"

CelesticTown_EventScript_SNVis_CEL_CYNTHIA:
	setflag FLAG_SN_HIDE_CEL_CYNTHIA
	goto_if_unset FLAG_SN_RECEIVED_HM_SURF, CelesticTown_EventScript_SNVis_CEL_CYNTHIA_End
	goto_if_set FLAG_BADGE06_GET, CelesticTown_EventScript_SNVis_CEL_CYNTHIA_End
	clearflag FLAG_SN_HIDE_CEL_CYNTHIA
CelesticTown_EventScript_SNVis_CEL_CYNTHIA_End:
	return

CelesticTown_EventScript_SNCynthia::
	lock
	faceplayer
	msgbox CelesticTown_EventScript_SNCynthia_T1, MSGBOX_DEFAULT
	msgbox CelesticTown_EventScript_SNCynthia_T2, MSGBOX_DEFAULT
	msgbox CelesticTown_EventScript_SNCynthia_T3, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_SN_CEL_CYNTHIA, 18, 13, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_SN_CEL_CYNTHIA
	removeobject LOCALID_SN_CEL_CYNTHIA
	setflag FLAG_SN_HIDE_CEL_CYNTHIA
	release
	end

CelesticTown_EventScript_SNCynthia_T1:
	.string "Cynthia: Oh! You've met my grandmother.\p"
	.string "Did she tell you about the three\n"
	.string "relics? She's told me that story since\l"
	.string "I was little.$"

CelesticTown_EventScript_SNCynthia_T2:
	.string "Cynthia: I always thought it was just\n"
	.string "an old legend.\p"
	.string "But if Team Galactic has heard it\n"
	.string "too... they might go looking for them.\p"
	.string "Keep your eyes open out there.$"

CelesticTown_EventScript_SNCynthia_T3:
	.string "By the way, were the ruins fun to\n"
	.string "explore?\p"
	.string "If you’re interested, there is a library\n"
	.string "in Canalave City.\p"
	.string "It’s stocked with ancient books. You\n"
	.string "can look up Sinnoh history there.\p"
	.string "It might help you complete your\n"
	.string "Pokédex, too.\p"
	.string "The quickest way to Canalave City is\n"
	.string "to go west from Jubilife City.$"

CelesticTown_Text_SNWillYouMess:
	.string "This town is insignificant! There’s\n"
	.string "nothing of value here.\p"
	.string "It doesn’t need to exist, so I’ll blow it\n"
	.string "up with a Galactic Bomb!\p"
	.string "If you try to mess with me, I’ll shut\n"
	.string "you down with a Pokémon battle.\p"
	.string "So, what’s it going to be? Are you going\n"
	.string "to mess with me?$"

CelesticTown_Text_SNVerySmart:
	.string "That’s right! Very smart! You know\n"
	.string "what’s good for you!\p"
	.string "Team Galactic has come out to the\n"
	.string "boonies like this for everyone’s sake.\p"
	.string "Your cooperation is appreciated. Now,\n"
	.string "where is my partner...?$"

CelesticTown_EventScript_SNElderOutScene::
	goto_if_set FLAG_SN_HIDE_CEL_ELDER_OUT, CelesticTown_EventScript_SNElderOutScene_End
	lockall
	setvar VAR_TEMP_F, 1
	applymovement LOCALID_SN_CEL_ELDER_OUT, Common_Movement_FaceRight
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox CelesticTown_Text_SNOddSpaceman, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SN_CEL_ELDER_OUT, Common_Movement_FaceUp
	waitmovement 0
	releaseall
CelesticTown_EventScript_SNElderOutScene_End:
	end

CelesticTown_EventScript_SNElderOut::
	msgbox CelesticTown_Text_SNOddSpaceman, MSGBOX_NPC
	end

CelesticTown_Text_SNOddSpaceman:
	.string "There’s an odd spaceman in front of\n"
	.string "the ruins.\p"
	.string "There isn’t anything there, but that\n"
	.string "only seemed to make him get angry.\p"
	.string "He’s saying he will blow the town up\n"
	.string "with a bomb...\p"
	.string "The nerve of it all...\p"
	.string "If only I were younger, I’d punish that\n"
	.string "spaceman with my Pokémon...$"
