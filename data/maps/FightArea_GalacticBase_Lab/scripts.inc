@ Age of Legends test 110: CHARON's lab (the Battle Tower partner room). Desks of notes on the RED
@ CHAIN, the lake trio, SPEAR PILLAR and the power sent to GIOVANNI. CHARON gloats by the drill
@ controls and drops through a hatch. You shut the drill down. (Test 112: the drill had already reached the ADAMANT CRYSTAL; see StarkMountain_Room3.)

FightArea_GalacticBase_Lab_MapScripts::
	.byte 0

FightArea_GalacticBase_Lab_EventScript_Charon::
	lock
	faceplayer
	msgbox FightArea_GalacticBase_Lab_Text_Charon, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GBASE_CHARON, Common_Movement_FaceDown
	waitmovement 0
	playse SE_SWITCH
	delay 20
	msgbox FightArea_GalacticBase_Lab_Text_Hatch, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GBASE_CHARON, Common_Movement_FacePlayer
	waitmovement 0
	msgbox FightArea_GalacticBase_Lab_Text_CharonBye, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GBASE_CHARON, FightArea_GalacticBase_Lab_Movement_CharonDrops
	waitmovement 0
	playse SE_FALL
	removeobject LOCALID_GBASE_CHARON
	setflag FLAG_AOL_GBASE_HIDE_CHARON
	delay 30
	playse SE_DOOR
	msgbox FightArea_GalacticBase_Lab_Text_HatchShut, MSGBOX_DEFAULT
	release
	end

FightArea_GalacticBase_Lab_Movement_CharonDrops:
	jump_in_place_down
	set_invisible
	step_end

FightArea_GalacticBase_Lab_EventScript_Controls::
	lockall
	goto_if_set FLAG_AOL_GBASE_DRILL_OFF, FightArea_GalacticBase_Lab_EventScript_ControlsOff
	goto_if_unset FLAG_AOL_GBASE_HIDE_CHARON, FightArea_GalacticBase_Lab_EventScript_ControlsCharon
	msgbox FightArea_GalacticBase_Lab_Text_Controls, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FightArea_GalacticBase_Lab_EventScript_ControlsNo
	closemessage
	playse SE_SWITCH
	delay 30
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	msgbox FightArea_GalacticBase_Lab_Text_DrillStops, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_AOL_GBASE_DRILL_OFF
	applymovement LOCALID_GBASE_LAB_GRUNT_F, Common_Movement_ExclamationMark
	applymovement LOCALID_GBASE_LAB_GRUNT_M, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox FightArea_GalacticBase_Lab_Text_GruntsFlee, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_GBASE_LAB_GRUNT_F
	removeobject LOCALID_GBASE_LAB_GRUNT_M
	fadescreen FADE_FROM_BLACK
	delay 30
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 6
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	@ Age of Legends test 112: HEATRAN is an ordinary wild POKeMON in STARK MOUNTAIN now, so nothing stirs.
	releaseall
	end

FightArea_GalacticBase_Lab_EventScript_ControlsNo::
	releaseall
	end

FightArea_GalacticBase_Lab_EventScript_ControlsCharon::
	msgbox FightArea_GalacticBase_Lab_Text_ControlsCharon, MSGBOX_DEFAULT
	releaseall
	end

FightArea_GalacticBase_Lab_EventScript_ControlsOff::
	msgbox FightArea_GalacticBase_Lab_Text_ControlsOff, MSGBOX_DEFAULT
	releaseall
	end

FightArea_GalacticBase_Lab_EventScript_Machine::
	msgbox FightArea_GalacticBase_Lab_Text_Machine, MSGBOX_SIGN
	end

FightArea_GalacticBase_Lab_EventScript_GruntF::
	msgbox FightArea_GalacticBase_Lab_Text_GruntF, MSGBOX_NPC
	end

FightArea_GalacticBase_Lab_EventScript_GruntM::
	msgbox FightArea_GalacticBase_Lab_Text_GruntM, MSGBOX_NPC
	end

FightArea_GalacticBase_Lab_EventScript_NoteChain::
	msgbox FightArea_GalacticBase_Lab_Text_NoteChain, MSGBOX_SIGN
	end

FightArea_GalacticBase_Lab_EventScript_NoteLakes::
	goto_if_unset FLAG_AOL_LAKE_ACUITY_DONE, FightArea_GalacticBase_Lab_EventScript_NoteLakesEarly
	msgbox FightArea_GalacticBase_Lab_Text_NoteLakes, MSGBOX_SIGN
	end

@ the ferry runs before Lake Acuity's scene
FightArea_GalacticBase_Lab_EventScript_NoteLakesEarly::
	msgbox FightArea_GalacticBase_Lab_Text_NoteLakesEarly, MSGBOX_SIGN
	end

FightArea_GalacticBase_Lab_EventScript_NotePillar::
	msgbox FightArea_GalacticBase_Lab_Text_NotePillar, MSGBOX_SIGN
	end

FightArea_GalacticBase_Lab_EventScript_NotePower::
	msgbox FightArea_GalacticBase_Lab_Text_NotePower, MSGBOX_SIGN
	end

