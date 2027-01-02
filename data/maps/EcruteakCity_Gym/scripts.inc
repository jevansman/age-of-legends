EcruteakCity_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EcruteakCity_Gym_OnTransition
	.byte 0

@ Age of Legends test 137: like Heart Gold and Soul Silver, Morty is down in the Burned Tower until
@ you've been there and seen Entei (FLAG_AOL_BURNED_TOWER_DONE).
EcruteakCity_Gym_OnTransition:
	goto_if_set FLAG_AOL_BURNED_TOWER_DONE, EcruteakCity_Gym_OnTransitionEnd
	goto_if_set FLAG_JOHTO_BADGE04_GET, EcruteakCity_Gym_OnTransitionEnd
	setflag FLAG_TEMP_1
EcruteakCity_Gym_OnTransitionEnd:
	end

EcruteakCity_Gym_EventScript_Chat1::
	lock
	faceplayer
	goto_if_set FLAG_AOL_BURNED_TOWER_DONE, EcruteakCity_Gym_EventScript_Chat1Normal
	goto_if_set FLAG_JOHTO_BADGE04_GET, EcruteakCity_Gym_EventScript_Chat1Normal
	msgbox AoL_Text_EcruteakGymMortyAway, MSGBOX_DEFAULT
	release
	end
EcruteakCity_Gym_EventScript_Chat1Normal:
	msgbox Johto_EcruteakCity_GymGuideText, MSGBOX_DEFAULT
	release
	end

EcruteakCity_Gym_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_JEFFREY, Johto_SageJeffreySeenText, Johto_SageJeffreyBeatenText
	msgbox Johto_SageJeffreyAfterBattleText, MSGBOX_AUTOCLOSE
	end

EcruteakCity_Gym_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_MARTHA, Johto_MediumMarthaSeenText, Johto_MediumMarthaBeatenText
	msgbox Johto_MediumMarthaAfterBattleText, MSGBOX_AUTOCLOSE
	end

EcruteakCity_Gym_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_PING, Johto_SagePingSeenText, Johto_SagePingBeatenText
	msgbox Johto_SagePingAfterBattleText, MSGBOX_AUTOCLOSE
	end

EcruteakCity_Gym_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_GRACE, Johto_MediumGraceSeenText, Johto_MediumGraceBeatenText
	msgbox Johto_MediumGraceAfterBattleText, MSGBOX_AUTOCLOSE
	end

@ Four Regions: MORTY, Johto's gym leader no. 4. STORY: the author's story can add to this.
EcruteakCity_Gym_EventScript_Leader6::
	aol_rematch_check 1, AoL_EventScript_RM_MORTY @ Age of Legends test 152
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_BADGE04_GET, EcruteakCity_Gym_EventScript_Leader6_Defeated
	msgbox Johto_MortyIntroText, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_MORTY_1, Johto_MortyWinLossText
	message EcruteakCity_Gym_EventScript_Leader6_Text_GotBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_JOHTO_BADGE04_GET
	giveitem ITEM_TM_SHADOW_BALL @ test 131: no SURF here any more (you've had it since the SAFARI ZONE)
	msgbox EcruteakCity_Gym_EventScript_Leader6_Text_AfterBadge, MSGBOX_DEFAULT
	msgbox AoL_Text_JohtoBlock_MortyWayOpen, MSGBOX_DEFAULT
	release
	end

EcruteakCity_Gym_EventScript_Leader6_Defeated:
	msgbox Johto_MortyFightDoneText, MSGBOX_DEFAULT
	release
	end

EcruteakCity_Gym_EventScript_Leader6_Text_GotBadge:
	.string "{PLAYER} received the Fog Badge\n"
	.string "from Morty.$"

EcruteakCity_Gym_EventScript_Leader6_Text_AfterBadge:
	.string "Morty: That TM is Shadow Ball.\n"
	.string "It can lower the foe's Sp. Def.$"

Johto_EcruteakCity_GymGuideText:
	.string "Hey, Champ! You're almost\n"
	.string "halfway there!\p"
	.string "Trainers here use Ghost and\n"
	.string "Dark-type Pokémon.\p"
	.string "Morty's Ghosts love to burn you, then\n"
	.string "sit back and wait.\p"
	.string "Normal and Fighting-type moves go\n"
	.string "straight through most of them.\p"
	.string "And don't take your eyes off his\n"
	.string "Haunter!$"

Johto_SageJeffreyAfterBattleText:
	.string "Where did Pokémon come from?$"

Johto_SageJeffreySeenText:
	.string "I spent the spring with my\n"
	.string "Pokémon.\p"
	.string "Then summer, fall, and winter...\p"
	.string "Then spring came again.\n"
	.string "We've been together a long time.$"

Johto_SageJeffreyBeatenText:
	.string "Wins and losses--I've known\n"
	.string "them both.$"

Johto_MediumMarthaAfterBattleText:
	.string "The one who wants to win the\n"
	.string "most is the one who will!$"

Johto_MediumMarthaSeenText:
	.string "I shall win!$"

Johto_MediumMarthaBeatenText:
	.string "I... I... I lost!$"

Johto_SagePingAfterBattleText:
	.string "We use Ghost-type Pokémon.\p"
	.string "No Normal-type attacks can\n"
	.string "harm them!$"

Johto_SagePingSeenText:
	.string "Can you inflict any damage\n"
	.string "on our Pokémon?$"

Johto_SagePingBeatenText:
	.string "Ah! Well done!$"

Johto_MediumGraceAfterBattleText:
	.string "Fine. I'll tell you the secret\n"
	.string "of the shadows.\p"
	.string "The path is right in front of\n"
	.string "your eyes!$"

Johto_MediumGraceSeenText:
	.string "Stumped by our dark corridors?\n"
	.string "Defeat me if you want a hint!$"

Johto_MediumGraceBeatenText:
	.string "Wha-what?$"

Johto_MortyFightDoneText:
	.string "I see...\p"
	.string "Your journey has taken you to\n"
	.string "far-off places.\p"
	.string "You've witnessed more than I\n"
	.string "ever have.\p"
	.string "I envy you for that...$"

Johto_MortyIntroText:
	.string "Good of you to have come.\p"
	.string "Here in Ecruteak, Pokémon have\n"
	.string "always been revered.\p"
	.string "It's said that a rainbow-colored\n"
	.string "Pokémon will come down to\l"
	.string "appear before a true Trainer.\p"
	.string "I believed that tale, so I've\n"
	.string "trained here in secret.\p"
	.string "As a result, I can now see what\n"
	.string "others cannot.\p"
	.string "Just a bit more...\p"
	.string "With a little more, I could see\n"
	.string "a future where I meet the\l"
	.string "rainbow-colored Pokémon.\p"
	.string "You're going to help me reach\n"
	.string "that level!$"

Johto_MortyWinLossText:
	.string "I'm not good enough yet...\p"
	.string "All right. This Badge is yours.$"

@ Chapter 4 notes: "No point in anyone in the games saying what level pokemon will obey you."

AoL_Text_EcruteakGymMortyAway:
	.string "Yo, Champ in the making!\p"
	.string "Bad news. Morty isn't here.\p"
	.string "He went down into the Burned Tower\n"
	.string "again. Said he could feel something\l"
	.string "stirring under the ash.\p"
	.string "Go and find him if you want your battle!$"
