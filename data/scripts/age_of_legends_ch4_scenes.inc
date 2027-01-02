@ Age of Legends, Chapter 4 replay: new Sinnoh scenes from the author's chapter 4 notes (9 Dec 2026).

@ ===================================================================== OREBURGH MINE B2F: ROARK and the STONE PLATE
@ Notes, section 2: "fix roarks line and reason for being in the mine. Maybe a team galactic member or 2 is in the
@ mine grabbing one of the type plates. Roarks there trying to stop them. You take on one grunt and roark takes on
@ the other. They get away with the plate anyways." the author's picks: two separate fights; a GEODUDE's Self-Destruct
@ caves the tunnel in behind them; the STONE PLATE.
@ The top tunnel's west end: a grunt digs the PLATE out of the wall at (9,12), another keeps watch at (7,14), and
@ ROARK blocks the way out at (10,15). You come down the shaft (trigger across row 12) and stop behind him at
@ (12,15). The grunts flee down the west tunnel (x 2-5); the cave-in fills its top row (row 16).
	.set MINE_G1, LOCALID_AOL_MINE_GRUNT1
	.set MINE_G2, LOCALID_AOL_MINE_GRUNT2

@ a wave of rock falling: up to four (metatile, x, y), each with a puff of dust, then the map redraws
	.macro aol_mine_rocks m1:req, x1:req, y1:req, m2=0, x2=0, y2=0, m3=0, x3=0, y3=0, m4=0, x4=0, y4=0
	playse SE_M_ROCK_THROW
	aol_fx_burst \x1, \y1, 8, 0, 7
	setmetatile \x1, \y1, \m1, TRUE
	.if \m2
	aol_fx_burst \x2, \y2, 8, 0, 7, 3
	setmetatile \x2, \y2, \m2, TRUE
	.endif
	.if \m3
	aol_fx_burst \x3, \y3, 8, 0, 7, 6
	setmetatile \x3, \y3, \m3, TRUE
	.endif
	.if \m4
	aol_fx_burst \x4, \y4, 8, 0, 7, 9
	setmetatile \x4, \y4, \m4, TRUE
	.endif
	special DrawWholeMapView
	delay 14
	.endm

AoL_EventScript_MineSetup::
	setflag FLAG_AOL_HIDE_MINE_RUBBLE
	setvar VAR_TEMP_F, 1
	goto_if_set FLAG_HIDE_MINE_ROARK, Common_EventScript_NopReturn
	setvar VAR_TEMP_F, 0
	return

AoL_EventScript_MineRoarkTalk::
	goto_if_unset FLAG_HIDE_MINE_ROARK, AoL_EventScript_MineScene
	end

