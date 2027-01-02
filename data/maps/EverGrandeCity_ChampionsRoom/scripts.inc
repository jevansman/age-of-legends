EverGrandeCity_ChampionsRoom_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EverGrandeCity_ChampionsRoom_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, EverGrandeCity_ChampionsRoom_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EverGrandeCity_ChampionsRoom_OnFrame
	.byte 0

EverGrandeCity_ChampionsRoom_OnTransition:
	call Common_EventScript_SetupRivalGfxId
	end

EverGrandeCity_ChampionsRoom_OnWarp:
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_ChampionsRoom_EventScript_PlayerTurnNorth
	.2byte 0

EverGrandeCity_ChampionsRoom_EventScript_PlayerTurnNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

EverGrandeCity_ChampionsRoom_OnFrame:
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_ChampionsRoom_EventScript_EnterRoom
	.2byte 0

EverGrandeCity_ChampionsRoom_EventScript_EnterRoom::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp4
	waitmovement 0
	delay 40
	applymovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerApproachWallace
	waitmovement 0
	setvar VAR_TEMP_1, 1
	goto EverGrandeCity_ChampionsRoom_EventScript_Wallace
	releaseall
	end

EverGrandeCity_ChampionsRoom_Movement_PlayerApproachWallace:
	walk_up
	walk_up
	step_end

EverGrandeCity_ChampionsRoom_EventScript_Wallace::
	playbgm MUS_ENCOUNTER_CHAMPION, FALSE
	msgbox EverGrandeCity_ChampionsRoom_Text_IntroSpeech, MSGBOX_DEFAULT
	aol_rematch_league 2, TRAINER_HOENN_WALLACE, TRAINER_JOHTO_AOL_RM_WALLACE, EverGrandeCity_ChampionsRoom_Text_Defeat @ test 152
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
	end

EverGrandeCity_ChampionsRoom_EventScript_Defeated::
	playse SE_DOOR
	setmetatile 6, 1, METATILE_EliteFour_OpenDoorChampion_Frame, FALSE
	setmetatile 6, 2, METATILE_EliteFour_OpenDoorChampion_Opening, FALSE
	special DrawWholeMapView
	msgbox EverGrandeCity_ChampionsRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
	@ Age of Legends: Emerald's rival is cut; PROF. BIRCH comes straight in.
	closemessage
	playse SE_DOOR
	goto EverGrandeCity_ChampionsRoom_EventScript_BirchArrivesExitForHoF
	end

EverGrandeCity_ChampionsRoom_EventScript_BirchArrivesExitForHoF::
	@ Age of Legends test 125: STEVEN and BRENDAN come in instead of PROF. BIRCH,
	@ and nobody rates your POKeDEX here.
	closemessage
	playbgm MUS_ENCOUNTER_BRENDAN, FALSE
	addobject LOCALID_AOL_CR_STEVEN
	addobject LOCALID_AOL_CR_BRENDAN
	applymovement LOCALID_AOL_CR_STEVEN, EverGrandeCity_ChampionsRoom_Movement_BirchArrives
	applymovement LOCALID_AOL_CR_BRENDAN, EverGrandeCity_ChampionsRoom_Movement_AoLBrendanArrives
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox EverGrandeCity_ChampionsRoom_Text_AoLSteven1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox EverGrandeCity_ChampionsRoom_Text_AoLBrendan1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox EverGrandeCity_ChampionsRoom_Text_AoLSteven2, MSGBOX_DEFAULT
	closemessage
	fadedefaultbgm
	applymovement LOCALID_CHAMPIONS_ROOM_WALLACE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	applymovement LOCALID_CHAMPIONS_ROOM_WALLACE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox EverGrandeCity_ChampionsRoom_Text_WallaceComeWithMe, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_CHAMPIONS_ROOM_WALLACE, EverGrandeCity_ChampionsRoom_Movement_WallaceExitStart
	applymovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerExitStart
	applymovement LOCALID_AOL_CR_STEVEN, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_AOL_CR_BRENDAN, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox EverGrandeCity_ChampionsRoom_Text_WallaceWaitOutside, MSGBOX_DEFAULT
	msgbox EverGrandeCity_ChampionsRoom_Text_BirchThatsTheRule, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CHAMPIONS_ROOM_WALLACE, EverGrandeCity_ChampionsRoom_Movement_WallaceExit
	applymovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerExit
	waitmovement 0
	setflag FLAG_HIDE_PETALBURG_GYM_GREETER
	warp MAP_EVER_GRANDE_CITY_HALL_OF_FAME, 7, 16
	waitstate
	releaseall
	end

EverGrandeCity_ChampionsRoom_Movement_PlayerExitStart:
	walk_up
	walk_up
	step_end

