Route39_MapScripts::
	.byte 0

Route39_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_NORMAN, Johto_Route39_Text_PsychicNormanSeen, Johto_Route39_Text_PsychicNormanBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route39_EventScript_Trainer1_Rematch
	msgbox Johto_Route39_Text_PsychicNormanAfter, MSGBOX_AUTOCLOSE
	end

Route39_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_NORMAN, Johto_Route39_Text_PsychicNormanSeen, Johto_Route39_Text_PsychicNormanBeaten
	msgbox Johto_Route39_Text_PsychicNormanAfter, MSGBOX_AUTOCLOSE
	end

Route39_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_RUTH, Johto_Route39_Text_PokefanFRuthSeen, Johto_Route39_Text_PokefanFRuthBeaten, AoL_EventScript_TrainerGift_JOHTO_RUTH
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route39_EventScript_Trainer2_Rematch
	msgbox Johto_Route39_Text_PokefanFRuthAfter, MSGBOX_AUTOCLOSE
	end

Route39_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_RUTH, Johto_Route39_Text_PokefanFRuthSeen, Johto_Route39_Text_PokefanFRuthBeaten
	msgbox Johto_Route39_Text_PokefanFRuthAfter, MSGBOX_AUTOCLOSE
	end

Route39_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_DEREK, Johto_Route39_Text_PokefanMDerekSeen, Johto_Route39_Text_PokefanMDerekBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route39_EventScript_Trainer3_Rematch
	msgbox Johto_Route39_Text_PokefanMDerekAfter, MSGBOX_AUTOCLOSE
	end

Route39_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_DEREK, Johto_Route39_Text_PokefanMDerekSeen, Johto_Route39_Text_PokefanMDerekBeaten
	msgbox Johto_Route39_Text_PokefanMDerekAfter, MSGBOX_AUTOCLOSE
	end

Route39_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_EUGENE, Johto_Route39_Text_SailorEugeneSeen, Johto_Route39_Text_SailorEugeneBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route39_EventScript_Trainer4_Rematch
	msgbox Johto_Route39_Text_SailorEugeneAfter, MSGBOX_AUTOCLOSE
	end

Route39_EventScript_Trainer4_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_EUGENE, Johto_Route39_Text_SailorEugeneSeen, Johto_Route39_Text_SailorEugeneBeaten
	msgbox Johto_Route39_Text_SailorEugeneAfter, MSGBOX_AUTOCLOSE
	end

Route39_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_JAMIE, Johto_Route39_Text_PokefanFJaimeSeen, Johto_Route39_Text_PokefanFJaimeBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route39_EventScript_Trainer5_Rematch
	msgbox Johto_Route39_Text_PokefanFJaimeAfter, MSGBOX_AUTOCLOSE
	end

Route39_EventScript_Trainer5_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_JAMIE, Johto_Route39_Text_PokefanFJaimeSeen, Johto_Route39_Text_PokefanFJaimeBeaten
	msgbox Johto_Route39_Text_PokefanFJaimeAfter, MSGBOX_AUTOCLOSE
	end

Route39_EventScript_Chat6::
	lock
	faceplayer
	msgbox Johto_Route39_Text_Woman, MSGBOX_DEFAULT
	release
	end

Route39_EventScript_Sign7::
	msgbox Johto_Route39_Text_TrainerTips, MSGBOX_SIGN
	end

Route39_EventScript_Sign8::
	msgbox Johto_Route39_Text_Sign, MSGBOX_SIGN
	end

Route39_EventScript_Sign9::
	msgbox Johto_Route39_Text_MoomooFarmSign, MSGBOX_SIGN
	end

Johto_Route39_Text_PsychicNormanAfter:
	.string "You know how Pokémon have\n"
	.string "different abilities?\p"
	.string "People are like that too.\n"
	.string "Everyone has different\l"
	.string "potential.$"

Johto_Route39_Text_PsychicNormanSeen:
	.string "Let me see what your\n"
	.string "Pokémon are capable of.$"

Johto_Route39_Text_PsychicNormanBeaten:
	.string "Ooh, your Pokémon have\n"
	.string "potential.$"

Johto_Route39_Text_PokefanFRuthAfter:
	.string "Do you know about baby\n"
	.string "Pokémon?\p"
	.string "I bet they're just adorable!$"

Johto_Route39_Text_PokefanFRuthSeen:
	.string "Such darling Pokémon.\p"
	.string "Let's show our Pokémon\n"
	.string "together at the same time.$"

Johto_Route39_Text_PokefanFRuthBeaten:
	.string "I don't mind losing.$"

Johto_Route39_Text_PokefanMDerekAfter:
	.string "I'm not listening to your\n"
	.string "bragging!\p"
	.string "We Poké Fans have a policy\n"
	.string "of not listening to bragging!$"

Johto_Route39_Text_PokefanMDerekSeen:
	.string "This is a good time to brag\n"
	.string "about my Pikachu!$"

Johto_Route39_Text_PokefanMDerekBeaten:
	.string "I had no time to show off\n"
	.string "Pikachu…$"

Johto_Route39_Text_SailorEugeneAfter:
	.string "My Pokémon were caught and\n"
	.string "raised overseas.\p"
	.string "They're my companions on\n"
	.string "those long voyages.$"

Johto_Route39_Text_SailorEugeneSeen:
	.string "I just got back to Olivine.\p"
	.string "So how about a Pokémon battle?$"

Johto_Route39_Text_SailorEugeneBeaten:
	.string "Awaaargh!$"

Johto_Route39_Text_PokefanFJaimeAfter:
	.string "I met Umbreon at night right\n"
	.string "here on Route 39.\p"
	.string "I'm not sure why, but it\n"
	.string "seems to like it when I\l"
	.string "train here.\p"
	.string "It seems to become friendlier\n"
	.string "by training here than\l"
	.string "anywhere else.$"

Johto_Route39_Text_PokefanFJaimeSeen:
	.string "You came at just the right\n"
	.string "time.\p"
	.string "Let's battle.$"

Johto_Route39_Text_PokefanFJaimeBeaten:
	.string "Oh, how disappointing…$"

Johto_Route39_Text_Woman:
	.string "That shadow... Maybe it was a giant\n"
	.string "Pidgey?$"

Johto_Route39_Text_TrainerTips:
	.string "Trainer Tips\p"
	.string "Use Headbutt on trees to shake\n"
	.string "Pokémon out.\p"
	.string "Different kinds of Pokémon\n"
	.string "drop out of trees.\p"
	.string "Use Headbutt on any tree\n"
	.string "you see!$"

Johto_Route39_Text_Sign:
	.string "Route 39\p"
	.string "Olivine City - Ecruteak City$"

Johto_Route39_Text_MoomooFarmSign:
	.string "Moomoo Farm\p"
	.string "Enjoy Our Fresh and Tasty Milk$"

