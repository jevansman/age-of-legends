Route35_MapScripts::
	.byte 0

Route35_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_KIM, Johto_Route35_Text_PicnickerKimSeen, Johto_Route35_Text_PicnickerKimBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route35_EventScript_Trainer1_Rematch
	msgbox Johto_Route35_Text_PicnickerKimAfter, MSGBOX_AUTOCLOSE
	end

Route35_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_KIM, Johto_Route35_Text_PicnickerKimSeen, Johto_Route35_Text_PicnickerKimBeaten
	msgbox Johto_Route35_Text_PicnickerKimAfter, MSGBOX_AUTOCLOSE
	end

Route35_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_BRYAN, Johto_Route35_Text_BirdKeeperBryanSeen, Johto_Route35_Text_BirdKeeperBryanBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route35_EventScript_Trainer2_Rematch
	msgbox Johto_Route35_Text_BirdKeeperBryanAfter, MSGBOX_AUTOCLOSE
	end

Route35_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_BRYAN, Johto_Route35_Text_BirdKeeperBryanSeen, Johto_Route35_Text_BirdKeeperBryanBeaten
	msgbox Johto_Route35_Text_BirdKeeperBryanAfter, MSGBOX_AUTOCLOSE
	end

Route35_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_BROOKE, Johto_Route35_Text_PicnickerBrookeSeen, Johto_Route35_Text_PicnickerBrookeBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route35_EventScript_Trainer3_Rematch
	msgbox Johto_Route35_Text_PicnickerBrookeAfter, MSGBOX_AUTOCLOSE
	end

Route35_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_BROOKE, Johto_Route35_Text_PicnickerBrookeSeen, Johto_Route35_Text_PicnickerBrookeBeaten
	msgbox Johto_Route35_Text_PicnickerBrookeAfter, MSGBOX_AUTOCLOSE
	end

Route35_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_ELLIOT, Johto_Route35_Text_CamperElliotSeen, Johto_Route35_Text_CamperElliotBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route35_EventScript_Trainer4_Rematch
	msgbox Johto_Route35_Text_CamperElliotAfter, MSGBOX_AUTOCLOSE
	end

Route35_EventScript_Trainer4_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_ELLIOT, Johto_Route35_Text_CamperElliotSeen, Johto_Route35_Text_CamperElliotBeaten
	msgbox Johto_Route35_Text_CamperElliotAfter, MSGBOX_AUTOCLOSE
	end

Route35_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_IVAN, Johto_Route35_Text_CamperIvanSeen, Johto_Route35_Text_CamperIvanBeaten, AoL_EventScript_TrainerGift_JOHTO_IVAN
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route35_EventScript_Trainer5_Rematch
	msgbox Johto_Route35_Text_CamperIvanAfter, MSGBOX_AUTOCLOSE
	end

Route35_EventScript_Trainer5_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_IVAN, Johto_Route35_Text_CamperIvanSeen, Johto_Route35_Text_CamperIvanBeaten
	msgbox Johto_Route35_Text_CamperIvanAfter, MSGBOX_AUTOCLOSE
	end

Route35_EventScript_Trainer6::
	trainerbattle_single TRAINER_JOHTO_WALT, Johto_Route35_Text_FirebreatherWaltSeen, Johto_Route35_Text_FirebreatherWaltBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route35_EventScript_Trainer6_Rematch
	msgbox Johto_Route35_Text_FirebreatherWaltAfter, MSGBOX_AUTOCLOSE
	end

Route35_EventScript_Trainer6_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_WALT, Johto_Route35_Text_FirebreatherWaltSeen, Johto_Route35_Text_FirebreatherWaltBeaten
	msgbox Johto_Route35_Text_FirebreatherWaltAfter, MSGBOX_AUTOCLOSE
	end

Route35_EventScript_Trainer7::
	trainerbattle_single TRAINER_JOHTO_IRWIN, Johto_Route35_Text_JugglerIrwinSeen, Johto_Route35_Text_JugglerIrwinBeaten, AoL_EventScript_TrainerGift_JOHTO_IRWIN
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route35_EventScript_Trainer7_Rematch
	msgbox Johto_Route35_Text_JugglerIrwinAfter, MSGBOX_AUTOCLOSE
	end

Route35_EventScript_Trainer7_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_IRWIN, Johto_Route35_Text_JugglerIrwinSeen, Johto_Route35_Text_JugglerIrwinBeaten
	msgbox Johto_Route35_Text_JugglerIrwinAfter, MSGBOX_AUTOCLOSE
	end

Route35_EventScript_Trainer8::
	trainerbattle_single TRAINER_JOHTO_DIRK, Johto_Route35_Text_OfficerDirkSeen, Johto_Route35_Text_OfficerDirkBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route35_EventScript_Trainer8_Rematch
	msgbox Johto_Route35_Text_OfficerDirkAfter, MSGBOX_AUTOCLOSE
	end

