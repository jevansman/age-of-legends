@ ---------------------------------------------------------------- test 178
@ "I want all pokemon daycares to have a person in them that will teach any pokemon their egg moves."
@ One Pokémon Breeder in each Day Care: Route 5 (Kanto), Route 34 (Johto), Route 117 (Hoenn), Solaceon Town (Sinnoh).
@ She teaches any Egg Move the Pokémon's family can have (the engine's egg-move relearner: the first stage's Egg
@ Moves, any the Pokémon doesn't already know), free, as often as you like. Pick from the party or the PC.
AoL_EventScript_EggMoveTutor::
	lock
	faceplayer
	msgbox AoL_Text_EggTutorIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_EggTutorBye
AoL_EventScript_EggTutorChoose:
	msgbox AoL_Text_EggTutorWhich, MSGBOX_DEFAULT
	setmoverelearnerstate MOVE_RELEARNER_EGG_MOVES
	bufferstring STR_VAR_3, MoveRelearner_Text_EggMoveLWR
	chooseboxmon SELECT_PC_MON_MOVE_RELEARNER
	waitstate
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, AoL_EventScript_EggTutorBye
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, AoL_EventScript_EggTutorIsEgg
	special Special_HasMoveToRelearn
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_EggTutorNone
	msgbox AoL_Text_EggTutorPickMove, MSGBOX_DEFAULT
	special TeachMoveRelearnerMove
	waitstate
AoL_EventScript_EggTutorAgain:
	msgbox AoL_Text_EggTutorAnother, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, AoL_EventScript_EggTutorChoose
AoL_EventScript_EggTutorBye:
	msgbox AoL_Text_EggTutorBye, MSGBOX_DEFAULT
	release
	end
AoL_EventScript_EggTutorIsEgg:
	msgbox AoL_Text_EggTutorIsEgg, MSGBOX_DEFAULT
	goto AoL_EventScript_EggTutorAgain
AoL_EventScript_EggTutorNone:
	msgbox AoL_Text_EggTutorNone, MSGBOX_DEFAULT
	goto AoL_EventScript_EggTutorAgain

AoL_Text_EggTutorIntro:
	.string "I'm the Day Care's Pokémon Breeder.\p"
	.string "Every Pokémon has moves it could only\n"
	.string "have learnt from its parents.\l"
	.string "Egg Moves, we call them.\p"
	.string "I can teach them to your Pokémon\n"
	.string "right now. No Egg needed, no charge.\p"
	.string "Shall I?$"

AoL_Text_EggTutorWhich:
	.string "Which Pokémon should I work with?$"

AoL_Text_EggTutorPickMove:
	.string "Here's what it can learn.\n"
	.string "Which Egg Move should I teach?$"

AoL_Text_EggTutorAnother:
	.string "Anyone else you'd like me to teach?$"

AoL_Text_EggTutorIsEgg:
	.string "Ha! Let it hatch first.$"

AoL_Text_EggTutorNone:
	.string "Hmm… That one has no Egg Moves\n"
	.string "it doesn't already know.$"

AoL_Text_EggTutorBye:
	.string "Come back any time. Raising Pokémon\n"
	.string "is what we do here.$"

@ ---------------------------------------------------------------- test 178: the Battle Frontier Mart's specialist goods
@ ( (design note)
@ at the battle frontier at the end of the game"). The clerk asks which counter you want; the second list is all the
@ Mints and the two ability items, at Scarlet/Violet's prices (Mints 20,000; Ability Capsule 100,000; Ability Patch
@ 250,000: src/data/items.h, I_PRICE GEN_LATEST).
AoL_EventScript_FrontierMartClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	dynmultipush AoL_Text_FrontierMartSupplies, 0
	dynmultipush AoL_Text_FrontierMartSpecial, 1
	dynmultipush AoL_Text_FrontierMartNothing, 2
	dynmultistack 0, 0, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	closemessage
	goto_if_eq VAR_RESULT, 0, AoL_EventScript_FrontierMartSupplies
	goto_if_eq VAR_RESULT, 1, AoL_EventScript_FrontierMartSpecial
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end
AoL_EventScript_FrontierMartSupplies:
	pokemart BattleFrontier_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end
