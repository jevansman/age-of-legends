Route45_MapScripts::
	.byte 0

Route45_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_ERIK, Johto_Route45_Text_HikerErikSeen, Johto_Route45_Text_HikerErikBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route45_EventScript_Trainer1_Rematch
	msgbox Johto_Route45_Text_HikerErikAfter, MSGBOX_AUTOCLOSE
	end

Route45_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_ERIK, Johto_Route45_Text_HikerErikSeen, Johto_Route45_Text_HikerErikBeaten
	msgbox Johto_Route45_Text_HikerErikAfter, MSGBOX_AUTOCLOSE
	end

Route45_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_RYAN, Johto_Route45_Text_CooltrainermRyanSeen, Johto_Route45_Text_CooltrainermRyanBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route45_EventScript_Trainer2_Rematch
	msgbox Johto_Route45_Text_CooltrainermRyanAfter, MSGBOX_AUTOCLOSE
	end

Route45_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_RYAN, Johto_Route45_Text_CooltrainermRyanSeen, Johto_Route45_Text_CooltrainermRyanBeaten
	msgbox Johto_Route45_Text_CooltrainermRyanAfter, MSGBOX_AUTOCLOSE
	end

Route45_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_MICHAEL, Johto_Route45_Text_HikerMichaelSeen, Johto_Route45_Text_HikerMichaelBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route45_EventScript_Trainer3_Rematch
	msgbox Johto_Route45_Text_HikerMichaelAfter, MSGBOX_AUTOCLOSE
	end

Route45_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_MICHAEL, Johto_Route45_Text_HikerMichaelSeen, Johto_Route45_Text_HikerMichaelBeaten
	msgbox Johto_Route45_Text_HikerMichaelAfter, MSGBOX_AUTOCLOSE
	end

Route45_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_KELLY, Johto_Route45_Text_CooltrainerfKellySeen, Johto_Route45_Text_CooltrainerfKellyBeaten, AoL_EventScript_TrainerGift_JOHTO_KELLY
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route45_EventScript_Trainer4_Rematch
	msgbox Johto_Route45_Text_CooltrainerfKellyAfter, MSGBOX_AUTOCLOSE
	end

Route45_EventScript_Trainer4_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_KELLY, Johto_Route45_Text_CooltrainerfKellySeen, Johto_Route45_Text_CooltrainerfKellyBeaten
	msgbox Johto_Route45_Text_CooltrainerfKellyAfter, MSGBOX_AUTOCLOSE
	end

Route45_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_KENJI, Johto_Route45_Text_BlackbeltKenjiSeen, Johto_Route45_Text_BlackbeltKenjiBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route45_EventScript_Trainer5_Rematch
	msgbox Johto_Route45_Text_BlackbeltKenjiAfter, MSGBOX_AUTOCLOSE
	end

Route45_EventScript_Trainer5_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_KENJI, Johto_Route45_Text_BlackbeltKenjiSeen, Johto_Route45_Text_BlackbeltKenjiBeaten
	msgbox Johto_Route45_Text_BlackbeltKenjiAfter, MSGBOX_AUTOCLOSE
	end

Route45_EventScript_Trainer6::
	trainerbattle_single TRAINER_JOHTO_TIMOTHY, Johto_Route45_Text_HikerTimothySeen, Johto_Route45_Text_HikerTimothyBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route45_EventScript_Trainer6_Rematch
	msgbox Johto_Route45_Text_HikerTimothyAfter, MSGBOX_AUTOCLOSE
	end

Route45_EventScript_Trainer6_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_TIMOTHY, Johto_Route45_Text_HikerTimothySeen, Johto_Route45_Text_HikerTimothyBeaten
	msgbox Johto_Route45_Text_HikerTimothyAfter, MSGBOX_AUTOCLOSE
	end

Route45_EventScript_Trainer7::
	trainerbattle_single TRAINER_JOHTO_PARRY, Johto_Route45_Text_HikerParrySeen, Johto_Route45_Text_HikerParryBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route45_EventScript_Trainer7_Rematch
	msgbox Johto_Route45_Text_HikerParryAfter, MSGBOX_AUTOCLOSE
	end

Route45_EventScript_Trainer7_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_PARRY, Johto_Route45_Text_HikerParrySeen, Johto_Route45_Text_HikerParryBeaten
	msgbox Johto_Route45_Text_HikerParryAfter, MSGBOX_AUTOCLOSE
	end

