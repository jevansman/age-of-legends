GalacticHQ_Hall_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GalacticHQ_Hall_OnTransitionSN
	map_script MAP_SCRIPT_ON_FRAME_TABLE, GalacticHQ_Hall_OnFrameSN
	.byte 0

@ Chapter 4 notes: "make cyrus' speech unavoidable somehow". It used to play only if you
@ talked to Ash in the hall. Now, the moment you walk in while it's due, Ash spots you and pulls you over.
GalacticHQ_Hall_OnTransitionSN:
	setvar VAR_TEMP_1, 0
	call GalacticHQ_Hall_EventScript_SNVis_HALL_SPEECH
	goto_if_set FLAG_SN_HIDE_HALL_SPEECH, GalacticHQ_Hall_OnTransitionSN_End
	setvar VAR_TEMP_1, 1
GalacticHQ_Hall_OnTransitionSN_End:
	end

GalacticHQ_Hall_OnFrameSN:
	map_script_2 VAR_TEMP_1, 1, GalacticHQ_Hall_EventScript_SNSpeechAuto
	.2byte 0

GalacticHQ_Hall_EventScript_SNSpeechAuto::
	lockall
	setvar VAR_TEMP_1, 0
	playse SE_PIN
	applymovement LOCALID_SN_HALL_LOOKER, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walktoplayer LOCALID_SN_HALL_LOOKER, SN_SPEED_FAST, 0, 0
	waitmovement LOCALID_SN_HALL_LOOKER
	sn_playerface LOCALID_SN_HALL_LOOKER, 1
	waitmovement OBJ_EVENT_ID_PLAYER
	goto GalacticHQ_Hall_EventScript_SNSpeechBody

GalacticHQ_Hall_EventScript_SNVis_HALL_SPEECH:
	setflag FLAG_SN_HIDE_HALL_SPEECH
	goto_if_set FLAG_SN_HEARD_CYRUS_SPEECH, GalacticHQ_Hall_EventScript_SNVis_HALL_SPEECH_End
	goto_if_ge VAR_SINNOH_STORY, 32, GalacticHQ_Hall_EventScript_SNVis_HALL_SPEECH_End
	clearflag FLAG_SN_HIDE_HALL_SPEECH
GalacticHQ_Hall_EventScript_SNVis_HALL_SPEECH_End:
	return

GalacticHQ_Hall_EventScript_SNSpeech::
	lockall
	applymovement LOCALID_SN_HALL_LOOKER, Common_Movement_FacePlayer
	waitmovement 0
GalacticHQ_Hall_EventScript_SNSpeechBody:
	msgbox GalacticHQ_Hall_EventScript_SNSpeech_T0, MSGBOX_DEFAULT
	closemessage
	call AoL_EventScript_HallGather
	msgbox GalacticHQ_Hall_EventScript_SNSpeech_T1, MSGBOX_DEFAULT
	msgbox GalacticHQ_Hall_EventScript_SNSpeech_T2, MSGBOX_DEFAULT
	msgbox GalacticHQ_Hall_EventScript_SNSpeech_T3, MSGBOX_DEFAULT
	msgbox GalacticHQ_Hall_EventScript_SNSpeech_T4, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SN_HALL_CYRUS
	call AoL_EventScript_HallCamBack
	fadescreen FADE_FROM_BLACK
	applymovement LOCALID_SN_HALL_LOOKER, Common_Movement_FacePlayer
	waitmovement 0
	msgbox GalacticHQ_Hall_EventScript_SNSpeech_T5, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SN_HEARD_CYRUS_SPEECH
	setflag FLAG_SN_HIDE_HALL_SPEECH
	sn_walkto LOCALID_SN_HALL_LOOKER, 10, 12, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_SN_HALL_LOOKER
	removeobject LOCALID_SN_HALL_LOOKER
	releaseall
	end

GalacticHQ_Hall_EventScript_SNSpeech_Cyrus::
	msgbox GalacticHQ_Hall_EventScript_SNSpeech_T1, MSGBOX_NPC
	end

GalacticHQ_Hall_EventScript_SNSpeech_Grunt::
	msgbox GalacticHQ_Hall_EventScript_SNSpeech_T6, MSGBOX_NPC
	end

GalacticHQ_Hall_EventScript_SNSpeech_T0:
	@ Age of Legends test 118: ASH, not LOOKER
	.string "Ash: Psst! {PLAYER}! Get down!\p"
	.string "Every Galactic grunt in the building's\n"
	.string "in here. Something big's going on…$"

GalacticHQ_Hall_EventScript_SNSpeech_T1:
	.string "Cyrus: Fellow members of Team Galactic!\n"
	.string "Hear me!\p"
	.string "My name, as I appear to you today, is\n"
	.string "Cyrus.\p"
	.string "This world of ours is a crude one. In a\n"
	.string "word, it is incomplete.\p"
	.string "It has been, and always will be, a\n"
	.string "struggle to survive in this world.\p"
	.string "We humans and Pokémon are likewise\n"
	.string "incomplete.\p"
	.string "Because we are all so lacking, we fight,\n"
	.string "we maim... It is ugly.\p"
	.string "I hate the incompleteness.\p"
	.string "That we are all incomplete, I hate it\n"
	.string "with my entire body and being.\p"
	.string "The world should be complete. The world\n"
	.string "must change.$"

GalacticHQ_Hall_EventScript_SNSpeech_T2:
	.string "Then, who will change it?\p"
	.string "Me, Cyrus. And Team Galactic. Yes, all of\n"
	.string "you.\p"
	.string "Together we pored over myths and\n"
	.string "exposed their secrets.\p"
	.string "Together we captured legendary\n"
	.string "Pokémon.\p"
	.string "And now, Team Galactic has obtained\n"
	.string "the energy to change the world!\p"
	.string "The power of dreams is within our\n"
	.string "grasp!$"

GalacticHQ_Hall_EventScript_SNSpeech_T3:
	.string "Understand it, fellow members!\p"
	.string "My long-held dreamworld is on the\n"
	.string "verge of becoming reality.\p"
	.string "All those headed to Mt. Coronet, and\n"
	.string "those who remain here...\p"
	.string "Though our missions may differ, our\n"
	.string "hearts beat as one.\p"
	.string "Let there be glory for Team Galactic!$"

GalacticHQ_Hall_EventScript_SNSpeech_T4:
	.string "Grunts: WROOOAR!!$"

GalacticHQ_Hall_EventScript_SNSpeech_T5:
	.string "Ash: …So that's Cyrus.\p"
	.string "He talks like he's in charge. But that\n"
	.string "Mewtwo at the lakes was Giovanni's.\p"
	.string "Cyrus isn't the one pulling the\n"
	.string "strings. I'd bet anything on it.\p"
	.string "Pikachu and I will look around down\n"
	.string "here. You keep going, {PLAYER}!\p"
	.string "Be careful!$"

GalacticHQ_Hall_EventScript_SNSpeech_T6:
	.string "Grunt: Master Cyrus is the greatest!$"
