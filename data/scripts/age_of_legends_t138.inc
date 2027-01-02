@ Age of Legends test 138: the last legends, and the flute that calls you to Arceus.
@ Uses the effect macros from age_of_legends_war.inc, which is included before this file.
@  - "The flute calls": the moment your Pokedex is complete, the Azure Flute plays by itself (src/four_regions.c,
@    AoL_FluteShouldCall, runs this from FourRegions_GetPendingStoryScript).
@  - Jirachi: "if you go to Steven's grave after catching groudon and kyogre the Steven's grave scene plays but you
@    see the meteor shoot across the sky and it appears to be headed to meteor falls. Brendan makes a wish apon the
@    star as it crosses the sky." Jirachi then waits in Steven's cave at Meteor Falls (my call: where he used to stand).
@  - Ho-Oh: "Golds ho-oh isn't his, it can be found at its tower after the war if you have all 3 dogs. Gold hints
@    that maybe it'll choose you someday too." (My calls: the dogs in your party, as in SoulSilver; Gold waits on
@    the Bell Tower roof; level 70.)
@  - Regigigas: "Lucas doesn't own Regigigas like ho oh it simply helps him with the war, he never catches it. The
@    same regigigas walks back to the snow point temple after the war. You can get it with 3 Regis too after the
@    world tournament." (My calls: the Regis in your party, as in Platinum; level 70.)

@ ---------------------------------------------------------------- the Azure Flute calls
AoL_EventScript_FluteCalls::
	lockall
	setflag FLAG_AOL_FLUTE_CALLED
	delay 20
	playbgm MUS_AOL_AZURE_FLUTE, FALSE
	special AoL_FxPointAtPlayer
	setvar VAR_0x8006, 1
	setvar VAR_0x8007, 2
	setvar VAR_0x8008, 18
	setvar VAR_0x8009, 200
	setvar VAR_0x800A, 5
	special AoL_FxSparkles
	aol_fx_tint 1, 5, 40, 160, 40
	delay 150
	msgbox AoL_Text_FluteCalls1, MSGBOX_DEFAULT
	closemessage
	aol_fx_wait
	fadedefaultbgm
	releaseall
	end

AoL_Text_FluteCalls1::
	.string "The Azure Flute is playing all by\n"
	.string "itself!\p"
	.string "Its notes drift away toward\n"
	.string "the summit of Spear Pillar…$"

@ ---------------------------------------------------------------- Jirachi: the star over Steven's grave
@ MtPyre_Summit ON_TRANSITION, after AoL_EventScript_FuneralSetup (which hides BRENDAN and METAGROSS again)
AoL_EventScript_JirachiStarSetup::
	goto_if_unset FLAG_AOL_FUNERAL_DONE, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_JIRACHI_STAR, Common_EventScript_NopReturn
	@ test 171: no longer needs Groudon and Kyogre caught: the first time you come up here
	@ once Red has given you Mewtwo
	goto_if_unset FLAG_AOL_RED_GAVE_MEWTWO, Common_EventScript_NopReturn
	@ BRENDAN visiting the grave, with STEVEN's METAGROSS (the funeral's own two)
	clearflag FLAG_AOL_HIDE_FUNERAL
	setflag FLAG_AOL_HIDE_PYRE_ELDERS @ my call: the summit's old couple stay home for it, so it's just the two of you
	setobjectmovementtype LOCALID_AOL_FUNERAL_BRENDAN, MOVEMENT_TYPE_FACE_UP
	setweather WEATHER_SUNNY @ my call: the fog clears for the star (the fog is made of sprites, and the star needs them)
	setvar VAR_TEMP_7, 1
	return

