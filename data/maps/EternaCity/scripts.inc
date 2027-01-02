EternaCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EternaCity_OnTransitionSN
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EternaCity_OnFrame
	.byte 0

EternaCity_OnFrame:
	map_script_2 VAR_SINNOH_STORY, 25, EternaCity_EventScript_Statue
	.2byte 0

EternaCity_EventScript_Barry::
	lockall
	goto_if_ne VAR_SINNOH_STORY, 24, EternaCity_EventScript_BarryEnd
	msgbox EternaCity_Text_StatueCommotion, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SINNOH_STORY, 25
	clearflag FLAG_HIDE_ETERNA_STATUE
	warpsilent MAP_ETERNA_CITY, 37, 15
	waitstate
EternaCity_EventScript_BarryEnd::
	releaseall
	end

EternaCity_EventScript_Statue::
	lockall
	goto_if_ne VAR_SINNOH_STORY, 25, EternaCity_EventScript_BarryEnd
	@ Age of Legends test 113: no Cyrus at the statue. Cynthia waves you over and
	@ gives you CUT as before. She walks over to you first (she was too far off to the side to see).
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	applymovement LOCALID_ETERNA_CYNTHIA, EternaCity_Movement_AoLCynthiaComes
	waitmovement 0
	msgbox EternaCity_Text_Cynthia, MSGBOX_DEFAULT
@ Age of Legends test 131: one copy of each HM in the whole game, so this one gives a TM instead
	giveitem ITEM_TM_DRAGON_CLAW
	msgbox EternaCity_Text_Cynthia2, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_ETERNA_CYNTHIA
	setflag FLAG_HIDE_ETERNA_STATUE
	fadescreenswapbuffers FADE_FROM_BLACK
	setvar VAR_SINNOH_STORY, 26
	releaseall
	end

EternaCity_Text_StatueCommotion:
	.string "Someone over by the Pokémon statue\n"
	.string "is waving you over...$"

@ Chapter 4 notes (row 23): fixed the page break in "with your / POKéDEX".
EternaCity_Text_Cynthia:
	.string "???: Oh, that device you have...\p"
	.string "It is a Pokédex? Wow, it brings back\n"
	.string "some memories.\p"
	.string "Pardon me, but what’s your name?\p"
	.string "...\p"
	.string "OK, hello, {PLAYER}. I’ll be sure to\n"
	.string "remember that name!\p"
	.string "My name is Cynthia. I’m a Trainer just\n"
	.string "like you.\p"
	.string "I’ve been studying Pokémon mythology\n"
	.string "lately, just out of curiosity.\p"
	.string "Cynthia: Here in Eterna City, there is a\n"
	.string "statue of an ancient Pokémon.\p"
	.string "Have you seen it already?\p"
	.string "According to myth, it was an extremely\n"
	.string "powerful Pokémon.\p"
	.string "Who knows? You may encounter\n"
	.string "something like it while you’re\l"
	.string "traveling with your Pokédex.\p"
	.string "Oh, I know! Try using this. It should be\n"
	.string "helpful.$"

@ Chapter 4 notes: no ages anywhere in the game.
EternaCity_Text_Cynthia2:
	.string "Cynthia: That TM is Dragon Claw.\n"
	.string "My partner swears by it.\p"
	.string "Then luck be with you, {PLAYER}!\p"
	.string "Oh, there’s one last thing! Please give\n"
	.string "my regards to Prof. Rowan.$"

EternaCity_EventScript_PtNpc1::
	msgbox EternaCity_Text_PtNpc1, MSGBOX_NPC
	end

EternaCity_Text_PtNpc1:
	.string "If you're visiting Eterna, you need to\n"
	.string "get yourself a Bicycle and take a ride\l"
	.string "down the Cycling Road.$"

EternaCity_EventScript_PtNpc2::
	msgbox EternaCity_Text_PtNpc2, MSGBOX_NPC
	end

EternaCity_Text_PtNpc2:
	.string "Eterna City's not anything like it was\n"
	.string "before, way back in the day.$"

EternaCity_EventScript_PtNpc3::
	msgbox EternaCity_Text_PtNpc3, MSGBOX_NPC
	end

EternaCity_Text_PtNpc3:
	.string "They say this is an awesome Pokémon\n"
	.string "that people saw long ago.$"

EternaCity_EventScript_PtNpc4::
	msgbox EternaCity_Text_PtNpc4, MSGBOX_NPC
	end

EternaCity_Text_PtNpc4:
	.string "Team Galactic put that big building up\n"
	.string "almost overnight.\p"
	.string "Then one night they just packed up and\n"
	.string "left. It's been empty ever since.\p"
	.string "I still walk past it a bit faster.$"

EternaCity_EventScript_PtNpc5::
	msgbox EternaCity_Text_PtNpc5, MSGBOX_NPC
	end

