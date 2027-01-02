@ Age of Legends test 129: more trainers for Johto (tools/four_regions/johto_trainers/gen.py).
@ test 129 second pass: only the trainers Johto needs were kept (keep.py).

AoL_EventScript_JT_Bruce::
	trainerbattle_single TRAINER_JOHTO_T129_BRUCE, AoL_Text_JT_Bruce_Intro, AoL_Text_JT_Bruce_Defeat
	msgbox AoL_Text_JT_Bruce_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Bruce_Intro:
	.string "Only real hikers make it down\n"
	.string "this far. Let's see if you're\l"
	.string "real!$"

AoL_Text_JT_Bruce_Defeat:
	.string "You're the real deal!$"

AoL_Text_JT_Bruce_After:
	.string "The water down here runs all\n"
	.string "the way to the sea.$"

AoL_EventScript_JT_Clifford::
	trainerbattle_single TRAINER_JOHTO_T129_CLIFFORD, AoL_Text_JT_Clifford_Intro, AoL_Text_JT_Clifford_Defeat
	msgbox AoL_Text_JT_Clifford_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Clifford_Intro:
	.string "I come down here for the rare\n"
	.string "Pokémon. And rare battles!$"

AoL_Text_JT_Clifford_Defeat:
	.string "A rare loss for me!$"

AoL_Text_JT_Clifford_After:
	.string "Rare Pokémon hide in the deep\n"
	.string "water down here.$"

AoL_EventScript_JT_Nolan::
	trainerbattle_single TRAINER_JOHTO_T129_NOLAN, AoL_Text_JT_Nolan_Intro, AoL_Text_JT_Nolan_Defeat
	msgbox AoL_Text_JT_Nolan_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Nolan_Intro:
	.string "The deepest floor of Union\n"
	.string "Cave! Nobody comes down here!$"

AoL_Text_JT_Nolan_Defeat:
	.string "Except tough kids, apparently.$"

AoL_Text_JT_Nolan_After:
	.string "The water down here comes all\n"
	.string "the way from the sea.$"

AoL_EventScript_JT_Ignatius::
	trainerbattle_single TRAINER_JOHTO_T129_IGNATIUS, AoL_Text_JT_Ignatius_Intro, AoL_Text_JT_Ignatius_Defeat
	msgbox AoL_Text_JT_Ignatius_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Ignatius_Intro:
	.string "It's cold and wet down here.\n"
	.string "Let me warm things up!$"

AoL_Text_JT_Ignatius_Defeat:
	.string "Fizzle...$"

AoL_Text_JT_Ignatius_After:
	.string "I came down here to practise\n"
	.string "where nobody would complain.$"

AoL_EventScript_JT_Franklin::
	trainerbattle_single TRAINER_JOHTO_T129_FRANKLIN, AoL_Text_JT_Franklin_Intro, AoL_Text_JT_Franklin_Defeat
	msgbox AoL_Text_JT_Franklin_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Franklin_Intro:
	.string "I'm measuring the magnetic\n"
	.string "field down here. Don't\l"
	.string "interrupt!$"

AoL_Text_JT_Franklin_Defeat:
	.string "My readings are ruined!$"

AoL_Text_JT_Franklin_After:
	.string "Magneton loves the iron in\n"
	.string "these rocks.$"

AoL_EventScript_JT_Burt::
	trainerbattle_single TRAINER_JOHTO_T129_BURT, AoL_Text_JT_Burt_Intro, AoL_Text_JT_Burt_Defeat
	msgbox AoL_Text_JT_Burt_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Burt_Intro:
	.string "Mt. Mortar! The best training\n"
	.string "cave in all of Johto!$"

AoL_Text_JT_Burt_Defeat:
	.string "And you're the best Trainer in\n"
	.string "it!$"

AoL_Text_JT_Burt_After:
	.string "Somewhere deep in here, a\n"
	.string "Karate King trains alone.$"

AoL_EventScript_JT_Gideon::
	trainerbattle_single TRAINER_JOHTO_T129_GIDEON, AoL_Text_JT_Gideon_Intro, AoL_Text_JT_Gideon_Defeat, AoL_EventScript_TrainerGift_JOHTO_T129_GIDEON
	msgbox AoL_Text_JT_Gideon_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Gideon_Intro:
	.string "I'm collecting rare cave\n"
	.string "Pokémon. Want to see?$"

AoL_Text_JT_Gideon_Defeat:
	.string "You saw them, all right.$"

AoL_Text_JT_Gideon_After:
	.string "There are more rare Pokémon\n"
	.string "deeper in.$"

AoL_EventScript_JT_Blaze::
	trainerbattle_single TRAINER_JOHTO_T129_BLAZE, AoL_Text_JT_Blaze_Intro, AoL_Text_JT_Blaze_Defeat
	msgbox AoL_Text_JT_Blaze_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Blaze_Intro:
	.string "My fire burns hot enough to\n"
	.string "melt this mountain!$"

AoL_Text_JT_Blaze_Defeat:
	.string "Not hot enough to beat you...$"