AoL_EventScript_JirachiStar::
	lockall
	setvar VAR_TEMP_7, 2
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 22, AoL_EventScript_FuneralStepRight
	call_if_eq VAR_0x8004, 24, AoL_EventScript_FuneralStepLeft
	applymovement LOCALID_PLAYER, AoL_Movement_JirachiPlayerUp
	waitmovement 0
	delay 30
	applymovement LOCALID_AOL_FUNERAL_BRENDAN, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_JirachiBrendan1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_FUNERAL_BRENDAN, Common_Movement_FaceUp
	waitmovement 0
	delay 40
	@ dusk comes down over the summit and the camera looks up at the sky
	aol_fx_tint 1, 7, 40, 760, 60
	aol_campan 0, -3, 2
	delay 30
	@ the star crosses from the east and falls away to the west, toward Meteor Falls
	playse SE_SHINY
	aol_fxpt VAR_0x8004, VAR_0x8005, 31, 3, 0, 0
	aol_fxpt VAR_0x8006, VAR_0x8007, 14, 7, 0, 0
	setvar VAR_0x8008, 520
	setvar VAR_0x8009, 1
	special AoL_FxShootingStar
	delay 40
	playse SE_PIN
	applymovement LOCALID_AOL_FUNERAL_BRENDAN, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AoL_Text_JirachiBrendan2, MSGBOX_DEFAULT
	closemessage
	@ BRENDAN makes his wish while it's still crossing the sky
	msgbox AoL_Text_JirachiBrendanWish, MSGBOX_DEFAULT
	closemessage
	aol_fx_wait
	delay 30
	playmoncry SPECIES_METAGROSS, CRY_MODE_NORMAL
	waitmoncry
	aol_camreturn 2
	applymovement LOCALID_AOL_FUNERAL_BRENDAN, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_JirachiBrendan3, MSGBOX_DEFAULT
	closemessage
	@ test 171: he heads off down the
	@ mountain with Metagross, and isn't up here again
	applymovement LOCALID_AOL_FUNERAL_BRENDAN, AoL_Movement_JirachiBrendanLeaves
	applymovement LOCALID_AOL_FUNERAL_METAGROSS, AoL_Movement_JirachiMetagrossLeaves
	delay 24
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement LOCALID_AOL_FUNERAL_BRENDAN
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	waitmovement LOCALID_AOL_FUNERAL_METAGROSS
	removeobject LOCALID_AOL_FUNERAL_BRENDAN
	removeobject LOCALID_AOL_FUNERAL_METAGROSS
	setflag FLAG_AOL_HIDE_FUNERAL
	setflag FLAG_AOL_JIRACHI_STAR
	clearflag FLAG_AOL_HIDE_MF_JIRACHI
	setvar VAR_TEMP_7, 3
	releaseall
	end

AoL_Movement_JirachiBrendanLeaves:
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

AoL_Movement_JirachiMetagrossLeaves:
	delay_16
	delay_16
	walk_down
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

@ talking to BRENDAN at the grave afterwards
AoL_EventScript_JirachiBrendanTalk::
	lock
	faceplayer
	msgbox AoL_Text_JirachiBrendan4, MSGBOX_DEFAULT
	applymovement LOCALID_AOL_FUNERAL_BRENDAN, Common_Movement_FaceUp
	waitmovement 0
	release
	end

AoL_Movement_JirachiPlayerUp:
	walk_up
	walk_up
	step_end

AoL_Text_JirachiBrendan1::
	.string "Brendan: {PLAYER}. You came up\n"
	.string "here too.\p"
	.string "I come up here when I miss him.\n"
	.string "It's quiet.$"

AoL_Text_JirachiBrendan2::
	.string "Brendan: Look! A shooting star!$"

AoL_Text_JirachiBrendanWish::
	.string "Brendan: … … …\p"
	.string "…I wish you were here to see it,\n"
	.string "Steven.$"

AoL_Text_JirachiBrendan3::
	.string "Brendan: It came down past the\n"
	.string "mountains. Right over Meteor Falls.\p"
	.string "That was Steven's favourite place.\n"
	.string "He went there when he needed to\l"
	.string "think.\p"
	.string "Go and see what it was, {PLAYER}.\n"
	.string "I'd better get home.$"

AoL_Text_JirachiBrendan4::
	.string "Brendan: Meteor Falls, {PLAYER}.\n"
	.string "Go and see what it was.$"

@ ---------------------------------------------------------------- Jirachi: Steven's cave, Meteor Falls
MeteorFalls_StevensCave_OnTransitionAoL::
	call MeteorFalls_StevensCave_EventScript_AoLSetup
	end

MeteorFalls_StevensCave_EventScript_AoLSetup::
	@ test 138: after the war STEVEN is gone from his cave (he was still standing here after the funeral)
	call_if_set FLAG_AOL_WAR_OVER, MeteorFalls_StevensCave_EventScript_HideSteven
	call_if_unset FLAG_AOL_WAR_OVER, MeteorFalls_StevensCave_EventScript_ShowSteven
	setflag FLAG_AOL_HIDE_MF_JIRACHI
	goto_if_unset FLAG_AOL_JIRACHI_STAR, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_JIRACHI_DONE, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_MF_JIRACHI
	setvar VAR_TEMP_7, 1
	return