EverGrandeCity_ChampionsRoom_Movement_PlayerExit:
	walk_up
	delay_16
	walk_up
	delay_8
	set_invisible
	step_end

EverGrandeCity_ChampionsRoom_Movement_WallaceExitStart:
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

EverGrandeCity_ChampionsRoom_Movement_WallaceExit:
	walk_up
	delay_8
	set_invisible
	step_end

EverGrandeCity_ChampionsRoom_Movement_AoLBrendanArrives:
	delay_16
	delay_16
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_up
	walk_in_place_faster_right
	step_end

EverGrandeCity_ChampionsRoom_Movement_BirchArrives:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_up
	walk_in_place_faster_left
	step_end

EverGrandeCity_ChampionsRoom_Text_IntroSpeech:
	@ Age of Legends test 108: no SOOTOPOLIS crisis in this story; WALLACE heard about
	@ the open sea (he wasn't there).
	.string "Wallace: Welcome, {PLAYER}{KUN}.\p"
	.string "I heard about the open sea.\n"
	.string "Groudon, Kyogre, Rayquaza…\p"
	.string "And you held your ground beside\n"
	.string "Steven and Brendan.\p"
	.string "You did that by working as one\n"
	.string "with your Pokémon.\p"
	.string "We Trainers raise Pokémon by giving\n"
	.string "them items and by teaching them new\l"
	.string "techniques for battle.\p"
	.string "But we ourselves also learn many\n"
	.string "things from Pokémon.\p"
	.string "And this is where your achievements\n"
	.string "are put to the test against what\l"
	.string "others like you have achieved.\p"
	.string "Now!\p"
	.string "Who can most elegantly dance with\n"
	.string "their Pokémon in Hoenn?\p"
	.string "Show me right here and now!$"

EverGrandeCity_ChampionsRoom_Text_Defeat:
	.string "I, the Champion, fall in defeat…\p"
	.string "That was wonderful work.\n"
	.string "You were elegant, infuriatingly so.\l"
	.string "And yet it was utterly glorious!\p"
	.string "Kudos to you, {PLAYER}{KUN}!\p"
	.string "You are a truly noble Pokémon\n"
	.string "Trainer!$"

EverGrandeCity_ChampionsRoom_Text_PostBattleSpeech:
	.string "Wallace: The Pokémon you sent into\n"
	.string "battle…\p"
	.string "At times they danced like a spring\n"
	.string "breeze, and at times they struck like\l"
	.string "lightning.\p"
	.string "It was with light, yet surefooted,\n"
	.string "elegance that you led your Pokémon.\p"
	.string "Even I felt bedazzled by your masterful\n"
	.string "performance!\p"
	.string "Steven, then Brendan, now me.\n"
	.string "Big shoes to fill.\p"
	.string "And now they are yours.\p"
	.string "You now stand at the glorious peak of\n"
	.string "the Pokémon League.\p"
	.string "I now proclaim you to be the new Hoenn\n"
	.string "region…$"

EverGrandeCity_ChampionsRoom_Text_AoLSteven1:
	.string "Steven: {PLAYER}! We came as soon as\n"
	.string "we heard.\p"
	.string "Hoenn's new Champion. I knew you had\n"
	.string "it in you, ever since that day in\l"
	.string "the Embedded Tower.$"  @ test 128: they met in JOHTO, not GRANITE CAVE

EverGrandeCity_ChampionsRoom_Text_AoLBrendan1:
	.string "Brendan: Way to go, {PLAYER}!\p"
	.string "Oh, and I heard Dad got chased by a\n"
	.string "Zigzagoon the day you landed.\p"
	.string "Don't tell him I know. Ha!$"

EverGrandeCity_ChampionsRoom_Text_AoLSteven2:
	.string "Steven: Giovanni still holds Groudon,\n"
	.string "Kyogre and Rayquaza. We'll face that\l"
	.string "soon enough.\p"
	.string "But today belongs to you.$"

EverGrandeCity_ChampionsRoom_Text_BirchThatsTheRule:
	.string "Brendan: Ha! I know, I know.\n"
	.string "That's the rule!\p"
	.string "Go on, {PLAYER}! We'll be right here.$"

EverGrandeCity_ChampionsRoom_Text_WallaceComeWithMe:
	.string "Wallace: {PLAYER}{KUN}…\p"
	.string "No, let me rephrase that properly.\p"
	.string "The new Champion!\p"
	.string "Come with me.$"

EverGrandeCity_ChampionsRoom_Text_WallaceWaitOutside:
	.string "Wallace: Steven, Brendan… You know\n"
	.string "the rule.\p"
	.string "This moment belongs to the new\n"
	.string "Champion alone.$"

