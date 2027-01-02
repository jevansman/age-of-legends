OlivineCity_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OlivineCity_Gym_OnTransition
	.byte 0

@ Test 122: JASMINE stays with AMPHY at the LIGHTHOUSE until you're back from the WHIRL ISLANDS
OlivineCity_Gym_OnTransition:
	call AoL_EventScript_OlivineGymSetup
	end

@ Four Regions: JASMINE, Johto's gym leader no. 6. STORY: the author's story can add to this.
OlivineCity_Gym_EventScript_Leader1::
	aol_rematch_check 1, AoL_EventScript_RM_JASMINE @ Age of Legends test 152
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_BADGE06_GET, OlivineCity_Gym_EventScript_Leader1_Defeated
	msgbox Johto_OlivineCity_Gym_Text_JasmineSteelTypeIntro, MSGBOX_DEFAULT
	specialvar VAR_RESULT, FourRegions_GetRegionBadgeCount
	goto_if_ge VAR_RESULT, 6, OlivineCity_Gym_EventScript_Leader1_Team3
	goto_if_eq VAR_RESULT, 5, OlivineCity_Gym_EventScript_Leader1_Team2
	trainerbattle_no_intro TRAINER_JOHTO_JASMINE_1, Johto_OlivineCity_Gym_Text_JasmineBetterTrainer
	goto OlivineCity_Gym_EventScript_Leader1_Won
OlivineCity_Gym_EventScript_Leader1_Team2:
	trainerbattle_no_intro TRAINER_JOHTO_JASMINE_1_2, Johto_OlivineCity_Gym_Text_JasmineBetterTrainer
	goto OlivineCity_Gym_EventScript_Leader1_Won
OlivineCity_Gym_EventScript_Leader1_Team3:
	trainerbattle_no_intro TRAINER_JOHTO_JASMINE_1_3, Johto_OlivineCity_Gym_Text_JasmineBetterTrainer
OlivineCity_Gym_EventScript_Leader1_Won:
	message OlivineCity_Gym_EventScript_Leader1_Text_GotBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_JOHTO_BADGE06_GET
	giveitem ITEM_TM_IRON_TAIL
	msgbox OlivineCity_Gym_EventScript_Leader1_Text_AfterBadge, MSGBOX_DEFAULT
	msgbox AoL_Text_JohtoBlock_JasmineWayOpen, MSGBOX_DEFAULT
	release
	end

OlivineCity_Gym_EventScript_Leader1_Defeated:
	msgbox Johto_OlivineCity_Gym_Text_JasmineGoodLuck, MSGBOX_DEFAULT
	release
	end

OlivineCity_Gym_EventScript_Leader1_Text_GotBadge:
	.string "{PLAYER} received the Mineral Badge\n"
	.string "from Jasmine.$"

OlivineCity_Gym_EventScript_Leader1_Text_AfterBadge:
	.string "Jasmine: Take this too.\n"
	.string "You've earned it.$"

Johto_OlivineCity_Gym_Text_JasmineGoodLuck:
	.string "Um… I don't know how to say this,\n"
	.string "but good luck…$"

Johto_OlivineCity_Gym_Text_JasmineSteelTypeIntro:
	.string "…You came back safely.\p"
	.string "Thank you, for Amphy, and for the\n"
	.string "Whirl Islands.\p"
	.string "But this is different.\n"
	.string "Here, I am a Gym Leader, and I use\l"
	.string "the Steel-type.\p"
	.string "…Do you know about the Steel-type?\p"
	.string "It's a type that was only recently\n"
	.string "discovered.\p"
	.string "…Um… May I begin?$"

Johto_OlivineCity_Gym_Text_JasmineBetterTrainer:
	.string "…You are a better Trainer than me,\n"
	.string "in both skill and kindness.\p"
	.string "In accordance with League rules,\n"
	.string "I confer upon you this Badge.$"

Johto_OlivineCity_Gym_Text_GymGuideText:
	.string "Jasmine uses the newly discovered\n"
	.string "Steel-type.\p"
	.string "Fire, Ground and Fighting-type moves\n"
	.string "all hurt Steel.\p"
	.string "She knows that, though. Not everything\n"
	.string "on her team stays on the ground.\p"
	.string "And one of them isn't a Steel-type at\n"
	.string "all. Watch out for Ampharos!$"