AoL_EventScript_FrontierMartSpecial:
	msgbox AoL_Text_FrontierMartSpecialIntro, MSGBOX_DEFAULT
	pokemart AoL_FrontierMart_Special
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
AoL_FrontierMart_Special:
	.2byte ITEM_ABILITY_CAPSULE
	.2byte ITEM_ABILITY_PATCH
	.2byte ITEM_ADAMANT_MINT
	.2byte ITEM_MODEST_MINT
	.2byte ITEM_JOLLY_MINT
	.2byte ITEM_TIMID_MINT
	.2byte ITEM_BOLD_MINT
	.2byte ITEM_IMPISH_MINT
	.2byte ITEM_CALM_MINT
	.2byte ITEM_CAREFUL_MINT
	.2byte ITEM_BRAVE_MINT
	.2byte ITEM_QUIET_MINT
	.2byte ITEM_RELAXED_MINT
	.2byte ITEM_SASSY_MINT
	.2byte ITEM_LONELY_MINT
	.2byte ITEM_NAUGHTY_MINT
	.2byte ITEM_LAX_MINT
	.2byte ITEM_MILD_MINT
	.2byte ITEM_RASH_MINT
	.2byte ITEM_GENTLE_MINT
	.2byte ITEM_HASTY_MINT
	.2byte ITEM_NAIVE_MINT
	.2byte ITEM_SERIOUS_MINT
	pokemartlistend

AoL_Text_FrontierMartSupplies:
	.string "Supplies$"
AoL_Text_FrontierMartSpecial:
	.string "Mints & Capsules$"
AoL_Text_FrontierMartNothing:
	.string "Nothing$"

AoL_Text_FrontierMartSpecialIntro:
	.string "Our specialist counter. A Mint changes\n"
	.string "how a Pokémon's nature grows its stats,\l"
	.string "and the Capsule and Patch change its\l"
	.string "Ability. They don't come cheap!$"

@ ---------------------------------------------------------------- test 178: Cynthia's warning (the author, Chapter 5:
@ "Cynthia's warning", at "Lilycove harbour", and the admins: "Yes, the police have them"). She waits by the harbour
@ rail once the tournament ferry runs (Red has caught Mewtwo) and before the first sailing; talking to the attendant
@ to board brings her over first, so it can't be missed. She tells you where the bosses went, who took the relics and
@ what happened to the admins, then leaves to catch the next ferry.
AoL_EventScript_HarborCynthiaSetup::
	setflag FLAG_AOL_HIDE_HARBOR_CYNTHIA
	goto_if_unset FLAG_AOL_RED_CAUGHT_MEWTWO, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_CYNTHIA_WARNED, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_WT_OPENED, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_HARBOR_CYNTHIA
	return

AoL_EventScript_HarborFerryAttendant::
	goto_if_set FLAG_AOL_CYNTHIA_WARNED, AoL_EventScript_WT_LilycoveFerry
	goto_if_set FLAG_AOL_WT_OPENED, AoL_EventScript_WT_LilycoveFerry
	playse SE_PIN
	msgbox AoL_Text_HarborCynthiaCall, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_eq VAR_0x8009, 10, AoL_EventScript_HarborCynthiaToGangway
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_AOL_HARBOR_CYNTHIA, AoL_Movement_HarborCynthiaIn
	waitmovement 0
	applymovement LOCALID_AOL_HARBOR_CYNTHIA, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	goto AoL_EventScript_HarborCynthiaTalk
AoL_EventScript_HarborCynthiaToGangway:
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_AOL_HARBOR_CYNTHIA, AoL_Movement_HarborCynthiaInFar
	waitmovement 0
	applymovement LOCALID_AOL_HARBOR_CYNTHIA, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
