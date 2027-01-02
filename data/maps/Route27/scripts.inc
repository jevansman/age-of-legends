Route27_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route27_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, Route27_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route27_OnFrame
	.byte 0

@ Age of Legends: RED and GOLD on the beach, and coming home from SHAMOUTI ISLAND
@ (data/scripts/age_of_legends_shamouti.inc). The first meeting is triggered from
@ FourRegions_GetPendingStoryScript.
Route27_OnTransition:
	call AoL_EventScript_R27Setup
	end

Route27_OnWarp:
	map_script_2 VAR_TEMP_1, 1, AoL_EventScript_R27HidePlayer
	.2byte 0

Route27_OnFrame:
	map_script_2 VAR_TEMP_1, 1, AoL_EventScript_R27Return
	.2byte 0

Route27_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_Route27_Text_FisherMessage, MSGBOX_DEFAULT
	release
	end

Route27_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_MEGAN, Johto_Route27_Text_CooltrainerfMeganSeen, Johto_Route27_Text_CooltrainerfMeganBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route27_EventScript_Trainer2_Rematch
	msgbox Johto_Route27_Text_CooltrainerfMeganAfter, MSGBOX_AUTOCLOSE
	end

Route27_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_MEGAN, Johto_Route27_Text_CooltrainerfMeganSeen, Johto_Route27_Text_CooltrainerfMeganBeaten
	msgbox Johto_Route27_Text_CooltrainerfMeganAfter, MSGBOX_AUTOCLOSE
	end

Route27_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_BRIAN, Johto_Route27_Text_CooltrainermBrianSeen, Johto_Route27_Text_CooltrainermBrianBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route27_EventScript_Trainer3_Rematch
	msgbox Johto_Route27_Text_CooltrainermBrianAfter, MSGBOX_AUTOCLOSE
	end

Route27_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_BRIAN, Johto_Route27_Text_CooltrainermBrianSeen, Johto_Route27_Text_CooltrainermBrianBeaten
	msgbox Johto_Route27_Text_CooltrainermBrianAfter, MSGBOX_AUTOCLOSE
	end

Route27_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_JOSE, Johto_Route27_Text_BirdKeeperJoseSeen, Johto_Route27_Text_BirdKeeperJoseBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route27_EventScript_Trainer4_Rematch
	msgbox Johto_Route27_Text_BirdKeeperJoseAfter, MSGBOX_AUTOCLOSE
	end

Route27_EventScript_Trainer4_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_JOSE, Johto_Route27_Text_BirdKeeperJoseSeen, Johto_Route27_Text_BirdKeeperJoseBeaten
	msgbox Johto_Route27_Text_BirdKeeperJoseAfter, MSGBOX_AUTOCLOSE
	end

Route27_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_BLAKE, Johto_Route27_Text_CooltrainermBlakeSeen, Johto_Route27_Text_CooltrainermBlakeBeaten, AoL_EventScript_TrainerGift_JOHTO_BLAKE
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route27_EventScript_Trainer5_Rematch
	msgbox Johto_Route27_Text_CooltrainermBlakeAfter, MSGBOX_AUTOCLOSE
	end

Route27_EventScript_Trainer5_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_BLAKE, Johto_Route27_Text_CooltrainermBlakeSeen, Johto_Route27_Text_CooltrainermBlakeBeaten
	msgbox Johto_Route27_Text_CooltrainermBlakeAfter, MSGBOX_AUTOCLOSE
	end

Route27_EventScript_Trainer6::
	trainerbattle_single TRAINER_JOHTO_GILBERT, Johto_Route27_Text_PsychicGilbertSeen, Johto_Route27_Text_PsychicGilbertBeaten, AoL_EventScript_TrainerGift_JOHTO_GILBERT
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route27_EventScript_Trainer6_Rematch
	msgbox Johto_Route27_Text_PsychicGilbertAfter, MSGBOX_AUTOCLOSE
	end

Route27_EventScript_Trainer6_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_GILBERT, Johto_Route27_Text_PsychicGilbertSeen, Johto_Route27_Text_PsychicGilbertBeaten
	msgbox Johto_Route27_Text_PsychicGilbertAfter, MSGBOX_AUTOCLOSE
	end

Route27_EventScript_Trainer7::
	trainerbattle_single TRAINER_JOHTO_REENA, Johto_Route27_Text_CooltrainerfReenaSeen, Johto_Route27_Text_CooltrainerfReenaBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route27_EventScript_Trainer7_Rematch
	msgbox Johto_Route27_Text_CooltrainerfReenaAfter, MSGBOX_AUTOCLOSE
	end

