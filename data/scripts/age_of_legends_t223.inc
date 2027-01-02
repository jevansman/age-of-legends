@ ---------------------------------------------------------------- test 223: Rocket's first dish, on Sprout Tower
@ Forced: Falkner's Gym waits for it (AoL_EventScript_SceneGate_Violet). Two grunts bolt a dish to the tower's great pillar;
@ the Elder's Bellsprout is down. You battle both, and the pillar itself sways and shakes the dish off.
@ Saves already past the Radio Tower takeover (VAR_AOL_SILVER 3) that never climbed just meet the Elder on 3F.

@ ---- who's showing (called from VioletCity, 3F and the roof as they load)
AoL_EventScript_SproutState::
	setflag FLAG_AOL_HIDE_SPROUT_ROOF
	clearflag FLAG_AOL_HIDE_SPROUT_ELDER_3F
	goto_if_set FLAG_AOL_SPROUT_DONE, Common_EventScript_NopReturn
	goto_if_ge VAR_AOL_SILVER, 3, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_SPROUT_ROOF
	setflag FLAG_AOL_HIDE_SPROUT_ELDER_3F
	return

VioletCity_OnTransitionAoL::
	call AoL_EventScript_SproutState
	goto_if_set FLAG_AOL_HIDE_SPROUT_ROOF, AoL_EventScript_SproutEnd
	goto_if_set FLAG_AOL_SPROUT_DISH_SEEN, AoL_EventScript_SproutEnd
	setvar VAR_TEMP_8, 1
	end

@ the first time you step into the tower's yard, you look up and there it is
AoL_EventScript_VioletDishLook::
	lockall
	setvar VAR_TEMP_8, 2
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	aol_campan 0, -10
	playse SE_M_STRENGTH
	delay 40
	playse SE_M_STRENGTH
	delay 50
	aol_camreturn
	setflag FLAG_AOL_SPROUT_DISH_SEEN
	releaseall
	end

SproutTower_3F_OnTransitionAoL::
	call AoL_EventScript_SproutState
	end

SproutTower_Roof_OnTransition::
	call AoL_EventScript_SproutState
	goto_if_set FLAG_AOL_HIDE_SPROUT_ROOF, AoL_EventScript_SproutEnd
	setvar VAR_TEMP_8, 1
AoL_EventScript_SproutEnd:
	end

AoL_EventScript_SproutRoofScene::
	lockall
	setvar VAR_TEMP_8, 2
	hidefollower 0
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_BellUp2
	waitmovement 0
	playse SE_M_STRENGTH
	delay 20
	msgbox AoL_Text_SproutBolt, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SPROUT_ELDER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AoL_Text_SproutElder1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SPROUT_GRUNT_1, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox AoL_Text_SproutGrunt1, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_BELLSPROUT, CRY_MODE_WEAK
	waitmoncry
	msgbox AoL_Text_SproutElder2, MSGBOX_DEFAULT
	closemessage
	@ they spot you
	playse SE_PIN
	applymovement LOCALID_AOL_SPROUT_GRUNT_1, Common_Movement_ExclamationMark
	applymovement LOCALID_AOL_SPROUT_GRUNT_2, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	applymovement LOCALID_AOL_SPROUT_GRUNT_1, AoL_Movement_SproutGrunt1In
	applymovement LOCALID_AOL_SPROUT_GRUNT_2, AoL_Movement_SproutGrunt2In
	waitmovement 0
	msgbox AoL_Text_SproutGrunts2, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, PARTY_SIZE
	specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	goto_if_lt VAR_RESULT, 2, AoL_EventScript_SproutSingles
	trainerbattle_two_trainers_sn TRAINER_JOHTO_AOL_GRUNT_SPROUT_1, AoL_Text_SproutGrunt1Defeat, TRAINER_JOHTO_AOL_GRUNT_SPROUT_2, AoL_Text_SproutGrunt2Defeat
	goto AoL_EventScript_SproutAfterBattle
AoL_EventScript_SproutSingles:
	msgbox AoL_Text_GruntsTakeTurns, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_AOL_GRUNT_SPROUT_1, AoL_Text_SproutGrunt1Defeat
	trainerbattle_no_intro TRAINER_JOHTO_AOL_GRUNT_SPROUT_2, AoL_Text_SproutGrunt2Defeat
