GalacticHQ_4F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GalacticHQ_4F_OnTransitionSN
	.byte 0

GalacticHQ_4F_EventScript_PtSign1::
	msgbox GalacticHQ_4F_Text_PtSign1, MSGBOX_SIGN
	end

GalacticHQ_4F_Text_PtSign1:
	.string "Team Galactic Warp Panels!\p"
	.string "The green warp panel returns you to\n"
	.string "the ground floor.\p"
	.string "Onward to a new universe! -Team\n"
	.string "Galactic$"

GalacticHQ_4F_EventScript_PtSign2::
	msgbox GalacticHQ_4F_Text_PtSign2, MSGBOX_SIGN
	end

GalacticHQ_4F_Text_PtSign2:
	.string "Team Galactic Report\p"
	.string "Plates held: 18 of 18\p"
	.string "Kanto: Pixie, Meadow, Toxic, Zap, Icicle,\n"
	.string "Blank\p"
	.string "Johto: Sky, Mind, Splash, Fist\p"
	.string "Hoenn: Flame, Spooky, Draco\p"
	.string "Sinnoh: Stone, Insect, Dread, Iron,\n"
	.string "Earth\p"
	.string "To be laid out at Spear Pillar on the\n"
	.string "Boss's order. Nobody else touches them.\l"
	.string "-Charon$"

GalacticHQ_4F_OnTransitionSN:
	call GalacticHQ_4F_EventScript_SNVis_HQ_CYRUS
	end

GalacticHQ_4F_EventScript_SNVis_HQ_CYRUS:
	setflag FLAG_SN_HIDE_HQ_CYRUS
	goto_if_lt VAR_SINNOH_STORY, 31, GalacticHQ_4F_EventScript_SNVis_HQ_CYRUS_End
	goto_if_defeated TRAINER_ABIGAIL_5, GalacticHQ_4F_EventScript_SNVis_HQ_CYRUS_End
	clearflag FLAG_SN_HIDE_HQ_CYRUS
GalacticHQ_4F_EventScript_SNVis_HQ_CYRUS_End:
	return

GalacticHQ_4F_EventScript_SNCyrus::
	lock
	faceplayer
	msgbox GalacticHQ_4F_EventScript_SNCyrus_Intro, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox GalacticHQ_4F_Text_SNIKnowWhy, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ABIGAIL_5, GalacticHQ_4F_EventScript_SNCyrus_Defeat
	msgbox GalacticHQ_4F_EventScript_SNCyrus_Post, MSGBOX_DEFAULT
	msgbox GalacticHQ_4F_EventScript_SNCyrus_Post2, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FacePlayer
	waitmovement 0
	msgbox GalacticHQ_4F_Text_SNWarpPanel, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SN_HIDE_HQ_CYRUS
	@ Age of Legends (handoff 02, item 6): no Spear Pillar visit before the
	@ League. Skip straight past it (33); the final war happens after Cynthia.
	setvar VAR_SINNOH_STORY, 33
	setflag FLAG_SN_GALACTIC_LEFT_LAKE_VALOR
	sn_walkto VAR_LAST_TALKED, 9, 3, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement 0
	playse SE_EXIT
	removeobject VAR_LAST_TALKED
	call AoL_EventScript_HQSilver
	release
	end
GalacticHQ_4F_EventScript_SNCyrus_Intro:
	.string "Cyrus: ...So, you’ve come.\p"
	.string "What I tell my followers is a lie,\n"
	.string "of course.\p"
	.string "It’s true insofar as my intention is to\n"
	.string "create a new world.\p"
	.string "But that world isn’t for the likes of\n"
	.string "Team Galactic.\p"
	.string "I seek an entirely new world solely for\n"
	.string "myself.\p"
	.string "If not, it could never be the complete\n"
	.string "and perfect world.\p"
	.string "You’ve seen my minions of Team\n"
	.string "Galactic.\p"
	.string "You yourself must know that they are\n"
	.string "uniformly useless and incomplete.$"

GalacticHQ_4F_EventScript_SNCyrus_Defeat:
	.string "Cyrus: ...$"

GalacticHQ_4F_EventScript_SNCyrus_Post:
	.string "Cyrus: I see. You are indeed strong.\p"
	.string "And the basis of your power is your\n"
	.string "compassion toward Pokémon.\p"
	.string "...How wasteful... Such emotions are but\n"
	.string "mere illusions.\p"
	.string "And, like all illusions, they fade over\n"
	.string "time until death banishes them\l"
	.string "forever.\p"
	.string "That is why I have abandoned all\n"
	.string "emotions as useless sentimentality.\p"
	.string "...But that doesn’t matter. I doubt you\n"
	.string "will ever understand my position.\p"
	.string "That said, I recognize that you are\n"
	.string "strong and courageous to come alone.\p"
	.string "So I will tell you this much.$"

GalacticHQ_4F_EventScript_SNCyrus_Post2:
	.string "Cyrus: Do you know what a Master\n"
	.string "Ball is? It catches anything.\p"
	.string "I hold several. They are reserved\n"
	.string "for beings far beyond your reach.\p"
	.string "Unlike you Trainers, I do not make\n"
	.string "Pokémon my friends or partners.\p"
	.string "Unlike other Team Galactic members, I\n"
	.string "don’t use Pokémon as tools.\p"
	.string "Instead, I make the power of Pokémon\n"
	.string "my own.$"

GalacticHQ_4F_Text_SNIKnowWhy:
	.string "I know why you’re here. I can sense it\n"
	.string "in you.\p"
	.string "It’s about Uxie, Mesprit, and Azelf,\n"
	.string "correct? You want to save them...\p"
	.string "You are too late. I have taken what\n"
	.string "I needed from them.\p"
	.string "They have been handed to our allies,\n"
	.string "and sent on to Mt. Coronet.\p"
	.string "But, I must say... You are a remarkable\n"
	.string "specimen.\p"
	.string "Those Pokémon have nothing to do with\n"
	.string "you, do they?\p"
	.string "But still you came to rescue them out\n"
	.string "of pity?\p"
	.string "Such pitifully useless emotions... It’s\n"
	.string "illogical and irrational.\p"
	.string "Pity and compassion are products of\n"
	.string "the weak and faulty human heart.\p"
	.string "You were compelled to come here by\n"
	.string "such vacuous sentimentality!\p"
	.string "I will make you regret paying heed to\n"
	.string "your heart!$"

@ Age of Legends test 108: the lake trio aren't here to be freed. They're already on
@ their way to MT. CORONET, where MEWTWO holds them in the war. The machines are empty.
GalacticHQ_4F_Text_SNWarpPanel:
	.string "Look at the machines ahead, if you\n"
	.string "must. You will find them empty.\p"
	.string "My allies are gathering far greater\n"
	.string "power.\p"
	.string "When all is ready, the peak of Mt.\n"
	.string "Coronet will see a new world born.$"
