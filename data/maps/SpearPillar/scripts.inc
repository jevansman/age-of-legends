SpearPillar_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SpearPillar_OnTransitionSN
	map_script MAP_SCRIPT_ON_LOAD, SpearPillar_OnLoadAoL
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SpearPillar_OnFrameAoL
	map_script MAP_SCRIPT_ON_RESUME, SpearPillar_OnResumeAoL
	.byte 0

@ test 106: the war's crowd after a Continue (ON_TRANSITION doesn't run then)
SpearPillar_OnResumeAoL:
	goto_if_eq VAR_AOL_WAR, 0, SpearPillar_OnResumeAoLEnd
	goto_if_ge VAR_AOL_WAR, 7, AoL_EventScript_HeavenStairsOnResume
	setvar VAR_0x8004, 6
	special AoL_CrowdEnsure
	call AoL_EventScript_WarPlatesOnResume
	@ test 107: the war opens the moment you arrive (you and GOLD fly in on HO-OH), so you're out of sight until then
	goto_if_ne VAR_AOL_WAR, 1, SpearPillar_OnResumeAoLEnd
	setvar VAR_TEMP_6, 1
	setvar VAR_0x8004, 0
	special AoL_SetPlayerVisible
SpearPillar_OnResumeAoLEnd:
	end

SpearPillar_OnFrameAoL:
	map_script_2 VAR_TEMP_5, 7, AoL_EventScript_WarFinale
	map_script_2 VAR_TEMP_6, 1, AoL_EventScript_WarSPOpening
	.2byte 0

@ Age of Legends: the Hall of Origin is kept for after the whole game. The carved door at
@ the head of the summit opens once you have won the WORLD TOURNAMENT and caught every other POKeMON.
SpearPillar_OnLoadAoL:
	call AoL_EventScript_HeavenStairsOnLoad @ test 190: the door never opens; the flute calls a stairway instead
	call AoL_EventScript_WarPlatesOnLoad
	call AoL_EventScript_WarPenOnLoad
	end

SpearPillar_EventScript_CarvedDoor::
	msgbox SpearPillar_Text_CarvedDoorSealed, MSGBOX_SIGN
	end

SpearPillar_Text_CarvedDoorSealed:
	.string "A door carved into the mountain.\n"
	.string "It won't move an inch.$"

SpearPillar_OnTransitionSN:
	call SpearPillar_EventScript_SNVis_SP_BARRY
	call SpearPillar_EventScript_SNVis_SP_GRUNT1
	call SpearPillar_EventScript_SNVis_SP_GRUNT2
	call SpearPillar_EventScript_SNVis_SP_MARS
	call SpearPillar_EventScript_SNVis_SP_JUPITER
	call SpearPillar_EventScript_SNVis_SP_CYRUS
	@ Age of Legends: no postgame Dialga/Palkia here; the final war will use them.
	setflag FLAG_SN_HIDE_DIALGA
	setflag FLAG_SN_HIDE_PALKIA
	call AoL_EventScript_WarTrioGfx
	call AoL_EventScript_WarSPSetup
	call SpearPillar_EventScript_AzureFluteVis
	end

@ Age of Legends test 123: CYRUS's AZURE FLUTE lies where he stood to play it, once the war is over (my call: the
@ flute that calls ARCEUS in the HALL OF ORIGIN; data/maps/HallOfOrigin/scripts.inc)
SpearPillar_EventScript_AzureFluteVis:
	setflag FLAG_AOL_HIDE_AZURE_FLUTE
	goto_if_unset FLAG_AOL_WAR_OVER, Common_EventScript_NopReturn
	goto_if_set FLAG_AOL_GOT_AZURE_FLUTE, Common_EventScript_NopReturn
	clearflag FLAG_AOL_HIDE_AZURE_FLUTE
	return

SpearPillar_EventScript_AzureFlute::
	lock
	msgbox SpearPillar_Text_AzureFlute1, MSGBOX_DEFAULT
	giveitem ITEM_AZURE_FLUTE
	setflag FLAG_AOL_GOT_AZURE_FLUTE
	removeobject LOCALID_SP_AZURE_FLUTE
	setflag FLAG_AOL_HIDE_AZURE_FLUTE
	msgbox SpearPillar_Text_AzureFlute2, MSGBOX_DEFAULT
	release
	end

SpearPillar_Text_AzureFlute1:
	.string "Something is lying on the stone\n"
	.string "where Cyrus stood…$"

