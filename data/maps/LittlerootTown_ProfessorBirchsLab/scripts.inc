LittlerootTown_ProfessorBirchsLab_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SandgemLab_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SandgemLab_OnFrame_AgeOfLegends
	.byte 0

SandgemLab_OnFrame_AgeOfLegends:
	map_script_2 VAR_FR_ARRIVAL_SCENE, FR_ARRIVAL_ROWAN_LAB, FourRegions_EventScript_RowanLabStarter
	map_script_2 VAR_AOL_POST_LEAGUE, 2, AoL_EventScript_RowanLabLeague
	.2byte 0

SandgemLab_OnTransition:
	@ Age of Legends: you first meet Dawn outside the lab (her Sandgem battle),
	@ and she is on the road with Ash after that, so she never stands in here.
	call_if_set FLAG_SINNOH_INTRO_SKIPPED, SandgemLab_EventScript_HideDawn
	call LittlerootTown_ProfessorBirchsLab_EventScript_SNVis_LAB_OAK
	aol_assistantisdawn
	goto_if_eq VAR_RESULT, MALE, SandgemLab_EventScript_SetDawn
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SINNOH_LUCAS
	end

SandgemLab_EventScript_SetDawn::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SINNOH_DAWN
	end

SandgemLab_EventScript_HideDawn:
	setflag FLAG_HIDE_LAB_DAWN
	return

SandgemLab_EventScript_SceneLeft::
	lockall
	applymovement LOCALID_PLAYER, SandgemLab_Movement_WalkToRowanLeft
	waitmovement 0
	goto SandgemLab_EventScript_Scene

SandgemLab_EventScript_SceneRight::
	lockall
	applymovement LOCALID_PLAYER, SandgemLab_Movement_WalkToRowanRight
	waitmovement 0
	goto SandgemLab_EventScript_Scene

SandgemLab_EventScript_Scene::
	call Sinnoh_EventScript_BufferCounterpartName
	bufferleadmonspeciesname STR_VAR_2
	msgbox SandgemLab_Text_RowanWelcome, MSGBOX_DEFAULT
	msgbox SandgemLab_Text_PtNickname, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SandgemLab_EventScript_PtNoNick
	setvar VAR_0x8004, 0
	call Common_EventScript_NameReceivedPartyMon
SandgemLab_EventScript_PtNoNick:
	msgbox SandgemLab_Text_PtSomething, MSGBOX_DEFAULT
	msgbox SandgemLab_Text_PtRecordData, MSGBOX_YESNO
SandgemLab_EventScript_PtAskDex:
	goto_if_eq VAR_RESULT, YES, SandgemLab_EventScript_PtDexYes
	msgbox SandgemLab_Text_PtAskAgain, MSGBOX_YESNO
	goto SandgemLab_EventScript_PtAskDex
SandgemLab_EventScript_PtDexYes:
	msgbox SandgemLab_Text_PtGoodAnswer, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SandgemLab_Text_ReceivedPokedex
	waitfanfare
	waitmessage
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	msgbox SandgemLab_Text_RowanPokedex, MSGBOX_DEFAULT
	call Sinnoh_EventScript_BufferCounterpartName
	aol_assistantisdawn
	call_if_eq VAR_RESULT, MALE, SandgemLab_Text_PtCounterpart_ScrD
	call_if_eq VAR_RESULT, FEMALE, SandgemLab_Text_PtCounterpart_ScrL
	closemessage
	applymovement LOCALID_SANDGEM_LAB_ASSISTANT, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SandgemLab_Text_AssistantGoHome, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HIDE_LAB_DAWN
	setvar VAR_SINNOH_STORY, 9
	releaseall
	end

SandgemLab_EventScript_Rowan::
	lock
	faceplayer
	goto_if_set FLAG_SN_GAME_CLEAR, SandgemLab_EventScript_SNRowanDex
SandgemLab_EventScript_RowanNormal:
	msgbox SandgemLab_Text_RowanAdvice, MSGBOX_DEFAULT
	release
	end

SandgemLab_EventScript_Assistant::
	lock
	call Sinnoh_EventScript_BufferCounterpartName
	faceplayer
	msgbox SandgemLab_Text_AssistantAdvice, MSGBOX_DEFAULT
	release
	end

SandgemLab_Movement_WalkToRowanLeft:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

SandgemLab_Movement_WalkToRowanRight:
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

SandgemLab_Text_RowanWelcome:
	.string "Professor: Well, well, look who’s here.\p"
	.string "{PLAYER}, was it? Let’s have a look at\n"
	.string "your Pokémon.\p"
	.string "Professor: ...\p"
	.string "Hmm... I see...\p"
	.string "This Pokémon seems to be rather happy.\p"
	.string "Professor: When I first saw you two\n"
	.string "about to step into the tall grass\p"
	.string "without Pokémon, I was shocked.\p"
	.string "I was astounded by these foolhardy\n"
	.string "children.\p"
	.string "But now, you’ve astounded me in an\n"
	.string "entirely different way.\p"
	.string "Already, there is a bond growing\n"
	.string "between you and that Pokémon.\p"
	.string "I feel privileged to have met you.\p"
	.string "I’m sure {STR_VAR_2} feels the same way\n"
	.string "about you.\p"
	.string "That’s why I’ll ask you to cherish that\n"
	.string "{STR_VAR_2} of yours.$"

SandgemLab_Text_ReceivedPokedex:
	.string "{PLAYER} obtained the Pokédex!$"