EternaCity_Text_PtNpc5:
	.string "They say this is an old city.\p"
	.string "It doesn't look it, though. Not with all\n"
	.string "these tall buildings.$"

EternaCity_EventScript_PtNpc6::
	msgbox EternaCity_Text_PtNpc6, MSGBOX_NPC
	end

EternaCity_Text_PtNpc6:
	.string "My friend said Team Galactic took his\n"
	.string "favorite Pokémon away.\p"
	.string "I don't think he's telling the truth.\n"
	.string "Team Galactic looks so cool.\p"
	.string "They don't look like common thugs.$"

EternaCity_EventScript_PtNpc7::
	msgbox EternaCity_Text_PtNpc7, MSGBOX_NPC
	end

EternaCity_Text_PtNpc7:
	.string "The bike shop here made its name with\n"
	.string "one bike. Four gears!\p"
	.string "I've fallen off it in all of them.$"

EternaCity_EventScript_PtNpc8::
	msgbox EternaCity_Text_PtNpc8, MSGBOX_NPC
	end

EternaCity_Text_PtNpc8:
	.string "Oh, wow! You got a Bicycle!\p"
	.string "You can ride down Cycling Road and end\n"
	.string "up in Hearthome City.\p"
	.string "It's a fast and fun ride. You should\n"
	.string "check it out!$"

EternaCity_EventScript_Sign1::
	msgbox EternaCity_Text_Sign1, MSGBOX_SIGN
	end

EternaCity_Text_Sign1:
	.string "Eterna City\p"
	.string "A city that remembers the past.$"

EternaCity_EventScript_Sign2::
	msgbox EternaCity_Text_Sign2, MSGBOX_SIGN
	end

EternaCity_Text_Sign2:
	.string "Eterna City\p"
	.string "A city that remembers the past.$"

EternaCity_EventScript_Sign3::
	msgbox EternaCity_Text_Sign3, MSGBOX_SIGN
	end

EternaCity_Text_Sign3:
	.string "Pokémon Center\p"
	.string "Heal your Pokémon!$"

EternaCity_EventScript_Sign4::
	msgbox EternaCity_Text_Sign4, MSGBOX_SIGN
	end

EternaCity_Text_Sign4:
	.string "Underground Man's House$"

EternaCity_EventScript_PtNpc9::
	msgbox EternaCity_Text_PtNpc9, MSGBOX_NPC
	end

EternaCity_Text_PtNpc9:
	.string "The man next door to the Pokémon\n"
	.string "Center digs tunnels under the whole\l"
	.string "region!\p"
	.string "You should have a word with him.$"

@ AoL NOT IN THIS GAME: Team Galactic in Eterna (cut, S5) - hidden for good by FLAG_HIDE_ETERNA_GALACTIC. Never runs; kept so the map builds.
EternaCity_EventScript_GalacticGruntM1::
	msgbox EternaCity_Text_GalacticGruntM1, MSGBOX_NPC
	end

EternaCity_Text_GalacticGruntM1:
	.string "Hey! You there, kid! Stay away from\n"
	.string "that Pokémon statue!\p"
	.string "Team Galactic is conducting an\n"
	.string "official investigation here!$"


@ AoL NOT IN THIS GAME: Team Galactic in Eterna (cut, S5) - hidden for good by FLAG_HIDE_ETERNA_GALACTIC. Never runs; kept so the map builds.
EternaCity_EventScript_GalacticGruntM2::
	msgbox EternaCity_Text_GalacticGruntM2, MSGBOX_NPC
	end

EternaCity_Text_GalacticGruntM2:
	.string "Hey, you! Yeah, you, Trainer!\p"
	.string "Errr... It's OK. Never mind. You look\n"
	.string "tough.\p"
	.string "I won't take... Um, I'll just let you\n"
	.string "keep your Pokémon. Carry on!$"


@ AoL NOT IN THIS GAME: Team Galactic in Eterna (cut, S5) - hidden for good by FLAG_HIDE_ETERNA_GALACTIC. Never runs; kept so the map builds.
EternaCity_EventScript_GalacticGruntM3::
	msgbox EternaCity_Text_GalacticGruntM3, MSGBOX_NPC
	end

EternaCity_Text_GalacticGruntM3:
	.string "Have you seen our building?\p"
	.string "Team Galactic is so stinking rich\n"
	.string "that we can have one built instantly!$"

EternaCity_OnTransitionSN:
	call EternaCity_EventScript_SNVis_ETERNA_CYNTHIA_EGG
	end

EternaCity_EventScript_SNVis_ETERNA_CYNTHIA_EGG:
	setflag FLAG_SN_HIDE_ETERNA_CYNTHIA_EGG
	goto_if_lt VAR_SINNOH_STORY, 28, EternaCity_EventScript_SNVis_ETERNA_CYNTHIA_EGG_End
	goto_if_set FLAG_SN_RECEIVED_TOGEPI_EGG, EternaCity_EventScript_SNVis_ETERNA_CYNTHIA_EGG_End
	clearflag FLAG_SN_HIDE_ETERNA_CYNTHIA_EGG
