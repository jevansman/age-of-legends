DragonsDen_Cavern_MapScripts::
	.byte 0

DragonsDen_Cavern_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_DARIN, Johto_DragonsDen_Cavern_Text_CooltrainermDarinSeen, Johto_DragonsDen_Cavern_Text_CooltrainermDarinBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, DragonsDen_Cavern_EventScript_Trainer1_Rematch
	msgbox Johto_DragonsDen_Cavern_Text_CooltrainermDarinAfter, MSGBOX_AUTOCLOSE
	end

DragonsDen_Cavern_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_DARIN, Johto_DragonsDen_Cavern_Text_CooltrainermDarinSeen, Johto_DragonsDen_Cavern_Text_CooltrainermDarinBeaten
	msgbox Johto_DragonsDen_Cavern_Text_CooltrainermDarinAfter, MSGBOX_AUTOCLOSE
	end

DragonsDen_Cavern_EventScript_Trainer2::
	trainerbattle_double TRAINER_JOHTO_LEA_AND_PIA, Johto_DragonsDen_Cavern_Text_TwinsLeaandPia2Seen, Johto_DragonsDen_Cavern_Text_TwinsLeaandPia2Beaten, Johto_Route104_Text_GinaNotEnoughMons
	msgbox Johto_DragonsDen_Cavern_Text_TwinsLeaandPia2After, MSGBOX_AUTOCLOSE
	end

DragonsDen_Cavern_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_CARA, Johto_DragonsDen_Cavern_Text_CooltrainerfCaraSeen, Johto_DragonsDen_Cavern_Text_CooltrainerfCaraBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, DragonsDen_Cavern_EventScript_Trainer3_Rematch
	msgbox Johto_DragonsDen_Cavern_Text_CooltrainerfCaraAfter, MSGBOX_AUTOCLOSE
	end

DragonsDen_Cavern_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_CARA, Johto_DragonsDen_Cavern_Text_CooltrainerfCaraSeen, Johto_DragonsDen_Cavern_Text_CooltrainerfCaraBeaten
	msgbox Johto_DragonsDen_Cavern_Text_CooltrainerfCaraAfter, MSGBOX_AUTOCLOSE
	end

Johto_DragonsDen_Cavern_Text_CooltrainermDarinAfter:
	.string "The Shrine ahead is home to the\n"
	.string "Master of our dragon-user clan.\p"
	.string "You're not allowed to just go in!$"

Johto_DragonsDen_Cavern_Text_CooltrainermDarinSeen:
	.string "You! How dare you enter\n"
	.string "uninvited!$"

Johto_DragonsDen_Cavern_Text_CooltrainermDarinBeaten:
	.string "S-strong!$"

Johto_DragonsDen_Cavern_Text_TwinsLeaandPia2After:
	.string "We'll tell on you.\p"
	.string "Master will be angry with you.$"

Johto_DragonsDen_Cavern_Text_TwinsLeaandPia2Seen:
	.string "Who are you?$"

Johto_DragonsDen_Cavern_Text_TwinsLeaandPia2Beaten:
	.string "Meanie.$"

Johto_DragonsDen_Cavern_Text_CooltrainerfCaraAfter:
	.string "Soon I'm going to get permission\n"
	.string "from our Master to use dragons.\p"
	.string "When I do, I'm going to become an\n"
	.string "admirable dragon Trainer and gain\l"
	.string "our Master's approval.$"

Johto_DragonsDen_Cavern_Text_CooltrainerfCaraSeen:
	.string "You shouldn't be in here!$"

Johto_DragonsDen_Cavern_Text_CooltrainerfCaraBeaten:
	.string "Oh yikes, I lost!$"