AoL_EventScript_MineScene::
	lockall
	setvar VAR_TEMP_F, 1
	playse SE_PIN
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walkto OBJ_EVENT_ID_PLAYER, 12, 15, SN_SPEED_NORMAL, DIR_WEST, 0, 0
	waitmovement OBJ_EVENT_ID_PLAYER
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	@ the grunt is working the PLATE loose; ROARK's had enough
	aol_plate_show AOL_PLATE_ID_STONE, 9, 12
	aol_plate_move 9, 12, 1, 10
	playse SE_M_ROCK_THROW
	aol_fx_burst 9, 12, 8, 8, 7
	aol_fx_wait
	msgbox AoL_Text_Mine_Roark1, MSGBOX_DEFAULT
	closemessage
	playse SE_M_ROCK_THROW
	aol_fx_burst 9, 12, 8, 8, 7
	aol_fx_wait
	playse SE_M_REFLECT
	aol_plate_show AOL_PLATE_ID_STONE, 9, 12, AOL_PLATE_GLOW
	aol_plate_move 9, 12, 1, 10
	aol_fx_sparkles 9, 12, 8, 4, 2, 3, 14, 40
	aol_fx_wait
	aol_plate_pocket
	delay 16
	applymovement MINE_G1, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_Mine_Grunt1, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement MINE_G2, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_Mine_Grunt2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MINE_ROARK, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_Mine_Roark2, MSGBOX_DEFAULT
	closemessage
	@ ROARK squares up to the lookout; the one with the PLATE comes for you
	sn_walkto LOCALID_MINE_ROARK, 7, 15, SN_SPEED_FAST, DIR_NORTH, 0, 0
	waitmovement LOCALID_MINE_ROARK
	applymovement LOCALID_MINE_ROARK, Common_Movement_FaceUp
	applymovement MINE_G2, Common_Movement_FaceDown
	waitmovement 0
	sn_walkto MINE_G1, 11, 15, SN_SPEED_NORMAL, DIR_EAST, 0, 1
	waitmovement MINE_G1
	applymovement MINE_G1, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_Mine_GruntIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_JOHTO_AOL_MINE_GRUNT, AoL_Text_Mine_GruntDefeat
	@ ROARK's done too
	applymovement MINE_G2, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox AoL_Text_Mine_Grunt2Lost, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MINE_ROARK, Common_Movement_FaceRight
	waitmovement 0
	msgbox AoL_Text_Mine_Roark3, MSGBOX_DEFAULT
	closemessage
	@ Self-Destruct: the tunnel comes down behind them
	msgbox AoL_Text_Mine_SelfDestruct, MSGBOX_DEFAULT
	closemessage
	aol_campan -3, 0, 4
	playmoncry SPECIES_GEODUDE, CRY_MODE_ENCOUNTER
	aol_fx_sparkles 10, 15, 8, 0, 0, 4, 20, 30
	aol_fx_wait
	waitmoncry
	playse SE_M_SELF_DESTRUCT
	aol_fx_burst 10, 15, 8, 0, 3
	aol_fx_burst 4, 16, 8, 0, 3, 6
	aol_fx_shake 4, 30, 2
	delay 10
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject MINE_G1
	removeobject MINE_G2
	clearflag FLAG_AOL_HIDE_MINE_RUBBLE
	addobject LOCALID_AOL_MINE_RUBBLE0
	addobject LOCALID_AOL_MINE_RUBBLE1
	addobject LOCALID_AOL_MINE_RUBBLE2
	addobject LOCALID_AOL_MINE_RUBBLE3
	playse SE_M_ROCK_THROW
	fadescreenswapbuffers FADE_FROM_WHITE
	aol_fx_burst 3, 16, 8, 0, 7
	aol_fx_burst 5, 16, 0, 0, 7, 4
	aol_fx_shake 3, 60, 2
	@ (design note) The roof keeps coming down in
	@ waves: a boulder where the grunt was digging and loose rock everywhere (setmetatile, so it's gone the next time
	@ you come down; the way back to the shaft stays clear)
	delay 8
	aol_mine_rocks 0x208, 9, 13, 0x20A, 10, 13, 0x218, 9, 14, 0x21A, 10, 14
	aol_mine_rocks 0x250, 8, 15, 0x250, 11, 15, 0x250, 10, 15
	aol_mine_rocks 0x250, 6, 14, 0x250, 8, 13, 0x250, 2, 15, 0x250, 7, 14
	aol_mine_rocks 0x250, 14, 15, 0x250, 16, 13, 0x250, 9, 15
	aol_mine_rocks 0x250, 16, 15, 0x250, 5, 18, 0x250, 16, 14, 0x250, 13, 11
	aol_fx_wait
	delay 20
	applymovement LOCALID_MINE_ROARK, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_Mine_Roark4, MSGBOX_DEFAULT
	closemessage
	@ ROARK smashes through the rubble
	sn_walkto LOCALID_MINE_ROARK, 4, 15, SN_SPEED_NORMAL, DIR_SOUTH, 0, 0
	waitmovement LOCALID_MINE_ROARK
	applymovement LOCALID_MINE_ROARK, Common_Movement_FaceDown
	waitmovement 0
	call AoL_EventScript_MineSmash2
	call AoL_EventScript_MineSmash3
	applymovement LOCALID_MINE_ROARK, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	call AoL_EventScript_MineSmash1
	call AoL_EventScript_MineSmash0
	setflag FLAG_AOL_HIDE_MINE_RUBBLE
	delay 20
	applymovement LOCALID_MINE_ROARK, Common_Movement_FaceRight
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox AoL_Text_Mine_Roark5, MSGBOX_DEFAULT
	closemessage
	@ he goes after them, down the ledge in the west tunnel
	applymovement LOCALID_MINE_ROARK, AoL_Movement_MineRoarkDown
	waitmovement LOCALID_MINE_ROARK
	removeobject LOCALID_MINE_ROARK
	aol_camreturn 4
	setflag FLAG_HIDE_MINE_ROARK
	clearflag FLAG_HIDE_GYM_ROARK
	setvar VAR_SINNOH_STORY, 18
	releaseall
	end

