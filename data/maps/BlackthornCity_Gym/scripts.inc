BlackthornCity_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BlackthornCity_Gym_OnFrameGate
	map_script MAP_SCRIPT_ON_LOAD, BlackthornGym_OnLoad
	.byte 0

@ test 163: scene gate (tools/aol163/gates.py)
BlackthornCity_Gym_OnFrameGate:
	map_script_2 VAR_TEMP_9, 0, AoL_EventScript_SceneGateFrame_Blackthorn
	.2byte 0

BlackthornCity_Gym_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_MIKE, Johto_BlackthornGym_Text_CooltrainermMikeSeenText, Johto_BlackthornGym_Text_CooltrainermMikeBeatenText
	msgbox Johto_BlackthornGym_Text_CooltrainermMikeAfterBattleText, MSGBOX_AUTOCLOSE
	end

BlackthornCity_Gym_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_PAUL, Johto_BlackthornGym_Text_CooltrainermPaulSeenText, Johto_BlackthornGym_Text_CooltrainermPaulBeatenText
	msgbox Johto_BlackthornGym_Text_CooltrainermPaulAfterBattleText, MSGBOX_AUTOCLOSE
	end

BlackthornCity_Gym_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_LOLA, Johto_BlackthornGym_Text_CooltrainerfLolaSeenText, Johto_BlackthornGym_Text_CooltrainerfLolaBeatenText
	msgbox Johto_BlackthornGym_Text_CooltrainerfLolaAfterBattleText, MSGBOX_AUTOCLOSE
	end

@ Four Regions: CLAIR, Johto's gym leader no. 8. STORY: the author's story can add to this.
BlackthornCity_Gym_EventScript_Leader4::
	aol_rematch_check 1, AoL_EventScript_RM_CLAIR @ Age of Legends test 152
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_BADGE08_GET, BlackthornCity_Gym_EventScript_Leader4_Defeated
	msgbox Johto_BlackthornGym_Text_ClairIntroText, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_CLAIR_1, Johto_BlackthornGym_Text_ClairWinText
	message BlackthornCity_Gym_EventScript_Leader4_Text_GotBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_JOHTO_BADGE08_GET
	giveitem ITEM_TM_DRAGON_PULSE @ test 131: no WATERFALL here any more (JUAN gives it in HOENN)
	msgbox BlackthornCity_Gym_EventScript_Leader4_Text_AfterBadge, MSGBOX_DEFAULT
	release
	end

BlackthornCity_Gym_EventScript_Leader4_Defeated:
	@ Age of Legends test 137 (J10): she only calls you Champion once you really are
	goto_if_unset FLAG_JOHTO_CHAMPION_DEFEATED, BlackthornCity_Gym_EventScript_ClairBeforeLeague
	msgbox Johto_BlackthornGym_Text_ClairAfterLeague, MSGBOX_DEFAULT
	release
	end

BlackthornCity_Gym_EventScript_Leader4_Text_GotBadge:
	.string "{PLAYER} received the Rising Badge\n"
	.string "from Clair.$"

BlackthornCity_Gym_EventScript_Leader4_Text_AfterBadge:
	.string "Clair: That TM is Dragon Pulse.\n"
	.string "Use it with pride.\p"
	.string "Eight badges. The Pokémon League\n"
	.string "waits at Indigo Plateau, the same\l"
	.string "one you conquered in Kanto.\p"
	.string "The falls past New Bark need\n"
	.string "Waterfall, so take the ship from\l"
	.string "Olivine to Vermilion, or fly there.$"

BlackthornCity_Gym_EventScript_Chat5::
	lock
	faceplayer
	msgbox Johto_BlackthornGym_Text_GuideText, MSGBOX_DEFAULT
	release
	end

BlackthornCity_Gym_EventScript_Trainer6::
	trainerbattle_single TRAINER_JOHTO_FRAN, Johto_BlackthornGym_Text_CooltrainerfFranSeenText, Johto_BlackthornGym_Text_CooltrainerfFranBeatenText
	msgbox Johto_BlackthornGym_Text_CooltrainerfFranAfterBattleText, MSGBOX_AUTOCLOSE
	end

