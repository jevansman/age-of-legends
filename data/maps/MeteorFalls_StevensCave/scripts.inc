MeteorFalls_StevensCave_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MeteorFalls_StevensCave_OnTransitionAoL
	map_script MAP_SCRIPT_ON_RESUME, MeteorFalls_StevensCave_OnResumeAoL
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MeteorFalls_StevensCave_OnFrameAoL
	.byte 0

MeteorFalls_StevensCave_OnFrameAoL:
	map_script_2 VAR_TEMP_7, 1, MeteorFalls_StevensCave_EventScript_JirachiFloat
	.2byte 0

MeteorFalls_StevensCave_EventScript_Steven::
	lock
	goto_if_set FLAG_DEFEATED_METEOR_FALLS_STEVEN, MeteorFalls_StevensCave_EventScript_Defeated
	waitse
	playse SE_PIN
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MeteorFalls_StevensCave_Text_ShouldKnowHowGoodIAmExpectWorst, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_HOENN_STEVEN, MeteorFalls_StevensCave_Text_StevenDefeat
	msgbox MeteorFalls_StevensCave_Text_MyPredictionCameTrue, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_METEOR_FALLS_STEVEN
	release
	end

MeteorFalls_StevensCave_EventScript_Defeated::
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MeteorFalls_StevensCave_Text_FindRowan, MSGBOX_DEFAULT
	release
	end

MeteorFalls_StevensCave_Text_ShouldKnowHowGoodIAmExpectWorst:
	.string "Steven: So you found me, {PLAYER}.\p"
	.string "Brendan has already left for\n"
	.string "Sinnoh. There's something there he\l"
	.string "needs to see for himself.\p"
	.string "Before I follow him, I wanted to\n"
	.string "see one thing with my own eyes.\p"
	.string "Just how strong Hoenn's new\n"
	.string "Champion really is.\p"
	.string "I won't hold back.\n"
	.string "Expect the worst!$"

MeteorFalls_StevensCave_Text_StevenDefeat:
	.string "You…\n"
	.string "I had no idea you'd become so strong…$"

MeteorFalls_StevensCave_Text_MyPredictionCameTrue:
	.string "Steven: Groudon, Kyogre and\n"
	.string "Rayquaza weren't their ultimate\l"
	.string "objective.\p"
	.string "They were stepping stones.\p"
	.string "Ancient Sinnoh speaks of Pokémon\n"
	.string "capable of governing time and\l"
	.string "space, and something even greater\l"
	.string "that existed before either.\p"
	.string "If Giovanni has discovered what we\n"
	.string "have, Sinnoh is already in danger.\p"
	.string "You need to find Professor Rowan.\n"
	.string "Brendan and I will meet you there.$"


MeteorFalls_StevensCave_Text_FindRowan:
	.string "Steven: Find Professor Rowan in\n"
	.string "Sinnoh. Brendan and I will meet\l"
	.string "you there.$"
