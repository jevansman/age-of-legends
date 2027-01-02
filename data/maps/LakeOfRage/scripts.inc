LakeOfRage_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LakeOfRage_OnTransition
	.byte 0

@ Age of Legends test 137: the second Suicune only appears in Gold's scene (AoL_EventScript_LakeGold)
LakeOfRage_OnTransition:
	setflag FLAG_AOL_HIDE_LAKE_SUICUNE
	call AoL_EventScript_LakeStorm  @ test 225
	call AoL_EventScript_CutLakeSetup   @ test 183: the war-start cutaway (Ho-Oh comes for Gold)
	end

LakeOfRage_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_LakeOfRage_Text_CooltrainerF, MSGBOX_DEFAULT
	release
	end

LakeOfRage_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_ANDRE, Johto_LakeOfRage_Text_FisherAndreSeen, Johto_LakeOfRage_Text_FisherAndreBeaten, AoL_EventScript_TrainerGift_JOHTO_ANDRE
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, LakeOfRage_EventScript_Trainer2_Rematch
	msgbox Johto_LakeOfRage_Text_FisherAndreAfter, MSGBOX_AUTOCLOSE
	end

LakeOfRage_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_ANDRE, Johto_LakeOfRage_Text_FisherAndreSeen, Johto_LakeOfRage_Text_FisherAndreBeaten
	msgbox Johto_LakeOfRage_Text_FisherAndreAfter, MSGBOX_AUTOCLOSE
	end

LakeOfRage_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_LakeOfRage_Text_Gramps, MSGBOX_DEFAULT
	release
	end

LakeOfRage_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_RAYMOND, Johto_LakeOfRage_Text_FisherRaymondSeen, Johto_LakeOfRage_Text_FisherRaymondBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, LakeOfRage_EventScript_Trainer4_Rematch
	msgbox Johto_LakeOfRage_Text_FisherRaymondAfter, MSGBOX_AUTOCLOSE
	end

LakeOfRage_EventScript_Trainer4_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_RAYMOND, Johto_LakeOfRage_Text_FisherRaymondSeen, Johto_LakeOfRage_Text_FisherRaymondBeaten
	msgbox Johto_LakeOfRage_Text_FisherRaymondAfter, MSGBOX_AUTOCLOSE
	end

LakeOfRage_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_AARON, Johto_LakeOfRage_Text_CooltrainermAaronSeen, Johto_LakeOfRage_Text_CooltrainermAaronBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, LakeOfRage_EventScript_Trainer5_Rematch
	msgbox Johto_LakeOfRage_Text_CooltrainermAaronAfter, MSGBOX_AUTOCLOSE
	end

LakeOfRage_EventScript_Trainer5_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_AARON, Johto_LakeOfRage_Text_CooltrainermAaronSeen, Johto_LakeOfRage_Text_CooltrainermAaronBeaten
	msgbox Johto_LakeOfRage_Text_CooltrainermAaronAfter, MSGBOX_AUTOCLOSE
	end

LakeOfRage_EventScript_Chat6::
	lock
	faceplayer
	msgbox Johto_LakeOfRage_Text_SuperNerd, MSGBOX_DEFAULT
	release
	end

LakeOfRage_EventScript_Sign7::
	msgbox Johto_LakeOfRage_Text_Sign, MSGBOX_SIGN
	end

LakeOfRage_EventScript_Sign8::
	msgbox Johto_LakeOfRage_Text_FishingGuruSign, MSGBOX_SIGN
	end

@ Age of Legends test 108: GOLD caught the red GYARADOS years ago (it's on his team);
@ its offspring are why this lake's MAGIKARP and GYARADOS are so often red.
Johto_LakeOfRage_Text_CooltrainerF:
	.string "Gold caught the famous red\n"
	.string "Gyarados here years ago.\p"
	.string "But its offspring still reside in\n"
	.string "this Lake. Keep your eyes open!$"

Johto_LakeOfRage_Text_FisherAndreAfter:
	.string "I won't lose as an angler! I catch\n"
	.string "Pokémon all day.$"

Johto_LakeOfRage_Text_FisherAndreSeen:
	.string "Let me battle with the Pokémon I\n"
	.string "just caught!$"

Johto_LakeOfRage_Text_FisherAndreBeaten:
	.string "I might be an expert angler, but\n"
	.string "I stink as a Pokémon Trainer…$"

Johto_LakeOfRage_Text_Gramps:
	.string "The Gyarados are angry!\p"
	.string "It's a bad omen!$"

Johto_LakeOfRage_Text_FisherRaymondAfter:
	.string "Why can't I catch any good\n"
	.string "Pokémon?$"

Johto_LakeOfRage_Text_FisherRaymondSeen:
	.string "No matter what I do, all I catch\n"
	.string "are the same Pokémon…$"

Johto_LakeOfRage_Text_FisherRaymondBeaten:
	.string "My line's all tangled up…$"

Johto_LakeOfRage_Text_CooltrainermAaronAfter:
	.string "Pokémon and their Trainer become\n"
	.string "powerful through constant battling.$"

Johto_LakeOfRage_Text_CooltrainermAaronSeen:
	.string "If a Trainer spots another Trainer,\n"
	.string "he has to make a challenge.\p"
	.string "That is our destiny.$"

Johto_LakeOfRage_Text_CooltrainermAaronBeaten:
	.string "Whew… Good battle.$"

Johto_LakeOfRage_Text_SuperNerd:
	.string "I heard this lake was made by\n"
	.string "rampaging Gyarados.\p"
	.string "I wonder if there is any\n"
	.string "connection to their mass outbreak\l"
	.string "now?$"

Johto_LakeOfRage_Text_Sign:
	.string "Lake of Rage, also known as Gyarados\n"
	.string "Lake.$"

Johto_LakeOfRage_Text_FishingGuruSign:
	.string "Fishing Guru's House$"

