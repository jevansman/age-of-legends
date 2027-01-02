Route38_MapScripts::
	.byte 0

Route38_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_HARRY, Johto_Route38_Text_SailorHarrySeen, Johto_Route38_Text_SailorHarryBeaten, AoL_EventScript_TrainerGift_JOHTO_HARRY
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route38_EventScript_Trainer1_Rematch
	msgbox Johto_Route38_Text_SailorHarryAfter, MSGBOX_AUTOCLOSE
	end

Route38_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_HARRY, Johto_Route38_Text_SailorHarrySeen, Johto_Route38_Text_SailorHarryBeaten
	msgbox Johto_Route38_Text_SailorHarryAfter, MSGBOX_AUTOCLOSE
	end

Route38_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_DANA, Johto_Route38_Text_LassDana1Seen, Johto_Route38_Text_LassDana1Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route38_EventScript_Trainer2_Rematch
	msgbox Johto_Route38_Text_LassDanaAfter, MSGBOX_AUTOCLOSE
	end

Route38_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_DANA, Johto_Route38_Text_LassDana1Seen, Johto_Route38_Text_LassDana1Beaten
	msgbox Johto_Route38_Text_LassDanaAfter, MSGBOX_AUTOCLOSE
	end

Route38_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_OLIVIA, Johto_Route38_Text_BeautyOliviaSeen, Johto_Route38_Text_BeautyOliviaBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route38_EventScript_Trainer3_Rematch
	msgbox Johto_Route38_Text_BeautyOliviaAfter, MSGBOX_AUTOCLOSE
	end

Route38_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_OLIVIA, Johto_Route38_Text_BeautyOliviaSeen, Johto_Route38_Text_BeautyOliviaBeaten
	msgbox Johto_Route38_Text_BeautyOliviaAfter, MSGBOX_AUTOCLOSE
	end

Route38_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_TOBY, Johto_Route38_Text_BirdKeeperTobySeen, Johto_Route38_Text_BirdKeeperTobyBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route38_EventScript_Trainer4_Rematch
	msgbox Johto_Route38_Text_BirdKeeperTobyAfter, MSGBOX_AUTOCLOSE
	end

Route38_EventScript_Trainer4_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_TOBY, Johto_Route38_Text_BirdKeeperTobySeen, Johto_Route38_Text_BirdKeeperTobyBeaten
	msgbox Johto_Route38_Text_BirdKeeperTobyAfter, MSGBOX_AUTOCLOSE
	end

Route38_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_CHAD, Johto_Route38_Text_SchoolboyChad1Seen, Johto_Route38_Text_SchoolboyChad1Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route38_EventScript_Trainer5_Rematch
	msgbox Johto_Route38_Text_SchoolboyChadAfter, MSGBOX_AUTOCLOSE
	end

Route38_EventScript_Trainer5_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_CHAD, Johto_Route38_Text_SchoolboyChad1Seen, Johto_Route38_Text_SchoolboyChad1Beaten
	msgbox Johto_Route38_Text_SchoolboyChadAfter, MSGBOX_AUTOCLOSE
	end

Route38_EventScript_Trainer6::
	trainerbattle_single TRAINER_JOHTO_VALERIE, Johto_Route38_Text_BeautyValerieSeen, Johto_Route38_Text_BeautyValerieBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route38_EventScript_Trainer6_Rematch
	msgbox Johto_Route38_Text_BeautyValerieAfter, MSGBOX_AUTOCLOSE
	end

Route38_EventScript_Trainer6_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_VALERIE, Johto_Route38_Text_BeautyValerieSeen, Johto_Route38_Text_BeautyValerieBeaten
	msgbox Johto_Route38_Text_BeautyValerieAfter, MSGBOX_AUTOCLOSE
	end

Route38_EventScript_Sign7::
	msgbox Johto_Route38_Text_Sign, MSGBOX_SIGN
	end

Route38_EventScript_Sign8::
	msgbox Johto_Route38_Text_WaterSign, MSGBOX_SIGN
	end

Johto_Route38_Text_SailorHarryAfter:
	.string "All kinds of people around\n"
	.string "the world live happily with\l"
	.string "Pokémon.$"

Johto_Route38_Text_SailorHarrySeen:
	.string "I've been overseas, so I\n"
	.string "know about all sorts of\l"
	.string "Pokémon!$"

Johto_Route38_Text_SailorHarryBeaten:
	.string "Your skill is world class!$"

Johto_Route38_Text_LassDanaAfter:
	.string "I know something good!\p"
	.string "Moomoo Farm's milk is\n"
	.string "famous for its flavor.$"

Johto_Route38_Text_LassDana1Seen:
	.string "You seem to be good at\n"
	.string "Pokémon.\p"
	.string "If you are, how about\n"
	.string "giving me some advice?$"

Johto_Route38_Text_LassDana1Beaten:
	.string "I see. So you can battle\n"
	.string "that way.$"

Johto_Route38_Text_BeautyOliviaAfter:
	.string "Moomoo Milk is good for\n"
	.string "beauty and health,\p"
	.string "but inconveniently, they\n"
	.string "only sell one bottle at a time.$"

Johto_Route38_Text_BeautyOliviaSeen:
	.string "Don't you think my Pokémon\n"
	.string "and I are beautiful?$"

Johto_Route38_Text_BeautyOliviaBeaten:
	.string "We drink Moomoo Milk every\n"
	.string "day.$"

Johto_Route38_Text_BirdKeeperTobyAfter:
	.string "I plan to train in Cianwood City\n"
	.string "to teach my Pokémon how to Fly.$"

Johto_Route38_Text_BirdKeeperTobySeen:
	.string "Fly high into the sky,\n"
	.string "my beloved bird Pokémon!$"

Johto_Route38_Text_BirdKeeperTobyBeaten:
	.string "I feel like just flying\n"
	.string "away now.$"

Johto_Route38_Text_SchoolboyChadAfter:
	.string "I have to take so many\n"
	.string "tests, I don't have much\l"
	.string "time for Pokémon.\p"
	.string "So when I do get to play,\n"
	.string "I really concentrate.$"

Johto_Route38_Text_SchoolboyChad1Seen:
	.string "Let me try something\n"
	.string "I learned today.$"

Johto_Route38_Text_SchoolboyChad1Beaten:
	.string "I didn't study enough,\n"
	.string "I guess.$"

Johto_Route38_Text_BeautyValerieAfter:
	.string "When I see Pokémon, it\n"
	.string "seems to soothe my nerves.$"

Johto_Route38_Text_BeautyValerieSeen:
	.string "Hi! Aren't you a cute\n"
	.string "Trainer!\p"
	.string "May I see your Pokémon?$"

Johto_Route38_Text_BeautyValerieBeaten:
	.string "I'm glad I got to see\n"
	.string "your Pokémon!$"

Johto_Route38_Text_Sign:
	.string "Route 38\p"
	.string "Olivine City - Ecruteak City$"

Johto_Route38_Text_WaterSign:
	.string "NO SWIMMING OR FISHING.\n"
	.string "WATER FOR FARMING ONLY.\p"
	.string "-Ecruteak Council$"

