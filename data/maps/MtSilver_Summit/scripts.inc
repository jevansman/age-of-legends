MtSilver_Summit_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtSilver_Summit_OnTransition
	.byte 0

@ It is snowing on the peak about 3 visits in 10. When it is, the battle with RED is fought in the same weather.
MtSilver_Summit_OnTransition:
	@ test 135: RED goes up the mountain after the WORLD TOURNAMENT
	setflag FLAG_AOL_HIDE_SILVER_RED
	call_if_set FLAG_AOL_WORLD_CHAMPION, MtSilver_Summit_EventScript_ShowRed
	random 10
	goto_if_ge VAR_RESULT, 3, MtSilver_Summit_EventScript_Clear
	setweather WEATHER_SNOW
MtSilver_Summit_EventScript_Clear:
	end

MtSilver_Summit_EventScript_ShowRed:
	clearflag FLAG_AOL_HIDE_SILVER_RED
	return

@ Age of Legends: RED trains here after the WORLD TOURNAMENT.
@ First battle: his strongest team (test 155: rebuilt around CHARIZARD and MEWTWO, no PIKACHU). Win it and he gives you MEWTWO.
@ After that he fields a new random team every time (party pool, see gen/red2.py), once per POKeMON CENTER visit.
MtSilver_Summit_EventScript_Red::
	lock
	faceplayer
	goto_if_set FLAG_AOL_RED_FOUGHT, MtSilver_Summit_EventScript_RedRest
	msgbox MtSilver_Summit_Text_RedBefore, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtSilver_Summit_EventScript_RedNo
	closemessage
	goto_if_set FLAG_AOL_RED_GAVE_MEWTWO, MtSilver_Summit_EventScript_RedRematch
	cleartrainerflag TRAINER_JOHTO_AOL_RED_SILVER
	trainerbattle_no_intro TRAINER_JOHTO_AOL_RED_SILVER, MtSilver_Summit_Text_RedDefeat
	goto MtSilver_Summit_EventScript_RedAfterBattle

@ One rematch in ten is one of RED's five teams from the games (ROT2 to ROT6); the rest are drawn from the pool (ROT1).
MtSilver_Summit_EventScript_RedRematch::
	@ Test 157: his classic teams are in his team list now (TRAINER_JOHTO_AOL_RED_ROT1), so every rematch draws from it
	goto MtSilver_Summit_EventScript_RedPool
	random 5
	goto_if_eq VAR_RESULT, 0, MtSilver_Summit_EventScript_RedClassic2
	goto_if_eq VAR_RESULT, 1, MtSilver_Summit_EventScript_RedClassic3
	goto_if_eq VAR_RESULT, 2, MtSilver_Summit_EventScript_RedClassic4
	goto_if_eq VAR_RESULT, 3, MtSilver_Summit_EventScript_RedClassic5
	cleartrainerflag TRAINER_JOHTO_AOL_RED_ROT6
	trainerbattle_no_intro TRAINER_JOHTO_AOL_RED_ROT6, MtSilver_Summit_Text_RedDefeat
	goto MtSilver_Summit_EventScript_RedAfterBattle

MtSilver_Summit_EventScript_RedClassic2::
	cleartrainerflag TRAINER_JOHTO_AOL_RED_ROT2
	trainerbattle_no_intro TRAINER_JOHTO_AOL_RED_ROT2, MtSilver_Summit_Text_RedDefeat
	goto MtSilver_Summit_EventScript_RedAfterBattle

MtSilver_Summit_EventScript_RedClassic3::
	cleartrainerflag TRAINER_JOHTO_AOL_RED_ROT3
	trainerbattle_no_intro TRAINER_JOHTO_AOL_RED_ROT3, MtSilver_Summit_Text_RedDefeat
	goto MtSilver_Summit_EventScript_RedAfterBattle

MtSilver_Summit_EventScript_RedClassic4::
	cleartrainerflag TRAINER_JOHTO_AOL_RED_ROT4
	trainerbattle_no_intro TRAINER_JOHTO_AOL_RED_ROT4, MtSilver_Summit_Text_RedDefeat
	goto MtSilver_Summit_EventScript_RedAfterBattle

MtSilver_Summit_EventScript_RedClassic5::
	cleartrainerflag TRAINER_JOHTO_AOL_RED_ROT5
	trainerbattle_no_intro TRAINER_JOHTO_AOL_RED_ROT5, MtSilver_Summit_Text_RedDefeat
	goto MtSilver_Summit_EventScript_RedAfterBattle