SandgemLab_Text_RowanPokedex:
	.string "Rowan: That Pokédex is a very\n"
	.string "high-tech device.\p"
	.string "It will automatically record data on\n"
	.string "every kind of Pokémon you encounter.\p"
	.string "{PLAYER}, I ask that you go everywhere\n"
	.string "and meet every kind of\p"
	.string "Pokémon in this region!\p"
	.string "Rowan: When you walked up Route 201\n"
	.string "with your Pokémon, what did you feel?\p"
	.string "Even now, I get a thrill whenever\n"
	.string "I’m with a Pokémon.\p"
	.string "Now, you should know that there are\n"
	.string "countless Pokémon in this world.\p"
	.string "That means there are just as many\n"
	.string "thrills waiting for you out there!\p"
	.string "Now go!\p"
	.string "{PLAYER}, your grand adventure begins\n"
	.string "right now!$"

SandgemLab_Text_AssistantGoHome:
	.string "{STR_VAR_1}: The Professor wants to talk\n"
	.string "to you outside. Come on!$"

SandgemLab_Text_RowanAdvice:
	.string "Rowan: A Pokémon grows when it is\n"
	.string "trusted. Remember that.$"

SandgemLab_Text_AssistantAdvice:
	.string "{STR_VAR_1}: Weaken a wild Pokémon\n"
	.string "before you throw a Poké Ball.\l"
	.string "It works much better that way!$"

@ Scripts antiguos del laboratorio de Hoenn (sin uso en Sinnoh). Se mantienen
@ porque otras partes del juego base los referencian.
	.set LOCALID_BIRCHS_LAB_AIDE, 10
	.set LOCALID_BIRCHS_LAB_BIRCH, 11
	.set LOCALID_BIRCHS_LAB_RIVAL, 12
	.set LOCALID_BIRCHS_LAB_CYNDAQUIL_BALL, 13
	.set LOCALID_BIRCHS_LAB_TOTODILE_BALL, 14
	.set LOCALID_BIRCHS_LAB_CHIKORITA_BALL, 15

LittlerootTown_ProfessorBirchsLab_OldHoenn_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LittlerootTown_ProfessorBirchsLab_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, LittlerootTown_ProfessorBirchsLab_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LittlerootTown_ProfessorBirchsLab_OnFrame
	.byte 0

	@ State descriptions for VAR_DEX_UPGRADE_JOHTO_STARTER_STATE
	@ 1: Beat Elite Four, Dex upgrade ready
	@ 2: Received National Dex
	@ 3: Left lab after receiving National Dex
	@ 4: Entered lab after catching all Hoenn mons
	@ 5: Birch told player to choose Johto starter
	@ 6: Chose Johto starter

	@ State descriptions for VAR_BIRCH_LAB_STATE
	@ 1: Never occurs
	@ 2: Chose starter
	@ 3: Received starter in lab
	@ 4: Defeated rival on Route 103
	@ 5: Received pokedex

LittlerootTown_ProfessorBirchsLab_OnTransition:
	call Common_EventScript_SetupRivalGfxId
	call ProfBirch_EventScript_UpdateLocation
	goto_if_ge VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 6, LittlerootTown_ProfessorBirchsLab_EventScript_SetAfterJohtoStarterLayout
	goto_if_ge VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 4, LittlerootTown_ProfessorBirchsLab_EventScript_SetJohtoStarterLayout
	goto_if_eq VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 3, LittlerootTown_ProfessorBirchsLab_EventScript_CheckReadyForJohtoStarter
	end

LittlerootTown_ProfessorBirchsLab_EventScript_CheckReadyForJohtoStarter::
	specialvar VAR_RESULT, HasAllHoennMons
	goto_if_eq VAR_RESULT, TRUE, LittlerootTown_ProfessorBirchsLab_EventScript_SetReadyForJohtoStarter
	setobjectmovementtype LOCALID_BIRCHS_LAB_RIVAL, MOVEMENT_TYPE_WANDER_UP_AND_DOWN
	setobjectxyperm LOCALID_BIRCHS_LAB_RIVAL, 5, 10
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SetReadyForJohtoStarter::
	setvar VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 4
	goto LittlerootTown_ProfessorBirchsLab_EventScript_SetJohtoStarterLayout

LittlerootTown_ProfessorBirchsLab_EventScript_SetJohtoStarterLayout::
	setmaplayoutindex LAYOUT_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB_WITH_TABLE
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SetAfterJohtoStarterLayout::
	setmaplayoutindex LAYOUT_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB_WITH_TABLE
	setobjectmovementtype LOCALID_BIRCHS_LAB_RIVAL, MOVEMENT_TYPE_WANDER_UP_AND_DOWN
	setobjectxyperm LOCALID_BIRCHS_LAB_RIVAL, 5, 10
	end

LittlerootTown_ProfessorBirchsLab_OnWarp:
	map_script_2 VAR_BIRCH_LAB_STATE, 2, LittlerootTown_ProfessorBirchsLab_EventScript_SetPlayerPosForReceiveStarter
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 1, LittlerootTown_ProfessorBirchsLab_EventScript_SetObjectPosForDexUpgrade
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 2, LittlerootTown_ProfessorBirchsLab_EventScript_SetObjectPosForDexUpgrade
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 3, LittlerootTown_ProfessorBirchsLab_EventScript_AddRivalObject
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 6, LittlerootTown_ProfessorBirchsLab_EventScript_AddRivalObject
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 4, LittlerootTown_ProfessorBirchsLab_EventScript_SetObjectPosForJohtoStarters
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 5, LittlerootTown_ProfessorBirchsLab_EventScript_SetObjectPosForJohtoStarters
	.2byte 0

LittlerootTown_ProfessorBirchsLab_EventScript_SetPlayerPosForReceiveStarter::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SetObjectPosForDexUpgrade::
	turnobject LOCALID_PLAYER, DIR_NORTH
	addobject LOCALID_BIRCHS_LAB_BIRCH
	addobject LOCALID_BIRCHS_LAB_RIVAL
	turnobject LOCALID_BIRCHS_LAB_RIVAL, DIR_NORTH
	setobjectxy LOCALID_BIRCHS_LAB_RIVAL, 5, 5
	turnobject LOCALID_BIRCHS_LAB_BIRCH, DIR_SOUTH
	setobjectxy LOCALID_BIRCHS_LAB_BIRCH, 6, 4
	turnobject LOCALID_BIRCHS_LAB_AIDE, DIR_EAST
	setobjectxy LOCALID_BIRCHS_LAB_AIDE, 10, 10
	end

