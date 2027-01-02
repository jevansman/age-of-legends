Route207_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route207_OnTransitionSN
	.byte 0

Route207_EventScript_Anthony::
	trainerbattle_single TRAINER_MATT, Route207_Text_AnthonyIntro, Route207_Text_AnthonyDefeat, AoL_EventScript_TrainerGift_MATT
	msgbox Route207_Text_AnthonyPost, MSGBOX_AUTOCLOSE
	end

Route207_Text_AnthonyIntro:
	.string "Go for it, my Pokémon! I'll do my best,\n"
	.string "too!$"

Route207_Text_AnthonyDefeat:
	.string "Oh... We lost...$"

Route207_Text_AnthonyPost:
	.string "The Underground Man in Eterna digs up\n"
	.string "Fossils all the time.\p"
	.string "The mining museum might be able to\n"
	.string "bring back the ancient Pokémon!$"

Route207_EventScript_Lauren::
	trainerbattle_single TRAINER_SHELLY_WEATHER_INSTITUTE, Route207_Text_LaurenIntro, Route207_Text_LaurenDefeat
	msgbox Route207_Text_LaurenPost, MSGBOX_AUTOCLOSE
	end

Route207_Text_LaurenIntro:
	.string "Go do it, my Pokémon! I'll work hard,\n"
	.string "too!$"

Route207_Text_LaurenDefeat:
	.string "Oh... We lost...$"

Route207_Text_LaurenPost:
	.string "I think we'll visit the TV station in\n"
	.string "Jubilife City next.\p"
	.string "Or maybe we should go shopping in\n"
	.string "Veilstone?$"

Route207_EventScript_Austin::
	trainerbattle_single TRAINER_SHELLY_SEAFLOOR_CAVERN, Route207_Text_AustinIntro, Route207_Text_AustinDefeat
	msgbox Route207_Text_AustinPost, MSGBOX_AUTOCLOSE
	end

Route207_Text_AustinIntro:
	.string "I wear shorts the whole year! I've got\n"
	.string "energy to burn!$"

Route207_Text_AustinDefeat:
	.string "I couldn't win with just energy...\n"
	.string "Nothing's really that easy!$"

Route207_Text_AustinPost:
	.string "Pokémon don't wear clothes. I worry\n"
	.string "about them getting cold.$"

Route207_EventScript_Justin::
	trainerbattle_single TRAINER_ARCHIE, Route207_Text_JustinIntro, Route207_Text_JustinDefeat
	msgbox Route207_Text_JustinPost, MSGBOX_AUTOCLOSE
	end

Route207_Text_JustinIntro:
	.string "I just got through Mt. Coronet, but\n"
	.string "I've still got energy to burn!$"

Route207_Text_JustinDefeat:
	.string "Whoops! Taken down easily!$"

Route207_Text_JustinPost:
	.string "We need to rest up in Oreburgh City\n"
	.string "before heading to Mt. Coronet again.$"

Route207_EventScript_Kevin::
	trainerbattle_single TRAINER_VINCENT, Route207_Text_KevinIntro, Route207_Text_KevinDefeat
	msgbox Route207_Text_KevinPost, MSGBOX_AUTOCLOSE
	end

Route207_Text_KevinIntro:
	.string "Wahaha! Laughter brings good\n"
	.string "fortune!$"

Route207_Text_KevinDefeat:
	.string "Wahahaha! There's nothing that I can\n"
	.string "do but laugh!$"

Route207_Text_KevinPost:
	.string "Wahahahaha! ...Go ahead, laugh at\n"
	.string "me--the loser!$"

Route207_EventScript_Helen::
	trainerbattle_single TRAINER_LEROY, Route207_Text_HelenIntro, Route207_Text_HelenDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route207_EventScript_Helen_Rematch
	msgbox Route207_Text_HelenPost, MSGBOX_AUTOCLOSE
	end