AoL_Movement_MineRoarkDown:
	walk_fast_down
	jump_2_down
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	set_invisible
	step_end


	.macro aol_mine_smash rock:req, x:req
	playse SE_M_ROCK_THROW
	aol_fx_burst \x, 16, 8, 0, 7
	removeobject \rock
	aol_fx_wait
	delay 6
	.endm
AoL_EventScript_MineSmash0:
	aol_mine_smash LOCALID_AOL_MINE_RUBBLE0, 2
	return
AoL_EventScript_MineSmash1:
	aol_mine_smash LOCALID_AOL_MINE_RUBBLE1, 3
	return
AoL_EventScript_MineSmash2:
	aol_mine_smash LOCALID_AOL_MINE_RUBBLE2, 4
	return
AoL_EventScript_MineSmash3:
	aol_mine_smash LOCALID_AOL_MINE_RUBBLE3, 5
	return

AoL_Text_Mine_Roark1:
	.string "Roark: Step away from that wall!\p"
	.string "That Plate's been in this mountain\n"
	.string "longer than this mine has!$"

AoL_Text_Mine_Grunt1:
	.string "Grunt: Too late, Gym Leader.\n"
	.string "It's out!\p"
	.string "The Stone Plate! The Boss wants\n"
	.string "every Plate in Sinnoh.$"

AoL_Text_Mine_Grunt2:
	.string "Grunt: Uh, heads up. Someone else\n"
	.string "just came down the shaft.$"

AoL_Text_Mine_Roark2:
	.string "Roark: {PLAYER}? Good timing!\p"
	.string "You take the one with the Plate.\n"
	.string "I've got the other!$"

AoL_Text_Mine_GruntIntro:
	.string "Grunt: You want the Plate? Come and\n"
	.string "take it!$"

AoL_Text_Mine_GruntDefeat:
	.string "Grunt: What?! How?!$"

AoL_Text_Mine_Grunt2Lost:
	.string "Grunt: Ow, ow, ow... He's a Gym\n"
	.string "Leader for a reason...$"

AoL_Text_Mine_Roark3:
	.string "Roark: That's both of you beaten.\n"
	.string "Now hand over that Plate!$"

AoL_Text_Mine_SelfDestruct:
	.string "Grunt: Not a chance!\n"
	.string "Geodude! Self-Destruct!$"

AoL_Text_Mine_Roark4:
	.string "Roark: They brought the tunnel down\n"
	.string "behind them!\p"
	.string "Stand back. I'll clear it.$"

AoL_Text_Mine_Roark5:
	.string "Roark: ...They're long gone. And they\n"
	.string "took the Stone Plate with them.\p"
	.string "Galactic, digging Plates out of my\n"
	.string "mine. I don't like it one bit.\p"
	.string "Thanks for the help, {PLAYER}.\n"
	.string "I'll check the lower tunnels.\p"
	.string "Then come and find me at the Gym in\n"
	.string "town. I owe you a real battle!$"

@ ===================================================================== HEARTHOME: the closed CONTEST HALL
@ Notes, section 3: "Have the hall un enterable due to renovations and at the end of the story dawns rematch will
@ trigger once you try to enter the hall she will pop out and battle you instead of letting you enter. This building
@ doesn't need to be enterable." The hall's warp is moved off the door (warp 4 keeps its index).
@ Test 153: "dawns and mays rematches are in the contest halls, when you try to enter they come out the
@ doors and push you back and you choose if you want to battle them." Holding Up into the door runs this
@ (AoL_DoorInterceptScript in src/aol_rematch.c), and so does pressing A at it. Before the war you get the notice.
@ After the war (test 152: "dawn to be rematchable now") Dawn steps out every time, pushing you back a step, and asks.
@ Her team is her rematch pool (TRAINER_JOHTO_AOL_RM_DAWN, level 100). FLAG_AOL_HALL_DAWN_DONE: you've battled her here.