AoL_Text_JT_Blaze_After:
	.string "It's warmer down by the lava\n"
	.string "rocks.$"

AoL_EventScript_JT_Ryo::
	trainerbattle_single TRAINER_JOHTO_T129_RYO, AoL_Text_JT_Ryo_Intro, AoL_Text_JT_Ryo_Defeat
	msgbox AoL_Text_JT_Ryo_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Ryo_Intro:
	.string "The mountain is my master!\n"
	.string "Hwaaah!$"

AoL_Text_JT_Ryo_Defeat:
	.string "My master would be ashamed!$"

AoL_Text_JT_Ryo_After:
	.string "I'll keep training until the\n"
	.string "mountain approves.$"

AoL_EventScript_JT_Hiroshi::
	trainerbattle_single TRAINER_JOHTO_T129_HIROSHI, AoL_Text_JT_Hiroshi_Intro, AoL_Text_JT_Hiroshi_Defeat
	msgbox AoL_Text_JT_Hiroshi_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Hiroshi_Intro:
	.string "My Hitmonlee kicks like\n"
	.string "thunder! Ready?$"

AoL_Text_JT_Hiroshi_Defeat:
	.string "Thunder beaten by lightning!$"

AoL_Text_JT_Hiroshi_After:
	.string "Hitmonlee trained on these very\n"
	.string "rocks.$"

AoL_EventScript_JT_Dustin::
	trainerbattle_single TRAINER_JOHTO_T129_DUSTIN, AoL_Text_JT_Dustin_Intro, AoL_Text_JT_Dustin_Defeat
	msgbox AoL_Text_JT_Dustin_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Dustin_Intro:
	.string "Strong Trainers come here to\n"
	.string "get stronger. Are you one?$"

AoL_Text_JT_Dustin_Defeat:
	.string "You're one, all right.$"

AoL_Text_JT_Dustin_After:
	.string "Train here before Mahogany. Trust me.$"

AoL_EventScript_JT_Lewis::
	trainerbattle_single TRAINER_JOHTO_T129_LEWIS, AoL_Text_JT_Lewis_Intro, AoL_Text_JT_Lewis_Defeat
	msgbox AoL_Text_JT_Lewis_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Lewis_Intro:
	.string "I sense a great power in this\n"
	.string "mountain... and in you.$"

AoL_Text_JT_Lewis_Defeat:
	.string "My senses were right!$"

AoL_Text_JT_Lewis_After:
	.string "Xatu sees the past and the\n"
	.string "future. It saw this loss\l"
	.string "coming.$"

AoL_EventScript_JT_Barnaby::
	trainerbattle_single TRAINER_JOHTO_T129_BARNABY, AoL_Text_JT_Barnaby_Intro, AoL_Text_JT_Barnaby_Defeat
	msgbox AoL_Text_JT_Barnaby_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Barnaby_Intro:
	.string "This cave is full of treasures.\n"
	.string "Like my Pokémon!$"

AoL_Text_JT_Barnaby_Defeat:
	.string "My treasures got scratched!$"

AoL_Text_JT_Barnaby_After:
	.string "I polish Marowak's bone every\n"
	.string "night.$"

AoL_EventScript_JT_Maya::
	trainerbattle_single TRAINER_JOHTO_T129_MAYA, AoL_Text_JT_Maya_Intro, AoL_Text_JT_Maya_Defeat, AoL_EventScript_TrainerGift_JOHTO_T129_MAYA
	msgbox AoL_Text_JT_Maya_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Maya_Intro:
	.string "The water in this mountain is\n"
	.string "perfect for my team!$"

AoL_Text_JT_Maya_Defeat:
	.string "Perfectly beaten.$"

AoL_Text_JT_Maya_After:
	.string "Azumarill can hear things from\n"
	.string "the other side of the lake.$"

AoL_EventScript_JT_Milton::
	trainerbattle_single TRAINER_JOHTO_T129_MILTON, AoL_Text_JT_Milton_Intro, AoL_Text_JT_Milton_Defeat
	msgbox AoL_Text_JT_Milton_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Milton_Intro:
	.string "I'm mapping this cave with my\n"
	.string "Magneton. Hold still!$"

AoL_Text_JT_Milton_Defeat:
	.string "My map's all wrong now!$"

AoL_Text_JT_Milton_After:
	.string "This cave has more floors than\n"
	.string "anyone has mapped.$"

AoL_EventScript_JT_Howard::
	trainerbattle_single TRAINER_JOHTO_T129_HOWARD, AoL_Text_JT_Howard_Intro, AoL_Text_JT_Howard_Defeat, AoL_EventScript_TrainerGift_JOHTO_T129_HOWARD
	msgbox AoL_Text_JT_Howard_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Howard_Intro:
	.string "My Pokémon are the cutest in\n"
	.string "Johto! And the toughest!$"

AoL_Text_JT_Howard_Defeat:
	.string "Still the cutest, at least.$"

AoL_Text_JT_Howard_After:
	.string "I knit Furret a little scarf\n"
	.string "for the cave.$"