LittlerootTown_ProfessorBirchsLab_EventScript_AddRivalObject::
	addobject LOCALID_BIRCHS_LAB_RIVAL
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SetObjectPosForJohtoStarters::
	addobject LOCALID_BIRCHS_LAB_CYNDAQUIL_BALL
	addobject LOCALID_BIRCHS_LAB_TOTODILE_BALL
	addobject LOCALID_BIRCHS_LAB_CHIKORITA_BALL
	addobject LOCALID_BIRCHS_LAB_RIVAL
	turnobject LOCALID_BIRCHS_LAB_CYNDAQUIL_BALL, DIR_SOUTH
	setobjectxy LOCALID_BIRCHS_LAB_CYNDAQUIL_BALL, 8, 4
	turnobject LOCALID_BIRCHS_LAB_TOTODILE_BALL, DIR_SOUTH
	setobjectxy LOCALID_BIRCHS_LAB_TOTODILE_BALL, 9, 4
	turnobject LOCALID_BIRCHS_LAB_CHIKORITA_BALL, DIR_SOUTH
	setobjectxy LOCALID_BIRCHS_LAB_CHIKORITA_BALL, 10, 4
	turnobject LOCALID_BIRCHS_LAB_BIRCH, DIR_SOUTH
	setobjectxy LOCALID_BIRCHS_LAB_BIRCH, 6, 4
	turnobject LOCALID_BIRCHS_LAB_RIVAL, DIR_EAST
	setobjectxy LOCALID_BIRCHS_LAB_RIVAL, 5, 5
	end

LittlerootTown_ProfessorBirchsLab_OnFrame:
	map_script_2 VAR_BIRCH_LAB_STATE, 2, LittlerootTown_ProfessorBirchsLab_EventScript_GiveStarterEvent
	map_script_2 VAR_BIRCH_LAB_STATE, 4, LittlerootTown_ProfessorBirchsLab_EventScript_GivePokedexEvent
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 1, LittlerootTown_ProfessorBirchsLab_EventScript_UpgradeToNationalDex
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 4, LittlerootTown_ProfessorBirchsLab_EventScript_ChooseJohtoStarter
	.2byte 0

@ The starter is technically given prior to this on Route 101 by special ChooseStarter
@ This is just where the game tells you its yours and lets you nickname it
LittlerootTown_ProfessorBirchsLab_EventScript_GiveStarterEvent::
	lockall
	bufferleadmonspeciesname STR_VAR_1
	message LittlerootTown_ProfessorBirchsLab_Text_LikeYouToHavePokemon
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	msgbox LittlerootTown_ProfessorBirchsLab_Text_WhyNotGiveNicknameToMon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, LittlerootTown_ProfessorBirchsLab_EventScript_NicknameStarter
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_GoSeeRival
	end

LittlerootTown_ProfessorBirchsLab_EventScript_NicknameStarter::
	setvar VAR_0x8004, 0
	call Common_EventScript_NameReceivedPartyMon
	goto LittlerootTown_ProfessorBirchsLab_EventScript_GoSeeRival
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GoSeeRival::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MightBeGoodIdeaToGoSeeRival, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, LittlerootTown_ProfessorBirchsLab_EventScript_AgreeToSeeRival
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_DeclineSeeingRival
	end

LittlerootTown_ProfessorBirchsLab_EventScript_AgreeToSeeRival::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_GetRivalToTeachYou, MSGBOX_DEFAULT
	clearflag FLAG_HIDE_ROUTE_101_BOY
	setvar VAR_BIRCH_LAB_STATE, 3
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_DeclineSeeingRival::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_DontBeThatWay, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, LittlerootTown_ProfessorBirchsLab_EventScript_AgreeToSeeRival
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_DeclineSeeingRival
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GivePokedexEvent::
	lockall
	applymovement LOCALID_PLAYER, LittlerootTown_ProfessorBirchsLab_Movement_PlayerEnterLabForPokedex
	waitmovement 0
	goto LittlerootTown_ProfessorBirchsLab_EventScript_GivePokedex
	end

LittlerootTown_ProfessorBirchsLab_Movement_PlayerEnterLabForPokedex:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

LittlerootTown_ProfessorBirchsLab_EventScript_UpgradeToNationalDex::
	lockall
	delay 30
	msgbox LittlerootTown_ProfessorBirchsLab_Text_OtherRegionsUpgradeToNational, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_BIRCH, LittlerootTown_ProfessorBirchsLab_Movement_BirchRetrievePokedexes
	waitmovement 0
	delay 20
	playse SE_CLICK
	delay 10
	playse SE_CLICK
	delay 10
	playse SE_CLICK
	delay 10
	playse SE_CLICK
	delay 20
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_ProfessorBirchsLab_EventScript_MayUpgradeComment
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_ProfessorBirchsLab_EventScript_BrendanUpgradeComment
	playse SE_PC_ON
	waitse
	delay 20
	applymovement LOCALID_BIRCHS_LAB_BIRCH, LittlerootTown_ProfessorBirchsLab_Movement_BirchReturnPokedex
	waitmovement 0
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_OkayAllDone, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message LittlerootTown_ProfessorBirchsLab_Text_PokedexUpgradedToNational
	waitmessage
	waitfanfare
	setflag FLAG_SYS_NATIONAL_DEX
	special EnableNationalPokedex
	msgbox LittlerootTown_ProfessorBirchsLab_Text_GrassyPatchWaiting2, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCH
	setflag FLAG_HIDE_LITTLEROOT_TOWN_RIVAL
	setvar VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 2
	setvar VAR_SCOTT_BF_CALL_STEP_COUNTER, 0
	setflag FLAG_SCOTT_CALL_BATTLE_FRONTIER
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_MayUpgradeComment::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayUpgradeSoCool, MSGBOX_DEFAULT
	closemessage
	return