Route27_EventScript_Trainer7_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_REENA, Johto_Route27_Text_CooltrainerfReenaSeen, Johto_Route27_Text_CooltrainerfReenaBeaten
	msgbox Johto_Route27_Text_CooltrainerfReenaAfter, MSGBOX_AUTOCLOSE
	end

Route27_EventScript_Trainer8::
	trainerbattle_single TRAINER_JOHTO_SCOTT, Johto_Route27_Text_FisherScottSeen, Johto_Route27_Text_FisherScottBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route27_EventScript_Trainer8_Rematch
	msgbox Johto_Route27_Text_FisherScottAfter, MSGBOX_AUTOCLOSE
	end

Route27_EventScript_Trainer8_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_SCOTT, Johto_Route27_Text_FisherScottSeen, Johto_Route27_Text_FisherScottBeaten
	msgbox Johto_Route27_Text_FisherScottAfter, MSGBOX_AUTOCLOSE
	end

Route27_EventScript_Sign9::
	msgbox Johto_TohjoFalls_Text_Sign, MSGBOX_SIGN
	end

Route27_EventScript_Sign10::
	msgbox Johto_TohjoFalls_Text_Sign, MSGBOX_SIGN
	end

Johto_Route27_Text_FisherMessage:
	.string "Do you know what you just did?\p"
	.string "You've taken your first step into\n"
	.string "Johto.\p"
	.string "Check your PokéNav map and see.$"

Johto_Route27_Text_CooltrainerfMeganAfter:
	.string "I'm checking out pre- and post-\n"
	.string "evolution Pokémon.\p"
	.string "Evolution really does make\n"
	.string "Pokémon stronger.\p"
	.string "But evolved forms also learn\n"
	.string "moves later on.$"

Johto_Route27_Text_CooltrainerfMeganSeen:
	.string "It's rare to see anyone come here.\p"
	.string "Are you training on your own?$"

Johto_Route27_Text_CooltrainerfMeganBeaten:
	.string "Oh! You're really strong!$"

Johto_Route27_Text_CooltrainermBrianAfter:
	.string "A good Trainer can recognize other\n"
	.string "good Trainers.$"

Johto_Route27_Text_CooltrainermBrianSeen:
	.string "Hm? You're good, aren't you?$"

Johto_Route27_Text_CooltrainermBrianBeaten:
	.string "Just as I thought!$"

Johto_Route27_Text_BirdKeeperJoseAfter:
	.string "Bird Keepers like me mimic bird\n"
	.string "whistles to command Pokémon.$"

Johto_Route27_Text_BirdKeeperJoseSeen:
	.string "Tweet! Tweet! Tetweet!$"

Johto_Route27_Text_BirdKeeperJoseBeaten:
	.string "Tweet!$"

Johto_Route27_Text_CooltrainermBlakeAfter:
	.string "If you prevail on this harsh trek,\n"
	.string "the truth will be revealed!\p"
	.string "Heh, sorry, I just wanted to say\n"
	.string "something cool.$"

Johto_Route27_Text_CooltrainermBlakeSeen:
	.string "You look pretty strong.\n"
	.string "Let me battle you!$"

Johto_Route27_Text_CooltrainermBlakeBeaten:
	.string "Yow!$"

Johto_Route27_Text_PsychicGilbertAfter:
	.string "With your skills, you'll do well at\n"
	.string "the League.\p"
	.string "That's what my premonition says.$"

Johto_Route27_Text_PsychicGilbertSeen:
	.string "Don't say a thing!\p"
	.string "Let me guess what you're thinking.\p"
	.string "Mmmmmmm…\p"
	.string "I got it! You're on the Pokémon\n"
	.string "League challenge!$"

Johto_Route27_Text_PsychicGilbertBeaten:
	.string "You're too much!$"

Johto_Route27_Text_CooltrainerfReenaAfter:
	.string "You're just a kid, but you're not\n"
	.string "to be underestimated either.$"

Johto_Route27_Text_CooltrainerfReenaSeen:
	.string "You shouldn't underestimate the\n"
	.string "wild Pokémon in these parts.$"

Johto_Route27_Text_CooltrainerfReenaBeaten:
	.string "Oh! You're much too strong!$"

Johto_Route27_Text_FisherScottAfter:
	.string "Just like in fishing, it's all over\n"
	.string "in Pokémon if you give up.$"

Johto_Route27_Text_FisherScottSeen:
	.string "I'm feeling great today!\p"
	.string "I feel like I could boot even the\n"
	.string "League Champ!$"

Johto_Route27_Text_FisherScottBeaten:
	.string "No! Not in this battle!$"

Johto_TohjoFalls_Text_Sign:
	.string "Tohjo Falls\p"
	.string "The link between Kanto and Johto$"