BlackthornCity_Gym_EventScript_Trainer7::
	trainerbattle_single TRAINER_JOHTO_CODY, Johto_BlackthornGym_Text_CooltrainermCodySeenText, Johto_BlackthornGym_Text_CooltrainermCodyBeatenText
	msgbox Johto_BlackthornGym_Text_CooltrainermCodyAfterBattleText, MSGBOX_AUTOCLOSE
	end

Johto_BlackthornGym_Text_CooltrainermMikeAfterBattleText:
	.string "I know my short-comings now.\p"
	.string "Thanks for showing me!$"

Johto_BlackthornGym_Text_CooltrainermMikeSeenText:
	.string "My chance of losing? Not even one\n"
	.string "percent!$"

Johto_BlackthornGym_Text_CooltrainermMikeBeatenText:
	.string "That's odd.$"

Johto_BlackthornGym_Text_CooltrainermPaulAfterBattleText:
	.string "Lance told you that he'd like to\n"
	.string "see you again?\p"
	.string "Not a chance!$"

Johto_BlackthornGym_Text_CooltrainermPaulSeenText:
	.string "Your first battle against dragons?\p"
	.string "I'll show you how tough they are!$"

Johto_BlackthornGym_Text_CooltrainermPaulBeatenText:
	.string "My Dragon-type Pokémon lost?$"

Johto_BlackthornGym_Text_CooltrainerfLolaAfterBattleText:
	.string "Dragons are weak against Dragon-\n"
	.string "type moves.$"

Johto_BlackthornGym_Text_CooltrainerfLolaSeenText:
	.string "Dragons are sacred Pokémon.\p"
	.string "They are full of life energy.\p"
	.string "If you're not serious, you won't\n"
	.string "be able to beat them.$"

Johto_BlackthornGym_Text_CooltrainerfLolaBeatenText:
	.string "Way to go!$"

BlackthornCity_Gym_EventScript_ClairBeforeLeague:
	msgbox AoL_Text_ClairBeforeLeague, MSGBOX_DEFAULT
	release
	end

AoL_Text_ClairBeforeLeague:
	.string "You beat me. Fair and square.\p"
	.string "Now go and take on the League.$"

Johto_BlackthornGym_Text_ClairAfterLeague:
	.string "You did it, huh?\p"
	.string "You are now the Johto Champ.$"

Johto_BlackthornGym_Text_ClairIntroText:
	.string "I am Clair.\p"
	.string "The world's best dragon master.\p"
	.string "I can hold my own against even the\n"
	.string "Pokémon League's Elite Four.\p"
	.string "Do you still want to take me on?\p"
	.string "…Fine. Let's do it!\p"
	.string "As a Gym Leader, I will use my full\n"
	.string "power against any opponent!$"

Johto_BlackthornGym_Text_ClairWinText:
	.string "I lost?\p"
	.string "I don't believe it. There must be\n"
	.string "some mistake…$"

Johto_BlackthornGym_Text_GuideText:
	.string "Yo! Champ in the making!\p"
	.string "It's been a long journey, but we\n"
	.string "are almost done! Count on me!\p"
	.string "While Clair looks up to the Dragon\n"
	.string "Master, Lance, she's managed to\l"
	.string "create her own identity with a\l"
	.string "team consisting of dragons from\l"
	.string "the sea.\p"
	.string "Dragons are supposed to be\n"
	.string "weak against Ice-type moves,\l"
	.string "but you'll need some Dragon-type\l"
	.string "or Fairy-type moves of your own if\l"
	.string "you want to win.$"
	.string "You got this!$"

Johto_BlackthornGym_Text_CooltrainerfFranAfterBattleText:
	.string "Uh-oh… Clair is going to be mad…$"

Johto_BlackthornGym_Text_CooltrainerfFranSeenText:
	.string "I can't allow a nameless Trainer\n"
	.string "past me!\p"
	.string "Clair would be livid if I did!$"

Johto_BlackthornGym_Text_CooltrainerfFranBeatenText:
	.string "Awww… I lost…$"

Johto_BlackthornGym_Text_CooltrainermCodyAfterBattleText:
	.string "Members of our dragon-user clan can\n"
	.string "use Dragon-type Pokémon only after our\l"
	.string "Master allows it.$"

Johto_BlackthornGym_Text_CooltrainermCodySeenText:
	.string "I just got access to use Dragon-\n"
	.string "type Pokémon!$"