AoL_EventScript_HallDoorSign::
	lockall
	setvar VAR_0x8004, 4 @ AOL_RM_WAR
	specialvar VAR_RESULT, AoL_RematchUnlocked
	goto_if_ne VAR_RESULT, TRUE, AoL_EventScript_HallClosed
	@ Dawn pops out and pushes you back
	playse SE_DOOR
	opendoor 29, 12
	waitdooranim
	clearflag FLAG_AOL_HIDE_HALL_DAWN
	addobject LOCALID_AOL_HALL_DAWN
	applymovement LOCALID_AOL_HALL_DAWN, AoL_Movement_DoorNpcOut
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_DoorPushedBack
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_AOL_HALL_DAWN, Common_Movement_ExclamationMark
	waitmovement 0
	closedoor 29, 12
	waitdooranim
	goto_if_set FLAG_AOL_HALL_DAWN_DONE, AoL_EventScript_HallDawnAgain
	msgbox AoL_Text_HallDawn1, MSGBOX_YESNO
	goto AoL_EventScript_HallDawnAnswer
AoL_EventScript_HallDawnAgain:
	msgbox AoL_Text_HallDawnAgain, MSGBOX_YESNO
AoL_EventScript_HallDawnAnswer:
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_HallDawnNo
	msgbox AoL_Text_HallDawnGo, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_JOHTO_AOL_RM_DAWN
	trainerbattle_no_intro TRAINER_JOHTO_AOL_RM_DAWN, AoL_Text_HallDawnDefeat
	setflag FLAG_AOL_HALL_DAWN_DONE
	msgbox AoL_Text_HallDawn2, MSGBOX_DEFAULT
	goto AoL_EventScript_HallDawnBackIn
AoL_EventScript_HallDawnNo:
	msgbox AoL_Text_HallDawnNo, MSGBOX_DEFAULT
AoL_EventScript_HallDawnBackIn:
	closemessage
	applymovement LOCALID_AOL_HALL_DAWN, Common_Movement_FaceUp
	waitmovement 0
	opendoor 29, 12
	waitdooranim
	applymovement LOCALID_AOL_HALL_DAWN, AoL_Movement_DoorNpcIn
	waitmovement 0
	removeobject LOCALID_AOL_HALL_DAWN
	setflag FLAG_AOL_HIDE_HALL_DAWN
	closedoor 29, 12
	waitdooranim
	releaseall
	end

AoL_EventScript_HallClosed:
	msgbox AoL_Text_HallClosed, MSGBOX_DEFAULT
	releaseall
	end

@ test 153: a Contest Hall door rematch. The Coordinator steps out of the doorway while you're shoved back a step
@ (still facing the door), then walks back in.
AoL_Movement_DoorNpcOut::
	walk_down
	step_end

AoL_Movement_DoorPushedBack::
	lock_facing_direction
	walk_fast_down
	unlock_facing_direction
	step_end

AoL_Movement_DoorNpcIn::
	walk_up
	set_invisible
	step_end

AoL_Text_HallClosed:
	.string "The doors of the Contest Hall are\n"
	.string "locked tight.\p"
	.string "“Closed for renovations. Sorry for\n"
	.string "the trouble!”$"

AoL_Text_HallDawn1:
	.string "Dawn: Whoa! {PLAYER}?! Shh! I snuck\n"
	.string "in to practise on the new stage!\p"
	.string "After Spear Pillar, I'm not letting\n"
	.string "my Pokémon get rusty.\p"
	.string "So how about it? A battle, right\n"
	.string "here?$"

AoL_Text_HallDawnAgain:
	.string "Dawn: Whoa! {PLAYER}! Back again?\p"
	.string "The stage can wait. Want to battle?$"

AoL_Text_HallDawnGo:
	.string "Dawn: No need to worry. I won't go\n"
	.string "easy on you!$"

AoL_Text_HallDawnDefeat:
	.string "Dawn: Wow... you're the real deal!$"

AoL_Text_HallDawn2:
	.string "Dawn: When this place opens again,\n"
	.string "I'm winning my first Ribbon here.\p"
	.string "You and Ash had better be in the\n"
	.string "front row!\p"
	.string "Now shoo, before somebody catches\n"
	.string "me in here!$"

AoL_Text_HallDawnNo:
	.string "Dawn: Okay! I'm in here most days.\p"
	.string "Now shoo, before somebody catches\n"
	.string "me in here!$"

@ ===================================================================== ROUTE 205: the way round ETERNA FOREST
@ Notes, section 2: "guard off the spot that allows you to ... skip the eterna forrest completely with tree loppers
@ removing a big fallen tree and they don't go away until you've beaten eterna gym." The skip is the cliff path that
@ runs north from the top of Route 205 South (x 22-23) round the forest's east side to Eterna; nothing needs cutting.
@ A big fallen tree (the Route 36 art) lies down that path, with two loppers at work on it; all four objects go
@ with FLAG_BADGE02_GET.
AoL_EventScript_R205_FallenTree::
	msgbox AoL_Text_R205_FallenTree, MSGBOX_SIGN
	end