AoL_EventScript_HarborCynthiaTalk:
	msgbox AoL_Text_HarborCynthia1, MSGBOX_DEFAULT
	msgbox AoL_Text_HarborCynthia2, MSGBOX_DEFAULT
	msgbox AoL_Text_HarborCynthia3, MSGBOX_DEFAULT
	msgbox AoL_Text_HarborCynthia4, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_AOL_CYNTHIA_WARNED
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_eq VAR_0x8009, 10, AoL_EventScript_HarborCynthiaOutFar
	applymovement LOCALID_AOL_HARBOR_CYNTHIA, AoL_Movement_HarborCynthiaOut
	waitmovement 0
	goto AoL_EventScript_HarborCynthiaGone
AoL_EventScript_HarborCynthiaOutFar:
	applymovement LOCALID_AOL_HARBOR_CYNTHIA, AoL_Movement_HarborCynthiaOutFar
	waitmovement 0
AoL_EventScript_HarborCynthiaGone:
	playse SE_EXIT
	removeobject LOCALID_AOL_HARBOR_CYNTHIA
	setflag FLAG_AOL_HIDE_HARBOR_CYNTHIA
	waitse
	applymovement LOCALID_LILYCOVE_HARBOR_ATTENDANT, Common_Movement_FacePlayer
	waitmovement 0
	goto AoL_EventScript_WT_LilycoveFerry

@ from the rail (14,11) to beside you at (9,11) / under you at (7,11)
AoL_Movement_HarborCynthiaIn:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end
AoL_Movement_HarborCynthiaInFar:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end
@ out of the harbour door (11,14)
AoL_Movement_HarborCynthiaOut:
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	step_end
AoL_Movement_HarborCynthiaOutFar:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	step_end

AoL_Text_HarborCynthiaCall:
	.string "{PLAYER}! Wait a moment!$"

AoL_Text_HarborCynthia1:
	.string "Cynthia: I hoped I'd catch you before\n"
	.string "you sailed.\p"
	.string "My grandmother and I have spent days\n"
	.string "going through Celestic's old records,\l"
	.string "trying to understand Spear Pillar.\p"
	.string "Giovanni, Cyrus, Maxie and Archie\n"
	.string "didn't simply vanish.\p"
	.string "Arceus cast them into Giratina's world.\n"
	.string "The Distortion World.\p"
	.string "As far as anyone can tell, they're\n"
	.string "still there.$"

AoL_Text_HarborCynthia2:
	.string "And the relics… When Dialga, Palkia and\n"
	.string "Giratina let them go, Uxie, Mesprit\l"
	.string "and Azelf carried them away.\p"
	.string "The Adamant Crystal, the Lustrous Globe\n"
	.string "and the Griseous Orb.\p"
	.string "I don't know what the lake trio mean\n"
	.string "to do with them.\p"
	.string "But those three never act without a\n"
	.string "reason. If they ever come to you,\l"
	.string "listen to them.$"

AoL_Text_HarborCynthia3:
	.string "One piece of good news, at least.\p"
	.string "While their towers were still burning,\n"
	.string "Looker's people rounded up the admins.\l"
	.string "Every one of them, and their grunts too.\p"
	.string "Rocket, Magma, Aqua, Galactic…\n"
	.string "They're finished.$"

AoL_Text_HarborCynthia4:
	.string "That's enough gloom. We're both on our\n"
	.string "way to the World Tournament, and I mean\l"
	.string "to win it.\p"
	.string "Go on ahead. I'll take the next ferry.\p"
	.string "Good luck, {PLAYER}. Steven would have\n"
	.string "loved to see this.$"

@ talking to Cynthia herself at the rail
AoL_EventScript_HarborCynthiaTalkDirect::
	lock
	faceplayer
	msgbox AoL_Text_HarborCynthia1, MSGBOX_DEFAULT
	msgbox AoL_Text_HarborCynthia2, MSGBOX_DEFAULT
	msgbox AoL_Text_HarborCynthia3, MSGBOX_DEFAULT
	msgbox AoL_Text_HarborCynthia4, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_AOL_CYNTHIA_WARNED
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_AOL_HARBOR_CYNTHIA
	setflag FLAG_AOL_HIDE_HARBOR_CYNTHIA
	delay 20
	fadescreen FADE_FROM_BLACK
	release
	end