MeteorFalls_StevensCave_EventScript_HideSteven::
	setflag FLAG_AOL_HIDE_MF_STEVEN
	return

MeteorFalls_StevensCave_EventScript_ShowSteven::
	clearflag FLAG_AOL_HIDE_MF_STEVEN
	return

@ ON_FRAME: JIRACHI floats where it is (levitate needs a running object, so it starts once the map is up)
MeteorFalls_StevensCave_EventScript_JirachiFloat::
	setvar VAR_TEMP_7, 2
	applymovement LOCALID_AOL_MF_JIRACHI, AoL_Movement_LegendLevitate
	end

MeteorFalls_StevensCave_OnResumeAoL::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, MeteorFalls_StevensCave_EventScript_TryRemoveJirachi
	end

MeteorFalls_StevensCave_EventScript_TryRemoveJirachi::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject LOCALID_AOL_MF_JIRACHI
	return

MeteorFalls_StevensCave_EventScript_Jirachi::
	lock
	faceplayer
	aol_fx_sparkles 19, 3, 8, -12, 2, 0, 18, 70, 3
	aol_fx_tint 2, 5, 20, 30, 20
	waitse
	playse SE_SHINY
	delay 40
	playmoncry SPECIES_JIRACHI, CRY_MODE_ENCOUNTER
	waitmoncry
	aol_fx_wait
	setwildbattle SPECIES_JIRACHI, 70
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, MeteorFalls_StevensCave_EventScript_JirachiJoins   @ beaten: it joins you
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, MeteorFalls_StevensCave_EventScript_JirachiRan
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, MeteorFalls_StevensCave_EventScript_JirachiRan
	setflag FLAG_AOL_JIRACHI_DONE
	setflag FLAG_AOL_HIDE_MF_JIRACHI
	goto Common_EventScript_RemoveStaticPokemon
	end

MeteorFalls_StevensCave_EventScript_JirachiRan::
	setvar VAR_0x8004, SPECIES_JIRACHI
	goto Common_EventScript_LegendaryFlewAway
	end

@ ---------------------------------------------------------------- Ho-Oh: the Bell Tower roof
TinTower_RoofDay_OnTransitionAoL::
	call TinTower_RoofDay_EventScript_AoLSetup
	call AoL_EventScript_BellRoofSetup   @ test 180: Chapter 2's Bell Tower scene
	end

TinTower_RoofDay_EventScript_AoLSetup::
	setflag FLAG_AOL_HIDE_ROOF_HOOH
	setflag FLAG_AOL_HIDE_ROOF_GOLD
	goto_if_unset FLAG_AOL_HOOH_TOLD, Common_EventScript_NopReturn   @ test 165: after Gold's call (was: after the war)
	goto_if_set FLAG_AOL_HOOH_DONE, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_ROOF_GOLD
	setvar VAR_TEMP_7, 1
	return

