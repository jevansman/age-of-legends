CanalaveCity_House3_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CanalaveCity_House3_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CanalaveCity_House3_OnFrame
	.byte 0

@ Age of Legends test 112: the boy is in his endless nightmare (in bed) from your first visit
@ until you bring ELDRITCH a CRESSELIA. Then CRESSELIA wakes him, and ELDRITCH gives you a LUCKY EGG.
CanalaveCity_House3_OnTransition:
	setflag FLAG_AOL_HIDE_HOUSE_ELDRITCH
	setflag FLAG_AOL_HIDE_HOUSE_CRESSELIA
	setvar VAR_TEMP_1, 0
	goto_if_set FLAG_AOL_ELDRITCH_SON_CURED, CanalaveCity_House3_OnTransition_End
	setobjectxyperm LOCALID_ELDRITCH_BOY, 8, 3
	setobjectmovementtype LOCALID_ELDRITCH_BOY, MOVEMENT_TYPE_FACE_DOWN
	goto_if_unset FLAG_AOL_ELDRITCH_CURE_PENDING, CanalaveCity_House3_OnTransition_End
	clearflag FLAG_AOL_HIDE_HOUSE_ELDRITCH
	setvar VAR_TEMP_1, 1
CanalaveCity_House3_OnTransition_End:
	end

CanalaveCity_House3_OnFrame:
	map_script_2 VAR_TEMP_1, 1, CanalaveCity_House3_EventScript_AoLWakeUp
	.2byte 0

CanalaveCity_House3_EventScript_AoLWakeUp::
	lockall
	setvar VAR_TEMP_1, 2
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox CanalaveCity_House3_Text_AoLHereHeIs, MSGBOX_DEFAULT
	closemessage
	aol_fx_ball 6, 4, 8, 0, 7, 3, 8, 0, 1, AOL_BALL_POKE
	delay 31
	playse SE_BALL_OPEN
	clearflag FLAG_AOL_HIDE_HOUSE_CRESSELIA
	addobject LOCALID_AOL_HOUSE_CRESSELIA
	playmoncry SPECIES_CRESSELIA, CRY_MODE_NORMAL
	waitmoncry
	aol_fx_wait
	msgbox CanalaveCity_House3_Text_AoLLight, MSGBOX_DEFAULT
	closemessage
	aol_fx_sparkles 8, 3, 8, -8, 0, 1, 20, 90
	aol_fx_tint 5, 8, 20, 30, 20
	aol_fx_wait
	playfanfare MUS_HEAL
	waitfanfare
	playse SE_PIN
	applymovement LOCALID_ELDRITCH_BOY, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox CanalaveCity_House3_Text_SNWokeUp, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ELDRITCH_MOM, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_ELDRITCH_MOM, Common_Movement_FaceRight
	waitmovement 0
	msgbox CanalaveCity_House3_Text_SNYoureAwake, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ELDRITCH_BOY, Common_Movement_FaceLeft
	waitmovement 0
	msgbox CanalaveCity_House3_Text_SNScary, MSGBOX_DEFAULT
	msgbox CanalaveCity_House3_Text_AoLBrightLight, MSGBOX_DEFAULT
	closemessage
	playse SE_BALL_OPEN
	removeobject LOCALID_AOL_HOUSE_CRESSELIA
	setflag FLAG_AOL_HIDE_HOUSE_CRESSELIA
	msgbox CanalaveCity_House3_Text_AoLCresseliaBack, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_HOUSE_ELDRITCH, Common_Movement_FaceDown
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox CanalaveCity_House3_Text_AoLEldritchThanks, MSGBOX_DEFAULT
	giveitem ITEM_LUCKY_EGG
	msgbox CanalaveCity_House3_Text_AoLEldritchDocks, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_AOL_ELDRITCH_SON_CURED
	setflag FLAG_SN_ELDRITCH_SON_WOKE
	clearflag FLAG_AOL_ELDRITCH_CURE_PENDING
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_AOL_HOUSE_ELDRITCH
	setflag FLAG_AOL_HIDE_HOUSE_ELDRITCH
	fadescreen FADE_FROM_BLACK
	releaseall
	end

CanalaveCity_House3_Text_AoLHereHeIs:
	.string "Eldritch: Here he is... He hasn't\n"
	.string "woken up in days.\p"
	.string "Please. Let Cresselia see him.$"

CanalaveCity_House3_Text_AoLLight:
	.string "Cresselia floated over to the bed...$"

CanalaveCity_House3_Text_AoLBrightLight:
	.string "...But then a bright light came, and\n"
	.string "the dark Pokémon went away.$"

CanalaveCity_House3_Text_AoLCresseliaBack:
	.string "Cresselia returned to its Poké Ball.$"