AoL_EventScript_SproutAfterBattle:
	hidefollower 0
	msgbox AoL_Text_SproutGrunts3, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	delay 40
	@ the great pillar starts to sway
	aol_float_start LOCALID_AOL_SPROUT_DISH, 0, 0, 0
	playse SE_M_EARTHQUAKE
	aol_fx_shake 1, 24, 3
	aol_float_line LOCALID_AOL_SPROUT_DISH, -3, 0, 14, 3
	aol_float_line LOCALID_AOL_SPROUT_DISH, 3, 0, 20, 3
	aol_float_line LOCALID_AOL_SPROUT_DISH, 0, 0, 14, 3
	aol_fx_wait
	applymovement LOCALID_AOL_SPROUT_GRUNT_1, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_AOL_SPROUT_GRUNT_2, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AoL_Text_SproutElder3, MSGBOX_DEFAULT
	closemessage
	playse SE_M_EARTHQUAKE
	aol_fx_shake 2, 40, 2
	aol_float_line LOCALID_AOL_SPROUT_DISH, -8, 1, 16, 3
	aol_float_line LOCALID_AOL_SPROUT_DISH, 8, 1, 20, 3
	aol_float_line LOCALID_AOL_SPROUT_DISH, -12, 2, 22, 3
	@ ...and throws the dish off
	playse SE_FALL
	aol_float_line LOCALID_AOL_SPROUT_DISH, 72, 12, 26, 2
	aol_float_line LOCALID_AOL_SPROUT_DISH, 104, 96, 18, 0
	aol_fx_wait
	removeobject LOCALID_AOL_SPROUT_DISH
	delay 16
	playse SE_BANG
	aol_fx_shake 3, 16, 2
	aol_fx_wait
	delay 40
	msgbox AoL_Text_SproutGrunts4, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_SPROUT_GRUNT_2, AoL_Movement_SproutGrunt2Out
	delay 14
	applymovement LOCALID_AOL_SPROUT_GRUNT_1, AoL_Movement_SproutGrunt1Out
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement LOCALID_AOL_SPROUT_GRUNT_2
	playse SE_EXIT
	removeobject LOCALID_AOL_SPROUT_GRUNT_2
	waitmovement LOCALID_AOL_SPROUT_GRUNT_1
	playse SE_EXIT
	removeobject LOCALID_AOL_SPROUT_GRUNT_1
	fadedefaultbgm
	delay 20
	@ the Elder comes over to you
	applymovement LOCALID_AOL_SPROUT_ELDER, AoL_Movement_SproutElderToYou
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox AoL_Text_SproutElder4, MSGBOX_DEFAULT
	setflag FLAG_AOL_SPROUT_DONE
	call AoL_EventScript_SproutTM
	msgbox AoL_Text_SproutElder5, MSGBOX_DEFAULT
	call_if_unset FLAG_JOHTO_BADGE01_GET, AoL_EventScript_SproutElderGym
	closemessage
	releaseall
	end

AoL_EventScript_SproutElderGym:
	msgbox AoL_Text_SproutElder6, MSGBOX_DEFAULT
	return

AoL_EventScript_SproutTM:
	giveitem ITEM_TM_DAZZLING_GLEAM
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_AOL_SPROUT_TM
	return

@ the Elder on the roof (just after the scene) and back in his place on 3F
AoL_EventScript_SproutElder::
	lock
	faceplayer
	goto_if_unset FLAG_AOL_SPROUT_TM, AoL_EventScript_SproutElderGives
	goto_if_ge VAR_AOL_JOHTO_STORY, 2, AoL_EventScript_SproutElderBell
	msgbox AoL_Text_SproutElderAfter, MSGBOX_DEFAULT
	release
	end
AoL_EventScript_SproutElderBell:
	goto_if_unset FLAG_AOL_SPROUT_DONE, AoL_EventScript_SproutElderBellOnly
	msgbox AoL_Text_SproutElderBell, MSGBOX_DEFAULT
	release
	end
AoL_EventScript_SproutElderBellOnly:
	msgbox AoL_Text_SproutElderBellOnly, MSGBOX_DEFAULT
	release
	end