TinTower_RoofDay_EventScript_HoOhScene::
	lockall
	setvar VAR_TEMP_7, 2
	applymovement LOCALID_AOL_ROOF_GOLD, Common_Movement_FaceDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_AOL_ROOF_GOLD, Common_Movement_ExclamationMark
	waitmovement 0
	checkspecies SPECIES_RAIKOU
	goto_if_eq VAR_RESULT, FALSE, TinTower_RoofDay_EventScript_GoldHint
	checkspecies SPECIES_ENTEI
	goto_if_eq VAR_RESULT, FALSE, TinTower_RoofDay_EventScript_GoldHint
	checkspecies SPECIES_SUICUNE
	goto_if_eq VAR_RESULT, FALSE, TinTower_RoofDay_EventScript_GoldHint
	msgbox AoL_Text_RoofGoldDogs, MSGBOX_DEFAULT
	closemessage
	@ the bells ring out on their own
	playse SE_M_HEAL_BELL
	waitse
	delay 10
	playse SE_M_HEAL_BELL
	waitse
	applymovement LOCALID_AOL_ROOF_GOLD, Common_Movement_FaceUp
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	@ a rainbow light, and HO-OH comes down out of it
	aol_campan 0, -3, 2
	aol_fx_tint 2, 6, 40, 200, 40
	aol_fx_sparkles 10, 7, 8, -8, 0, 1, 40, 150, 3
	aol_fx_sparkles 10, 7, 8, -8, 2, 1, 40, 150, 4
	clearflag FLAG_AOL_HIDE_ROOF_HOOH
	aol_pin LOCALID_AOL_ROOF_HOOH, 10, 3, MOVEMENT_TYPE_FACE_DOWN   @ comes down to (10, 9)
	addobject LOCALID_AOL_ROOF_HOOH
	setvar VAR_0x8004, 4  @ num loops
	setvar VAR_0x8005, 35 @ delay
	special LoopWingFlapSE
	applymovement LOCALID_AOL_ROOF_HOOH, AoL_Movement_RoofHoOhDown
	waitmovement 0
	playmoncry SPECIES_HO_OH, CRY_MODE_ENCOUNTER
	waitmoncry
	aol_fx_wait
	delay 20
	applymovement LOCALID_AOL_ROOF_GOLD, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_RoofGoldGoOn, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_ROOF_GOLD, Common_Movement_FaceUp
	waitmovement 0
	aol_camreturn 4
	setvar VAR_LAST_TALKED, LOCALID_AOL_ROOF_HOOH
	setwildbattle SPECIES_HO_OH, 70
	special BattleSetup_StartLegendaryBattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, TinTower_RoofDay_EventScript_HoOhJoins
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, TinTower_RoofDay_EventScript_HoOhCaught
TinTower_RoofDay_EventScript_HoOhFliesOff:
	@ got away (or no room for it): it flies off, and comes back the next time you bring the three of them
	aol_campan 0, -3, 2
	setvar VAR_0x8004, 3  @ num loops
	setvar VAR_0x8005, 30 @ delay
	special LoopWingFlapSE
	applymovement LOCALID_AOL_ROOF_HOOH, AoL_Movement_RoofHoOhUp
	waitmovement 0
	removeobject LOCALID_AOL_ROOF_HOOH
	setflag FLAG_AOL_HIDE_ROOF_HOOH
	aol_camreturn 2
	applymovement LOCALID_AOL_ROOF_GOLD, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_RoofGoldBack, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_7, 3
	releaseall
	end

TinTower_RoofDay_EventScript_HoOhJoins::
	aol_campan 0, -3, 2
	setvar VAR_0x8004, SPECIES_HO_OH
	call AoL_EventScript_LegendAccepts
	copyvar VAR_0x800A, VAR_RESULT
	aol_camreturn 2
	goto_if_eq VAR_0x800A, FALSE, TinTower_RoofDay_EventScript_HoOhFliesOff
	setflag FLAG_AOL_HIDE_ROOF_HOOH
	setflag FLAG_AOL_HOOH_DONE
	applymovement LOCALID_AOL_ROOF_GOLD, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_RoofGoldCaught, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_7, 3
	releaseall
	end

TinTower_RoofDay_EventScript_HoOhCaught::
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_AOL_ROOF_HOOH
	setflag FLAG_AOL_HIDE_ROOF_HOOH
	fadescreenswapbuffers FADE_FROM_BLACK
	setflag FLAG_AOL_HOOH_DONE
	applymovement LOCALID_AOL_ROOF_GOLD, Common_Movement_FaceDown
	waitmovement 0
	msgbox AoL_Text_RoofGoldCaught, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_7, 3
	releaseall
	end

TinTower_RoofDay_EventScript_GoldHint::
	msgbox AoL_Text_RoofGoldHint, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_AOL_ROOF_GOLD, Common_Movement_FaceUp
	waitmovement 0
	setvar VAR_TEMP_7, 3
	releaseall
	end

TinTower_RoofDay_EventScript_Gold::
	lock
	faceplayer
	goto_if_set FLAG_AOL_HOOH_DONE, TinTower_RoofDay_EventScript_GoldAfter
	msgbox AoL_Text_RoofGoldTalk, MSGBOX_DEFAULT
	release
	end

TinTower_RoofDay_EventScript_GoldAfter::
	msgbox AoL_Text_RoofGoldAfter, MSGBOX_DEFAULT
	release
	end