EternaCity_EventScript_SNVis_ETERNA_CYNTHIA_EGG_End:
	return

EternaCity_EventScript_SNCynthiaEggScene::
	goto_if_set FLAG_SN_HIDE_ETERNA_CYNTHIA_EGG, EternaCity_EventScript_SNCynthiaEggScene_End
	lock
	setvar VAR_TEMP_F, 1
	applymovement LOCALID_SN_ETERNA_CYNTHIA, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox EternaCity_Text_SNDontLeaveWithoutEgg, MSGBOX_DEFAULT
	closemessage
	sn_walktoplayer LOCALID_SN_ETERNA_CYNTHIA, SN_SPEED_NORMAL, 0, 0
	waitmovement LOCALID_SN_ETERNA_CYNTHIA
	sn_playerface LOCALID_SN_ETERNA_CYNTHIA, 1
	waitmovement OBJ_EVENT_ID_PLAYER
	goto EternaCity_EventScript_SNCynthiaEgg_Main
EternaCity_EventScript_SNCynthiaEggScene_End:
	end

EternaCity_EventScript_SNCynthiaEgg::
	lock
	faceplayer
EternaCity_EventScript_SNCynthiaEgg_Main:
	msgbox EternaCity_EventScript_SNCynthiaEgg_T1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EternaCity_EventScript_SNCynthiaEgg_No
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, EternaCity_EventScript_SNCynthiaEgg_Full
	giveegg SPECIES_TOGEPI
	playfanfare MUS_OBTAIN_ITEM
	message EternaCity_EventScript_SNCynthiaEgg_Got
	waitfanfare
	waitmessage
	setflag FLAG_SN_RECEIVED_TOGEPI_EGG
	msgbox EternaCity_EventScript_SNCynthiaEgg_T15, MSGBOX_DEFAULT
	msgbox EternaCity_EventScript_SNCynthiaEgg_T2, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_SN_ETERNA_CYNTHIA, 12, 36, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_SN_ETERNA_CYNTHIA
	removeobject LOCALID_SN_ETERNA_CYNTHIA
	setflag FLAG_SN_HIDE_ETERNA_CYNTHIA_EGG
	release
	end
EternaCity_EventScript_SNCynthiaEgg_Full:
	msgbox EternaCity_EventScript_SNCynthiaEgg_FullT, MSGBOX_DEFAULT
	release
	end
EternaCity_EventScript_SNCynthiaEgg_No:
	msgbox EternaCity_EventScript_SNCynthiaEgg_NoT, MSGBOX_DEFAULT
	release
	end

EternaCity_EventScript_SNCynthiaEgg_T1:
	.string "Cynthia: Oh, there you are!\p"
	.string "I was looking for you. I’ve got\n"
	.string "something nice.\p"
	.string "I wanted you to have this Pokémon Egg.\n"
	.string "Will you accept it?$"

EternaCity_EventScript_SNCynthiaEgg_Got:
	.string "{PLAYER} received an Egg from Cynthia!$"

EternaCity_EventScript_SNCynthiaEgg_T2:
	.string "Cynthia: Keep that Egg with you in your\n"
	.string "party of Pokémon.\p"
	.string "A Pokémon will hatch from it while you\n"
	.string "are traveling.\p"
	.string "I would be happy to know that it will\n"
	.string "help fill another page of your Pokédex.\p"
	.string "See you again!$"

EternaCity_EventScript_SNCynthiaEgg_FullT:
	.string "Cynthia: Oh? You have six Pokémon with\n"
	.string "you already.\p"
	.string "You don’t have room for this Egg.\p"
	.string "You’ll have to store a Pokémon in a PC\n"
	.string "Box at the Pokémon Center first.\p"
	.string "I’ll give you this Egg when you’ve made\n"
	.string "room for it.\p"
	.string "I’ll be waiting right here.$"

EternaCity_EventScript_SNCynthiaEgg_T15:
	.string "Cynthia: That’s wonderful!\p"
	.string "The Pokémon inside the Egg is happy,\n"
	.string "too. I’m sure of it!$"

EternaCity_EventScript_SNCynthiaEgg_NoT:
	.string "Cynthia: Oh...? You don’t need to feel\n"
	.string "obligated.\p"
	.string "It’s hard filling the pages of the\n"
	.string "Pokédex, isn’t it?\p"
	.string "I only want to lend you a little hand,\n"
	.string "that’s all.$"

EternaCity_Text_SNDontLeaveWithoutEgg:
	.string "Cynthia: Oh, wait!\p"
	.string "Don’t leave without this Pokémon Egg.\n"
	.string "Please? I want you to have it.$"

EternaCity_Movement_AoLCynthiaComes:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end