AoL_EventScript_R205_Lopper1::
	msgbox AoL_Text_R205_Lopper1, MSGBOX_NPC
	end

AoL_EventScript_R205_Lopper2::
	msgbox AoL_Text_R205_Lopper2, MSGBOX_NPC
	end

AoL_Text_R205_FallenTree:
	.string "A huge tree has come down right across\n"
	.string "the path.$"

AoL_Text_R205_Lopper1:
	.string "Bzzzzzzzz!\p"
	.string "Oh, sorry! Didn't see you over the\n"
	.string "saw. This old giant came down in the\l"
	.string "last storm.\p"
	.string "It's going to take us a good while to\n"
	.string "cut through all this.\p"
	.string "Heading to Eterna? You'll have to go\n"
	.string "through the forest, I'm afraid.$"

AoL_Text_R205_Lopper2:
	.string "We've got to chop this trunk into\n"
	.string "pieces small enough to cart off.\p"
	.string "By the time you've seen what Eterna's\n"
	.string "Gym Leader can do, we'll be done!$"

@ ===================================================================== GALACTIC HQ hall: CYRUS's speech
@ Notes, section 5: "make cyrus' speech unavoidable somehow". The hall's map script now starts it the moment you walk
@ in (Ash spots you). These two bits need the camera macros: Ash takes you to the back of the crowd and the view
@ lifts to Cyrus on his stage; afterwards it comes back to you.
AoL_EventScript_HallGather::
	sn_walkto OBJ_EVENT_ID_PLAYER, 21, 13, SN_SPEED_NORMAL, DIR_NORTH, 0, 1
	sn_walkto LOCALID_SN_HALL_LOOKER, 22, 13, SN_SPEED_NORMAL, DIR_NORTH, 0, 0
	waitmovement OBJ_EVENT_ID_PLAYER
	waitmovement LOCALID_SN_HALL_LOOKER
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	applymovement LOCALID_SN_HALL_LOOKER, Common_Movement_FaceUp
	waitmovement 0
	aol_campan -2, -5, 4
	delay 20
	return

AoL_EventScript_HallCamBack::
	aol_camreturn 8
	applymovement LOCALID_SN_HALL_LOOKER, Common_Movement_FaceLeft
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	return

@ Chapter 4 notes s8: "Mt coronet through to spear pillar should have some grunts along the way, not just
@ from team galactic but from team rocket, team magma and team aqua too." The base game's GALACTIC grunts on MT. CORONET
@ (1F tunnel room, 3F, 4F, 5F) are now a mix of all four teams, and they're only there on the way up to the war
@ (VAR_AOL_WAR 1); before and after it the mountain is clear (my call).
AoL_EventScript_CoronetWarGruntsSetup::
	setflag FLAG_AOL_HIDE_CORONET_GRUNTS
	goto_if_ne VAR_AOL_WAR, 1, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_CORONET_GRUNTS
	return

@ ===================================================================== THE SIGNAL TOWERS
@ "lets make top of the battle tower that looks like its had a radio attached to it ... when we first get to it the
@ camera should pan up to show that its a big tower thats been over run by team galactic and that its got a big dish
@ emitting a signal or whatever. i want aqua and magmas base to be the rocket tower too, we should use that as another
@ tower for arceus to destroy and we should write that into the main story too."
@ 9:02am: "Those towers all look so shit, make them out of blocks you have to build with in the game already, don't
@ draw them from scratch". 9:16am: "Just add this part of the tower on top of the existing places" (the tall part of
@ Goldenrod's Radio Tower). So it's those blocks, built into the maps on top of the Battle Tower and on top of the
@ Aqua Hideout's rock (tools/four_regions/towers/build_tower.py; the FIGHT AREA grew 8 rows at the top and LILYCOVE 9
@ to fit them). ARCEUS's Judgment tears the dish off each roof (VAR_AOL_WAR_SCENE 10 and 11 in age_of_legends_war.inc); they stay
@ that way after the war (ON_LOAD).