MtSilver_Summit_EventScript_RedPool::
	cleartrainerflag TRAINER_JOHTO_AOL_RED_ROT1
	trainerbattle_no_intro TRAINER_JOHTO_AOL_RED_ROT1, MtSilver_Summit_Text_RedDefeat

@ Only reached after a win: losing blacks you out to the last POKeMON CENTER like any other battle.
MtSilver_Summit_EventScript_RedAfterBattle::
	setflag FLAG_AOL_RED_FOUGHT
	goto_if_unset FLAG_AOL_RED_GAVE_MEWTWO, MtSilver_Summit_EventScript_RedGivesMewtwo
	msgbox MtSilver_Summit_Text_RedAfterRematch, MSGBOX_DEFAULT
	release
	end

MtSilver_Summit_EventScript_RedRest::
	msgbox MtSilver_Summit_Text_RedRest, MSGBOX_DEFAULT
	release
	end

MtSilver_Summit_EventScript_RedNo::
	release
	end

@ He turns away to the peak, comes back, and holds out a single POKe BALL.
MtSilver_Summit_EventScript_RedGivesMewtwo::
	delay 40
	applymovement LOCALID_MT_SILVER_RED, Common_Movement_FaceUp
	waitmovement 0
	delay 80
	applymovement LOCALID_MT_SILVER_RED, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MtSilver_Summit_Text_RedMewtwo1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MT_SILVER_RED, MtSilver_Summit_Movement_RedOffers
	waitmovement 0
	playmoncry SPECIES_MEWTWO, CRY_MODE_NORMAL
	waitmoncry
	givemon SPECIES_MEWTWO, 100, ITEM_NONE
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, MtSilver_Summit_EventScript_RedNoRoom
	copyvar VAR_0x8008, VAR_RESULT
	setflag FLAG_AOL_RED_GAVE_MEWTWO
	playfanfare MUS_OBTAIN_ITEM
	message MtSilver_Summit_Text_ReceivedMewtwo
	waitmessage
	waitfanfare
	closemessage
	call_if_eq VAR_0x8008, MON_GIVEN_TO_PC, MtSilver_Summit_EventScript_MewtwoToPC
	msgbox MtSilver_Summit_Text_RedMewtwo2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MT_SILVER_RED, Common_Movement_FaceUp
	waitmovement 0
	release
	end

MtSilver_Summit_EventScript_MewtwoToPC::
	msgbox MtSilver_Summit_Text_MewtwoToPC, MSGBOX_DEFAULT
	closemessage
	return

MtSilver_Summit_EventScript_RedNoRoom::
	msgbox MtSilver_Summit_Text_RedNoRoom, MSGBOX_DEFAULT
	clearflag FLAG_AOL_RED_FOUGHT
	release
	end

MtSilver_Summit_Movement_RedOffers:
	walk_in_place_slow_down
	step_end

MtSilver_Summit_Text_RedBefore::
	.string "Red: ………\p"
	.string "Battle Red?$"

MtSilver_Summit_Text_RedDefeat::
	.string "………!$"

MtSilver_Summit_Text_RedRest::
	.string "Red: ………\p"
	.string "Red: …Rest first. Then we go again.$"

MtSilver_Summit_Text_RedAfterRematch::
	.string "Red: ………\p"
	.string "Red: …Still the strongest.$"

MtSilver_Summit_Text_RedMewtwo1::
	.string "Red: ………\p"
	.string "Red: …I carried it because no one\n"
	.string "else could stand against it.\p"
	.string "Red: …You can. It should be with\n"
	.string "the strongest Trainer in the world.\p"
	.string "Red: …That isn't me any more.$"

MtSilver_Summit_Text_ReceivedMewtwo::
	.string "{PLAYER} received Mewtwo\n"
	.string "from Red!$"

MtSilver_Summit_Text_RedMewtwo2::
	.string "Red: …I'm staying. The mountain\n"
	.string "still has things to teach me.\p"
	.string "Red: …You know where to find me.$"

MtSilver_Summit_Text_RedNoRoom::
	.string "Red: …Make room. Then come back.$"

MtSilver_Summit_Text_MewtwoToPC::
	.string "Mewtwo was sent to the PC.$"