AoL_Movement_RoofHoOhDown:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_in_place_down
	step_end

AoL_Movement_RoofHoOhUp:
	walk_in_place_down
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

AoL_Text_RoofGoldHint::
	.string "Gold: Hey, {PLAYER}! Come to hear\n"
	.string "the bells?\p"
	.string "Everyone calls it my Ho-Oh. It\n"
	.string "never was. I never caught it.\p"
	.string "It just turns up when someone\n"
	.string "needs it. Like on the mountain.\p"
	.string "The old stories say it brought\n"
	.string "Raikou, Entei and Suicune back\l"
	.string "when the Brass Tower burned.\p"
	.string "If they were with you…\p"
	.string "…maybe it'd choose you someday too.$"

AoL_Text_RoofGoldTalk::
	.string "Gold: Raikou, Entei and Suicune.\n"
	.string "If they're with you, maybe…$"

AoL_Text_RoofGoldDogs::
	.string "Gold: {PLAYER}! Are those Raikou,\n"
	.string "Entei and Suicune with you?$"

AoL_Text_RoofGoldGoOn::
	.string "Gold: It's choosing you.\n"
	.string "Go on, {PLAYER}!$"

AoL_Text_RoofGoldBack::
	.string "Gold: It'll be back. Ho-Oh doesn't\n"
	.string "give up on people.$"

AoL_Text_RoofGoldCaught::
	.string "Gold: Told you. It was waiting for\n"
	.string "you all along.\p"
	.string "Look after it, okay?$"

AoL_Text_RoofGoldAfter::
	.string "Gold: The bells sound different\n"
	.string "now. Happier, I think.$"

@ ---------------------------------------------------------------- Regigigas: home in Snowpoint Temple
@ SnowpointTemple_B5F's SN visibility script calls this instead of Platinum's "after the Sinnoh League"
SnowpointTemple_B5F_EventScript_AoLRegigigasVis::
	setflag FLAG_SN_HIDE_REGIGIGAS
	goto_if_unset FLAG_AOL_WAR_OVER, Common_EventScript_NopReturn
	goto_if_set FLAG_SN_DONE_REGIGIGAS, Common_EventScript_NopReturn
	clearflag FLAG_SN_HIDE_REGIGIGAS
	return

SnowpointTemple_B5F_EventScript_AoLRegigigas::
	lock
	goto_if_unset FLAG_AOL_WORLD_CHAMPION, SnowpointTemple_B5F_EventScript_AoLRegigigasResting
	checkspecies SPECIES_REGIROCK
	goto_if_eq VAR_RESULT, FALSE, SnowpointTemple_B5F_EventScript_AoLRegigigasStill
	checkspecies SPECIES_REGICE
	goto_if_eq VAR_RESULT, FALSE, SnowpointTemple_B5F_EventScript_AoLRegigigasStill
	checkspecies SPECIES_REGISTEEL
	goto_if_eq VAR_RESULT, FALSE, SnowpointTemple_B5F_EventScript_AoLRegigigasStill
	@ the three of them call out, and it wakes
	playmoncry SPECIES_REGIROCK, CRY_MODE_NORMAL
	waitmoncry
	playmoncry SPECIES_REGICE, CRY_MODE_NORMAL
	waitmoncry
	playmoncry SPECIES_REGISTEEL, CRY_MODE_NORMAL
	waitmoncry
	delay 20
	aol_fx_sparkles 12, 14, 8, -20, 2, 0, 20, 60, 3
	aol_fx_shake 2, 16, 3
	waitse
	playmoncry SPECIES_REGIGIGAS, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	aol_fx_wait
	goto SnowpointTemple_B5F_EventScript_SNREGIGIGAS

SnowpointTemple_B5F_EventScript_AoLRegigigasResting::
	msgbox AoL_Text_RegigigasResting, MSGBOX_DEFAULT
	release
	end

SnowpointTemple_B5F_EventScript_AoLRegigigasStill::
	msgbox AoL_Text_RegigigasStill, MSGBOX_DEFAULT
	release
	end

AoL_Text_RegigigasResting::
	.string "Regigigas is standing perfectly\n"
	.string "still.\p"
	.string "It came home after the war, just\n"
	.string "like Lucas said it would.$"

AoL_Text_RegigigasStill::
	.string "Regigigas won't move.\p"
	.string "The carving on the wall reads:\n"
	.string "“When the ones of rock, ice and\l"
	.string "steel are gathered…”$"