Johto_BlackthornGym_Text_CooltrainermCodyBeatenText:
	.string "Rats! If only I had a Dragonite!$"


@ Four Regions: step-trigger puzzle ported from Heart & Soul (tools/johto/port_gym_triggers.py)
BlackthornGym_OnLoad::
	call_if_eq VAR_JOHTO_BLACKTHORN_GYM_STATE, 1, BlackthornGym_MapScript_Var1
	call_if_eq VAR_JOHTO_BLACKTHORN_GYM_STATE, 2, BlackthornGym_MapScript_Var2
	call_if_eq VAR_JOHTO_BLACKTHORN_GYM_STATE, 3, BlackthornGym_MapScript_Var3
	call_if_eq VAR_JOHTO_BLACKTHORN_GYM_STATE, 4, BlackthornGym_MapScript_Var4
	end

BlackthornGym_TriggerBridge1::
	call BlackthornGym_MapScript_BuildBridge1
	playse SE_BANG
	special DrawWholeMapView
	setvar VAR_JOHTO_BLACKTHORN_GYM_STATE, 1
	end

BlackthornGym_TriggerBridge2::
	call BlackthornGym_MapScript_BuildBridge2
	playse SE_BANG
	special DrawWholeMapView
	setvar VAR_JOHTO_BLACKTHORN_GYM_STATE, 2
	end

BlackthornGym_TriggerBridge3::
	call BlackthornGym_MapScript_BuildBridge3
	playse SE_BANG
	special DrawWholeMapView
	setvar VAR_JOHTO_BLACKTHORN_GYM_STATE, 3
	end

BlackthornGym_TriggerBridge4::
	call BlackthornGym_MapScript_BuildBridge4
	playse SE_BANG
	special DrawWholeMapView
	setvar VAR_JOHTO_BLACKTHORN_GYM_STATE, 4
	end

BlackthornGym_MapScript_Var1::
	call BlackthornGym_MapScript_BuildBridge1
	end

BlackthornGym_MapScript_Var2::
	call BlackthornGym_MapScript_BuildBridge1
	call BlackthornGym_MapScript_BuildBridge2
	end

BlackthornGym_MapScript_Var3::
	call BlackthornGym_MapScript_BuildBridge1
	call BlackthornGym_MapScript_BuildBridge2
	call BlackthornGym_MapScript_BuildBridge3
	end

BlackthornGym_MapScript_Var4::
	call BlackthornGym_MapScript_BuildBridge1
	call BlackthornGym_MapScript_BuildBridge2
	call BlackthornGym_MapScript_BuildBridge3
	call BlackthornGym_MapScript_BuildBridge4
	end

BlackthornGym_MapScript_BuildBridge1::
	setmetatile 19, 47, 0x35A, FALSE
	setmetatile 19, 48, 0x35A, FALSE
	setmetatile 19, 49, 0x35A, FALSE
	setmetatile 19, 50, 0x35A, FALSE
	setmetatile 19, 51, 0x35A, FALSE
	setmetatile 19, 52, 0x35A, FALSE
	setmetatile 19, 53, 0x35A, FALSE
	setmetatile 19, 54, 0x35A, FALSE
	setmetatile 20, 47, 0x35A, FALSE
	setmetatile 20, 48, 0x35A, FALSE
	setmetatile 20, 49, 0x35A, FALSE
	setmetatile 20, 50, 0x35A, FALSE
	setmetatile 20, 51, 0x35A, FALSE
	setmetatile 20, 52, 0x35A, FALSE
	setmetatile 20, 53, 0x35A, FALSE
	setmetatile 20, 54, 0x35A, FALSE
	setmetatile 21, 47, 0x35A, FALSE
	setmetatile 21, 48, 0x35A, FALSE
	setmetatile 21, 49, 0x35A, FALSE
	setmetatile 21, 50, 0x35A, FALSE
	setmetatile 21, 51, 0x35A, FALSE
	setmetatile 21, 52, 0x35A, FALSE
	setmetatile 21, 53, 0x35A, FALSE
	setmetatile 21, 54, 0x35A, FALSE
	return