Route207_EventScript_Helen_Rematch:
	trainerbattle_rematch TRAINER_LEROY, Route207_Text_HelenIntro, Route207_Text_HelenDefeat
	msgbox Route207_Text_HelenPost, MSGBOX_AUTOCLOSE
	end

Route207_Text_HelenIntro:
	.string "OK, OK! Let's be quick about this!$"

Route207_Text_HelenDefeat:
	.string "Oh, yeah? Let's do this again! ...Oops.\n"
	.string "I'm out of Pokémon!$"

Route207_Text_HelenPost:
	.string "Yup! Good going! I like the way you\n"
	.string "battle!$"

Route207_EventScript_PtNpc1::
	msgbox Route207_Text_PtNpc1, MSGBOX_NPC
	end

Route207_Text_PtNpc1:
	.string "That slope's too slippery. You'll need\n"
	.string "a Bike to get up.\p"
	.string "You don't have a Bicycle? There's a\n"
	.string "Cycle Shop in Eterna City.$"

Route207_EventScript_PtSign1::
	msgbox Route207_Text_PtSign1, MSGBOX_SIGN
	end

Route207_Text_PtSign1:
	.string "Route 207\p"
	.string "Oreburgh City$"

Route207_EventScript_PtSign2::
	msgbox Route207_Text_PtSign2, MSGBOX_SIGN
	end

Route207_Text_PtSign2:
	.string "Route 207\p"
	.string "Mt. Coronet$"

Route207_EventScript_PtSign3::
	msgbox Route207_Text_PtSign3, MSGBOX_SIGN
	end

Route207_Text_PtSign3:
	.string "Trainer Tips\p"
	.string "Pokémon may become immobilized if\n"
	.string "they are asleep or paralyzed.\p"
	.string "If it happens to your Pokémon, it\n"
	.string "could be disastrous.\p"
	.string "If your opponent's Pokémon can't\n"
	.string "move, it's a big opportunity!$"

Route207_OnTransitionSN:
	call Route207_EventScript_SNGfx
	call Route207_EventScript_SNVis_R207_COUNTERPART
	end

Route207_EventScript_SNGfx:
	aol_assistantisdawn
	goto_if_eq VAR_RESULT, MALE, Route207_EventScript_SNGfxDawn
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SINNOH_LUCAS
	return
Route207_EventScript_SNGfxDawn:
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SINNOH_DAWN
	return

Route207_EventScript_SNVis_R207_COUNTERPART:
	setflag FLAG_SN_HIDE_R207_COUNTERPART
	@ Chapter 4 notes: Dawn isn't Rowan's assistant, and you've had a Vs. Seeker since Vermilion and
	@ a Dowsing Machine since Hoenn, so Platinum's hand-over here never shows.
	goto Route207_EventScript_SNVis_R207_COUNTERPART_End
	goto_if_unset FLAG_BADGE02_GET, Route207_EventScript_SNVis_R207_COUNTERPART_End
	goto_if_set FLAG_SN_RECEIVED_VS_SEEKER, Route207_EventScript_SNVis_R207_COUNTERPART_End
	clearflag FLAG_SN_HIDE_R207_COUNTERPART
Route207_EventScript_SNVis_R207_COUNTERPART_End:
	return

Route207_EventScript_SNCounterpartScene::
	goto_if_set FLAG_SN_HIDE_R207_COUNTERPART, Route207_EventScript_SNCounterpartScene_End
	lockall
	applymovement LOCALID_R207_COUNTERPART, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walktoplayer LOCALID_R207_COUNTERPART, SN_SPEED_NORMAL, 0, 0
	waitmovement LOCALID_R207_COUNTERPART
	sn_playerface LOCALID_R207_COUNTERPART, 1
	waitmovement OBJ_EVENT_ID_PLAYER
	goto Route207_EventScript_SNCounterpart_Main
Route207_EventScript_SNCounterpartScene_End:
	end

Route207_EventScript_SNCounterpart::
	lock
	faceplayer