@ ---------------------------------------------------------------- beaten legends join you
@ "Jirachi, regigigas, dialga, palkia, giratina, rayquaza, groudon, ho-oh, kyogre, should all accept you as their
@ master after you defeat them, they shouldn't be catchable mid battle but they should go into your pokeball after you
@ beat them in battle though." Balls fail on them in battle (FourRegions_IsSacredSpecies). Straight after a won
@ battle, with VAR_0x8004 = the species and VAR_LAST_TALKED = its object still standing there: it looks at you, your
@ Poke Ball flies to it, and it joins you (party, or the PC). VAR_RESULT = TRUE when it joined, FALSE when there was
@ no room for it (nothing thrown: the caller sends it off as if you'd run, so it comes back).
AoL_EventScript_LegendAccepts::
	copyvar VAR_0x800B, VAR_0x8004
	bufferspeciesname STR_VAR_1, VAR_0x800B
	specialvar VAR_RESULT, AoL_LegendHasRoom
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_LegendNoRoom
	@ test 167: each legend joins its own way, into its own kind of ball (age_of_legends_t167.inc)
	@ test 170: it offers, and you choose. No = it waits for you here (no battle next time)
	delay 20
	msgbox AoL_Text_LegendOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_LegendNotYet
	copyvar VAR_0x8004, VAR_0x800B
	setvar VAR_0x8005, FALSE
	special AoL_LegendSetWaiting
	copyvar VAR_0x8001, VAR_0x800B
	setvar VAR_0x8002, BALL_POKE
	setvar VAR_0x8003, ITEM_POKE_BALL
	call AoL_EventScript_LegendMoment
	copyvar VAR_0x8004, VAR_0x8002
	special AoL_GiveDefeatedLegend
	copyvar VAR_0x8008, VAR_RESULT
	bufferspeciesname STR_VAR_1, VAR_0x8001
	bufferitemname STR_VAR_2, VAR_0x8003
	playfanfare MUS_OBTAIN_ITEM
	message AoL_Text_LegendJoined
	waitmessage
	waitfanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_LegendJoinedDone
	call_if_eq VAR_0x8008, MON_GIVEN_TO_PARTY, AoL_EventScript_LegendNameParty
	call_if_eq VAR_0x8008, MON_GIVEN_TO_PC, Common_EventScript_NameReceivedBoxMon
AoL_EventScript_LegendJoinedDone:
	call_if_eq VAR_0x8008, MON_GIVEN_TO_PC, Common_EventScript_TransferredToPC
	setvar VAR_RESULT, TRUE
	return

AoL_EventScript_LegendNameParty:
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	return

AoL_EventScript_LegendNoRoom:
	msgbox AoL_Text_LegendNoRoom, MSGBOX_DEFAULT
	closemessage
	setvar VAR_RESULT, FALSE
	return

AoL_EventScript_LegendNotYet:
	copyvar VAR_0x8004, VAR_0x800B
	setvar VAR_0x8005, TRUE
	special AoL_LegendSetWaiting
	msgbox AoL_Text_LegendWaits, MSGBOX_DEFAULT
	closemessage
	setvar VAR_RESULT, FALSE
	return

AoL_Text_LegendOffer:
	.string "{STR_VAR_1} is offering {PLAYER}\n"
	.string "its companionship.\p"
	.string "Will you accept it?$"

AoL_Text_LegendWaits:
	.string "{STR_VAR_1} will wait for you.$"

AoL_Text_LegendAccepts::
	.string "{STR_VAR_1} is looking straight at\n"
	.string "you…\p"
	.string "It has accepted you as its Trainer!$"

AoL_Text_LegendJoined::
	.string "{STR_VAR_1} went into {PLAYER}'s\n"
	.string "{STR_VAR_2}!$"

AoL_Text_LegendNoRoom::
	.string "{STR_VAR_1} wants to go with you,\n"
	.string "but there's no room in your party\l"
	.string "or your PC!$"

@ ---------------------------------------------------------------- the joins, one per battle
MeteorFalls_StevensCave_EventScript_JirachiJoins::
	setvar VAR_0x8004, SPECIES_JIRACHI
	call AoL_EventScript_LegendAccepts
	goto_if_eq VAR_RESULT, FALSE, MeteorFalls_StevensCave_EventScript_JirachiRan
	setflag FLAG_AOL_JIRACHI_DONE
	setflag FLAG_AOL_HIDE_MF_JIRACHI
	release
	end

SnowpointTemple_B5F_EventScript_RegigigasJoins::
	setvar VAR_0x8004, SPECIES_REGIGIGAS
	call AoL_EventScript_LegendAccepts
	goto_if_eq VAR_RESULT, FALSE, SnowpointTemple_B5F_EventScript_SNREGIGIGAS_Ran
	setflag FLAG_SN_DONE_REGIGIGAS
	setflag FLAG_SN_HIDE_REGIGIGAS
	release
	end

SkyPillar_Top_EventScript_RayquazaJoins::
	setvar VAR_0x8004, SPECIES_RAYQUAZA
	call AoL_EventScript_LegendAccepts
	goto_if_eq VAR_RESULT, FALSE, SkyPillar_Top_EventScript_RanFromRayquaza
	setflag FLAG_DEFEATED_RAYQUAZA
	setflag FLAG_AOL_PWT_RAYQUAZA_DONE
	call AoL_EventScript_PWTRayquazaClears   @ test 171: the storm breaks
	releaseall
	end

TurnbackCave_GiratinaRoom_EventScript_GiratinaJoins::
	setvar VAR_0x8004, SPECIES_GIRATINA
	call AoL_EventScript_LegendAccepts
	goto_if_eq VAR_RESULT, FALSE, TurnbackCave_GiratinaRoom_EventScript_SNGIRATINA_Ran
	setflag FLAG_SN_DONE_GIRATINA
	setflag FLAG_SN_HIDE_GIRATINA
	release
	end

AoL_EventScript_PWTGroudonJoins::
	call AoL_EventScript_PWTGroudonCalms   @ test 169
	setvar VAR_LAST_TALKED, LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	setvar VAR_0x8004, SPECIES_GROUDON
	call AoL_EventScript_LegendAccepts
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_PWTGroudonNoRoom
	setflag FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON
	setflag FLAG_AOL_PWT_GROUDON_DONE
	releaseall
	end

AoL_EventScript_PWTGroudonNoRoom:
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	setflag FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON
	goto AoL_EventScript_PWTGroudonRan

AoL_EventScript_PWTKyogreJoins::
	call AoL_EventScript_PWTKyogreCalms   @ test 169
	setvar VAR_LAST_TALKED, LOCALID_SEAFLOOR_CAVERN_KYOGRE
	setvar VAR_0x8004, SPECIES_KYOGRE
	call AoL_EventScript_LegendAccepts
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_PWTKyogreNoRoom
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE
	setflag FLAG_AOL_PWT_KYOGRE_DONE
	releaseall
	end

AoL_EventScript_PWTKyogreNoRoom:
	removeobject LOCALID_SEAFLOOR_CAVERN_KYOGRE
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE
	goto AoL_EventScript_PWTKyogreRan

@ test 139: the lake trio join you after you beat them too, still holding their relics
LakeAcuity_Cavern_EventScript_UxieJoins::
	setvar VAR_0x8004, SPECIES_UXIE
	call AoL_EventScript_LegendAccepts
	goto_if_eq VAR_RESULT, FALSE, LakeAcuity_Cavern_EventScript_SNUXIE_Ran
	setflag FLAG_SN_DONE_UXIE
	setflag FLAG_SN_HIDE_UXIE
	release
	end

LakeValor_Cavern_EventScript_AzelfJoins::
	setvar VAR_0x8004, SPECIES_AZELF
	call AoL_EventScript_LegendAccepts
	goto_if_eq VAR_RESULT, FALSE, LakeValor_Cavern_EventScript_SNAZELF_Ran
	setflag FLAG_SN_DONE_AZELF
	setflag FLAG_SN_HIDE_AZELF
	release
	end

LakeVerity_Cavern_EventScript_MespritJoins::
	setvar VAR_0x8004, SPECIES_MESPRIT
	call AoL_EventScript_LegendAccepts
	goto_if_eq VAR_RESULT, FALSE, LakeVerity_Cavern_EventScript_AoLMespritRan
	setflag FLAG_SN_DONE_MESPRIT
	setflag FLAG_SN_HIDE_MESPRIT
	release
	end