LittlerootTown_ProfessorBirchsLab_EventScript_BrendanUpgradeComment::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BrendanYouCanThankMe, MSGBOX_DEFAULT
	closemessage
	return

LittlerootTown_ProfessorBirchsLab_Movement_BirchRetrievePokedexes:
	walk_left
	walk_in_place_faster_down
	delay_16
	delay_16
	walk_right
	walk_in_place_faster_down
	delay_16
	delay_16
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

LittlerootTown_ProfessorBirchsLab_Movement_BirchReturnPokedex:
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_in_place_faster_down
	step_end

LittlerootTown_ProfessorBirchsLab_EventScript_ChooseJohtoStarter::
	lockall
	applymovement LOCALID_PLAYER, LittlerootTown_ProfessorBirchsLab_Movement_PlayerEnterLabForJohtoStarter
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_CompletedDexChoosePokemon, MSGBOX_DEFAULT
	setvar VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 5
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_Movement_PlayerEnterLabForJohtoStarter:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

EventScript_RegisterProfBirch::
	msgbox MatchCall_Text_BirchRegisterCall, MSGBOX_DEFAULT
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox MatchCall_Text_RegisteredBirch, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_PROF_BIRCH_MATCH_CALL
	setvar VAR_REGISTER_BIRCH_STATE, 2
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GivePokedex::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_HeardYouBeatRivalTakePokedex, MSGBOX_DEFAULT
	call LittlerootTown_ProfessorBirchsLab_EventScript_ReceivePokedex
	msgbox LittlerootTown_ProfessorBirchsLab_Text_ExplainPokedex, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_RIVAL, LittlerootTown_ProfessorBirchsLab_Movement_RivalApproachPlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_ProfessorBirchsLab_EventScript_MayGivePokeBalls
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_ProfessorBirchsLab_EventScript_BrendanGivePokeBalls
	setvar VAR_BIRCH_LAB_STATE, 5
	setflag FLAG_ADVENTURE_STARTED
	setvar VAR_OLDALE_TOWN_STATE, 1
	setvar VAR_LITTLEROOT_RIVAL_STATE, 4
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_MayGivePokeBalls::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayGotPokedexTooTakeThese, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 5
	call_if_eq VAR_RESULT, FALSE, LittlerootTown_ProfessorBirchsLab_EventScript_MayNoRoomForPokeBalls
	msgbox LittlerootTown_ProfessorBirchsLab_Text_CatchCutePokemonWithPokeBalls, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	return

LittlerootTown_ProfessorBirchsLab_EventScript_BrendanGivePokeBalls::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BrendanGotPokedexTooTakeThese, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 5
	call_if_eq VAR_RESULT, FALSE, LittlerootTown_ProfessorBirchsLab_EventScript_BrendanNoRoomForPokeBalls
	msgbox LittlerootTown_ProfessorBirchsLab_Text_CatchCoolPokemonWithPokeBalls, MSGBOX_DEFAULT
	setvar VAR_RESULT, 1
	return

LittlerootTown_ProfessorBirchsLab_EventScript_ReceivePokedex::
	playfanfare MUS_OBTAIN_ITEM
	message LittlerootTown_ProfessorBirchsLab_Text_ReceivedPokedex
	waitfanfare
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setvar VAR_CABLE_CLUB_TUTORIAL_STATE, 1
	return

LittlerootTown_ProfessorBirchsLab_EventScript_MayNoRoomForPokeBalls::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_OhYourBagsFull, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_BrendanNoRoomForPokeBalls::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_HeyYourBagsFull, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_Movement_RivalApproachPlayer:
	walk_down
	walk_in_place_faster_left
	step_end

LittlerootTown_ProfessorBirchsLab_EventScript_ScottAboardSSTidalCall::
	lockall
	pokenavcall LittlerootTown_ProfessorBirchsLab_Text_ScottAboardSSTidalCall
	waitmessage
	clearflag FLAG_SCOTT_CALL_BATTLE_FRONTIER
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_Text_LikeYouToHavePokemon:
	.string "Prof. Birch: So, {PLAYER}{KUN}.\p"
	.string "I've heard so much about you from\n"
	.string "your father.\p"
	.string "I've heard that you don't have your\n"
	.string "own Pokémon yet.\p"
	.string "But the way you battled earlier,\n"
	.string "you pulled it off with aplomb!\p"
	.string "I guess you have your father's blood\n"
	.string "in your veins after all!\p"
	.string "Oh, yes. As thanks for rescuing me,\n"
	.string "I'd like you to have the Pokémon you\l"
	.string "used earlier.\p"
	.string "{PLAYER} received the {STR_VAR_1}!$"

LittlerootTown_ProfessorBirchsLab_Text_WhyNotGiveNicknameToMon:
	.string "Prof. Birch: While you're at it, why not\n"
	.string "give a nickname to that {STR_VAR_1}?$"

LittlerootTown_ProfessorBirchsLab_Text_MightBeGoodIdeaToGoSeeRival:
	.string "Prof. Birch: If you work at Pokémon\n"
	.string "and gain experience, I think you'll make\l"
	.string "an extremely good Trainer.\p"
	.string "My kid, {RIVAL}, is also studying\n"
	.string "Pokémon while helping me out.\p"
	.string "{PLAYER}{KUN}, don't you think it might be\n"
	.string "a good idea to go see {RIVAL}?$"