@ ---- FIGHT AREA: the Battle Tower, Galactic's base (ON_TRANSITION); the first look up at it on your first visit
AoL_EventScript_FATowerSetup::
	goto_if_set FLAG_AOL_FA_TOWER_SEEN, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_WAR_OVER, Common_EventScript_NopReturn
	goto_if_ne VAR_AOL_WAR_SCENE, 0, Common_EventScript_NopReturn
	setvar VAR_TEMP_9, 1
	return

@ ON_LOAD: the dishes gone after the war
AoL_EventScript_FATowerOnLoad::
	goto_if_unset FLAG_AOL_WAR_OVER, Common_EventScript_NopReturn
AoL_EventScript_FATowerWreck::
	setmetatile 49, 3, 0x213, TRUE
	setmetatile 50, 3, 0x22D, TRUE
	setmetatile 51, 3, 0x246, TRUE
	setmetatile 52, 3, 0x25C, TRUE
	setmetatile 49, 4, 0x215, TRUE
	setmetatile 50, 4, 0x22F, TRUE
	setmetatile 51, 4, 0x248, TRUE
	setmetatile 52, 4, 0x25E, TRUE
	setmetatile 49, 5, 0x217, TRUE
	setmetatile 50, 5, 0x231, TRUE
	setmetatile 51, 5, 0x24A, TRUE
	setmetatile 52, 5, 0x260, TRUE
	setmetatile 53, 5, 0x278, TRUE
	setmetatile 48, 6, 0x204, TRUE
	setmetatile 49, 6, 0x219, TRUE
	setmetatile 50, 6, 0x233, TRUE
	setmetatile 51, 6, 0x24C, TRUE
	setmetatile 52, 6, 0x262, TRUE
	setmetatile 53, 6, 0x27D, TRUE
	setmetatile 48, 7, 0x206, TRUE
	setmetatile 49, 7, 0x21B, TRUE
	setmetatile 50, 7, 0x235, TRUE
	setmetatile 52, 7, 0x264, TRUE
	setmetatile 53, 7, 0x27F, TRUE
	setmetatile 48, 8, 0x208, TRUE
	setmetatile 49, 8, 0x21D, TRUE
	setmetatile 50, 8, 0x237, TRUE
	setmetatile 51, 8, 0x24F, TRUE
	setmetatile 53, 8, 0x281, TRUE
	setmetatile 48, 9, 0x20A, TRUE
	setmetatile 49, 9, 0x21F, TRUE
	setmetatile 50, 9, 0x239, TRUE
	setmetatile 51, 9, 0x251, TRUE
	setmetatile 52, 9, 0x267, TRUE
	setmetatile 53, 9, 0x285, TRUE
	setmetatile 48, 10, 0x20C, TRUE
	setmetatile 49, 10, 0x221, TRUE
	setmetatile 50, 10, 0x23B, TRUE
	setmetatile 51, 10, 0x253, TRUE
	setmetatile 52, 10, 0x269, TRUE
	setmetatile 49, 11, 0x223, TRUE
	setmetatile 50, 11, 0x23D, TRUE
	setmetatile 51, 11, 0x255, TRUE
	setmetatile 52, 11, 0x26B, TRUE
	setmetatile 49, 12, 0x225, TRUE
	setmetatile 50, 12, 0x23F, TRUE
	setmetatile 52, 12, 0x26D, TRUE
	setmetatile 53, 12, 0x289, TRUE
	setmetatile 49, 13, 0x227, TRUE
	setmetatile 50, 13, 0x241, TRUE
	setmetatile 52, 13, 0x26F, TRUE
	setmetatile 53, 13, 0x28B, TRUE
	setmetatile 49, 14, 0x229, TRUE
	setmetatile 50, 14, 0x243, TRUE
	setmetatile 51, 15, 0x25A, FALSE
	return

AoL_EventScript_FATowerFirstLook::
	lockall
	setvar VAR_TEMP_9, 0
	setflag FLAG_AOL_FA_TOWER_SEEN
	delay 16
	@ across to the Battle Tower's door, then slowly up it to the dishes on its roof
	aol_campanto 51, 13, 4
	delay 20
	aol_campanto 51, 7, 1
	playse SE_M_SUPERSONIC
	aol_fx_rings 51, 4, 0, 4, 1, 0, 6, 14
	aol_fx_sparkles 51, 4, 0, -4, 1, 0, 6, 80, 6
	delay 50
	msgbox AoL_Text_FATowerFirstLook, MSGBOX_DEFAULT
	closemessage
	aol_fx_wait
	aol_camreturn 4
	releaseall
	end