BlackthornGym_MapScript_BuildBridge2::
	setmetatile 17, 35, 0x35A, FALSE
	setmetatile 17, 36, 0x35A, FALSE
	setmetatile 17, 37, 0x35A, FALSE
	setmetatile 17, 38, 0x35A, FALSE
	setmetatile 17, 39, 0x35A, FALSE
	setmetatile 17, 40, 0x35A, FALSE
	setmetatile 18, 35, 0x35A, FALSE
	setmetatile 18, 36, 0x35A, FALSE
	setmetatile 18, 37, 0x35A, FALSE
	setmetatile 18, 38, 0x35A, FALSE
	setmetatile 18, 39, 0x35A, FALSE
	setmetatile 18, 40, 0x35A, FALSE
	setmetatile 19, 35, 0x35A, FALSE
	setmetatile 19, 36, 0x35A, FALSE
	setmetatile 19, 37, 0x35A, FALSE
	setmetatile 19, 38, 0x35A, FALSE
	setmetatile 19, 39, 0x35A, FALSE
	setmetatile 19, 40, 0x35A, FALSE
	setmetatile 20, 32, 0x359, FALSE
	setmetatile 21, 32, 0x359, FALSE
	setmetatile 22, 32, 0x359, FALSE
	setmetatile 20, 35, 0x361, TRUE
	setmetatile 21, 35, 0x361, TRUE
	setmetatile 22, 35, 0x361, TRUE
	setmetatile 20, 33, 0x35A, FALSE
	setmetatile 20, 34, 0x35A, FALSE
	setmetatile 21, 33, 0x35A, FALSE
	setmetatile 21, 34, 0x35A, FALSE
	setmetatile 22, 33, 0x35A, FALSE
	setmetatile 22, 34, 0x35A, FALSE
	return

BlackthornGym_MapScript_BuildBridge3::
	setmetatile 17, 26, 0x359, FALSE
	setmetatile 18, 26, 0x359, FALSE
	setmetatile 19, 26, 0x359, FALSE
	setmetatile 20, 26, 0x359, FALSE
	setmetatile 21, 26, 0x359, FALSE
	setmetatile 22, 26, 0x359, FALSE
	setmetatile 23, 26, 0x359, FALSE

	setmetatile 17, 29, 0x361, TRUE
	setmetatile 18, 29, 0x361, TRUE
	setmetatile 19, 29, 0x361, TRUE
	setmetatile 20, 29, 0x361, TRUE
	setmetatile 21, 29, 0x361, TRUE
	setmetatile 22, 29, 0x361, TRUE
	setmetatile 23, 29, 0x361, TRUE

	setmetatile 17, 27, 0x35A, FALSE
	setmetatile 17, 28, 0x35A, FALSE
	setmetatile 18, 27, 0x35A, FALSE
	setmetatile 18, 28, 0x35A, FALSE
	setmetatile 19, 27, 0x35A, FALSE
	setmetatile 19, 28, 0x35A, FALSE
	setmetatile 20, 27, 0x35A, FALSE
	setmetatile 20, 28, 0x35A, FALSE
	setmetatile 21, 27, 0x35A, FALSE
	setmetatile 21, 28, 0x35A, FALSE
	setmetatile 22, 27, 0x35A, FALSE
	setmetatile 22, 28, 0x35A, FALSE
	setmetatile 23, 27, 0x35A, FALSE
	setmetatile 23, 28, 0x35A, FALSE
	return

BlackthornGym_MapScript_BuildBridge4::
	setmetatile 19, 11, 0x35A, FALSE
	setmetatile 19, 12, 0x35A, FALSE
	setmetatile 19, 13, 0x35A, FALSE
	setmetatile 19, 14, 0x35A, FALSE
	setmetatile 19, 15, 0x35A, FALSE
	setmetatile 20, 11, 0x35A, FALSE
	setmetatile 20, 12, 0x35A, FALSE
	setmetatile 20, 13, 0x35A, FALSE
	setmetatile 20, 14, 0x35A, FALSE
	setmetatile 20, 15, 0x35A, FALSE
	setmetatile 21, 11, 0x35A, FALSE
	setmetatile 21, 12, 0x35A, FALSE
	setmetatile 21, 13, 0x35A, FALSE
	setmetatile 21, 14, 0x35A, FALSE
	setmetatile 21, 15, 0x35A, FALSE
	return