FightArea_GalacticBase_Lab_Text_Charon:
	.string "Charon: Fufufu... The child from the\n"
	.string "Lost Tower. So you got past Mars.\l"
	.string "She does love a fight. I prefer to think.\p"
	.string "You'll want to know what all this is.\n"
	.string "Everyone always does.\p"
	.string "My drill takes the heat from deep inside\n"
	.string "Stark Mountain and turns it into power.\l"
	.string "Endless power!\p"
	.string "It goes along Giovanni's pylons, and it\n"
	.string "feeds the tower on our roof.\p"
	.string "Giovanni rebuilt his Goldenrod mast,\n"
	.string "bigger than before.\l"
	.string "He speaks from there, and my dishes\l"
	.string "carry his voice across Sinnoh, to every\l"
	.string "Pokémon he owns.\p"
	.string "He gets his power. I get his money.\n"
	.string "Everybody wins!\p"
	.string "But the drill is only a power plant.\n"
	.string "My real work is on those desks.\p"
	.string "The Red Chain. Made from the spirits of\n"
	.string "Uxie, Mesprit and Azelf.\p"
	.string "Its light wakes the old relics, and the\n"
	.string "relics call their masters to Spear\l"
	.string "Pillar...\p"
	.string "Oh dear. I've said too much again.\n"
	.string "Read my notes if you like.\l"
	.string "I have copies, of course.$"

FightArea_GalacticBase_Lab_Text_Hatch:
	.string "Charon pressed a button on the\n"
	.string "controls. A hatch opened in the floor!$"

FightArea_GalacticBase_Lab_Text_CharonBye:
	.string "Charon: Now if you'll excuse me,\n"
	.string "I have a ferry to catch.\p"
	.string "Oh, and do switch my drill off if\n"
	.string "you like. The tower will just draw\l"
	.string "its power back down the pylons from\l"
	.string "Kanto instead.\p"
	.string "Fufufu! Toodle-oo!$"

FightArea_GalacticBase_Lab_Text_HatchShut:
	.string "Charon dropped through the hatch,\n"
	.string "and it slammed shut behind him!$"

FightArea_GalacticBase_Lab_Text_Controls:
	.string "It's the drill's controls.\n"
	.string "Drill: RUNNING. POWER OUT: 100%\p"
	.string "There's a big red switch.\n"
	.string "Shut the drill down?$"

FightArea_GalacticBase_Lab_Text_DrillStops:
	.string "{PLAYER} pulled the switch!\p"
	.string "The whole building shudders...\n"
	.string "The drill grinds to a stop!\p"
	.string "...But far overhead, the dishes on\n"
	.string "the roof keep on humming.$"

FightArea_GalacticBase_Lab_Text_GruntsFlee:
	.string "Grunts: The drill's stopped!\n"
	.string "Everybody out! Out!$"

FightArea_GalacticBase_Lab_Text_ControlsCharon:
	.string "Charon: Fufufu. Hands off my\n"
	.string "machine, please.$"

FightArea_GalacticBase_Lab_Text_ControlsOff:
	.string "Drill: STOPPED. POWER OUT: 0%\p"
	.string "Roof tower: RUNNING.\n"
	.string "Power in: Kanto pylons.$"

FightArea_GalacticBase_Lab_Text_Machine:
	.string "A machine full of dials. The needles\n"
	.string "all point at Kanto.$"

FightArea_GalacticBase_Lab_Text_GruntF:
	.string "Shh! I'm copying Charon's notes.\p"
	.string "He gets cross if I spell\n"
	.string "Mesprit wrong.$"

FightArea_GalacticBase_Lab_Text_GruntM:
	.string "These numbers are how much power\n"
	.string "we send to Kanto.\p"
	.string "That's a lot of zeroes.$"

FightArea_GalacticBase_Lab_Text_NoteChain:
	.string "Charon's notes.\p"
	.string "“THE RED CHAIN. Crystals made from\n"
	.string "the spirits of Uxie, Mesprit and\l"
	.string "Azelf.\p"
	.string "Its light wakes the three relics.\n"
	.string "Find all three.”$"

FightArea_GalacticBase_Lab_Text_NoteLakes:
	.string "A report.\p"
	.string "“The lake guardians slept under\n"
	.string "Lake Verity, Lake Valor and Lake\l"
	.string "Acuity. All three taken, as the Boss\l"
	.string "wanted.”$"

FightArea_GalacticBase_Lab_Text_NoteLakesEarly:
	.string "A report.\p"
	.string "“The lake guardians sleep under Lake\n"
	.string "Verity, Lake Valor and Lake Acuity.\p"
	.string "The first two are ours. Commander\n"
	.string "Jupiter has gone for the third.”$"

FightArea_GalacticBase_Lab_Text_NotePillar:
	.string "A map of Mt. Coronet with Spear\n"
	.string "Pillar circled in red.\p"
	.string "In the margin: “Chain ready, then\n"
	.string "Spear Pillar. Rocket, Magma and Aqua\l"
	.string "will be there too.”$"

FightArea_GalacticBase_Lab_Text_NotePower:
	.string "A power report.\p"
	.string "“Stark Mountain Plant. Output: steady.\n"
	.string "Sent to: Rocket relay pylons, Kanto.\l"
	.string "Roof tower: Goldenrod signal, sent\l"
	.string "on across Sinnoh.\l"
	.string "Payment: received.”$"