AoL_Text_FATowerFirstLook:
	.string "Team Galactic has taken over the\n"
	.string "Battle Tower!\p"
	.string "They've built a radio tower right on\n"
	.string "top of it, and the dish on its roof\l"
	.string "is beaming out some kind of signal…$"

@ ---- LILYCOVE: Aqua and Magma's tower, standing on the rock over the mouth of their hideout; the first look up at it
@ the first time you come across the water toward the hideout (coord events)
AoL_EventScript_LYTowerSetup::
	goto_if_set FLAG_AOL_LY_TOWER_SEEN, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_WAR_OVER, Common_EventScript_NopReturn
	goto_if_ne VAR_AOL_WAR_SCENE, 0, Common_EventScript_NopReturn
	setvar VAR_TEMP_9, 1
	return

AoL_EventScript_LYTowerOnLoad::
	goto_if_unset FLAG_AOL_WAR_OVER, Common_EventScript_NopReturn
	@ test 167: this used to run on into Goldenrod's tower wreck
	@ below and stamp Goldenrod's tiles over the middle of Lilycove after the war; it's Lilycove's own wreck
	goto AoL_EventScript_LYTowerWreck

@ (design note) Goldenrod's own Radio Tower after
@ ARCEUS's Judgment: both dishes gone, cracked, scorched, windows smashed (tools/four_regions/towers/goldenrod_wreck.py,
@ in Goldenrod's own copy of its tileset, gTileset_AoL_GoldenrodWreck). From the strike on, and for good after the war.
AoL_EventScript_GRTowerWreck::
	setmetatile 19, 7, 0x280, TRUE
	setmetatile 14, 8, 0x28B, TRUE
	setmetatile 15, 8, 0x2A8, TRUE
	setmetatile 16, 8, 0x2A9, TRUE
	setmetatile 19, 8, 0x2AA, TRUE
	setmetatile 14, 9, 0x2B1, TRUE
	setmetatile 15, 9, 0x2B6, TRUE
	setmetatile 16, 9, 0x2B7, TRUE
	setmetatile 14, 10, 0x2BC, TRUE
	setmetatile 15, 10, 0x2DE, TRUE
	setmetatile 16, 10, 0x308, TRUE
	setmetatile 15, 11, 0x309, TRUE
	setmetatile 16, 11, 0x30A, TRUE
	setmetatile 17, 11, 0x30B, TRUE
	setmetatile 15, 12, 0x30D, TRUE
	setmetatile 16, 12, 0x30E, TRUE
	setmetatile 18, 12, 0x30F, TRUE
	setmetatile 13, 13, 0x314, TRUE
	setmetatile 14, 13, 0x31D, TRUE
	setmetatile 15, 13, 0x31E, TRUE
	setmetatile 16, 13, 0x31F, TRUE
	setmetatile 13, 14, 0x320, TRUE
	setmetatile 14, 14, 0x322, TRUE
	setmetatile 15, 14, 0x323, TRUE
	setmetatile 16, 14, 0x32B, TRUE
	setmetatile 13, 15, 0x333, TRUE
	setmetatile 14, 15, 0x334, TRUE
	setmetatile 16, 15, 0x335, TRUE
	setmetatile 18, 15, 0x336, FALSE
	setmetatile 19, 15, 0x337, FALSE
	setmetatile 20, 15, 0x338, FALSE
	setmetatile 13, 16, 0x33A, TRUE
	setmetatile 14, 16, 0x33D, TRUE
	setmetatile 15, 16, 0x33E, TRUE
	setmetatile 16, 16, 0x33F, TRUE
	setmetatile 18, 16, 0x340, TRUE
	setmetatile 19, 16, 0x341, TRUE
	setmetatile 20, 16, 0x342, TRUE
	setmetatile 14, 17, 0x343, TRUE
	setmetatile 15, 17, 0x345, TRUE
	setmetatile 18, 17, 0x346, TRUE
	setmetatile 19, 17, 0x347, TRUE
	setmetatile 20, 17, 0x35A, TRUE
	setmetatile 15, 18, 0x35C, TRUE
	setmetatile 16, 18, 0x377, TRUE
	setmetatile 19, 18, 0x3A8, TRUE
	setmetatile 20, 18, 0x3AE, TRUE
	setmetatile 16, 19, 0x3B4, TRUE
	setmetatile 17, 19, 0x3BC, TRUE
	setmetatile 14, 20, 0x3BD, TRUE
	setmetatile 15, 20, 0x3C3, TRUE
	setmetatile 17, 20, 0x3C5, TRUE
	setmetatile 18, 20, 0x3CD, TRUE
	setmetatile 18, 21, 0x3CE, TRUE
	return