Route45_EventScript_Trainer8::
	trainerbattle_single TRAINER_JOHTO_QUENTIN, Johto_Route45_Text_CamperQuentinSeen, Johto_Route45_Text_CamperQuentinBeaten, AoL_EventScript_TrainerGift_JOHTO_QUENTIN
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route45_EventScript_Trainer8_Rematch
	msgbox Johto_Route45_Text_CamperQuentinAfter, MSGBOX_AUTOCLOSE
	end

Route45_EventScript_Trainer8_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_QUENTIN, Johto_Route45_Text_CamperQuentinSeen, Johto_Route45_Text_CamperQuentinBeaten
	msgbox Johto_Route45_Text_CamperQuentinAfter, MSGBOX_AUTOCLOSE
	end

Route45_EventScript_Sign9::
	msgbox Johto_Route45_Text_Sign, MSGBOX_SIGN
	end

Johto_Route45_Text_HikerErikAfter:
	.string "I'll head back to Blackthorn's\n"
	.string "Ice Path and train some more.$"

Johto_Route45_Text_HikerErikSeen:
	.string "Be prepared for anything!\p"
	.string "Let me see if your Pokémon have\n"
	.string "been raised properly!$"

Johto_Route45_Text_HikerErikBeaten:
	.string "Oh, I lost that!$"

Johto_Route45_Text_CooltrainermRyanAfter:
	.string "I see you're raising your Pokémon\n"
	.string "with care.\p"
	.string "The bond you build will save you\n"
	.string "in tough situations.$"

Johto_Route45_Text_CooltrainermRyanSeen:
	.string "What are your thoughts on\n"
	.string "raising Pokémon?$"

Johto_Route45_Text_CooltrainermRyanBeaten:
	.string "You've won my respect.$"

Johto_Route45_Text_HikerMichaelAfter:
	.string "Boy, do I love HP Up! Mmmm, yum!\p"
	.string "I keep drinking my Pokémon's!\p"
	.string "I can't help it!$"

Johto_Route45_Text_HikerMichaelSeen:
	.string "Yo! You're spunky! But you know\n"
	.string "what?\p"
	.string "When it comes to sheer\n"
	.string "spunkiness, I'm the man!$"

Johto_Route45_Text_HikerMichaelBeaten:
	.string "My Pokémon weren't spunky enough!$"

Johto_Route45_Text_CooltrainerfKellyAfter:
	.string "I'm not in favor of overly\n"
	.string "powerful moves.\p"
	.string "I want to win, but I also don't\n"
	.string "want to harm Pokémon.$"

Johto_Route45_Text_CooltrainerfKellySeen:
	.string "What is your battle strategy?\p"
	.string "It is foolish to use strong moves\n"
	.string "indiscriminately.$"

Johto_Route45_Text_CooltrainerfKellyBeaten:
	.string "Fine. I lost.$"

Johto_Route45_Text_BlackbeltKenjiAfter:
	.string "This calls for extreme measures.\p"
	.string "I must take to the hills and train\n"
	.string "in solitude.$"

Johto_Route45_Text_BlackbeltKenjiSeen:
	.string "I was training here alone.\p"
	.string "Behold the fruits of my labor!$"

Johto_Route45_Text_BlackbeltKenjiBeaten:
	.string "Waaaargh!$"

Johto_Route45_Text_HikerTimothyAfter:
	.string "The best thing to ever happen to\n"
	.string "me was discovering Pokémon.$"

Johto_Route45_Text_HikerTimothySeen:
	.string "Why do I climb mountains?\p"
	.string "Because they're there.\p"
	.string "Why do I train Pokémon?\p"
	.string "Because they're there!$"

Johto_Route45_Text_HikerTimothyBeaten:
	.string "Losses… They're there too!$"

Johto_Route45_Text_HikerParryAfter:
	.string "I'm not much good at thinking,\n"
	.string "see?\p"
	.string "So, I just plow ahead with power!$"

Johto_Route45_Text_HikerParrySeen:
	.string "My Pokémon are power packed!$"

Johto_Route45_Text_HikerParryBeaten:
	.string "Wahahah! I'm the big loser!$"

Johto_Route45_Text_CamperQuentinAfter:
	.string "I never, ever lose on this route, but…$"

Johto_Route45_Text_CamperQuentinSeen:
	.string "I'm really, really tough!$"

Johto_Route45_Text_CamperQuentinBeaten:
	.string "I was so sure I'd win…$"

Johto_Route45_Text_Sign:
	.string "Route 45\n"
	.string "Mountain Rd. Ahead$"

