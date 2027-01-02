Route41_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AoL_OnTransition_SeaStorm  @ test 225
	.byte 0

Route41_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_BERKE, Johto_Route41_Text_SwimmermBerkeSeen, Johto_Route41_Text_SwimmermBerkeBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route41_EventScript_Trainer1_Rematch
	msgbox Johto_Route41_Text_SwimmermBerkeAfter, MSGBOX_AUTOCLOSE
	end

Route41_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_BERKE, Johto_Route41_Text_SwimmermBerkeSeen, Johto_Route41_Text_SwimmermBerkeBeaten
	msgbox Johto_Route41_Text_SwimmermBerkeAfter, MSGBOX_AUTOCLOSE
	end

Route41_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_CHARLIE, Johto_Route41_Text_SwimmermCharlieSeen, Johto_Route41_Text_SwimmermCharlieBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route41_EventScript_Trainer2_Rematch
	msgbox Johto_Route41_Text_SwimmermCharlieAfter, MSGBOX_AUTOCLOSE
	end

Route41_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_CHARLIE, Johto_Route41_Text_SwimmermCharlieSeen, Johto_Route41_Text_SwimmermCharlieBeaten
	msgbox Johto_Route41_Text_SwimmermCharlieAfter, MSGBOX_AUTOCLOSE
	end

Route41_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_DENISE, Johto_Route41_Text_SwimmerfDeniseSeen, Johto_Route41_Text_SwimmerfDeniseBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route41_EventScript_Trainer3_Rematch
	msgbox Johto_Route41_Text_SwimmerfDeniseAfter, MSGBOX_AUTOCLOSE
	end

Route41_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_DENISE, Johto_Route41_Text_SwimmerfDeniseSeen, Johto_Route41_Text_SwimmerfDeniseBeaten
	msgbox Johto_Route41_Text_SwimmerfDeniseAfter, MSGBOX_AUTOCLOSE
	end

Route41_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_KARA, Johto_Route41_Text_SwimmerfKaraSeen, Johto_Route41_Text_SwimmerfKaraBeaten, AoL_EventScript_TrainerGift_JOHTO_KARA
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route41_EventScript_Trainer4_Rematch
	msgbox Johto_Route41_Text_SwimmerfKaraAfter, MSGBOX_AUTOCLOSE
	end

Route41_EventScript_Trainer4_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_KARA, Johto_Route41_Text_SwimmerfKaraSeen, Johto_Route41_Text_SwimmerfKaraBeaten
	msgbox Johto_Route41_Text_SwimmerfKaraAfter, MSGBOX_AUTOCLOSE
	end

Route41_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_KAYLEE, Johto_Route41_Text_SwimmerfKayleeSeen, Johto_Route41_Text_SwimmerfKayleeBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route41_EventScript_Trainer5_Rematch
	msgbox Johto_Route41_Text_SwimmerfKayleeAfter, MSGBOX_AUTOCLOSE
	end

Route41_EventScript_Trainer5_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_KAYLEE, Johto_Route41_Text_SwimmerfKayleeSeen, Johto_Route41_Text_SwimmerfKayleeBeaten
	msgbox Johto_Route41_Text_SwimmerfKayleeAfter, MSGBOX_AUTOCLOSE
	end

Route41_EventScript_Trainer6::
	trainerbattle_single TRAINER_JOHTO_GEORGE, Johto_Route41_Text_SwimmermGeorgeSeen, Johto_Route41_Text_SwimmermGeorgeBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route41_EventScript_Trainer6_Rematch
	msgbox Johto_Route41_Text_SwimmermGeorgeAfter, MSGBOX_AUTOCLOSE
	end

Route41_EventScript_Trainer6_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_GEORGE, Johto_Route41_Text_SwimmermGeorgeSeen, Johto_Route41_Text_SwimmermGeorgeBeaten
	msgbox Johto_Route41_Text_SwimmermGeorgeAfter, MSGBOX_AUTOCLOSE
	end

Route41_EventScript_Trainer7::
	trainerbattle_single TRAINER_JOHTO_KIRK, Johto_Route41_Text_SwimmermKirkSeen, Johto_Route41_Text_SwimmermKirkBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route41_EventScript_Trainer7_Rematch
	msgbox Johto_Route41_Text_SwimmermKirkAfter, MSGBOX_AUTOCLOSE
	end

Route41_EventScript_Trainer7_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_KIRK, Johto_Route41_Text_SwimmermKirkSeen, Johto_Route41_Text_SwimmermKirkBeaten
	msgbox Johto_Route41_Text_SwimmermKirkAfter, MSGBOX_AUTOCLOSE
	end

Route41_EventScript_Trainer8::
	trainerbattle_single TRAINER_JOHTO_SUSIE, Johto_Route41_Text_SwimmerfSusieSeen, Johto_Route41_Text_SwimmerfSusieBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route41_EventScript_Trainer8_Rematch
	msgbox Johto_Route41_Text_SwimmerfSusieAfter, MSGBOX_AUTOCLOSE
	end

Route41_EventScript_Trainer8_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_SUSIE, Johto_Route41_Text_SwimmerfSusieSeen, Johto_Route41_Text_SwimmerfSusieBeaten
	msgbox Johto_Route41_Text_SwimmerfSusieAfter, MSGBOX_AUTOCLOSE
	end

Route41_EventScript_Trainer9::
	trainerbattle_single TRAINER_JOHTO_MATHEW, Johto_Route41_Text_SwimmermMathewSeen, Johto_Route41_Text_SwimmermMathewBeaten, AoL_EventScript_TrainerGift_JOHTO_MATHEW
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route41_EventScript_Trainer9_Rematch
	msgbox Johto_Route41_Text_SwimmermMathewAfter, MSGBOX_AUTOCLOSE
	end