SpearPillar_Text_AzureFlute2:
	.string "It's the flute Cyrus played to call\n"
	.string "Arceus down to the summit.\p"
	.string "Its notes seem to echo from far\n"
	.string "above the summit…$"

SpearPillar_EventScript_SNVis_SP_GRUNT1:
	setflag FLAG_SN_HIDE_SP_GRUNT1
	goto_if_lt VAR_SINNOH_STORY, 32, SpearPillar_EventScript_SNVis_SP_GRUNT1_End
	goto_if_ge VAR_SINNOH_STORY, 33, SpearPillar_EventScript_SNVis_SP_GRUNT1_End
	goto_if_defeated TRAINER_DYLAN_1, SpearPillar_EventScript_SNVis_SP_GRUNT1_End
	clearflag FLAG_SN_HIDE_SP_GRUNT1
SpearPillar_EventScript_SNVis_SP_GRUNT1_End:
	return

SpearPillar_EventScript_SNVis_SP_GRUNT2:
	setflag FLAG_SN_HIDE_SP_GRUNT2
	goto_if_lt VAR_SINNOH_STORY, 32, SpearPillar_EventScript_SNVis_SP_GRUNT2_End
	goto_if_ge VAR_SINNOH_STORY, 33, SpearPillar_EventScript_SNVis_SP_GRUNT2_End
	goto_if_defeated TRAINER_DYLAN_2, SpearPillar_EventScript_SNVis_SP_GRUNT2_End
	clearflag FLAG_SN_HIDE_SP_GRUNT2
SpearPillar_EventScript_SNVis_SP_GRUNT2_End:
	return

SpearPillar_EventScript_SNVis_SP_MARS:
	setflag FLAG_SN_HIDE_SP_MARS
	goto_if_lt VAR_SINNOH_STORY, 32, SpearPillar_EventScript_SNVis_SP_MARS_End
	goto_if_ge VAR_SINNOH_STORY, 33, SpearPillar_EventScript_SNVis_SP_MARS_End
	goto_if_defeated TRAINER_DYLAN_3, SpearPillar_EventScript_SNVis_SP_MARS_End
	clearflag FLAG_SN_HIDE_SP_MARS
SpearPillar_EventScript_SNVis_SP_MARS_End:
	return

SpearPillar_EventScript_SNVis_SP_JUPITER:
	setflag FLAG_SN_HIDE_SP_JUPITER
	goto_if_lt VAR_SINNOH_STORY, 32, SpearPillar_EventScript_SNVis_SP_JUPITER_End
	goto_if_ge VAR_SINNOH_STORY, 33, SpearPillar_EventScript_SNVis_SP_JUPITER_End
	goto_if_defeated TRAINER_DYLAN_4, SpearPillar_EventScript_SNVis_SP_JUPITER_End
	clearflag FLAG_SN_HIDE_SP_JUPITER
SpearPillar_EventScript_SNVis_SP_JUPITER_End:
	return

SpearPillar_EventScript_SNVis_SP_CYRUS:
	setflag FLAG_SN_HIDE_SP_CYRUS
	goto_if_lt VAR_SINNOH_STORY, 32, SpearPillar_EventScript_SNVis_SP_CYRUS_End
	goto_if_ge VAR_SINNOH_STORY, 33, SpearPillar_EventScript_SNVis_SP_CYRUS_End
	clearflag FLAG_SN_HIDE_SP_CYRUS
SpearPillar_EventScript_SNVis_SP_CYRUS_End:
	return

SpearPillar_EventScript_SNCyrus::
	lock
	faceplayer
	msgbox SpearPillar_EventScript_SNCyrus_T1, MSGBOX_DEFAULT
	msgbox SpearPillar_EventScript_SNCyrus_T2, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_DYLAN_5, SpearPillar_EventScript_SNCyrus_Defeat
	msgbox SpearPillar_EventScript_SNCyrus_T3, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SN_HIDE_SP_CYRUS
	fadescreen FADE_FROM_BLACK
	msgbox SpearPillar_EventScript_SNCyrus_T4, MSGBOX_DEFAULT
	closemessage
	@ Age of Legends (28 Nov): GIRATINA only shows its shadow here. It comes through for real in the
	@ final war, and can be caught at TURNBACK CAVE once the war is over.
	waitse
	playmoncry SPECIES_GIRATINA, CRY_MODE_ENCOUNTER
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	waitmoncry
	setvar VAR_SINNOH_STORY, 33
	release
	end
