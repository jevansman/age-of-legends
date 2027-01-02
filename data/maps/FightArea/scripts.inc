FightArea_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FightArea_OnTransitionSN
	map_script MAP_SCRIPT_ON_LOAD, AoL_EventScript_FATowerOnLoad
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, FightArea_OnWarpAoL
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FightArea_OnFrameAoL
	.byte 0

@ Age of Legends, Chapter 4 notes s8: the final war's second cutaway. ARCEUS's Judgment takes out the BATTLE TOWER too
@ (VAR_AOL_WAR_SCENE 10; see age_of_legends_war.inc). ARCEUS's music carries on through it.
FightArea_OnWarpAoL:
	map_script_2 VAR_AOL_WAR_SCENE, 10, AoL_EventScript_WarBattleTowerHide
	.2byte 0

FightArea_OnFrameAoL:
	map_script_2 VAR_AOL_WAR_SCENE, 10, AoL_EventScript_WarBattleTower
	map_script_2 VAR_TEMP_9, 1, AoL_EventScript_FATowerFirstLook
	.2byte 0

FightArea_EventScript_PtNpc1::
	msgbox FightArea_Text_PtNpc1, MSGBOX_NPC
	end

FightArea_Text_PtNpc1:
	.string "Whenever I go to a new place, I get\n"
	.string "excited over what I might discover.\p"
	.string "But places I've visited before...\p"
	.string "Even those places thrill me with new\n"
	.string "discoveries!$"

FightArea_EventScript_PtNpc2::
	msgbox FightArea_Text_PtNpc2, MSGBOX_NPC
	end

FightArea_Text_PtNpc2:
	.string "Because of the volcano, the land\n"
	.string "around here is craggy.\p"
	.string "The rough terrain and all the ups and\n"
	.string "downs make it hard to hike.$"

FightArea_EventScript_PtNpc3::
	@ Age of Legends test 111: the BATTLE TOWER is TEAM GALACTIC's base until you shut their drill down
	goto_if_set FLAG_AOL_GBASE_DRILL_OFF, FightArea_EventScript_PtNpc3_After
	msgbox FightArea_Text_PtNpc3, MSGBOX_NPC
	end

FightArea_EventScript_PtNpc3_After::
	msgbox FightArea_Text_PtNpc3_After, MSGBOX_NPC
	end

FightArea_Text_PtNpc3:
	.string "Team Galactic took over the Battle\n"
	.string "Tower. Nobody's allowed in any more.\p"
	.string "They built a whole radio tower on\n"
	.string "top of it, great big dish and all.\p"
	.string "And there's this rumbling coming up\n"
	.string "from under the ground...$"

FightArea_Text_PtNpc3_After:
	.string "Team Galactic cleared out of the\n"
	.string "Battle Tower in a big hurry.\p"
	.string "That rumbling has stopped, too…\p"
	.string "But that tower on top is still\n"
	.string "humming away, day and night.$"

FightArea_EventScript_PtNpc4::
	msgbox FightArea_Text_PtNpc4, MSGBOX_NPC
	end

FightArea_Text_PtNpc4:
	.string "I've battled many Trainers over the\n"
	.string "years.\p"
	.string "I've gained some confidence in my\n"
	.string "skill levels, too.\p"
	.string "But the world is still a huge place.\n"
	.string "It's not easy to win in life!$"

FightArea_EventScript_PtNpc5::
	msgbox FightArea_Text_PtNpc5, MSGBOX_NPC
	end

FightArea_Text_PtNpc5:
	.string "The ferry only runs from Snowpoint.\n"
	.string "You have to really want to come here!$"

FightArea_EventScript_PtNpc6::
	msgbox FightArea_Text_PtNpc6, MSGBOX_NPC
	end

FightArea_Text_PtNpc6:
	.string "Your Pokémon are from Sinnoh, aren't\n"
	.string "they?\p"
	.string "They're not what we're used to seeing\n"
	.string "around here.$"

FightArea_EventScript_PtNpc7::
	lock
	faceplayer
	msgbox FightArea_Text_PtNpc7, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FightArea_EventScript_PtNpc7_No
	msgbox FightArea_Text_PtNpc7_Yes, MSGBOX_DEFAULT
	closemessage
	warp MAP_SNOWPOINT_CITY, 5, 57
	waitstate
	release
	end

FightArea_EventScript_PtNpc7_No:
	msgbox FightArea_Text_PtNpc7_No, MSGBOX_DEFAULT
	release
	end

FightArea_Text_PtNpc7:
	.string "What's up? Do you want to sail to\n"
	.string "Snowpoint City?$"