CanalaveCity_House3_Text_AoLEldritchThanks:
	.string "Eldritch: I... I don't know how to\n"
	.string "thank you.\p"
	.string "Here. I pulled this out of my nets\n"
	.string "years ago. I've always kept it for\l"
	.string "luck. I want you to have it.$"

CanalaveCity_House3_Text_AoLEldritchDocks:
	.string "Eldritch: I'll be back at the docks\n"
	.string "whenever you need a boat.$"

CanalaveCity_House3_Text_PtNpc1:
	.string "The little boy is thrashing about in his\n"
	.string "sleep.\p"
	.string "He appears to be in torment... He is\n"
	.string "muttering something...\p"
	.string "“Dar... DARK...is watching...me...”$"

CanalaveCity_House3_EventScript_PtNpc1::
	lock
	goto_if_set FLAG_AOL_ELDRITCH_SON_CURED, CanalaveCity_House3_EventScript_SNBoyAwake
	goto CanalaveCity_House3_EventScript_SNBoyThrash
	msgbox CanalaveCity_House3_Text_SNWingGlows, MSGBOX_DEFAULT
	playfanfare MUS_HEAL
	waitfanfare
	applymovement LOCALID_ELDRITCH_BOY, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox CanalaveCity_House3_Text_SNWokeUp, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SN_ELDRITCH_SON_WOKE
	applymovement LOCALID_ELDRITCH_MOM, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walktoplayer LOCALID_ELDRITCH_MOM, SN_SPEED_FAST, 0, 0
	waitmovement LOCALID_ELDRITCH_MOM
	sn_playerface LOCALID_ELDRITCH_MOM, 1
	waitmovement OBJ_EVENT_ID_PLAYER
	msgbox CanalaveCity_House3_Text_SNYoureAwake, MSGBOX_DEFAULT
	msgbox CanalaveCity_House3_Text_SNNeverForget, MSGBOX_DEFAULT
	release
	end
CanalaveCity_House3_EventScript_SNBoyAwake:
	faceplayer
	msgbox CanalaveCity_House3_Text_SNSailor, MSGBOX_DEFAULT
	release
	end
CanalaveCity_House3_EventScript_SNBoyThrash:
	msgbox CanalaveCity_House3_Text_PtNpc1, MSGBOX_DEFAULT
	release
	end

CanalaveCity_House3_Text_PtNpc2:
	.string "I never thought our boy would fall into\n"
	.string "this endless nightmare...\p"
	.string "It's happened in Canalave before...\n"
	.string "People who never woke up at all.\p"
	.string "My husband Eldritch is down at the\n"
	.string "docks. He says there's a Pokémon on\l"
	.string "Fullmoon Island that could help...$"

CanalaveCity_House3_EventScript_PtNpc2::
	lock
	faceplayer
	goto_if_set FLAG_AOL_ELDRITCH_SON_CURED, CanalaveCity_House3_EventScript_SNMomThanks
	goto CanalaveCity_House3_EventScript_SNMomWorried
	release
	end
CanalaveCity_House3_EventScript_SNMomWorried:
	msgbox CanalaveCity_House3_Text_PtNpc2, MSGBOX_DEFAULT
	release
	end
CanalaveCity_House3_EventScript_SNMomThanks:
	msgbox CanalaveCity_House3_Text_SNCantThank, MSGBOX_DEFAULT
	release
	end

CanalaveCity_House3_Text_SNWingGlows:
	.string "The little boy is thrashing about in his\n"
	.string "sleep.\p"
	.string "{PLAYER}’s Lunar Wing began to glow...\p"
	.string "The boy’s sleeping face became\n"
	.string "untroubled and serene!$"

CanalaveCity_House3_Text_SNWokeUp:
	.string "The little boy woke up!$"

CanalaveCity_House3_Text_SNYoureAwake:
	.string "Oh, my gosh! You’re awake!\p"
	.string "Oh, my son... I... I don’t know what to\n"
	.string "say...$"

CanalaveCity_House3_Text_SNNeverForget:
	.string "Thank you! We’ll never forget you!$"

CanalaveCity_House3_Text_SNSailor:
	.string "I’m going to be a Sailor like my daddy!\p"
	.string "He’s a real man among men! Even the sea\n"
	.string "doesn’t scare him!\p"
	.string "Oh, but a Gym Leader’d be cool, too!\n"
	.string "Byron is so awesome!$"

CanalaveCity_House3_Text_SNScary:
	.string "I couldn’t wake up... I saw it...\p"
	.string "It was a scary dream... It was a dark\n"
	.string "place...\p"
	.string "And there was a dark Pokémon...\p"
	.string "But, Daddy, Mommy... I could always hear\n"
	.string "your voices...$"

CanalaveCity_House3_Text_SNCantThank:
	.string "Thank you! We can’t thank you enough,\n"
	.string "but thank you!$"