AoL_EventScript_JT_Takumi::
	trainerbattle_single TRAINER_JOHTO_T129_TAKUMI, AoL_Text_JT_Takumi_Intro, AoL_Text_JT_Takumi_Defeat
	msgbox AoL_Text_JT_Takumi_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Takumi_Intro:
	.string "The deepest part of Mt. Mortar!\n"
	.string "Only the strongest train here!$"

AoL_Text_JT_Takumi_Defeat:
	.string "You're stronger than me!$"

AoL_Text_JT_Takumi_After:
	.string "The Karate King came down here\n"
	.string "once. I'm still looking for\l"
	.string "him.$"

AoL_EventScript_JT_Elias::
	trainerbattle_single TRAINER_JOHTO_T129_ELIAS, AoL_Text_JT_Elias_Intro, AoL_Text_JT_Elias_Defeat
	msgbox AoL_Text_JT_Elias_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Elias_Intro:
	.string "I came down here to meditate.\n"
	.string "You're disturbing me.$"

AoL_Text_JT_Elias_Defeat:
	.string "My mind's in pieces...$"

AoL_Text_JT_Elias_After:
	.string "Girafarig's tail has a mind of\n"
	.string "its own. Literally.$"

AoL_EventScript_JT_Horace::
	trainerbattle_single TRAINER_JOHTO_T129_HORACE, AoL_Text_JT_Horace_Intro, AoL_Text_JT_Horace_Defeat
	msgbox AoL_Text_JT_Horace_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Horace_Intro:
	.string "I followed a Kangaskhan all the\n"
	.string "way down here!$"

AoL_Text_JT_Horace_Defeat:
	.string "And now I'm lost!$"

AoL_Text_JT_Horace_After:
	.string "Rare Pokémon hide deep\n"
	.string "underground.$"

AoL_EventScript_JT_Shinji::
	trainerbattle_single TRAINER_JOHTO_T129_SHINJI, AoL_Text_JT_Shinji_Intro, AoL_Text_JT_Shinji_Defeat
	msgbox AoL_Text_JT_Shinji_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Shinji_Intro:
	.string "Primeape gets angry when it's\n"
	.string "dark. Don't make it worse!$"

AoL_Text_JT_Shinji_Defeat:
	.string "It's even angrier now!$"

AoL_Text_JT_Shinji_After:
	.string "Heracross and Primeape spar\n"
	.string "every morning.$"

AoL_EventScript_JT_Hana::
	trainerbattle_single TRAINER_JOHTO_T129_HANA, AoL_Text_JT_Hana_Intro, AoL_Text_JT_Hana_Defeat, AoL_EventScript_TrainerGift_JOHTO_T129_HANA
	msgbox AoL_Text_JT_Hana_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Hana_Intro:
	.string "Oh my, a young Trainer this\n"
	.string "deep? Let an old lady see your\l"
	.string "skill.$"

AoL_Text_JT_Hana_Defeat:
	.string "Splendid skill indeed!$"

AoL_Text_JT_Hana_After:
	.string "My Noctowl guides me through\n"
	.string "the dark.$"

AoL_EventScript_JT_Malcolm::
	trainerbattle_single TRAINER_JOHTO_T129_MALCOLM, AoL_Text_JT_Malcolm_Intro, AoL_Text_JT_Malcolm_Defeat
	msgbox AoL_Text_JT_Malcolm_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Malcolm_Intro:
	.string "The lake by Mt. Mortar is full\n"
	.string "of big ones!$"

AoL_Text_JT_Malcolm_Defeat:
	.string "The big one got away. That was\n"
	.string "you.$"

AoL_Text_JT_Malcolm_After:
	.string "Octillery started out as a\n"
	.string "little Remoraid.$"

AoL_EventScript_JT_Kaito::
	trainerbattle_single TRAINER_JOHTO_T129_KAITO, AoL_Text_JT_Kaito_Intro, AoL_Text_JT_Kaito_Defeat, AoL_EventScript_TrainerGift_JOHTO_T129_KAITO
	msgbox AoL_Text_JT_Kaito_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Kaito_Intro:
	.string "This floor's mine! The Karate\n"
	.string "King can keep the basement!$"

AoL_Text_JT_Kaito_Defeat:
	.string "He'd be impressed by you!$"

AoL_Text_JT_Kaito_After:
	.string "The Karate King lets his fists\n"
	.string "do the talking.$"

AoL_EventScript_JT_Finn::
	trainerbattle_single TRAINER_JOHTO_T129_FINN, AoL_Text_JT_Finn_Intro, AoL_Text_JT_Finn_Defeat
	msgbox AoL_Text_JT_Finn_After, MSGBOX_AUTOCLOSE
	end

AoL_Text_JT_Finn_Intro:
	.string "It's freezing up here! Let me\n"
	.string "fix that!$"

AoL_Text_JT_Finn_Defeat:
	.string "Still freezing. And now I lost.$"

AoL_Text_JT_Finn_After:
	.string "Rapidash keeps my feet warm.$"