FightArea_Text_PtNpc7_Yes:
	.string "Aye, right! It's anchors aweigh, then!$"

FightArea_Text_PtNpc7_No:
	.string "Oh, right. You'd rather just fly\n"
	.string "everywhere in some big hurry.$"

FightArea_EventScript_PtNpc8::
	msgbox FightArea_Text_PtNpc8, MSGBOX_NPC
	end

FightArea_Text_PtNpc8:
	.string "There's no end to becoming tough!\p"
	.string "I just made that up, but it sounds\n"
	.string "kind of cool, huh?$"

FightArea_OnTransitionSN:
	call_if_eq VAR_AOL_WAR_SCENE, 10, AoL_EventScript_WarGoldenrodMusic
	call AoL_EventScript_FATowerSetup
	call FightArea_EventScript_SNVis_FA_MULTI
	call FightArea_EventScript_SNVis_FA_PALMER
	call FightArea_EventScript_SNVis_FA_BUCK
	call AoL_EventScript_FACandiceSetup  @ test 163: Candice, after Stark Mountain
	end

FightArea_EventScript_SNFisher::
	lock
	faceplayer
	goto_if_set FLAG_SN_RECEIVED_SUPER_ROD, FightArea_EventScript_SNFisher_Done
	msgbox FightArea_EventScript_SNFisher_Ask, MSGBOX_YESNO
	giveitem ITEM_SUPER_ROD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SN_RECEIVED_SUPER_ROD
FightArea_EventScript_SNFisher_Done:
	msgbox FightArea_EventScript_SNFisher_After, MSGBOX_DEFAULT
	release
	end
FightArea_EventScript_SNFisher_Ask:
	.string "Hmm! A Super Rod is really good!\p"
	.string "Wouldn’t you agree?$"

FightArea_EventScript_SNFisher_After:
	.string "What’s that? Any advice for fishing?\p"
	.string "Well, I’ll tell you. It’s all about the\n"
	.string "rod and technique!$"

FightArea_EventScript_SNVis_FA_MULTI:
	setflag FLAG_SN_HIDE_FA_MULTI
	@ Age of Legends test 111: no post-League events in the BATTLE ZONE.
	goto FightArea_EventScript_SNVis_FA_MULTI_End
	@ Age of Legends test 109: the zone opens before CANDICE now, and VOLKNER is your 8th GYM, so FLINT and
	@ VOLKNER wait for you here only after the League.
	goto_if_unset FLAG_SN_GAME_CLEAR, FightArea_EventScript_SNVis_FA_MULTI_End
	goto_if_set FLAG_SN_FIGHT_MULTI_DONE, FightArea_EventScript_SNVis_FA_MULTI_End
	clearflag FLAG_SN_HIDE_FA_MULTI
FightArea_EventScript_SNVis_FA_MULTI_End:
	return

FightArea_EventScript_SNVis_FA_PALMER:
	setflag FLAG_SN_HIDE_FA_PALMER
	goto FightArea_EventScript_SNVis_FA_PALMER_End
	clearflag FLAG_SN_HIDE_FA_PALMER
FightArea_EventScript_SNVis_FA_PALMER_End:
	return

FightArea_EventScript_SNVis_FA_BUCK:
	setflag FLAG_SN_HIDE_FA_BUCK
	@ Age of Legends test 111: no post-League events in the BATTLE ZONE.
	goto FightArea_EventScript_SNVis_FA_BUCK_End
	goto_if_unset FLAG_SN_FIGHT_MULTI_DONE, FightArea_EventScript_SNVis_FA_BUCK_End
	goto_if_set FLAG_SN_FA_MET_BUCK, FightArea_EventScript_SNVis_FA_BUCK_End
	clearflag FLAG_SN_HIDE_FA_BUCK
FightArea_EventScript_SNVis_FA_BUCK_End:
	return

FightArea_EventScript_SNMulti::
	@ Age of Legends: Barry is cut, so Flint and Volkner test you on your
	@ own (two-on-one) and Palmer's visit for his son is skipped.
	lock
	faceplayer
	setvar VAR_0x8004, PARTY_SIZE
	specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	goto_if_lt VAR_RESULT, 2, FightArea_EventScript_SNMultiOnlyOne
	msgbox FightArea_EventScript_SNMulti_F1, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_V1, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_F2, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_V2, MSGBOX_DEFAULT
	closemessage