LittlerootTown_ProfessorBirchsLab_Text_GetRivalToTeachYou:
	.string "Prof. Birch: Great!\n"
	.string "{RIVAL} should be happy, too.\p"
	.string "Get {RIVAL} to teach you what it\n"
	.string "means to be a Trainer.$"

LittlerootTown_ProfessorBirchsLab_Text_DontBeThatWay:
	.string "Prof. Birch: Oh, don't be that way.\n"
	.string "You should go meet my kid.$"

LittlerootTown_ProfessorBirchsLab_Text_HeardYouBeatRivalTakePokedex:
	.string "Prof. Birch: Oh, hi, {PLAYER}{KUN}!\p"
	.string "I heard you beat {RIVAL} on\n"
	.string "your first try. That's excellent!\p"
	.string "{RIVAL}'s been helping with my research\n"
	.string "for a long time.\p"
	.string "{RIVAL} has an extensive history as\n"
	.string "a Trainer already.\p"
	.string "Here, {PLAYER}{KUN}, I ordered this for my\n"
	.string "research, but I think you should have\l"
	.string "this Pokédex.$"

LittlerootTown_ProfessorBirchsLab_Text_ReceivedPokedex:
	.string "{PLAYER} received the Pokédex!$"

LittlerootTown_ProfessorBirchsLab_Text_ExplainPokedex:
	.string "Prof. Birch: The Pokédex is a high-tech\n"
	.string "tool that automatically makes a record\l"
	.string "of any Pokémon you meet or catch.\p"
	.string "My kid, {RIVAL}, goes everywhere\n"
	.string "with it.\p"
	.string "Whenever my kid catches a rare Pokémon\n"
	.string "and records its data in the Pokédex,\l"
	.string "why, {RIVAL} looks for me while I'm out\l"
	.string "doing fieldwork, and shows me.$"

LittlerootTown_ProfessorBirchsLab_Text_MayGotPokedexTooTakeThese:
	.string "May: Oh, wow, {PLAYER}{KUN}!\n"
	.string "You got a Pokédex, too!\p"
	.string "That's great! Just like me!\n"
	.string "I've got something for you, too!$"

LittlerootTown_ProfessorBirchsLab_Text_CatchCutePokemonWithPokeBalls:
	.string "May: It's fun if you can get a lot of\n"
	.string "Pokémon!\p"
	.string "I'm going to look all over the place\n"
	.string "because I want different Pokémon.\p"
	.string "If I find any cute Pokémon, I'll catch\n"
	.string "them with Poké Balls!$"

LittlerootTown_ProfessorBirchsLab_Text_OhYourBagsFull:
	.string "Oh? Your Bag's full.$"

LittlerootTown_ProfessorBirchsLab_Text_BrendanGotPokedexTooTakeThese:
	.string "Brendan: Huh…\n"
	.string "So you got a Pokédex, too.\p"
	.string "Well then, here.\n"
	.string "I'll give you these.$"

LittlerootTown_ProfessorBirchsLab_Text_CatchCoolPokemonWithPokeBalls:
	.string "Brendan: You know it's more fun to\n"
	.string "have a whole bunch of Pokémon.\p"
	.string "I'm going to explore all over the place\n"
	.string "to find different Pokémon.\p"
	.string "If I find any cool Pokémon, you bet\n"
	.string "I'll try to get them with Poké Balls.$"

LittlerootTown_ProfessorBirchsLab_Text_HeyYourBagsFull:
	.string "Hey, your Bag's full.$"

LittlerootTown_ProfessorBirchsLab_Text_OtherRegionsUpgradeToNational:
	.string "Prof. Birch: Now…\p"
	.string "{PLAYER}{KUN} and {RIVAL}, I've had the two\n"
	.string "of you help me study Pokémon.\p"
	.string "Thanks to your help, new facts\n"
	.string "are coming to light.\p"
	.string "It appears that in the Hoenn region,\n"
	.string "there are also Pokémon from other\l"
	.string "regions.\p"
	.string "It goes to show how rich and varied\n"
	.string "the natural environments of Hoenn\l"
	.string "happen to be.\p"
	.string "That's why I think it's necessary for\n"
	.string "me to upgrade your Pokédex to\l"
	.string "the National Mode.\p"
	.string "Here, let me see your Pokédex units.$"

LittlerootTown_ProfessorBirchsLab_Text_MayUpgradeSoCool:
	.string "May: Eheheh!\p"
	.string "It's so cool that even my Pokédex\n"
	.string "is getting updated!\p"
	.string "It's because you went out and caught\n"
	.string "so many Pokémon, {PLAYER}{KUN}!$"

LittlerootTown_ProfessorBirchsLab_Text_BrendanYouCanThankMe:
	.string "Brendan: I went out all over Hoenn\n"
	.string "and checked out Pokémon.\p"
	.string "You can thank me for getting\n"
	.string "the National Mode Pokédex.\p"
	.string "Yep, you're lucky, {PLAYER}!$"

LittlerootTown_ProfessorBirchsLab_Text_OkayAllDone:
	.string "Prof. Birch: Okay, all done!$"

LittlerootTown_ProfessorBirchsLab_Text_PokedexUpgradedToNational:
	.string "{PLAYER}'s Pokédex was upgraded\n"
	.string "to the National Mode!$"

LittlerootTown_ProfessorBirchsLab_Text_GrassyPatchWaiting2:
	.string "Prof. Birch: But listen.\n"
	.string "You've become the Champion,\l"
	.string "but your Pokémon journey isn't over.\p"
	.string "There is no end to the road\n"
	.string "that is Pokémon.\p"
	.string "Somewhere, there is a grassy patch\n"
	.string "that's waiting for you!$"

