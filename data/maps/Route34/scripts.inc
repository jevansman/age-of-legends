Route34_MapScripts::
	.byte 0

Route34_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_SAMUEL, Johto_Route34_Text_YoungsterSamuel_Seen, Johto_Route34_Text_YoungsterSamuel_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route34_EventScript_Trainer1_Rematch
	msgbox Johto_Route34_Text_YoungsterSamuel_After, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_SAMUEL, Johto_Route34_Text_YoungsterSamuel_Seen, Johto_Route34_Text_YoungsterSamuel_Beaten
	msgbox Johto_Route34_Text_YoungsterSamuel_After, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_BRANDON, Johto_Route34_Text_PokefanBrandon_Seen, Johto_Route34_Text_PokefanBrandon_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route34_EventScript_Trainer2_Rematch
	msgbox Johto_Route34_Text_PokefanBrandon_After, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_BRANDON, Johto_Route34_Text_PokefanBrandon_Seen, Johto_Route34_Text_PokefanBrandon_Beaten
	msgbox Johto_Route34_Text_PokefanBrandon_After, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_TODD, Johto_Route34_Text_CamperTodd_Seen, Johto_Route34_Text_CamperTodd_Beaten, AoL_EventScript_TrainerGift_JOHTO_TODD
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route34_EventScript_Trainer3_Rematch
	msgbox Johto_Route34_Text_CamperTodd_After, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_TODD, Johto_Route34_Text_CamperTodd_Seen, Johto_Route34_Text_CamperTodd_Beaten
	msgbox Johto_Route34_Text_CamperTodd_After, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_IAN, Johto_Route34_Text_YoungsterIan_Seen, Johto_Route34_Text_YoungsterIan_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route34_EventScript_Trainer4_Rematch
	msgbox Johto_Route34_Text_YoungsterIan_After, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_Trainer4_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_IAN, Johto_Route34_Text_YoungsterIan_Seen, Johto_Route34_Text_YoungsterIan_Beaten
	msgbox Johto_Route34_Text_YoungsterIan_After, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_JENN, Johto_Route34_Text_CooltrainerJenn_Seen, Johto_Route34_Text_CooltrainerJenn_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route34_EventScript_Trainer5_Rematch
	msgbox Johto_Route34_Text_CooltrainerJenn_After2, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_Trainer5_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_JENN, Johto_Route34_Text_CooltrainerJenn_Seen, Johto_Route34_Text_CooltrainerJenn_Beaten
	msgbox Johto_Route34_Text_CooltrainerJenn_After2, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_Trainer6::
	trainerbattle_single TRAINER_JOHTO_IRENE, Johto_Route34_Text_CooltrainerIrene_Seen, Johto_Route34_Text_CooltrainerIrene_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route34_EventScript_Trainer6_Rematch
	msgbox Johto_Route34_Text_CooltrainerIrene_After2, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_Trainer6_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_IRENE, Johto_Route34_Text_CooltrainerIrene_Seen, Johto_Route34_Text_CooltrainerIrene_Beaten
	msgbox Johto_Route34_Text_CooltrainerIrene_After2, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_Trainer7::
	trainerbattle_single TRAINER_JOHTO_KATE, Johto_Route34_Text_CooltrainerKate_Seen, Johto_Route34_Text_CooltrainerKate_Beaten, AoL_EventScript_TrainerGift_JOHTO_KATE
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route34_EventScript_Trainer7_Rematch
	msgbox Johto_Route34_Text_CooltrainerKate_After, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_Trainer7_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_KATE, Johto_Route34_Text_CooltrainerKate_Seen, Johto_Route34_Text_CooltrainerKate_Beaten
	msgbox Johto_Route34_Text_CooltrainerKate_After, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_Trainer8::
	trainerbattle_single TRAINER_JOHTO_KEITH, Johto_Route34_Text_OfficerKeith_Seen, Johto_Route34_Text_OfficerKeith_Win
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route34_EventScript_Trainer8_Rematch
	msgbox Johto_Route34_Text_OfficerKeith_After, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_Trainer8_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_KEITH, Johto_Route34_Text_OfficerKeith_Seen, Johto_Route34_Text_OfficerKeith_Win
	msgbox Johto_Route34_Text_OfficerKeith_After, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_Trainer9::
	trainerbattle_single TRAINER_JOHTO_GINA, Johto_Route34_Text_PicnickerGina_Seen, Johto_Route34_Text_PicnickerGina_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route34_EventScript_Trainer9_Rematch
	msgbox Johto_Route34_Text_PicnickerGina_After, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_Trainer9_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_GINA, Johto_Route34_Text_PicnickerGina_Seen, Johto_Route34_Text_PicnickerGina_Beaten
	msgbox Johto_Route34_Text_PicnickerGina_After, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_Sign10::
	msgbox Johto_Route34_Text_TrainerTips, MSGBOX_SIGN
	end