AoL_EventScript_SproutElderGives:
	call_if_unset FLAG_AOL_SPROUT_DONE, AoL_EventScript_SproutElderMissed
	call AoL_EventScript_SproutTM
	msgbox AoL_Text_SproutElderTM, MSGBOX_DEFAULT
	release
	end
AoL_EventScript_SproutElderMissed:
	msgbox AoL_Text_SproutElderMissed, MSGBOX_DEFAULT
	return

AoL_Movement_SproutGrunt1In:
	walk_fast_down
	walk_fast_right
	face_down
	step_end
AoL_Movement_SproutGrunt2In:
	walk_fast_down
	walk_fast_left
	face_down
	step_end
AoL_Movement_SproutGrunt1Out:
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_down
	walk_fast_down
	step_end
AoL_Movement_SproutGrunt2Out:
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_down
	walk_fast_down
	step_end
AoL_Movement_SproutElderToYou:
	walk_right
	walk_down
	walk_right
	face_right
	step_end

AoL_Text_SproutBolt:
	.string "Grunt: Hold it still! One more bolt and\n"
	.string "this dish is on here for good!$"
AoL_Text_SproutElder1:
	.string "Elder: Stop this, I beg you!\p"
	.string "That pillar has to be free to sway.\n"
	.string "Pin it down, and the next earthquake\l"
	.string "will bring the whole tower down!$"
AoL_Text_SproutGrunt1:
	.string "Grunt: Give it a rest, old man.\p"
	.string "You sent out your Bellsprout, and look\n"
	.string "how that went.$"
AoL_Text_SproutElder2:
	.string "Elder: It did all it could.\p"
	.string "I've nothing left to stop you with…$"
AoL_Text_SproutGrunts2:
	.string "Grunt: Huh? Another monk?\p"
	.string "Grunt: That's no monk.\n"
	.string "That's some kid!\p"
	.string "Grunt: Well, take a good look, kid.\n"
	.string "Team Rocket's very first dish!\p"
	.string "Soon there'll be one on every tower in\n"
	.string "Johto. And once they're switched on,\l"
	.string "every Pokémon that hears it will…\p"
	.string "Grunt: Shut up! That bit's secret!\p"
	.string "Grunt: …You didn't hear that.\n"
	.string "And we'll make sure you don't repeat\l"
	.string "it!$"
AoL_Text_SproutGrunt1Defeat:
	.string "We're only here to do the bolts!$"
AoL_Text_SproutGrunt2Defeat:
	.string "This wasn't in the instructions!$"
AoL_Text_SproutGrunts3:
	.string "Grunt: So you beat us. Big deal!\p"
	.string "That dish is bolted on tight.\n"
	.string "It's not going anywhere.$"
AoL_Text_SproutElder3:
	.string "Elder: …The pillar.\p"
	.string "It's swaying!$"
AoL_Text_SproutGrunts4:
	.string "Grunt: …\p"
	.string "Grunt: …\p"
	.string "Grunt: Proton's going to kill us.\p"
	.string "Grunt: We'll tell him it was the wind.\n"
	.string "Run!$"
AoL_Text_SproutElder4:
	.string "Elder: Thank you, child.\n"
	.string "And thank you, old friend.\p"
	.string "They say this pillar was a Bellsprout\n"
	.string "once. It bends, so it never breaks.\p"
	.string "And it won't carry what doesn't belong\n"
	.string "to it.\p"
	.string "But they said one on every tower in\n"
	.string "Johto…\p"
	.string "I'll write to the Sages at the Bell\n"
	.string "Tower in Ecruteak. They should keep an\l"
	.string "eye on their roof.\p"
	.string "Every Trainer who reaches the top of\n"
	.string "our tower leaves with this. You've\l"
	.string "earned it more than most.$"
AoL_Text_SproutElder5:
	.string "Elder: Dazzling Gleam. It lights even\n"
	.string "pitch-black darkness.\p"
	.string "Falkner's been circling the tower with\n"
	.string "his birds all this time. He'll have\l"
	.string "seen that dish go past!$"
AoL_Text_SproutElder6:
	.string "Elder: He'll be waiting for you at the\n"
	.string "Gym.$"