SpearPillar_EventScript_SNCyrus_T1:
	.string "Cyrus: ... ...\p"
	.string "Everything is ready for the creation\n"
	.string "of a new world.\p"
	.string "Now, all will end. And everything will\n"
	.string "begin.\p"
	.string "With this, the Red Chain made from the\n"
	.string "crystals of the three lake Pokémon...\p"
	.string "And this, the Red Chain I replicated\n"
	.string "with technological means...\p"
	.string "With these Red Chains I will pry open\n"
	.string "the portal to another dimension.\p"
	.string "I command that you unleash your power\n"
	.string "for me...$"

SpearPillar_EventScript_SNCyrus_T2:
	.string "Cyrus: I’ve waited so long for this\n"
	.string "moment, Dialga and Palkia.\p"
	.string "Shaping this world is a double spiral of\n"
	.string "time and space.\p"
	.string "Yes, the very things that you have the\n"
	.string "ability to control!\p"
	.string "You will do my bidding! I will have your\n"
	.string "abilities as mine!\p"
	.string "With the power I wield, I will create an\n"
	.string "entirely new world!$"

SpearPillar_EventScript_SNCyrus_Defeat:
	.string "Cyrus: ...How can this be?$"

SpearPillar_EventScript_SNCyrus_T3:
	.string "Cyrus: ...I should have expected as\n"
	.string "much.\p"
	.string "Uxie, “The Being of Knowledge.”\p"
	.string "Azelf, “The Being of Willpower.”\p"
	.string "And Mesprit, “The Being of Emotion”...$"

SpearPillar_EventScript_SNCyrus_T4:
	.string "Cyrus: Interesting.\p"
	.string "So, there is a Pokémon that can only\n"
	.string "appear as a shadow.$"

SpearPillar_EventScript_SNSPGrunts::
	goto_if_set FLAG_SN_HIDE_SP_GRUNT1, SpearPillar_EventScript_SNSPGrunts_End
	lockall
	applymovement LOCALID_SN_SP_GRUNT_F, Common_Movement_WalkInPlaceRight
	applymovement LOCALID_SN_SP_GRUNT_M, Common_Movement_WalkInPlaceLeft
	waitmovement 0
	setvar VAR_0x8004, PARTY_SIZE
	specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	goto_if_lt VAR_RESULT, 2, SpearPillar_EventScript_SNSPGruntsOnlyOne
	msgbox SpearPillar_Text_SNGruntsIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_two_trainers_sn TRAINER_DYLAN_1, SpearPillar_EventScript_SNSPGrunts_DA, TRAINER_DYLAN_2, SpearPillar_EventScript_SNSPGrunts_DB
	msgbox SpearPillar_EventScript_SNSPGrunts_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SN_SP_GRUNT_F
	removeobject LOCALID_SN_SP_GRUNT_M
	setflag FLAG_SN_HIDE_SP_GRUNT1
	setflag FLAG_SN_HIDE_SP_GRUNT2
	fadescreen FADE_FROM_BLACK
	releaseall
SpearPillar_EventScript_SNSPGrunts_End:
	end

SpearPillar_EventScript_SNSPGruntsOnlyOne:
	msgbox SpearPillar_Text_SNGruntsOnlyOne, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	applymovement LOCALID_SN_SP_GRUNT_F, Common_Movement_FaceDown
	applymovement LOCALID_SN_SP_GRUNT_M, Common_Movement_FaceDown
	waitmovement 0
	releaseall
	end

SpearPillar_Text_SNGruntsIntro:
	.string "Our boss is about to do something\n"
	.string "spectacular!\p"
	.string "Don’t get in the way! Of course you\n"
	.string "will, won’t you?\p"
	.string "That’s why the two of us will team up to\n"
	.string "take you down in an epic duel!$"

SpearPillar_Text_SNGruntsOnlyOne:
	.string "Our boss is about to do something\n"
	.string "spectacular!\p"
	.string "Don’t get in the way! Of course you\n"
	.string "will, won’t you?\p"
	.string "That’s why the two of us will team up to\n"
	.string "take you down in an epic duel!\p"
	.string "What? You only have one Pokémon? Bah,\n"
	.string "come back when you’re ready!$"

SpearPillar_EventScript_SNSPGrunts_DA:
	.string "Grunt: No way...!$"

SpearPillar_EventScript_SNSPGrunts_DB:
	.string "Grunt: We lost...?!$"

