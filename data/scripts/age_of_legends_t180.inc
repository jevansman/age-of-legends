@ ---------------------------------------------------------------- test 180: the Bell Tower
@ (design note)
@ the end of chapter 2." His picks (7:47-8:05am): "team rocket trying to utilise the tower for a radio signal and gold
@ and [you] stop them and gold befriends ho oh because of it"; after Clair's badge; grunts on the way up, then you and
@ Gold v Archer and Proton on the roof; Gold's Suicune, Entei and Raikou come out to greet Ho-Oh.
@ Gold rings the first time you're outdoors in Johto after Clair's badge (src/four_regions.c). The Johto League waits
@ for VAR_AOL_JOHTO_STORY 2 (PokemonLeague_LoreleisRoom_Frlg).
@ Rocket's last try in Johto: with the Radio Tower lost, Archer rigs the Bell Tower, the tallest point in Johto, as
@ the new antenna for the signal that bends Pokémon. Rocket aren't after Ho-Oh (Giovanni only wants the gods); the
@ signal is simply hurting it. The scene also plants the war: "Ho-Oh flies to wherever the world's balance breaks."

AoL_EventScript_GoldCallBell::
	lockall
	delay 30
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_GoldCallBell
	call AoL_EventScript_PhoneHangUp
	setflag FLAG_AOL_GOLD_BELL_CALLED
	releaseall
	end

AoL_Text_GoldCallBell:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "Phone: Gold\p"
	.string "Gold: {PLAYER}! Rocket's not done.\p"
	.string "The Sages at the Bell Tower just rang\n"
	.string "me. Men in black forced their way in\l"
	.string "and they're dragging a dish up to the\l"
	.string "roof.\p"
	.string "The Elder of Sprout Tower had written\n"
	.string "to warn them. They thought it was a\l"
	.string "joke!\p"
	.string "First Sprout Tower, then the Radio\n"
	.string "Tower. Now they're trying the tallest\l"
	.string "thing in Johto.\p"
	.string "I'm on my way to Ecruteak.\n"
	.string "Meet me at the top!\p"
	.string "Click!$"

@ ---- who's showing: everything only while the Bell Tower is happening (called, not done)
AoL_EventScript_BellOn:
	goto_if_unset FLAG_AOL_GOLD_BELL_CALLED, AoL_EventScript_BellOff
	goto_if_ge VAR_AOL_JOHTO_STORY, 2, AoL_EventScript_BellOff
	setvar VAR_RESULT, TRUE
	return
AoL_EventScript_BellOff:
	setvar VAR_RESULT, FALSE
	return

TinTower_1F_OnTransitionAoL::
	setflag FLAG_AOL_HIDE_BELL_GRUNT_1
	setflag FLAG_AOL_HIDE_BELL_GRUNT_2
	call AoL_EventScript_BellOn
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_BellEnd
	goto_if_defeated TRAINER_JOHTO_AOL_GRUNT_BELL_1, AoL_EventScript_Bell1Skip
	clearflag FLAG_AOL_HIDE_BELL_GRUNT_1
AoL_EventScript_Bell1Skip:
	goto_if_defeated TRAINER_JOHTO_AOL_GRUNT_BELL_2, AoL_EventScript_BellEnd
	clearflag FLAG_AOL_HIDE_BELL_GRUNT_2
AoL_EventScript_BellEnd:
	end

TinTower_8F_OnTransitionAoL::
	setflag FLAG_AOL_HIDE_BELL_GRUNT_3
	call AoL_EventScript_BellOn
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_BellEnd
	goto_if_defeated TRAINER_JOHTO_AOL_GRUNT_BELL_3, AoL_EventScript_BellEnd
	clearflag FLAG_AOL_HIDE_BELL_GRUNT_3
	end