LittlerootTown_ProfessorBirchsLab_Text_CompletedDexChoosePokemon:
	.string "Prof. Birch: Oh, {PLAYER}{KUN}!\n"
	.string "Let's have a look at your Pokédex.\p"
	.string "… … … … … …\n"
	.string "… … … … … …\p"
	.string "Yes, there's no doubt about it.\p"
	.string "You really have completed the Hoenn\n"
	.string "region's Pokédex.\p"
	.string "That's more than just impressive.\p"
	.string "I have a gift for you.\p"
	.string "Consider it my show of appreciation\n"
	.string "for the fantastic work you've done.\p"
	.string "My gift is a rare Pokémon only found\n"
	.string "in another region!\p"
	.string "You can have any one of these\n"
	.string "three Pokémon!$"

@ Unused
@ Unused
@ Unused
LittlerootTown_ProfessorBirchsLab_Text_ScottAboardSSTidalCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "Scott: Hi, hi, {PLAYER}!\n"
	.string "It's me, Scott.\p"
	.string "I'm aboard the S.S. Tidal now.\n"
	.string "It feels great to be on the sea!\p"
	.string "By the way…\p"
	.string "There's this place that I'd like to\n"
	.string "invite you to for a visit.\p"
	.string "If you're interested, board a ferry\n"
	.string "at either Slateport or Lilycove.\p"
	.string "I'll fill you in on the details when\n"
	.string "we meet. I'll be waiting!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

LittlerootTown_ProfessorBirchsLab_EventScript_PtNpc1::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_PtNpc1, MSGBOX_NPC
	end

LittlerootTown_ProfessorBirchsLab_Text_PtNpc1:
	.string "The Professor studies Pokémon\n"
	.string "evolution. He says 90 percent of\l"
	.string "Pokémon are related through it!$"

LittlerootTown_ProfessorBirchsLab_EventScript_PtNpc2::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_PtNpc2, MSGBOX_NPC
	end

LittlerootTown_ProfessorBirchsLab_Text_PtNpc2:
	.string "We record data on every Pokémon we\n"
	.string "can find. Your Pokédex helps a\l"
	.string "lot!$"

LittlerootTown_ProfessorBirchsLab_EventScript_SNVis_LAB_OAK:
	setflag FLAG_SN_HIDE_LAB_OAK
	goto LittlerootTown_ProfessorBirchsLab_EventScript_SNVis_LAB_OAK_End
	clearflag FLAG_SN_HIDE_LAB_OAK
LittlerootTown_ProfessorBirchsLab_EventScript_SNVis_LAB_OAK_End:
	return

SandgemLab_EventScript_SNRowanDex::
	setvar VAR_0x8004, 0
	special ScriptGetPokedexInfo
	goto_if_eq VAR_RESULT, TRUE, SandgemLab_EventScript_SNRowanDex_HasNational
	buffernumberstring STR_VAR_1, VAR_0x8005
	msgbox SandgemLab_EventScript_SNRowanDex_T1, MSGBOX_DEFAULT
	msgbox SandgemLab_EventScript_SNRowanDex_T2, MSGBOX_DEFAULT
	goto_if_ge VAR_0x8005, 210, SandgemLab_EventScript_SNRowanDex_Oak
	msgbox SandgemLab_EventScript_SNRowanDex_T3, MSGBOX_DEFAULT
	release
	end
SandgemLab_EventScript_SNRowanDex_HasNational:
	call SandgemLab_EventScript_SNGiveRadar
	msgbox SandgemLab_EventScript_SNRowanDex_Many, MSGBOX_DEFAULT
	release
	end
SandgemLab_EventScript_SNRowanDex_Oak:
	msgbox SandgemLab_EventScript_SNRowanDex_Met, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_SN_HIDE_LAB_OAK
	@ test 127: OAK comes in through the lab door
	setobjectxyperm LOCALID_SN_LAB_OAK, 7, 12
	addobject LOCALID_SN_LAB_OAK
	playse SE_EXIT
	applymovement LOCALID_SN_LAB_OAK, Common_Movement_WalkUp
	waitmovement 0
	applymovement LOCALID_SN_LAB_OAK, SandgemLab_EventScript_SNRowanDex_OakIn
	waitmovement 0
	msgbox SandgemLab_EventScript_SNRowanDex_O1, MSGBOX_DEFAULT
	msgbox SandgemLab_EventScript_SNRowanDex_O2, MSGBOX_DEFAULT
	msgbox SandgemLab_EventScript_SNRowanDex_O3, MSGBOX_DEFAULT
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox SandgemLab_EventScript_SNRowanDex_O4, MSGBOX_DEFAULT
	special EnableNationalPokedex
	playfanfare MUS_OBTAIN_ITEM
	message SandgemLab_EventScript_SNRowanDex_O5
	waitfanfare
	waitmessage
	msgbox SandgemLab_EventScript_SNRowanDex_O6, MSGBOX_DEFAULT
	msgbox SandgemLab_EventScript_SNRowanDex_O7, MSGBOX_DEFAULT
	msgbox SandgemLab_EventScript_SNRowanDex_Birds, MSGBOX_DEFAULT
	setvar VAR_0x8005, 60
	setvar VAR_0x8004, SPECIES_DARKRAI
	special SinnohAddRoamer
	setvar VAR_0x8004, SPECIES_SHAYMIN
	special SinnohAddRoamer
	closemessage
	applymovement LOCALID_SN_LAB_OAK, SandgemLab_EventScript_SNRowanDex_OakOut
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_SN_LAB_OAK
	setflag FLAG_SN_HIDE_LAB_OAK
	waitse
	call SandgemLab_EventScript_SNGiveRadar
	msgbox SandgemLab_EventScript_SNRowanDex_Off, MSGBOX_DEFAULT
	msgbox SandgemLab_EventScript_SNRowanDex_Many, MSGBOX_DEFAULT
	release
	end

