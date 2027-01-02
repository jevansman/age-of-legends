MahoganyTown_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MahoganyTown_Gym_OnFrameGate
	.byte 0

@ test 163: scene gate (tools/aol163/gates.py)
MahoganyTown_Gym_OnFrameGate:
	map_script_2 VAR_TEMP_9, 0, AoL_EventScript_SceneGateFrame_Mahogany
	.2byte 0

MahoganyTown_Gym_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_CLARISSA, Johto_MahoganyTown_Gym_Text_SkierClarissaSeen, Johto_MahoganyTown_Gym_Text_SkierClarissaBeaten
	msgbox Johto_MahoganyTown_Gym_Text_SkierClarissaAfter, MSGBOX_AUTOCLOSE
	end

MahoganyTown_Gym_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_BRAD, Johto_MahoganyTown_Gym_Text_BoarderBradSeen, Johto_MahoganyTown_Gym_Text_BoarderBradBeaten
	msgbox Johto_MahoganyTown_Gym_Text_BoarderBradAfter, MSGBOX_AUTOCLOSE
	end

MahoganyTown_Gym_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_RONALD, Johto_MahoganyTown_Gym_Text_BoarderRonaldSeen, Johto_MahoganyTown_Gym_Text_BoarderRonaldBeaten
	msgbox Johto_MahoganyTown_Gym_Text_BoarderRonaldAfter, MSGBOX_AUTOCLOSE
	end

MahoganyTown_Gym_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_DOUGLAS, Johto_MahoganyTown_Gym_Text_BoarderDouglasSeen, Johto_MahoganyTown_Gym_Text_BoarderDouglasBeaten
	msgbox Johto_MahoganyTown_Gym_Text_BoarderDouglasAfter, MSGBOX_AUTOCLOSE
	end

MahoganyTown_Gym_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_ROXANNE, Johto_MahoganyTown_Gym_Text_SkierRoxanneSeen, Johto_MahoganyTown_Gym_Text_SkierRoxanneBeaten
	msgbox Johto_MahoganyTown_Gym_Text_SkierRoxanneAfter, MSGBOX_AUTOCLOSE
	end

@ Four Regions: PRYCE, Johto's gym leader no. 7. STORY: the author's story can add to this.
MahoganyTown_Gym_EventScript_Leader6::
	aol_rematch_check 1, AoL_EventScript_RM_PRYCE @ Age of Legends test 152
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_BADGE07_GET, MahoganyTown_Gym_EventScript_Leader6_Defeated
	msgbox Johto_MahoganyTown_Gym_Text_PryceIntro, MSGBOX_DEFAULT
	specialvar VAR_RESULT, FourRegions_GetRegionBadgeCount
	goto_if_ge VAR_RESULT, 6, MahoganyTown_Gym_EventScript_Leader6_Team3
	goto_if_eq VAR_RESULT, 5, MahoganyTown_Gym_EventScript_Leader6_Team2
	trainerbattle_no_intro TRAINER_JOHTO_PRYCE_1, Johto_MahoganyTown_Gym_Text_PryceImpressed
	goto MahoganyTown_Gym_EventScript_Leader6_Won
MahoganyTown_Gym_EventScript_Leader6_Team2:
	trainerbattle_no_intro TRAINER_JOHTO_PRYCE_1_2, Johto_MahoganyTown_Gym_Text_PryceImpressed
	goto MahoganyTown_Gym_EventScript_Leader6_Won
MahoganyTown_Gym_EventScript_Leader6_Team3:
	trainerbattle_no_intro TRAINER_JOHTO_PRYCE_1_3, Johto_MahoganyTown_Gym_Text_PryceImpressed
MahoganyTown_Gym_EventScript_Leader6_Won:
	message MahoganyTown_Gym_EventScript_Leader6_Text_GotBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_JOHTO_BADGE07_GET
	giveitem ITEM_TM_HAIL
	msgbox MahoganyTown_Gym_EventScript_Leader6_Text_AfterBadge, MSGBOX_DEFAULT
	msgbox AoL_Text_JohtoBlock_PryceWayOpen, MSGBOX_DEFAULT
	release
	end

MahoganyTown_Gym_EventScript_Leader6_Defeated:
	msgbox Johto_MahoganyTown_Gym_Text_CherishPokemon, MSGBOX_DEFAULT
	release
	end

