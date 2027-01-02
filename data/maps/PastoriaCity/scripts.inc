PastoriaCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PastoriaCity_OnTransitionSN
	.byte 0

PastoriaCity_EventScript_PtNpc1::
	msgbox PastoriaCity_Text_PtNpc1, MSGBOX_NPC
	end

PastoriaCity_Text_PtNpc1:
	.string "Some Trainers deliberately prevent\n"
	.string "their Pokémon from evolving.\p"
	.string "They wait until the Pokémon levels up\n"
	.string "and learns certain moves.$"

PastoriaCity_EventScript_PtNpc2::
	lock
	faceplayer
	goto_if_set FLAG_BADGE05_GET, PastoriaCity_EventScript_PtNpc2_SNVar0
	msgbox PastoriaCity_Text_PtNpc2, MSGBOX_DEFAULT
	release
	end
PastoriaCity_EventScript_PtNpc2_SNVar0:
	msgbox PastoriaCity_Text_PtNpc2_SNVar0, MSGBOX_DEFAULT
	release
	end

PastoriaCity_Text_PtNpc2:
	.string "Pastoria's Gym Leader is awesome with\n"
	.string "his water attacks.\p"
	.string "You'll know what I mean when you\n"
	.string "challenge him.$"

PastoriaCity_EventScript_PtNpc3::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CLEFAIRY, CRY_MODE_NORMAL
	msgbox PastoriaCity_Text_PtNpc3, MSGBOX_DEFAULT
	waitmoncry
	release
	end

PastoriaCity_Text_PtNpc3:
	.string "Clefairy: Fiiih?!$"

PastoriaCity_EventScript_PtNpc4::
	msgbox PastoriaCity_Text_PtNpc4, MSGBOX_NPC
	end

PastoriaCity_Text_PtNpc4:
	.string "Here where I am standing, I'm\n"
	.string "smack-dab in the middle of town.$"

PastoriaCity_EventScript_PtNpc5::
	msgbox PastoriaCity_Text_PtNpc5, MSGBOX_NPC
	end

PastoriaCity_Text_PtNpc5:
	.string "I'm visiting here to see the Great\n"
	.string "Marsh.\p"
	.string "I'm staying at the lakeside hotel.$"

PastoriaCity_EventScript_PtNpc6::
	msgbox PastoriaCity_Text_PtNpc6, MSGBOX_NPC
	end

PastoriaCity_Text_PtNpc6:
	.string "None of my Pokémon can use Surf, so I\n"
	.string "just splash about at the edge.$"

PastoriaCity_EventScript_PtNpc7::
	msgbox PastoriaCity_Text_PtNpc7, MSGBOX_NPC
	end

PastoriaCity_Text_PtNpc7:
	.string "Have you been to the Pokémon\n"
	.string "Mansion? It's on Route 212.\p"
	.string "The owner, Mr. Backlot, likes to brag\n"
	.string "about his herd of rare Pokémon.$"

PastoriaCity_EventScript_PtSign1::
	msgbox PastoriaCity_Text_PtSign1, MSGBOX_SIGN
	end

PastoriaCity_Text_PtSign1:
	.string "Pastoria City\p"
	.string "The Marsh City$"

PastoriaCity_EventScript_PtSign2::
	msgbox PastoriaCity_Text_PtSign2, MSGBOX_SIGN
	end

PastoriaCity_Text_PtSign2:
	.string "Pastoria City Pokémon Gym\n"
	.string "Leader: Crasher Wake\p"
	.string "The Torrential Masked Master!$"

PastoriaCity_EventScript_PtSign3::
	msgbox PastoriaCity_Text_PtSign3, MSGBOX_SIGN
	end

PastoriaCity_Text_PtSign3:
	.string "Pastoria Great Marsh Observatory\n"
	.string "Gate$"

PastoriaCity_EventScript_PtSign4::
	msgbox PastoriaCity_Text_PtSign4, MSGBOX_SIGN
	end

PastoriaCity_Text_PtSign4:
	.string "Try the Safari Game in Pastoria's\n"
	.string "Great Marsh!$"

PastoriaCity_OnTransitionSN:
	call PastoriaCity_EventScript_SNVis_PAST_WAKE_A
	call PastoriaCity_EventScript_SNVis_PAST_BOMB
	call PastoriaCity_EventScript_SNVis_PAST_GRUNT
	call PastoriaCity_EventScript_SNVis_PAST_BARRY
	call PastoriaCity_EventScript_SNVis_PAST_GUARD
	end

PastoriaCity_EventScript_SNVis_PAST_GUARD:
	setflag FLAG_SN_HIDE_PAST_BARRY_GUARD
	goto_if_unset FLAG_SN_PAST_BOMB_DONE, PastoriaCity_EventScript_SNVis_PAST_GUARD_End
	goto_if_defeated TRAINER_ROBERT_2, PastoriaCity_EventScript_SNVis_PAST_GUARD_End
PastoriaCity_EventScript_SNVis_PAST_GUARD_End:
	return