SpearPillar_EventScript_SNSPGrunts_After:
	.string "We are not capable of slowing you.\p"
	.string "We will let you pass so you can get\n"
	.string "pulverized by our bosses!$"

SpearPillar_EventScript_SNSPCommanders::
	@ Age of Legends: Barry no longer turns up to tag in. Mars and Jupiter
	@ take you on together in a double battle.
	goto_if_set FLAG_SN_HIDE_SP_MARS, SpearPillar_EventScript_SNSPCommanders_End
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_SN_SP_MARS, Common_Movement_ExclamationMark
	applymovement LOCALID_SN_SP_JUPITER, Common_Movement_ExclamationMark
	waitmovement 0
	setvar VAR_0x8004, PARTY_SIZE
	specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	goto_if_lt VAR_RESULT, 2, SpearPillar_EventScript_SNSPCommandersOnlyOne
	msgbox SpearPillar_EventScript_SNSPCommanders_T1, MSGBOX_DEFAULT
	msgbox SpearPillar_EventScript_SNSPCommanders_T2, MSGBOX_DEFAULT
	msgbox SpearPillar_EventScript_SNSPCommanders_T6, MSGBOX_DEFAULT
	closemessage
SpearPillar_EventScript_SNSPCommanders_Battle:
	trainerbattle_two_trainers_sn TRAINER_DYLAN_3, SpearPillar_EventScript_SNSPCommanders_DA, TRAINER_DYLAN_4, SpearPillar_EventScript_SNSPCommanders_DB
SpearPillar_EventScript_SNSPCommanders_Won:
	msgbox SpearPillar_EventScript_SNSPCommanders_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SN_SP_MARS
	removeobject LOCALID_SN_SP_JUPITER
	setflag FLAG_SN_HIDE_SP_MARS
	setflag FLAG_SN_HIDE_SP_JUPITER
	special HealPlayerParty
	fadescreen FADE_FROM_BLACK
	playfanfare MUS_HEAL
	msgbox SpearPillar_EventScript_SNSPCommanders_T8, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	releaseall
SpearPillar_EventScript_SNSPCommanders_End:
	end

SpearPillar_EventScript_SNSPCommandersOnlyOne:
	msgbox SpearPillar_Text_SNCommandersOnlyOne, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
	end

SpearPillar_Text_SNCommandersOnlyOne:
	.string "Mars: Only one Pokémon that can\n"
	.string "battle? There are two of us!\p"
	.string "Come back when you can take on\n"
	.string "both of us at once!$"

SpearPillar_EventScript_SNSPBarryTalk::
	lock
	faceplayer
	msgbox SpearPillar_EventScript_SNSPCommanders_T9, MSGBOX_DEFAULT
	release
	end

SpearPillar_EventScript_SNSPCommanders_T1:
	.string "Mars: Where do you think you’re going?\n"
	.string "I won’t let you disturb our boss.\p"
	.string "If you’re not going to listen, you’ll\n"
	.string "have to go through me first.\p"
	.string "After all, you’ve made me look bad more\n"
	.string "times than I care to remember!$"

SpearPillar_EventScript_SNSPCommanders_T2:
	.string "Jupiter: And I’ll be next.\p"
	.string "You might be tough, but this time, the\n"
	.string "gloves are coming off!$"

SpearPillar_EventScript_SNSPCommanders_T6:
	.string "Jupiter: Two of us against one\n"
	.string "little kid? Fine by me.\p"
	.string "Let's battle, two-on-one!$"

SpearPillar_EventScript_SNSPCommanders_T8:
	.string "{PLAYER} caught their breath...\p"
	.string "{PLAYER}'s Pokémon were fully\n"
	.string "healed!$"

SpearPillar_EventScript_SNSPCommanders_T9:
	.string "Barry: Hey, {PLAYER}! This is it! It’s\n"
	.string "your show now!$"

SpearPillar_EventScript_SNSPCommanders_DA:
	.string "Mars: Oh, come on! Not again!$"

SpearPillar_EventScript_SNSPCommanders_DB:
	.string "Jupiter: Gah... you two are tough.$"

SpearPillar_EventScript_SNSPCommanders_After:
	.string "Jupiter: Fine. Go on ahead... Our boss\n"
	.string "will finish you off anyway!$"

SpearPillar_EventScript_SNVis_SP_BARRY:
	setflag FLAG_SN_HIDE_SP_BARRY
	goto SpearPillar_EventScript_SNVis_SP_BARRY_End
SpearPillar_EventScript_SNVis_SP_BARRY_End:
	return