Route207_EventScript_SNCounterpart_Main:
	call Sinnoh_EventScript_BufferCounterpartName
	aol_assistantisdawn
	goto_if_eq VAR_RESULT, FEMALE, Route207_EventScript_SNCounterpart_Lucas
	msgbox Route207_EventScript_SNCounterpart_D1, MSGBOX_DEFAULT
	goto Route207_EventScript_SNCounterpart_Gift
Route207_EventScript_SNCounterpart_Lucas:
	msgbox Route207_EventScript_SNCounterpart_L1, MSGBOX_DEFAULT
Route207_EventScript_SNCounterpart_Gift:  @ test 221: you start with a Vs. Seeker, and Oak's Aide may have given you the Dowsing Machine
	checkitem ITEM_DOWSING_MACHINE
	goto_if_eq VAR_RESULT, TRUE, Route207_EventScript_SNCounterpart_Balls
	msgbox Route207_EventScript_SNCounterpart_WantDowser, MSGBOX_DEFAULT
	giveitem ITEM_DOWSING_MACHINE
	msgbox Route207_EventScript_SNCounterpart_AboutDowser, MSGBOX_DEFAULT
	goto Route207_EventScript_SNCounterpart_End
Route207_EventScript_SNCounterpart_Balls:
	msgbox Route207_EventScript_SNCounterpart_WantBalls, MSGBOX_DEFAULT
	giveitem ITEM_ULTRA_BALL, 5
	call Sinnoh_EventScript_BufferCounterpartName
	msgbox Route207_EventScript_SNCounterpart_AboutBalls, MSGBOX_DEFAULT
Route207_EventScript_SNCounterpart_End:
	setflag FLAG_SN_RECEIVED_VS_SEEKER
	closemessage
	sn_walkto LOCALID_R207_COUNTERPART, 21, 0, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_R207_COUNTERPART
	removeobject LOCALID_R207_COUNTERPART
	setflag FLAG_SN_HIDE_R207_COUNTERPART
	releaseall
	end
Route207_EventScript_SNCounterpart_D1:
	.string "{STR_VAR_1}: Hi, {PLAYER}! How’s your\n"
	.string "Pokédex coming along?\p"
	.string "Me? I’m somewhere between fantastic\n"
	.string "and, uh, hopeless...\p"
	.string "But this isn’t about me! I’ve got\n"
	.string "something nice for you.\p"
	.string "{PLAYER}, choose which hand you want.$"

Route207_EventScript_SNCounterpart_WantDowser:
	.string "{STR_VAR_1}: I see… You want the\n"
	.string "Dowsing Machine.\p"
	.string "I’m impressed, {PLAYER}. You know what’s\n"
	.string "important.$"

Route207_EventScript_SNCounterpart_AboutDowser:
	.string "{STR_VAR_1}: It will tell you if there is an\n"
	.string "item on the ground that you can’t see.\p"
	.string "I think there’s something here, even.\n"
	.string "You should try it out.\p"
	.string "OK, let’s keep working on our\n"
	.string "Pokédexes.\p"
	.string "Professor Rowan is counting on us!$"

Route207_EventScript_SNCounterpart_WantBalls:
	.string "{STR_VAR_1}: I see… You want the\n"
	.string "Ultra Balls.\p"
	.string "I’m impressed, {PLAYER}. You know what’s\n"
	.string "important.$"

Route207_EventScript_SNCounterpart_AboutBalls:
	.string "{STR_VAR_1}: Fill them up, OK?\p"
	.string "Let’s keep working on our Pokédexes.\n"
	.string "Professor Rowan is counting on us!$"

Route207_EventScript_SNCounterpart_L1:
	.string "{STR_VAR_1}: Hey, {PLAYER}! How’s your\n"
	.string "Pokédex coming along?\p"
	.string "Me? I’m always doing great! ...I wish...\p"
	.string "But that’s not important.\p"
	.string "Lately, I’ve been experimenting with a\n"
	.string "couple of neat tools.\p"
	.string "{PLAYER}, I’ll share with you. Choose a\n"
	.string "hand!$"