PastoriaCity_EventScript_SNVis_PAST_BARRY:
	setflag FLAG_SN_HIDE_PAST_BARRY
	goto_if_unset FLAG_BADGE04_GET, PastoriaCity_EventScript_SNVis_PAST_BARRY_End
	goto_if_defeated TRAINER_CALVIN_3, PastoriaCity_EventScript_SNVis_PAST_BARRY_End
	goto_if_defeated TRAINER_CALVIN_4, PastoriaCity_EventScript_SNVis_PAST_BARRY_End
	goto_if_defeated TRAINER_CALVIN_5, PastoriaCity_EventScript_SNVis_PAST_BARRY_End
PastoriaCity_EventScript_SNVis_PAST_BARRY_End:
	return







PastoriaCity_EventScript_SNVis_PAST_GRUNT:
	setflag FLAG_SN_HIDE_PAST_GRUNT
	goto_if_unset FLAG_BADGE05_GET, PastoriaCity_EventScript_SNVis_PAST_GRUNT_End
	goto PastoriaCity_EventScript_SNVis_PAST_GRUNT_End
	clearflag FLAG_SN_HIDE_PAST_GRUNT
PastoriaCity_EventScript_SNVis_PAST_GRUNT_End:
	return

PastoriaCity_EventScript_SNGrunt::
	lock
	faceplayer
	msgbox PastoriaCity_Text_SNGrunt1, MSGBOX_DEFAULT
	msgbox PastoriaCity_Text_SNGrunt2, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_SN_PAST_GRUNT, 46, 9, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_SN_PAST_GRUNT
	removeobject LOCALID_SN_PAST_GRUNT
	setflag FLAG_SN_HIDE_PAST_GRUNT
	msgbox PastoriaCity_Text_SNGrunt3, MSGBOX_DEFAULT
	release
	end
PastoriaCity_Text_SNGrunt1:
	.string "What’s with you? Stop chasing after\n"
	.string "me, you.\p"
	.string "I’ve half a mind to pulverize you with\n"
	.string "my Pokémon!\p"
	.string "But I have to be on my way to the lake\n"
	.string "Asap! So, you’re lucky! I’m out!\p"
	.string "All right, do I make myself clear? Don’t\n"
	.string "you dare follow me!$"

PastoriaCity_Text_SNGrunt2:
	.string "Grunt: What’ve I done, you’re asking?\n"
	.string "Well, technically speaking, it wasn’t\l"
	.string "me.\p"
	.string "The package that arrived, see, that\n"
	.string "was a bomb, named the Galactic Bomb.\p"
	.string "Me, I was told to push the button. So I\n"
	.string "did. Like, “Poink!”\p"
	.string "Oh, that’s right! Mustn’t forget! The\n"
	.string "test results need reporting!\p"
	.string "Cheerio, then! You daft codger, your\n"
	.string "mask’s absurd!$"

PastoriaCity_Text_SNGrunt3:
	.string "The Galactic grunt ran off toward\n"
	.string "Route 213 and Valor Lakefront!$"

PastoriaCity_EventScript_SNVis_PAST_WAKE_A:
	setflag FLAG_SN_HIDE_PAST_WAKE_A
	goto PastoriaCity_EventScript_SNVis_PAST_WAKE_A_End  @ Chapter 4 replay: no Galactic bomb, no chase and no Psyduck; fog off Mt. Coronet blocks Route 210 instead
	goto_if_unset FLAG_BADGE05_GET, PastoriaCity_EventScript_SNVis_PAST_WAKE_A_End
	goto_if_set FLAG_SN_PAST_WAKE_A, PastoriaCity_EventScript_SNVis_PAST_WAKE_A_End
	clearflag FLAG_SN_HIDE_PAST_WAKE_A
PastoriaCity_EventScript_SNVis_PAST_WAKE_A_End:
	return

PastoriaCity_EventScript_SNVis_PAST_BOMB:
	setflag FLAG_SN_HIDE_PAST_BOMB
	goto PastoriaCity_EventScript_SNVis_PAST_BOMB_End  @ Chapter 4 replay: no Galactic bomb, no chase and no Psyduck; fog off Mt. Coronet blocks Route 210 instead
	goto_if_unset FLAG_SN_PAST_WAKE_A, PastoriaCity_EventScript_SNVis_PAST_BOMB_End
	goto_if_set FLAG_SN_PAST_BOMB_DONE, PastoriaCity_EventScript_SNVis_PAST_BOMB_End
	clearflag FLAG_SN_HIDE_PAST_BOMB
PastoriaCity_EventScript_SNVis_PAST_BOMB_End:
	return