@ called from TinTower_RoofDay_OnTransitionAoL (age_of_legends_t138.inc)
AoL_EventScript_BellRoofSetup::
	setflag FLAG_AOL_HIDE_BELL_ROCKETS
	setflag FLAG_AOL_HIDE_BELL_GOLD
	setflag FLAG_AOL_HIDE_BELL_LEGENDS
	call AoL_EventScript_BellOn
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_BELL_ROCKETS
	setvar VAR_TEMP_8, 1
	return

@ ---- the grunts: they battle, then run for it
AoL_EventScript_BellGrunt1::
	trainerbattle_single TRAINER_JOHTO_AOL_GRUNT_BELL_1, AoL_Text_BellGrunt1Intro, AoL_Text_BellGrunt1Defeat, AoL_EventScript_BellGruntRuns
	end
AoL_EventScript_BellGrunt2::
	lock
	faceplayer
	trainerbattle_single TRAINER_JOHTO_AOL_GRUNT_BELL_2, AoL_Text_BellGrunt2Intro, AoL_Text_BellGrunt2Defeat, AoL_EventScript_BellGruntRuns
	end
AoL_EventScript_BellGrunt3::
	trainerbattle_single TRAINER_JOHTO_AOL_GRUNT_BELL_3, AoL_Text_BellGrunt3Intro, AoL_Text_BellGrunt3Defeat, AoL_EventScript_BellGruntRuns
	end
AoL_EventScript_BellGruntRuns::
	lock
	msgbox AoL_Text_BellGruntRuns, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	call_if_eq VAR_LAST_TALKED, LOCALID_AOL_BELL_GRUNT_1, AoL_EventScript_BellHide1
	call_if_eq VAR_LAST_TALKED, LOCALID_AOL_BELL_GRUNT_2, AoL_EventScript_BellHide2
	call_if_eq VAR_LAST_TALKED, LOCALID_AOL_BELL_GRUNT_3, AoL_EventScript_BellHide3
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
AoL_EventScript_BellHide1:
	setflag FLAG_AOL_HIDE_BELL_GRUNT_1
	return
AoL_EventScript_BellHide2:
	setflag FLAG_AOL_HIDE_BELL_GRUNT_2
	return
AoL_EventScript_BellHide3:
	setflag FLAG_AOL_HIDE_BELL_GRUNT_3
	return

AoL_Text_BellGrunt1Intro:
	.string "Hey! This tower's closed. Rocket\n"
	.string "business only!$"
AoL_Text_BellGrunt1Defeat:
	.string "Ugh! You again?!$"
AoL_Text_BellGrunt2Intro:
	.string "Archer said nobody goes up.\n"
	.string "That means you, kid!$"
AoL_Text_BellGrunt2Defeat:
	.string "No way…$"
AoL_Text_BellGrunt3Intro:
	.string "The roof's right there, and you're\n"
	.string "not getting anywhere near it!$"
AoL_Text_BellGrunt3Defeat:
	.string "Archer's gonna kill me…$"
AoL_Text_BellGruntRuns:
	.string "I'm out of here!$"