SandgemLab_EventScript_SNOakTalk::
	msgbox SandgemLab_EventScript_SNRowanDex_O6, MSGBOX_NPC
	end

SandgemLab_EventScript_SNRowanDex_OakIn:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

SandgemLab_EventScript_SNRowanDex_OakOut:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

SandgemLab_EventScript_SNRowanDex_T1:
	.string "Rowan: Ah, {PLAYER}!\p"
	.string "You’ve come to show me your progress\n"
	.string "on the Pokédex?$"

SandgemLab_EventScript_SNRowanDex_T2:
	.string "Hmm...\p"
	.string "So, you’ve seen {STR_VAR_1} Pokémon.$"

SandgemLab_EventScript_SNRowanDex_T3:
	.string "Excellent work, {PLAYER}!\p"
	.string "The Pokémon of the Sinnoh region are\n"
	.string "being added to your Pokédex.\p"
	.string "This will certainly help with my studies\n"
	.string "of Pokémon evolution...$"

SandgemLab_EventScript_SNRowanDex_Met:
	.string "Rowan: Hm! {PLAYER}, I’ve been waiting\n"
	.string "to see you!\p"
	.string "You’ve met every kind of Pokémon there\n"
	.string "is in the Sinnoh region!\p"
	.string "This will help immensely with my studies\n"
	.string "on Pokémon evolution...$"

SandgemLab_EventScript_SNRowanDex_O1:
	.string "Oak: Greetings, Professor Rowan! It’s\n"
	.string "been a very long time!\p"
	.string "I’ll tell you, Sinnoh certainly is a long\n"
	.string "trip from Kanto.\p"
	.string "Of course, if it means meeting new\n"
	.string "Pokémon, there’s no distance too\p"
	.string "great for the likes of us to travel.$"

SandgemLab_EventScript_SNRowanDex_O2:
	.string "Rowan: Oh! If it isn’t my old colleague,\n"
	.string "Professor Oak!\p"
	.string "I should have expected as much from\n"
	.string "the world’s authority on Pokémon!\p"
	.string "We always used to joke, “Where there\n"
	.string "are Pokémon, you’ll find Oak!”\p"
	.string "It’s good to see that hasn’t changed\n"
	.string "one bit!$"

SandgemLab_EventScript_SNRowanDex_O3:
	.string "Professor Oak, let me introduce you to\n"
	.string "my young assistant.\p"
	.string "This youngster has filled every page\n"
	.string "of the Sinnoh Pokédex for me.$"

SandgemLab_EventScript_SNRowanDex_O4:
	.string "Oak: Ah, well, very glad to meet you! As\n"
	.string "you’ve heard, my name is Oak.\p"
	.string "I’ve been hearing a great deal about\n"
	.string "you from Professor Rowan lately.\p"
	.string "He’s been exuberant in praise about a\n"
	.string "fantastic young Trainer.\p"
	.string "I see that you live up to--no--that\n"
	.string "you’ve surpassed his praise.\p"
	.string "You’ve also got an impeccable sense of\n"
	.string "timing.\p"
	.string "You see, I had an errand to run for\n"
	.string "Professor Rowan on my visit here.\p"
	.string "He’d asked me to bring the data for the\n"
	.string "National Pokédex, you see.\p"
	.string "So, since you’re here, let me upgrade\n"
	.string "your Pokédex with the National Mode.\p"
	.string "After all, there are many kinds of\n"
	.string "Pokémon in this world of ours!$"

SandgemLab_EventScript_SNRowanDex_O5:
	.string "{PLAYER}’s Pokédex was upgraded with\n"
	.string "the National Mode!$"

SandgemLab_EventScript_SNRowanDex_O6:
	.string "Oak: I’m afraid it won’t be easy to\n"
	.string "complete the National Pokédex.\p"
	.string "However, I’m sure you will make an\n"
	.string "honest attempt on our behalf!$"

SandgemLab_EventScript_SNRowanDex_O7:
	.string "Rowan: Have no fear, {PLAYER} will get\n"
	.string "the job done.\p"
	.string "By the way, Professor Oak, what\n"
	.string "compelled you to visit this region?$"

SandgemLab_EventScript_SNRowanDex_Birds:
	.string "Oak: Why did I come? Well, I have been\n"
	.string "chasing reports of three rare Pokémon:\l"
	.string "Darkrai, Shaymin and Manaphy.\p"
	.string "It seems all three are on the move in\n"
	.string "Sinnoh! Darkrai and Shaymin roam the\l"
	.string "routes. Manaphy keeps to the sea.\p"
	.string "{PLAYER}, if you meet them, try to catch\n"
	.string "them. It would be a great help to my\l"
	.string "research!$"

SandgemLab_EventScript_SNRowanDex_Off:
	.string "Rowan: Off he goes, as busy as ever...$"

SandgemLab_EventScript_SNRowanDex_Many:
	.string "Rowan: The world is immense. There are\n"
	.string "many more Pokémon.\p"
	.string "That means there are many more thrills\n"
	.string "for you to seek and enjoy!$"

SandgemLab_Text_PtRecordData:
	.string "Rowan: Allow me to properly introduce\n"
	.string "myself first.\p"
	.string "My name, as you know, is Rowan. I study\n"
	.string "Pokémon.\p"
	.string "First of all, I want to know exactly\n"
	.string "what kinds of Pokémon live in the\p"
	.string "Sinnoh region.\p"
	.string "To do so, it is necessary to collect\n"
	.string "data using the Pokédex.\p"
	.string "This is what I wish to ask of you.\p"
	.string "I want to entrust you with this\n"
	.string "Pokédex.\p"
	.string "Will you use it to record data on all\n"
	.string "the Pokémon in Sinnoh for me?$"