FightArea_EventScript_SNMulti_Battle:
	trainerbattle_two_trainers_sn TRAINER_ANGELINA, FightArea_EventScript_SNMulti_DF, TRAINER_KAI, FightArea_EventScript_SNMulti_DV
	msgbox FightArea_EventScript_SNMulti_F3, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_V3, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_V4, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SN_FA_FLINT
	removeobject LOCALID_SN_FA_VOLKNER
	setflag FLAG_SN_FIGHT_MULTI_DONE
	setflag FLAG_SN_HIDE_FA_MULTI
	clearflag FLAG_SN_HIDE_FA_BUCK
	addobject LOCALID_SN_FA_BUCK
	fadescreen FADE_FROM_BLACK
	release
	end

FightArea_EventScript_SNMultiOnlyOne:
	msgbox FightArea_Text_SNMultiOnlyOne, MSGBOX_DEFAULT
	release
	end

FightArea_Text_SNMultiOnlyOne:
	.string "Flint: Yo, amigo! It's two of us\n"
	.string "against you, so bring at least two\l"
	.string "Pokémon that can battle!$"

FightArea_EventScript_SNMulti_Palmer::
	msgbox FightArea_EventScript_SNMulti_P2T, MSGBOX_NPC
	end

FightArea_EventScript_SNMulti_Buck::
	lock
	faceplayer
	msgbox FightArea_EventScript_SNMulti_K1, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SN_FA_MET_BUCK
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SN_FA_BUCK
	setflag FLAG_SN_HIDE_FA_BUCK
	fadescreen FADE_FROM_BLACK
	release
	end

FightArea_EventScript_SNMulti_F1:
	.string "Flint: Yo, Trainer! It’s been too long,\n"
	.string "amigo!\p"
	.string "Volkner and I come out to the Battle\n"
	.string "Zone to blow off some steam.\p"
	.string "Lucky you! We’re kind enough to see\n"
	.string "if you’re up to the challenge!\p"
	.string "You really ought to be grateful!$"

FightArea_EventScript_SNMulti_V1:
	.string "Volkner: I’m sorry about my friend.\n"
	.string "He’s off on his own thing again...$"

FightArea_EventScript_SNMulti_F2:
	.string "Flint: This situation just cooks! The\n"
	.string "drama and tension sizzles!\p"
	.string "Flint, the fiery master of Fire-type\n"
	.string "Pokémon, is going to put you to the\l"
	.string "test!\p"
	.string "Let Flint see how hot your spirit burns!$"

FightArea_EventScript_SNMulti_V2:
	.string "Volkner: I don’t know how I managed to\n"
	.string "get myself into this, but...\p"
	.string "Show me the skills that got you\n"
	.string "through the Pokémon League!$"

FightArea_EventScript_SNMulti_DF:
	.string "Flint: Burned out...$"

FightArea_EventScript_SNMulti_DV:
	.string "Volkner: Now that was electrifying!$"

FightArea_EventScript_SNMulti_F3:
	.string "Flint: ... ...\p"
	.string "... ...\p"
	.string "... ...$"

FightArea_EventScript_SNMulti_V3:
	.string "Volkner: Hey! Don’t burn out on us! Now\n"
	.string "you’re just getting in the way.$"

FightArea_EventScript_SNMulti_V4:
	.string "Volkner: Hahaha! That was a blast!\p"
	.string "Our combination came up short, but\n"
	.string "you’re also a lot tougher as well.\p"
	.string "Promise me we’ll do this again. I’ll see\n"
	.string "to taking this husk home.$"

FightArea_EventScript_SNMulti_P2T:
	.string "Barry, your mother told me you’d gone\n"
	.string "off to the Battle Zone.\p"
	.string "So I had to come running looking for\n"
	.string "you.\p"
	.string "So, are you two going to take the\n"
	.string "Battle Frontier challenge?\p"
	.string "The Frontier has five facilities that\n"
	.string "are all dedicated to battling.\p"
	.string "Each one has a unique set of rules, so\n"
	.string "they’re all different.\p"
	.string "Of course, you have to be good to win\n"
	.string "at any of them.\p"
	.string "Anyway, I’m satisfied to see that\n"
	.string "you’re both doing well.\p"
	.string "I’ll go back to my usual place in the\n"
	.string "Battle Tower.\p"
	.string "I’ll be looking forward to your\n"
	.string "challenge.$"

FightArea_EventScript_SNMulti_K1:
	.string "Hey, hey. I just watched you two\n"
	.string "battle.\p"
	.string "You’re something special, aren’t you?\n"
	.string "Beating an Elite Four like that.\p"
	.string "Oh, right, howdy. The name’s Buck.\p"
	.string "I’m usually training at the Survival\n"
	.string "Area or Stark Mountain.\p"
	.string "You should come up there. You’ll get\n"
	.string "toughened up for sure!$"