AoL_Text_SproutElderAfter:
	.string "Elder: Listen. The pillar's swaying\n"
	.string "again, just as it should.\p"
	.string "The Sages at the Bell Tower will have\n"
	.string "my letter soon. If anyone turns up\l"
	.string "there with a dish, they'll know what\l"
	.string "it is.$"
AoL_Text_SproutElderBell:
	.string "Elder: So they tried the Bell Tower in\n"
	.string "the end.\p"
	.string "The Sages wrote to me about it. They\n"
	.string "say you were there for that one, too,\l"
	.string "and that Ho-Oh came down to thank you.\p"
	.string "I'd have given a great deal to see\n"
	.string "that.$"
AoL_Text_SproutElderBellOnly:
	.string "Elder: The Sages at the Bell Tower\n"
	.string "wrote to me. They say you saved their\l"
	.string "roof, and that Ho-Oh came down to\l"
	.string "thank you.\p"
	.string "I'd have given a great deal to see\n"
	.string "that.$"
AoL_Text_SproutElderMissed:
	.string "Elder: Men in black came here a while\n"
	.string "ago. They tried to bolt a great metal\l"
	.string "dish to our pillar.\p"
	.string "The pillar swayed, and off it came.\n"
	.string "They haven't been back.\p"
	.string "Every Trainer who reaches the top of\n"
	.string "our tower leaves with this. Take it.$"
AoL_Text_SproutElderTM:
	.string "Elder: Dazzling Gleam. It lights even\n"
	.string "pitch-black darkness.$"

@ ---------------------------------------------------------------- Falkner's Gym waits for it
AoL_EventScript_SceneGateFrame_Violet::
	setvar VAR_TEMP_9, 1
AoL_EventScript_SceneGate_Violet::
	goto_if_set FLAG_JOHTO_BADGE01_GET, AoL_EventScript_SceneGate_Done
	goto_if_set FLAG_AOL_SPROUT_DONE, AoL_EventScript_SceneGate_Done
	lockall
	msgbox AoL_Text_SceneGate_Violet_0, MSGBOX_DEFAULT
	closemessage
	warp MAP_VIOLET_CITY, 7
	waitstate
	releaseall
	end

AoL_Text_SceneGate_Violet_0:
	.string "Hold on! Falkner's not here.\p"
	.string "He saw someone hauling a great big dish\n"
	.string "up onto the roof of Sprout Tower. He's\l"
	.string "out there now with his birds, circling\l"
	.string "it.\p"
	.string "He won't battle anyone until he knows\n"
	.string "the tower's safe. Could you climb up\l"
	.string "and see what's going on?$"

AoL_Text_FalknerSprout::
	.string "Falkner: You're the one who climbed\n"
	.string "Sprout Tower, aren't you?\p"
	.string "I was circling it with my birds. I saw\n"
	.string "Team Rocket run, and I saw that dish\l"
	.string "come flying off the roof!\p"
	.string "Violet City owes you one.\n"
	.string "But don't expect me to go easy on you.$"

@ ---------------------------------------------------------------- Violet's lines while it's going on
AoL_EventScript_VioletBoySprout::
	msgbox AoL_Text_VioletBoySprout, MSGBOX_DEFAULT
	release
	end
AoL_Text_VioletBoySprout:
	.string "Did you see that thing on the roof of\n"
	.string "Sprout Tower?\p"
	.string "Some people in black carried it in this\n"
	.string "morning. I asked what it was, and they\l"
	.string "told me to get lost!$"
AoL_EventScript_SageTroySprout::
	msgbox AoL_Text_SageTroySprout, MSGBOX_AUTOCLOSE
	end
AoL_Text_SageTroySprout:
	.string "The Elder climbed the ladder to the\n"
	.string "roof. Some people went up to mend it,\l"
	.string "they said.\p"
	.string "He's been gone a long time…$"

@ Ecruteak's Sage after the Elder's letter, until Rocket really do turn up at the Bell Tower
AoL_EventScript_SageLetter::
	msgbox AoL_Text_SageLetter, MSGBOX_DEFAULT
	release
	end
AoL_Text_SageLetter:
	.string "The Elder of Sprout Tower has written\n"
	.string "to us.\p"
	.string "“Beware of people in black carrying\n"
	.string "dishes.”\p"
	.string "…A curious letter.$"