SandgemLab_Text_PtAskAgain:
	.string "Rowan: ...\p"
	.string "...\p"
	.string "...\p"
	.string "...\p"
	.string "I can stand here without speaking for\n"
	.string "hours. I’m a very patient man.\p"
	.string "Let me ask you again, {PLAYER}.\p"
	.string "I want to entrust you with this\n"
	.string "Pokédex.\p"
	.string "Will you use it to record data on all\n"
	.string "the Pokémon in Sinnoh for me?$"

SandgemLab_Text_PtGoodAnswer:
	.string "Rowan: Hm!\p"
	.string "Good answer!$"

SandgemLab_Text_PtNickname:
	.string "Professor: Well, would you like to give\n"
	.string "it a nickname?$"

SandgemLab_Text_PtSomething:
	.string "Professor: Er-hem! Let’s move on to\n"
	.string "the main topic.\p"
	.string "There is something I want you to do for\n"
	.string "me.$"

SandgemLab_Text_PtCounterpart:
	.string "{STR_VAR_1}: I’m so glad that you’re\n"
	.string "kind toward Pokémon!\p"
	.string "If you weren’t, I’d have to... Oh, I just\n"
	.string "can’t say it...\p"
	.string "{STR_VAR_1}: I’ve got one, too!\p"
	.string "{STR_VAR_1}: The Pokémon that I met\n"
	.string "for the first time was {STR_VAR_2}!\p"
	.string "If you would have chosen {STR_VAR_2} on\n"
	.string "Route 201, we’d have the same\p"
	.string "Pokémon now!\p"
	.string "Not that it matters, but...\p"
	.string "Anyway, I’m Dawn.\p"
	.string "I also help the professor add pages to\n"
	.string "the Pokédex.\p"
	.string "So, in a sense, I’m just like you.\p"
	.string "I just got a little head start on you,\n"
	.string "that’s all.\p"
	.string "I’ll be happy to teach you things. Glad\n"
	.string "to meet you, {PLAYER}!$"

SandgemLab_Text_PtCounterpart_ScrD:
	bufferspeciesname STR_VAR_2, SPECIES_PIPLUP
	goto_if_eq VAR_STARTER_MON, 0, SandgemLab_Text_PtCounterpart_ScrD2
	bufferspeciesname STR_VAR_2, SPECIES_TURTWIG
	goto_if_eq VAR_STARTER_MON, 1, SandgemLab_Text_PtCounterpart_ScrD2
	bufferspeciesname STR_VAR_2, SPECIES_CHIMCHAR
SandgemLab_Text_PtCounterpart_ScrD2:
	aol_assistantisdawn
	call_if_eq VAR_RESULT, FEMALE, SandgemLab_Text_PtCounterpart_SNLucasCall
	call_if_ne VAR_RESULT, FEMALE, SandgemLab_Text_PtCounterpart_SNDawnCall
	return
SandgemLab_Text_PtCounterpart_ScrL:
	msgbox SandgemLab_Text_PtCounterpart_Lu, MSGBOX_DEFAULT
	return

SandgemLab_Text_PtCounterpart_Lu:
	.string "{STR_VAR_1}: Boy, am I glad you’re kind\n"
	.string "toward Pokémon.\p"
	.string "If you weren’t, well... I don’t even want\n"
	.string "to think about it.\p"
	.string "{STR_VAR_1}: I’ve got the same kind of\n"
	.string "Pokédex as you.\p"
	.string "{STR_VAR_1}: The professor asked me to\n"
	.string "help, so I’m filling the Pokédex pages,\l"
	.string "too.\p"
	.string "That makes us comrades working toward\n"
	.string "the same goal.\p"
	.string "I’ll teach you stuff later, OK?$"

SandgemLab_Text_PtCounterpart_SNDawnCall:
	msgbox SandgemLab_Text_PtCounterpart, MSGBOX_DEFAULT
	return

SandgemLab_Text_PtCounterpart_SNLucasCall:
	msgbox SandgemLab_Text_PtCounterpart_SNLu, MSGBOX_DEFAULT
	return

SandgemLab_Text_PtCounterpart_SNLu:
	.string "{STR_VAR_1}: Boy, am I glad you’re kind\n"
	.string "toward Pokémon.\p"
	.string "If you weren’t, well... I don’t even want\n"
	.string "to think about it.\p"
	.string "{STR_VAR_1}: I’ve got the same kind of\n"
	.string "Pokédex as you.\p"
	.string "{STR_VAR_1}: The professor asked me to\n"
	.string "help, so I’m filling the Pokédex pages,\l"
	.string "too.\p"
	.string "That makes us comrades working toward\n"
	.string "the same goal.\p"
	.string "I’ll teach you stuff later, OK?$"

SandgemLab_EventScript_SNGiveRadar:
	checkitem ITEM_POKE_RADAR
	goto_if_eq VAR_RESULT, TRUE, SandgemLab_EventScript_SNGiveRadarEnd
	msgbox SandgemLab_Text_SNRadar1, MSGBOX_DEFAULT
	giveitem ITEM_POKE_RADAR
	msgbox SandgemLab_Text_SNRadar2, MSGBOX_DEFAULT
SandgemLab_EventScript_SNGiveRadarEnd:
	return

SandgemLab_Text_SNRadar1:
	.string "Rowan: Oh, yes. Take this with you as\n"
	.string "well.$"

SandgemLab_Text_SNRadar2:
	.string "Rowan: That’s the Pokémon Radar, or\n"
	.string "just Poké Radar for short.\p"
	.string "Use it, and it will indicate grass\n"
	.string "patches where Pokémon are lurking.\p"
	.string "I’d prepared that to help my field\n"
	.string "assistants put together the Sinnoh\l"
	.string "Pokédex, but you took care of that!\p"
	.string "I’m sure it will be useful for your goal\n"
	.string "of filling the National Pokédex.$"