Route41_EventScript_Trainer9_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_MATHEW, Johto_Route41_Text_SwimmermMathewSeen, Johto_Route41_Text_SwimmermMathewBeaten
	msgbox Johto_Route41_Text_SwimmermMathewAfter, MSGBOX_AUTOCLOSE
	end

Route41_EventScript_Trainer10::
	trainerbattle_single TRAINER_JOHTO_WENDY, Johto_Route41_Text_SwimmerfWendySeen, Johto_Route41_Text_SwimmerfWendyBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route41_EventScript_Trainer10_Rematch
	msgbox Johto_Route41_Text_SwimmerfWendyAfter, MSGBOX_AUTOCLOSE
	end

Route41_EventScript_Trainer10_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_WENDY, Johto_Route41_Text_SwimmerfWendySeen, Johto_Route41_Text_SwimmerfWendyBeaten
	msgbox Johto_Route41_Text_SwimmerfWendyAfter, MSGBOX_AUTOCLOSE
	end

Johto_Route41_Text_SwimmermBerkeAfter:
	.string "It was a dark and stormy night…\p"
	.string "I saw this giant Pokémon flying\n"
	.string "from the islands.\p"
	.string "It was scattering feathers\n"
	.string "from its silver wings.$"

Johto_Route41_Text_SwimmermBerkeSeen:
	.string "See those islands that are\n"
	.string "blocked by whirlpools?\p"
	.string "There just has to be a secret!$"

Johto_Route41_Text_SwimmermBerkeBeaten:
	.string "What's the secret to your\n"
	.string "strength?$"

Johto_Route41_Text_SwimmermCharlieAfter:
	.string "Isn't it relaxing just floating\n"
	.string "like this?$"

Johto_Route41_Text_SwimmermCharlieSeen:
	.string "The water's warm here.\n"
	.string "I'm loose and limber.\p"
	.string "Sure, I'll take you on!$"

Johto_Route41_Text_SwimmermCharlieBeaten:
	.string "Yikes! I've got prune skin!$"

Johto_Route41_Text_SwimmerfDeniseAfter:
	.string "A sunburn is the worst for skin.\p"
	.string "But I don't use a sunblock.\p"
	.string "I won't pollute the water.$"

Johto_Route41_Text_SwimmerfDeniseSeen:
	.string "The sea is so beautiful,\n"
	.string "I'm in a daze!$"

Johto_Route41_Text_SwimmerfDeniseBeaten:
	.string "Ohhh!$"

Johto_Route41_Text_SwimmerfKaraAfter:
	.string "I heard roars from deep inside\n"
	.string "the islands.$"

Johto_Route41_Text_SwimmerfKaraSeen:
	.string "If you need to rest,\n"
	.string "just tread water.\p"
	.string "You'll get your wind back,\n"
	.string "so you can keep on going strong.$"

Johto_Route41_Text_SwimmerfKaraBeaten:
	.string "Oh! You have more energy than I do.$"

Johto_Route41_Text_SwimmerfKayleeAfter:
	.string "There's supposed to be a big\n"
	.string "Pokémon deep beneath Whirl Islands.\p"
	.string "I wonder what it could be?$"

Johto_Route41_Text_SwimmerfKayleeSeen:
	.string "I'm on my way to Whirl Islands.\p"
	.string "I'm going exploring with friends.$"

Johto_Route41_Text_SwimmerfKayleeBeaten:
	.string "Is that how you do it?$"

Johto_Route41_Text_SwimmermGeorgeAfter:
	.string "It's so far to Cianwood.\p"
	.string "But it's no easy return trip\n"
	.string "to Olivine either.\p"
	.string "What should I do?$"

Johto_Route41_Text_SwimmermGeorgeSeen:
	.string "I'm a bit tired.\n"
	.string "If I win, lend me your Pokémon.$"

Johto_Route41_Text_SwimmermGeorgeBeaten:
	.string "Pant, pant…$"

Johto_Route41_Text_SwimmermKirkAfter:
	.string "The currents keep me from\n"
	.string "reaching that island.$"

Johto_Route41_Text_SwimmermKirkSeen:
	.string "The waves are wild here.\p"
	.string "They tire you out while\n"
	.string "you swim.$"

Johto_Route41_Text_SwimmermKirkBeaten:
	.string "I'm beat!$"

Johto_Route41_Text_SwimmerfSusieAfter:
	.string "Wasn't there a hit song about\n"
	.string "a boy riding a Lapras?$"

Johto_Route41_Text_SwimmerfSusieSeen:
	.string "You look so elegant,\n"
	.string "riding your Pokémon.$"

Johto_Route41_Text_SwimmerfSusieBeaten:
	.string "I'm crushed…$"

Johto_Route41_Text_SwimmermMathewAfter:
	.string "A secret about Whirl Islands…\p"
	.string "It's pitch-black inside!$"

Johto_Route41_Text_SwimmermMathewSeen:
	.string "Are you seeking the secrets\n"
	.string "of Whirl Islands?$"

Johto_Route41_Text_SwimmermMathewBeaten:
	.string "Ooh, you've got great endurance!$"

Johto_Route41_Text_SwimmerfWendyAfter:
	.string "The clusters of Staryu light up\n"
	.string "at the same time.\p"
	.string "It's so beautiful, it's scary.$"

Johto_Route41_Text_SwimmerfWendySeen:
	.string "At night, Staryu gather near\n"
	.string "the water's surface.$"

Johto_Route41_Text_SwimmerfWendyBeaten:
	.string "Oh, dear…$"