Route35_EventScript_Trainer8_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_DIRK, Johto_Route35_Text_OfficerDirkSeen, Johto_Route35_Text_OfficerDirkBeaten
	msgbox Johto_Route35_Text_OfficerDirkAfter, MSGBOX_AUTOCLOSE
	end

Route35_EventScript_Trainer9::
	trainerbattle_single TRAINER_JOHTO_ARNIE, Johto_Route35_Text_BugCatcherArnieSeen, Johto_Route35_Text_BugCatcherArnieBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route35_EventScript_Trainer9_Rematch
	msgbox Johto_Route35_Text_BugCatcherArnieAfter, MSGBOX_AUTOCLOSE
	end

Route35_EventScript_Trainer9_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_ARNIE, Johto_Route35_Text_BugCatcherArnieSeen, Johto_Route35_Text_BugCatcherArnieBeaten
	msgbox Johto_Route35_Text_BugCatcherArnieAfter, MSGBOX_AUTOCLOSE
	end

Route35_EventScript_Sign10::
	msgbox Johto_Route35_Text_Sign2, MSGBOX_SIGN
	end

Route35_EventScript_Sign11::
	msgbox Johto_Route35_Text_Sign, MSGBOX_SIGN
	end

Johto_Route35_Text_PicnickerKimAfter:
	.string "The Gym Badges are pretty. I collect\n"
	.string "them.$"

Johto_Route35_Text_PicnickerKimSeen:
	.string "Are you going to the Gym? Me too!$"

Johto_Route35_Text_PicnickerKimBeaten:
	.string "Oh. I couldn't win…$"

Johto_Route35_Text_BirdKeeperBryanAfter:
	.string "Some Pokémon flee right away.\p"
	.string "Try catching them with a Fast Ball!$"

Johto_Route35_Text_BirdKeeperBryanSeen:
	.string "What kinds of Balls do you use?$"

Johto_Route35_Text_BirdKeeperBryanBeaten:
	.string "Yikes! Not fast enough!$"

Johto_Route35_Text_PicnickerBrookeAfter:
	.string "I can count on my Pokémon more than\n"
	.string "my boyfriend.$"

Johto_Route35_Text_PicnickerBrookeSeen:
	.string "My boyfriend's weak, so I can't rely\n"
	.string "on him.$"

Johto_Route35_Text_PicnickerBrookeBeaten:
	.string "Oh, my! You're so strong!$"

Johto_Route35_Text_CamperElliotAfter:
	.string "I was humiliated in front of my\n"
	.string "girlfriend…$"

Johto_Route35_Text_CamperElliotSeen:
	.string "I'm gonna show my girlfriend I'm\n"
	.string "hot stuff!$"

Johto_Route35_Text_CamperElliotBeaten:
	.string "I wish you would have lost for me…$"

Johto_Route35_Text_CamperIvanAfter:
	.string "Music on the radio changes the\n"
	.string "moods of wild Pokémon.$"

Johto_Route35_Text_CamperIvanSeen:
	.string "I've been getting Pokémon data off\n"
	.string "my radio. I think I'm good.$"

Johto_Route35_Text_CamperIvanBeaten:
	.string "I give!$"

Johto_Route35_Text_FirebreatherWaltAfter:
	.string "The Pokémon March on the radio\n"
	.string "lures wild Pokémon.$"

Johto_Route35_Text_FirebreatherWaltSeen:
	.string "I'm practicing my fire breathing.$"

Johto_Route35_Text_FirebreatherWaltBeaten:
	.string "Ow! I scorched the tip of my nose!$"

Johto_Route35_Text_JugglerIrwinAfter:
	.string "I was going to dazzle you with my\n"
	.string "prize Pokémon.\p"
	.string "But your prowess electrified me!$"

Johto_Route35_Text_JugglerIrwinSeen:
	.string "Behold my graceful Ball dexterity!$"

Johto_Route35_Text_JugglerIrwinBeaten:
	.string "Whew! That was a jolt!$"

Johto_Route35_Text_OfficerDirkAfter:
	.string "You know, night time is fun in its\n"
	.string "own ways.\p"
	.string "But don't overdo it, OK?$"

Johto_Route35_Text_OfficerDirkSeen:
	.string "Danger lurks in the night!$"

Johto_Route35_Text_OfficerDirkBeaten:
	.string "Whoops!$"

Johto_Route35_Text_BugCatcherArnieAfter:
	.string "My Venonat won me the Bug-Catching\n"
	.string "Contest at the National Park.$"

Johto_Route35_Text_BugCatcherArnieSeen:
	.string "I'll go anywhere if Bug-type Pokémon\n"
	.string "appear there.$"

Johto_Route35_Text_BugCatcherArnieBeaten:
	.string "Huh? I shouldn't have lost that…$"

Johto_Route35_Text_Sign2:
	.string "National Park Gate$"

Johto_Route35_Text_Sign:
	.string "Route 35$"