@ ---- the roof (test 181 (design note): one dish, cut from the
@ Goldenrod Radio Tower's own dish art, OBJ_EVENT_GFX_AOL_BELL_DISH)
AoL_EventScript_BellRoofScene::
	lockall
	setvar VAR_TEMP_8, 2
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_BellUp2
	waitmovement 0
	delay 20
	playse SE_PIN
	applymovement LOCALID_AOL_BELL_ARCHER, Common_Movement_FaceDown
	applymovement LOCALID_AOL_BELL_PROTON, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_BellProton1, MSGBOX_DEFAULT
	closemessage
	aol_campan 0, -2
	msgbox AoL_Text_BellArcher1, MSGBOX_DEFAULT
	closemessage
	aol_camreturn
	@ Gold comes up the stairs behind you
	clearflag FLAG_AOL_HIDE_BELL_GOLD
	addobject LOCALID_AOL_BELL_GOLD
	playse SE_EXIT
	applymovement LOCALID_AOL_BELL_GOLD, AoL_Movement_BellGoldUp
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox AoL_Text_BellGold1, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_AOL_BELL_GOLD, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AoL_Text_BellArcher2, MSGBOX_DEFAULT
	msgbox AoL_Text_BellGold2, MSGBOX_DEFAULT
	closemessage
	special AoL_HealBetweenBattles
	setfollowernpc LOCALID_AOL_BELL_GOLD, FNPC_ALL_LAND, 0, PARTNER_AOL_GOLD_BELL
	trainerbattle_two_trainers_sn TRAINER_JOHTO_AOL_ARCHER_BELL, AoL_Text_BellArcherDefeat, TRAINER_JOHTO_AOL_PROTON_BELL, AoL_Text_BellProtonDefeat
	destroyfollowernpc
	addobject LOCALID_AOL_BELL_GOLD
	setobjectxy LOCALID_AOL_BELL_GOLD, 9, 11
	applymovement LOCALID_AOL_BELL_GOLD, Common_Movement_FaceUp
	waitmovement 0
	msgbox AoL_Text_BellProton2, MSGBOX_DEFAULT
	msgbox AoL_Text_BellArcher3, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_AOL_BELL_ARCHER
	removeobject LOCALID_AOL_BELL_PROTON
	fadescreenswapbuffers FADE_FROM_BLACK
	delay 20
	@ the author: Gold sends out Entei, Raikou and Suicune to destroy the dish (was Typhlosion),
	@ then Ho-Oh comes down to show it's grateful, facing you
	msgbox AoL_Text_BellGold3, MSGBOX_DEFAULT
	closemessage
	aol_fx_ball 9, 11, 8, -8, 8, 10, 8, -16, 1, AOL_BALL_POKE
	delay 6
	aol_fx_ball 9, 11, 8, -8, 10, 10, 8, -16, 1, AOL_BALL_POKE
	delay 6
	aol_fx_ball 9, 11, 8, -8, 12, 10, 8, -16, 1, AOL_BALL_POKE
	aol_fx_wait
	clearflag FLAG_AOL_HIDE_BELL_LEGENDS
	addobject LOCALID_AOL_BELL_RAIKOU
	addobject LOCALID_AOL_BELL_SUICUNE
	addobject LOCALID_AOL_BELL_ENTEI
	playmoncry SPECIES_ENTEI, CRY_MODE_NORMAL
	waitmoncry
	playmoncry SPECIES_RAIKOU, CRY_MODE_NORMAL
	waitmoncry
	playmoncry SPECIES_SUICUNE, CRY_MODE_NORMAL
	waitmoncry
	aol_campan 0, -3
	@ Suicune: Hydro Pump
	applymovement LOCALID_AOL_BELL_SUICUNE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playmoncry SPECIES_SUICUNE, CRY_MODE_ENCOUNTER
	playse SE_M_HYDRO_PUMP
	aol_fx_stream 10, 10, 8, 0, 10, 6, 8, 8, 1, 36
	aol_fx_wait
	aol_fx_burst 10, 6, 8, 8, 5
	waitmoncry
	aol_fx_wait
	delay 16
	@ Raikou: Thunder
	applymovement LOCALID_AOL_BELL_RAIKOU, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playmoncry SPECIES_RAIKOU, CRY_MODE_ENCOUNTER
	playse SE_THUNDER
	aol_fx_tint 5, 10, 2, 4, 12
	aol_fx_bolt 10, 6, 8, 8
	aol_fx_shake 2, 12, 2
	aol_fx_burst 9, 6, 8, 8, 2
	waitmoncry
	delay 20
	@ Entei: Flamethrower
	applymovement LOCALID_AOL_BELL_ENTEI, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playmoncry SPECIES_ENTEI, CRY_MODE_ENCOUNTER
	playse SE_M_FLAMETHROWER
	aol_fx_stream 12, 10, 8, 0, 10, 6, 8, 8, 0, 36
	aol_fx_wait
	aol_fx_burst 11, 6, 8, 8, 6
	waitmoncry
	@ down it comes
	aol_fx_burst 10, 6, 8, 0, 3
	aol_fx_shake 3, 10, 2
	playse SE_BANG
	removeobject LOCALID_AOL_BELL_DISH
	aol_fx_burst 10, 6, 8, 8, 4, 10
	aol_fx_wait
	setflag FLAG_AOL_HIDE_BELL_ROCKETS
	delay 40
	@ Ho-Oh
	playmoncry SPECIES_HO_OH, CRY_MODE_NORMAL
	waitmoncry
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	applymovement LOCALID_AOL_BELL_GOLD, Common_Movement_ExclamationMark
	waitmovement 0
	addobject LOCALID_AOL_BELL_HOOH
	special LoopWingFlapSE
	aol_fx_sparkles 10, 4, 8, 0, 2, 1, 40, 120, 2
	applymovement LOCALID_AOL_BELL_HOOH, AoL_Movement_BellHoOhDown
	waitmovement 0
	@ it thanks you
	playmoncry SPECIES_HO_OH, CRY_MODE_NORMAL
	aol_fx_rings 10, 7, 8, 0, 2
	applymovement LOCALID_AOL_BELL_HOOH, AoL_Movement_BellHoOhThanks
	waitmovement 0
	waitmoncry
	delay 20
	msgbox AoL_Text_BellGold4, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_HO_OH, CRY_MODE_NORMAL
	aol_fx_sparkles 10, 7, 8, 0, 2, 0, 48, 90, 2
	applymovement LOCALID_AOL_BELL_RAIKOU, AoL_Movement_BellBeastBow
	applymovement LOCALID_AOL_BELL_SUICUNE, AoL_Movement_BellBeastBow
	applymovement LOCALID_AOL_BELL_ENTEI, AoL_Movement_BellBeastBow
	waitmovement 0
	waitmoncry
	delay 30
	msgbox AoL_Text_BellGold5, MSGBOX_DEFAULT
	closemessage
	@ it chooses Gold
	applymovement LOCALID_AOL_BELL_GOLD, AoL_Movement_BellGoldToHoOh
	waitmovement 0
	playmoncry SPECIES_HO_OH, CRY_MODE_WEAK
	applymovement LOCALID_AOL_BELL_GOLD, AoL_Movement_BellHeart
	waitmovement 0
	waitmoncry
	delay 30
	msgbox AoL_Text_BellGold6, MSGBOX_DEFAULT
	closemessage
	@ the beasts go back, Ho-Oh leaves
	playse SE_BALL_OPEN
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_AOL_BELL_RAIKOU
	removeobject LOCALID_AOL_BELL_SUICUNE
	removeobject LOCALID_AOL_BELL_ENTEI
	fadescreenswapbuffers FADE_FROM_WHITE
	playmoncry SPECIES_HO_OH, CRY_MODE_NORMAL
	special LoopWingFlapSE
	applymovement LOCALID_AOL_BELL_HOOH, AoL_Movement_BellHoOhUp
	waitmovement 0
	removeobject LOCALID_AOL_BELL_HOOH
	setflag FLAG_AOL_HIDE_BELL_LEGENDS
	waitmoncry
	delay 30
	aol_camreturn
	applymovement LOCALID_AOL_BELL_GOLD, AoL_Movement_BellGoldBack
	waitmovement 0
	applymovement LOCALID_AOL_BELL_GOLD, Common_Movement_WalkInPlaceFasterRight
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox AoL_Text_BellGold7, MSGBOX_DEFAULT
	closemessage
	setvar VAR_AOL_JOHTO_STORY, 2
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_AOL_BELL_GOLD
	setflag FLAG_AOL_HIDE_BELL_GOLD
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

AoL_Movement_BellUp2:
	walk_up
	walk_up
	step_end
AoL_Movement_BellGoldUp:
	walk_up
	walk_left
	walk_up
	step_end
AoL_Movement_BellHoOhDown:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	step_end
AoL_Movement_BellHoOhThanks:
	jump_in_place_down
	delay_16
	jump_in_place_down
	face_down
	step_end
AoL_Movement_BellBeastBow:
	jump_in_place_up
	face_up
	step_end
AoL_Movement_BellHeart:
	emote_heart
	step_end
AoL_Movement_BellGoldToHoOh:
	walk_up
	face_up
	step_end
AoL_Movement_BellGoldBack:
	walk_down
	step_end
AoL_Movement_BellHoOhUp:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

AoL_Text_BellProton1:
	.string "Proton: You?! How many times do I have\n"
	.string "to throw you off a Rocket job?$"
AoL_Text_BellArcher1:
	.string "Archer: Ah. The Trainer who cost us the\n"
	.string "Radio Tower.\p"
	.string "Look up. A dish of our own, on the\n"
	.string "tallest tower in Johto.\p"
	.string "Once it's tuned, our signal will reach\n"
	.string "every corner of this region.\p"
	.string "And there's no swaying pillar to throw\n"
	.string "this one off.\p"
	.string "The Boss asked for a bigger antenna.\n"
	.string "I found him one.$"
AoL_Text_BellGold1:
	.string "Gold: Sorry I'm late. Those Sages\n"
	.string "wanted me to hear the whole history\l"
	.string "of the tower first.$"
AoL_Text_BellArcher2:
	.string "Archer: The retired Champion as well.\n"
	.string "What an honour.\p"
	.string "Proton. Make this quick.$"
AoL_Text_BellGold2:
	.string "Gold: Can you hear that? Up above\n"
	.string "the clouds.\p"
	.string "Something up there doesn't like your\n"
	.string "signal.\p"
	.string "Here, {PLAYER}. Patch your team up.\p"
	.string "Your Pokémon were healed!\p"
	.string "Gold: Same as the hideout. I've got\n"
	.string "your left side!$"
AoL_Text_BellArcherDefeat:
	.string "Archer: …The Boss will hear of this.$"
AoL_Text_BellProtonDefeat:
	.string "Proton: This isn't over!$"
AoL_Text_BellProton2:
	.string "Proton: Archer! What now?!$"
AoL_Text_BellArcher3:
	.string "Archer: Now we leave.\p"
	.string "Johto was only ever practice.\n"
	.string "The Boss is already looking further\l"
	.string "afield.\p"
	.string "Enjoy your little tower.$"
AoL_Text_BellGold3:
	.string "Gold: Now for that dish. This tower\n"
	.string "won't shake it off for us.\p"
	.string "Entei! Raikou! Suicune!\n"
	.string "Bring it down!$"
AoL_Text_BellGold4:
	.string "Gold: …Ho-Oh.\p"
	.string "The Sages always said it guards this\n"
	.string "tower. I never thought I'd see it.\p"
	.string "It must've felt that signal all the\n"
	.string "way up in the sky.\p"
	.string "…It's thanking us. All of us.$"
AoL_Text_BellGold5:
	.string "Gold: The Sages tell a story about\n"
	.string "the Burned Tower.\p"
	.string "When it burned down, three Pokémon\n"
	.string "died in the fire, and Ho-Oh brought\l"
	.string "them back to life.\p"
	.string "Suicune, Entei and Raikou.\p"
	.string "It remembers them.$"
AoL_Text_BellGold6:
	.string "Gold: Hey… easy.\p"
	.string "I'm not going to catch you.\n"
	.string "You don't belong in a Poké Ball.\p"
	.string "But if you ever need me, I'll come.$"
AoL_Text_BellGold7:
	.string "Gold: Did that really just happen?\p"
	.string "The Sages have a saying about Ho-Oh.\p"
	.string "It flies to wherever the world's\n"
	.string "balance breaks.\p"
	.string "Rocket's done in Johto, but Archer\n"
	.string "said the Boss is looking further\l"
	.string "afield.\p"
	.string "If Ho-Oh ever takes off in a hurry,\n"
	.string "I'm going with it.\p"
	.string "Go on. The League's waiting for you.\n"
	.string "I'll be cheering!$"