AoL_EventScript_GRTowerOnLoad::
	goto_if_unset FLAG_AOL_WAR_OVER, Common_EventScript_NopReturn
	goto AoL_EventScript_GRTowerWreck

AoL_EventScript_LYTowerWreck::
	setmetatile 69, 2, 0x264, TRUE
	setmetatile 70, 2, 0x29A, TRUE
	setmetatile 71, 2, 0x2D4, TRUE
	setmetatile 69, 3, 0x273, TRUE
	setmetatile 70, 3, 0x2A7, TRUE
	setmetatile 71, 3, 0x2DD, TRUE
	setmetatile 72, 3, 0x309, TRUE
	setmetatile 68, 4, 0x227, TRUE
	setmetatile 69, 4, 0x275, TRUE
	setmetatile 70, 4, 0x2B6, TRUE
	setmetatile 71, 4, 0x2DF, TRUE
	setmetatile 72, 4, 0x310, TRUE
	setmetatile 68, 5, 0x229, TRUE
	setmetatile 69, 5, 0x277, TRUE
	setmetatile 70, 5, 0x2B9, TRUE
	setmetatile 71, 5, 0x2E6, TRUE
	setmetatile 72, 5, 0x312, TRUE
	setmetatile 68, 6, 0x231, TRUE
	setmetatile 69, 6, 0x27C, TRUE
	setmetatile 70, 6, 0x2BB, TRUE
	setmetatile 71, 6, 0x2E9, TRUE
	setmetatile 72, 6, 0x314, TRUE
	setmetatile 68, 7, 0x239, TRUE
	setmetatile 69, 7, 0x27E, TRUE
	setmetatile 70, 7, 0x2BD, TRUE
	setmetatile 72, 7, 0x316, TRUE
	setmetatile 68, 8, 0x248, TRUE
	setmetatile 69, 8, 0x282, TRUE
	setmetatile 70, 8, 0x2C3, TRUE
	setmetatile 71, 8, 0x2EC, TRUE
	setmetatile 72, 8, 0x318, TRUE
	setmetatile 68, 9, 0x24E, TRUE
	setmetatile 69, 9, 0x284, TRUE
	setmetatile 70, 9, 0x2C5, TRUE
	setmetatile 71, 9, 0x2F0, TRUE
	setmetatile 69, 10, 0x287, TRUE
	setmetatile 70, 10, 0x2C7, TRUE
	setmetatile 71, 10, 0x2F2, TRUE
	setmetatile 72, 10, 0x31B, TRUE
	setmetatile 69, 11, 0x289, TRUE
	setmetatile 70, 11, 0x2CD, TRUE
	setmetatile 71, 11, 0x2F4, TRUE
	setmetatile 72, 11, 0x31D, TRUE
	setmetatile 69, 12, 0x28F, TRUE
	setmetatile 70, 12, 0x2CF, TRUE
	setmetatile 71, 12, 0x2F9, TRUE
	setmetatile 72, 12, 0x31F, TRUE
	return

AoL_EventScript_LYTowerFirstLook::
	lockall
	setvar VAR_TEMP_9, 0
	setflag FLAG_AOL_LY_TOWER_SEEN
	playse SE_PIN
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	aol_campanto 70, 11, 2
	delay 10
	aol_campanto 70, 6, 1
	playse SE_M_SUPERSONIC
	aol_fx_rings 70, 3, 8, 4, 1, 0, 6, 14
	aol_fx_sparkles 70, 3, 8, -4, 1, 0, 6, 80, 6
	delay 50
	msgbox AoL_Text_LYTowerFirstLook, MSGBOX_DEFAULT
	closemessage
	aol_fx_wait
	aol_camreturn 4
	releaseall
	end

AoL_Text_LYTowerFirstLook:
	.string "A tower stands right on top of\n"
	.string "Team Aqua's hideout!\p"
	.string "It's just like Goldenrod's Radio\n"
	.string "Tower… Aqua and Magma must have\l"
	.string "built it together.\p"
	.string "The dish on its roof is beaming out\n"
	.string "some kind of signal…$"