MahoganyTown_Gym_EventScript_Leader6_Text_GotBadge:
	.string "{PLAYER} received the Glacier Badge\n"
	.string "from Pryce.$"

MahoganyTown_Gym_EventScript_Leader6_Text_AfterBadge:
	.string "Pryce: Take this too.\n"
	.string "You've earned it.$"

MahoganyTown_Gym_EventScript_Chat7::
	lock
	faceplayer
	msgbox Johto_MahoganyTown_Gym_Text_Guide, MSGBOX_DEFAULT
	release
	end

Johto_MahoganyTown_Gym_Text_SkierClarissaAfter:
	.string "I shouldn't have been bragging\n"
	.string "about my skiing…$"

Johto_MahoganyTown_Gym_Text_SkierClarissaSeen:
	.string "Check out my parallel turn!$"

Johto_MahoganyTown_Gym_Text_SkierClarissaBeaten:
	.string "No! You made me wipe out!$"

Johto_MahoganyTown_Gym_Text_BoarderBradAfter:
	.string "This Gym is great.\n"
	.string "I love boarding with my\l"
	.string "Pokémon!$"

Johto_MahoganyTown_Gym_Text_BoarderBradSeen:
	.string "This Gym has a slippery floor.\p"
	.string "It's fun, isn't it?\p"
	.string "But hey--we're not playing\n"
	.string "games here!$"

Johto_MahoganyTown_Gym_Text_BoarderBradBeaten:
	.string "Do you see how serious we are?$"

Johto_MahoganyTown_Gym_Text_BoarderRonaldAfter:
	.string "I think there's a move a\n"
	.string "Pokémon can use while it's\l"
	.string "frozen.$"

Johto_MahoganyTown_Gym_Text_BoarderRonaldSeen:
	.string "I'll freeze your Pokémon,\n"
	.string "so you can't do a thing!$"

Johto_MahoganyTown_Gym_Text_BoarderRonaldBeaten:
	.string "Darn. I couldn't do a thing.$"

Johto_MahoganyTown_Gym_Text_BoarderDouglasAfter:
	.string "The secret behind Pryce's power…\p"
	.string "He meditates under a waterfall\n"
	.string "daily to strengthen his mind\l"
	.string "and body.$"

Johto_MahoganyTown_Gym_Text_BoarderDouglasSeen:
	.string "I know Pryce's secret.$"

Johto_MahoganyTown_Gym_Text_BoarderDouglasBeaten:
	.string "OK. I'll tell you Pryce's secret.$"

Johto_MahoganyTown_Gym_Text_SkierRoxanneAfter:
	.string "If you don't skate with precision,\n"
	.string "you won't get far in this Gym.$"

Johto_MahoganyTown_Gym_Text_SkierRoxanneSeen:
	.string "To get to Pryce, our Gym Leader,\n"
	.string "you need to think before you skate.$"

Johto_MahoganyTown_Gym_Text_SkierRoxanneBeaten:
	.string "I wouldn't lose to you in skiing!$"

Johto_MahoganyTown_Gym_Text_CherishPokemon:
	.string "When the ice and snow melt,\n"
	.string "spring arrives.\p"
	.string "You and your Pokémon will be\n"
	.string "together for many years to come.\p"
	.string "Cherish your time together!$"

Johto_MahoganyTown_Gym_Text_PryceIntro:
	.string "Pokémon have many experiences\n"
	.string "in their lives, just like we do.\p"
	.string "I, too, have seen and suffered\n"
	.string "much in my life.\p"
	.string "Since I am your elder, let me\n"
	.string "show you what I mean.\p"
	.string "I have been with Pokémon since\n"
	.string "before you were born.\p"
	.string "I do not lose easily.\p"
	.string "I, Pryce--the winter Trainer--\n"
	.string "shall demonstrate my power!$"

Johto_MahoganyTown_Gym_Text_PryceImpressed:
	.string "Ah, I am impressed by your\n"
	.string "prowess.\p"
	.string "With your strong will, I know you\n"
	.string "will overcome all life's obstacles.\p"
	.string "You are worthy of this Badge!$"

Johto_MahoganyTown_Gym_Text_Guide:
	.string "Pryce is a veteran who has\n"
	.string "trained Pokémon for some 50 years.\p"
	.string "He's got a solid lineup of\n"
	.string "Pokémon to cover whatever\l"
	.string "you bring his way.\p"
	.string "Fire is a good place to start, but\n"
	.string "half his team is at home in the water!$"