PastoriaCity_EventScript_SNWakeA::
	lock
	faceplayer
	msgbox PastoriaCity_Text_SNWA1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SN_PAST_WAKE_A, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox PastoriaCity_Text_SNWA4, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_SN_PAST_WAKE_A, 15, 26, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_SN_PAST_WAKE_A
	removeobject LOCALID_SN_PAST_WAKE_A
	setflag FLAG_SN_HIDE_PAST_WAKE_A
	setflag FLAG_SN_PAST_WAKE_A
	clearflag FLAG_SN_HIDE_PAST_BOMB
	addobject LOCALID_SN_PAST_WAKE_B
	msgbox PastoriaCity_Text_SNWA5, MSGBOX_DEFAULT
	release
	end

PastoriaCity_EventScript_SNBomb::
	lock
	msgbox PastoriaCity_Text_SNWB1, MSGBOX_DEFAULT
	closemessage
	playse SE_M_EXPLOSION
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 3
	setvar VAR_0x8006, 12
	setvar VAR_0x8007, 3
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special ShakeCamera
	waitstate
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	msgbox PastoriaCity_Text_SNWB2, MSGBOX_DEFAULT
	clearflag FLAG_SN_HIDE_PAST_GRUNT
	aol_walk_in LOCALID_SN_PAST_GRUNT, 36, 9, DIR_SOUTH, 4  @ test 127: runs in from off screen
	applymovement LOCALID_SN_PAST_WAKE_B, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox PastoriaCity_Text_SNWB3, MSGBOX_DEFAULT
	msgbox PastoriaCity_Text_SNGrunt2, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_SN_PAST_GRUNT, 48, 12, SN_SPEED_FAST, 0, 0, 0
	waitmovement LOCALID_SN_PAST_GRUNT
	removeobject LOCALID_SN_PAST_GRUNT
	setflag FLAG_SN_HIDE_PAST_GRUNT
	msgbox PastoriaCity_Text_SNGrunt3, MSGBOX_DEFAULT
	msgbox PastoriaCity_Text_SNGreatMarsh, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SN_PAST_WAKE_B, Common_Movement_FacePlayer
	waitmovement 0
	msgbox PastoriaCity_Text_SNDoNotFollow, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_SN_PAST_WAKE_B, 36, 8, SN_SPEED_FAST, 0, 0, 0
	waitmovement LOCALID_SN_PAST_WAKE_B
	playse SE_EXIT
	removeobject LOCALID_SN_PAST_WAKE_B
	setflag FLAG_SN_PAST_BOMB_DONE
	setflag FLAG_SN_HIDE_PAST_BOMB
	release
	end

PastoriaCity_Text_SNWA1:
	.string "Wake: Hm? You're a Trainer, aren't\n"
	.string "you? Then listen up!\p"
	.string "Folks are saying there's a Team\n"
	.string "Galactic goon in front of the\l"
	.string "Great Marsh gate...\p"
	.string "Going on about using a bomb!$"

PastoriaCity_Text_SNWA4:
	.string "Wake: No one messes with Pastoria!\n"
	.string "Not on my watch!$"

PastoriaCity_Text_SNWA5:
	.string "Wake rushed off toward the\n"
	.string "Great Marsh!$"

PastoriaCity_Text_SNWB1:
	.string "Wake: So, where's this Galac...$"

PastoriaCity_Text_SNWB2:
	.string "DDDOOOMMM!!$"

PastoriaCity_Text_SNWB3:
	.string "Grunt: Fweh! That was rough.\p"
	.string "Wake: YOU! What’ve you done?!$"


PastoriaCity_EventScript_SNPtSCIENTISTM::
	msgbox PastoriaCity_EventScript_SNPtSCIENTISTM_Text, MSGBOX_NPC
	end

PastoriaCity_EventScript_SNPtSCIENTISTM_Text:
	.string "I study rare Pokémon that appear only\n"
	.string "in the Great Marsh.$"

PastoriaCity_EventScript_SNPtPARASOLLADY::
	msgbox PastoriaCity_EventScript_SNPtPARASOLLADY_Text, MSGBOX_NPC
	end

PastoriaCity_EventScript_SNPtPARASOLLADY_Text:
	.string "Someone gave me a Berry, so I planted\n"
	.string "it and grew some more.\p"
	.string "Then, I took the Berries and cooked\n"
	.string "them into Poffins.\p"
	.string "All the work is worth it when I see how\n"
	.string "happy they make my Pokémon!$"

PastoriaCity_Text_SNGreatMarsh:
	.string "Wake: The Great Marsh is invaluable...$"

PastoriaCity_Text_SNDoNotFollow:
	.string "Wake: I have to check the Great\n"
	.string "Marsh in case any of that bomb\l"
	.string "is left. Don't follow me in!\p"
	.string "You go after that Galactic goon,\n"
	.string "kid! Don't let him get away!$"


PastoriaCity_Text_PtNpc2_SNVar0:
	.string "Wasn’t the Pastoria Gym Leader kind of\n"
	.string "awesome in all sorts of ways?\p"
	.string "But don’t judge him by the way he looks\n"
	.string "and acts.\p"
	.string "I hear he enters professional\n"
	.string "wrestling matches for prize money.\p"
	.string "That money goes to help people and\n"
	.string "Pokémon in trouble.$"
