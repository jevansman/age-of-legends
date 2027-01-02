Route30_MapScripts::
	.byte 0

Route30_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_Route30_Text_YoungsterDirectionsToMrPokemon, MSGBOX_DEFAULT
	release
	end

Route30_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_JOEY, Johto_Route30_Text_YoungsterJoey1Seen, Johto_Route30_Text_YoungsterJoey1Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route30_EventScript_Trainer2_Rematch
	msgbox Johto_Route30_Text_YoungsterJoey1After, MSGBOX_AUTOCLOSE
	end

Route30_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_JOEY, Johto_Route30_Text_YoungsterJoey1Seen, Johto_Route30_Text_YoungsterJoey1Beaten
	msgbox Johto_Route30_Text_YoungsterJoey1After, MSGBOX_AUTOCLOSE
	end

Route30_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_Route30_Text_CooltrainerF, MSGBOX_DEFAULT
	release
	end

Route30_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_DON, Johto_Route30_Text_BugCatcherDonSeen, Johto_Route30_Text_BugCatcherDonBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route30_EventScript_Trainer4_Rematch
	msgbox Johto_Route30_Text_BugCatcherDonAfter, MSGBOX_AUTOCLOSE
	end

Route30_EventScript_Trainer4_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_DON, Johto_Route30_Text_BugCatcherDonSeen, Johto_Route30_Text_BugCatcherDonBeaten
	msgbox Johto_Route30_Text_BugCatcherDonAfter, MSGBOX_AUTOCLOSE
	end

Route30_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_MIKEY, Johto_Route30_Text_YoungsterMikeySeen, Johto_Route30_Text_YoungsterMikeyBeaten, AoL_EventScript_TrainerGift_JOHTO_MIKEY
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route30_EventScript_Trainer5_Rematch
	msgbox Johto_Route30_Text_YoungsterMikeyAfter, MSGBOX_AUTOCLOSE
	end

Route30_EventScript_Trainer5_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_MIKEY, Johto_Route30_Text_YoungsterMikeySeen, Johto_Route30_Text_YoungsterMikeyBeaten
	msgbox Johto_Route30_Text_YoungsterMikeyAfter, MSGBOX_AUTOCLOSE
	end

Route30_EventScript_Sign6::
	msgbox Johto_Route30_Text_Sign, MSGBOX_SIGN
	end

Route30_EventScript_Sign7::
	msgbox Johto_Route30_Text_TrainerTips, MSGBOX_SIGN
	end

Route30_EventScript_Sign8::
	msgbox Johto_Route30_Text_Mailbox, MSGBOX_SIGN
	end

Johto_Route30_Text_YoungsterDirectionsToMrPokemon:
	.string "Mr. Pokémon's house?\n"
	.string "It's a bit farther ahead.\p"
	.string "You won't find him in. He's always\n"
	.string "abroad, hunting for rare things!$"

Johto_Route30_Text_YoungsterJoey1After:
	.string "Do I have to have more Pokémon\n"
	.string "in order to battle better?\p"
	.string "No! I'm sticking with this one\n"
	.string "no matter what!$"

Johto_Route30_Text_YoungsterJoey1Seen:
	.string "I just lost, so I'm trying to\n"
	.string "find more Pokémon.\p"
	.string "Wait! You look weak! Come on,\n"
	.string "let's battle!$"

Johto_Route30_Text_YoungsterJoey1Beaten:
	.string "Ack! I lost again!\n"
	.string "Doggone it!$"

Johto_Route30_Text_CooltrainerF:
	.string "I'm not a Trainer.\p"
	.string "But if you look one in the\n"
	.string "eyes, prepare to battle.$"

Johto_Route30_Text_BugCatcherDonAfter:
	.string "I ran out of Poké Balls while\n"
	.string "I was catching Pokémon.\p"
	.string "I should've bought some more…$"

Johto_Route30_Text_BugCatcherDonSeen:
	.string "Instead of a Bug-type Pokémon, I found\n"
	.string "a Trainer!$"

Johto_Route30_Text_BugCatcherDonBeaten:
	.string "Argh! You're too strong!$"

Johto_Route30_Text_YoungsterMikeyAfter:
	.string "Becoming a good Trainer is\n"
	.string "really tough.\p"
	.string "I'm going to battle other\n"
	.string "people to get better.$"

Johto_Route30_Text_YoungsterMikeySeen:
	.string "You're a Pokémon Trainer,\n"
	.string "right?\p"
	.string "Then you have to battle!$"

Johto_Route30_Text_YoungsterMikeyBeaten:
	.string "That's strange.\n"
	.string "I won before.$"

Johto_Route30_Text_Sign:
	.string "Route 30\p"
	.string "Violet City - Cherrygrove City$"

Johto_Route30_Text_TrainerTips:
	.string "Trainer Tips\p"
	.string "No stealing other people's\n"
	.string "Pokémon!\p"
	.string "Poké Balls are to be thrown\n"
	.string "only at wild Pokémon!$"

Johto_Route30_Text_Mailbox:
	.string "Mr. Pokémon's House$"