Route34_EventScript_Sign11::
	msgbox Johto_Route34_Text_Sign_DayCare, MSGBOX_SIGN
	end

Route34_EventScript_Sign12::
	msgbox Johto_Route34_Text_Sign_Route34, MSGBOX_SIGN
	end

Route34_EventScript_Sign13::
	msgbox Johto_Route7_Text_LockedDoor, MSGBOX_SIGN
	end

Johto_Route34_Text_YoungsterSamuel_After:
	.string "I'm going to train even harder.\p"
	.string "After all, I'm trying to become\n"
	.string "a Gym Leader.$"

Johto_Route34_Text_YoungsterSamuel_Seen:
	.string "Hey! I'm looking for Mankey!$"

Johto_Route34_Text_YoungsterSamuel_Beaten:
	.string "Beaten by a passing stranger!$"

Johto_Route34_Text_PokefanBrandon_After:
	.string "My Pokémon came back with new moves.\p"
	.string "That confounded me to no end!$"

Johto_Route34_Text_PokefanBrandon_Seen:
	.string "I just got my Pokémon back from\n"
	.string "Day-Care.\p"
	.string "Let's see how much stronger it got!$"

Johto_Route34_Text_PokefanBrandon_Beaten:
	.string "Why does it end this way?$"

Johto_Route34_Text_CamperTodd_After:
	.string "Maybe I should take one to Day-Care,\n"
	.string "or maybe use some items…$"

Johto_Route34_Text_CamperTodd_Seen:
	.string "I'm confident in my ability to\n"
	.string "raise Pokémon.\p"
	.string "Want to see?$"

Johto_Route34_Text_CamperTodd_Beaten:
	.string "Did I screw up my training?$"

Johto_Route34_Text_YoungsterIan_After:
	.string "I'm trying hard so I can be the\n"
	.string "star in my class.$"

Johto_Route34_Text_YoungsterIan_Seen:
	.string "I'm the best in my class at\n"
	.string "Pokémon.$"

Johto_Route34_Text_YoungsterIan_Beaten:
	.string "No! There are better Trainers…$"

Johto_Route34_Text_CooltrainerJenn_After2:
	.string "Jenn: Sunlight makes your body\n"
	.string "stronger.$"

Johto_Route34_Text_CooltrainerJenn_Seen:
	.string "Jenn: What the...?\n"
	.string "What are you doing?$"

Johto_Route34_Text_CooltrainerJenn_Beaten:
	.string "Jenn: So sorry, Irene! Dear Sis!$"

Johto_Route34_Text_CooltrainerIrene_After2:
	.string "Irene: Isn't this beach great?\p"
	.string "It's our secret little getaway!$"

Johto_Route34_Text_CooltrainerIrene_Seen:
	.string "Irene: Who are you?!$"

Johto_Route34_Text_CooltrainerIrene_Beaten:
	.string "Irene: Ohhh! You're too strong!$"

Johto_Route34_Text_CooltrainerKate_After:
	.string "Kate: I'm sorry we jumped you.\p"
	.string "We never expected anyone to find\n"
	.string "us here. You sure startled us.$"

Johto_Route34_Text_CooltrainerKate_Seen:
	.string "Kate: I must pay you back for\n"
	.string "taking care of my sisters!$"

Johto_Route34_Text_CooltrainerKate_Beaten:
	.string "Kate: No! I can't believe I lost.$"

Johto_Route34_Text_OfficerKeith_After:
	.string "Yep, nothing wrong today.\p"
	.string "Be good and stay out of trouble.$"

Johto_Route34_Text_OfficerKeith_Seen:
	.string "Who goes there?\n"
	.string "What are you up to?$"

Johto_Route34_Text_OfficerKeith_Win:
	.string "You're a tough little kid.$"

Johto_Route34_Text_PicnickerGina_After:
	.string "You're too strong to be a\n"
	.string "practice partner.$"

Johto_Route34_Text_PicnickerGina_Seen:
	.string "Are you a Trainer?\p"
	.string "Let's have a practice battle.$"

Johto_Route34_Text_PicnickerGina_Beaten:
	.string "Oh, no! I just can't win…$"

Johto_Route34_Text_TrainerTips:
	.string "Trainer Tips\p"
	.string "Berry trees grow new Berries\n"
	.string "several times a day.\p"
	.string "Note which trees bear which\n"
	.string "Berries.$"

Johto_Route34_Text_Sign_DayCare:
	.string "Day-Care\p"
	.string "Let us raise your Pokémon for you!$"

Johto_Route34_Text_Sign_Route34:
	.string "Route 34\n"
	.string "Goldenrod City - Azalea Town\p"
	.string "Ilex Forest Somewhere Between$"

Johto_Route7_Text_LockedDoor:
	.string "It's locked…$"

