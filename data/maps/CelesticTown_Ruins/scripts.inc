CelesticTown_Ruins_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, AoL_EventScript_TimePortalOurResume   @ test 170: the portal, there as you arrive
	map_script MAP_SCRIPT_ON_TRANSITION, CelesticTown_Ruins_OnTransitionSN
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CelesticTown_Ruins_OnFrame
	.byte 0

@ Age of Legends test 165: Dialga's rift opens in front of the painting once Red has given you Mewtwo (until Dialga is yours)
CelesticTown_Ruins_OnFrame:
	map_script_2 VAR_TEMP_4, 0, AoL_EventScript_CelesticRiftOpen
	map_script_2 VAR_TEMP_6, 0, AoL_EventScript_CelesticCynthiaCheck
	.2byte 0

CelesticTown_Ruins_Text_PtNpc1_0:
	.string "That cave painting isn’t protected\n"
	.string "simply because it’s old.\p"
	.string "We’ve preserved it because we value\n"
	.string "the memories that it represents.\p"
	.string "It is a legacy of people and Pokémon\n"
	.string "beyond measure.\p"
	.string "A man who fails to understand that...\n"
	.string "What world could he dream of?$"

CelesticTown_Ruins_EventScript_PtSign1::
	setvar VAR_0x8004, 1  @ test 167: AOL_RIFT_DIALGA; the painting is its far older self while the rift is open
	specialvar VAR_RESULT, AoL_IsRiftOpen
	goto_if_eq VAR_RESULT, TRUE, AoL_EventScript_RuinsRiftPainting
	msgbox CelesticTown_Ruins_Text_PtSign1, MSGBOX_SIGN
	end

CelesticTown_Ruins_Text_PtSign1:
	.string "{PLAYER} examined the ancient cave\n"
	.string "painting.\p"
	.string "Mysterious designs cover a whole\n"
	.string "section of the wall.\p"
	.string "There are three strange things forming\n"
	.string "a triangle.\p"
	.string "In the middle of them, a shining\n"
	.string "sphere?\p"
	.string "What is this all about?$"

CelesticTown_Ruins_EventScript_PtSign2::
	msgbox CelesticTown_Ruins_Text_PtSign2, MSGBOX_SIGN
	end

CelesticTown_Ruins_Text_PtSign2:
	.string "{PLAYER} examined the ancient cave\n"
	.string "painting.\p"
	.string "Mysterious designs cover a whole\n"
	.string "section of the wall.\p"
	.string "There are three strange things forming\n"
	.string "a triangle.\p"
	.string "In the middle of them, a shining\n"
	.string "sphere?\p"
	.string "What is this all about?$"

CelesticTown_Ruins_OnTransitionSN:
	setflag FLAG_AOL_HIDE_RIFT_CYNTHIA
	call CelesticTown_Ruins_EventScript_SNVis_CEL_PAINT_CYN
	@ test 165: while Dialga's rift is open (until Cynthia has come in to see you after it) she isn't also at the painting
	call_if_set FLAG_AOL_RIFT_DIALGA_TOLD, CelesticTown_Ruins_EventScript_AoLRiftCynthiaAway
	call CelesticTown_Ruins_EventScript_SNVis_CEL_CYRUS
	@ test 167: while Dialga's rift is open the tunnel is the time-distorted one (AoL_RemapLayoutId): the elder waits at
	@ the entrance and a RAMPARDOS comes for you near the portal
	call AoL_EventScript_RuinsRiftSetup
	end

CelesticTown_Ruins_EventScript_SNVis_CEL_CYRUS:
	setflag FLAG_SN_HIDE_CEL_CYRUS
	goto CelesticTown_Ruins_EventScript_SNVis_CEL_CYRUS_End  @ Age of Legends test 116: no CYRUS here
	goto_if_not_defeated TRAINER_ELLIOT_1, CelesticTown_Ruins_EventScript_SNVis_CEL_CYRUS_End
	goto_if_defeated TRAINER_ELLIOT_2, CelesticTown_Ruins_EventScript_SNVis_CEL_CYRUS_End
	clearflag FLAG_SN_HIDE_CEL_CYRUS
CelesticTown_Ruins_EventScript_SNVis_CEL_CYRUS_End:
	return

CelesticTown_Ruins_EventScript_SNCyrus::
	lock
	faceplayer
	msgbox CelesticTown_Ruins_Text_SNCyrusTalk, MSGBOX_DEFAULT
CelesticTown_Ruins_EventScript_SNCyrus_Ask:
	msgbox CelesticTown_Ruins_Text_SNCyrusAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CelesticTown_Ruins_EventScript_SNCyrus_Coward
	msgbox CelesticTown_Ruins_EventScript_SNCyrus_Intro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ELLIOT_2, CelesticTown_Ruins_EventScript_SNCyrus_Defeat
	goto CelesticTown_Ruins_EventScript_SNCyrus_Won
CelesticTown_Ruins_EventScript_SNCyrus_Coward:
	msgbox CelesticTown_Ruins_Text_SNCyrusCoward, MSGBOX_DEFAULT
	release
	end

CelesticTown_Ruins_EventScript_SNCyrus_Won:
	lock
	msgbox CelesticTown_Ruins_EventScript_SNCyrus_Post, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SN_HIDE_CEL_CYRUS
	fadescreen FADE_FROM_BLACK
	release
	end

CelesticTown_Ruins_EventScript_SNElder::
	setvar VAR_0x8004, 1  @ test 165: AOL_RIFT_DIALGA
	specialvar VAR_RESULT, AoL_IsRiftOpen
	goto_if_eq VAR_RESULT, TRUE, AoL_EventScript_CelesticElderRift
	call CelesticTown_Ruins_EventScript_SNCharm
	lock
	faceplayer
	goto_if_set FLAG_SN_RECEIVED_HM_SURF, CelesticTown_Ruins_EventScript_SNElderDone
	goto_if_unset FLAG_BADGE05_GET, CelesticTown_Ruins_EventScript_SNElderDone
	msgbox CelesticTown_Ruins_Text_AoLLegend, MSGBOX_DEFAULT
	msgbox CelesticTown_Ruins_Text_SNElder1, MSGBOX_DEFAULT
@ Age of Legends test 131: one copy of each HM in the whole game, so this one gives a TM instead
	giveitem ITEM_TM_PSYCHIC
	setflag FLAG_SN_RECEIVED_HM_SURF
	msgbox CelesticTown_Ruins_Text_SNElder2, MSGBOX_DEFAULT
	release
	end

CelesticTown_Ruins_EventScript_SNElderDone:
	msgbox CelesticTown_Ruins_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end
CelesticTown_Ruins_EventScript_SNCyrus_Intro:
	.string "Cyrus: ...I know you, Trainer. We’ve met\n"
	.string "at Mt. Coronet.\p"
	.string "Why would you want to protect this\n"
	.string "incomplete world?\p"
	.string "As the boss of Team Galactic, I will\n"
	.string "show you the error of your ways.$"

CelesticTown_Ruins_EventScript_SNCyrus_Defeat:
	.string "...Remarkable.$"

CelesticTown_Ruins_EventScript_SNCyrus_Post:
	.string "Cyrus: ...Remarkable.\p"
	.string "But, Elder, your attitude told me what\n"
	.string "I needed to know.\p"
	.string "If the beings of time and space are\n"
	.string "brought together, they can’t be\p"
	.string "stopped...$"

CelesticTown_Ruins_Text_SNElder1:
	.string "Elder: Now. My granddaughter Cynthia\n"
	.string "asked me to give this to a Trainer\l"
	.string "worth trusting.\p"
	.string "I think that's you.$"

@ Chapter 4 notes: no ages anywhere in the game.
CelesticTown_Ruins_Text_SNElder2:
	.string "Elder: That TM holds Psychic. The old\n"
	.string "legends say the mind is the strongest\l"
	.string "power of all.\p"
	.string "Take care out there.$"

CelesticTown_Ruins_EventScript_SNCharm::
	checkitem ITEM_OLD_CHARM
	goto_if_eq VAR_RESULT, FALSE, CelesticTown_Ruins_EventScript_SNCharmEnd
	lock
	faceplayer
	msgbox CelesticTown_Ruins_Text_SNCharm, MSGBOX_DEFAULT
	removeitem ITEM_OLD_CHARM
	playse SE_SUCCESS
	msgbox CelesticTown_Ruins_Text_SNCharm2, MSGBOX_DEFAULT
	msgbox CelesticTown_Ruins_Text_SNCharm3, MSGBOX_DEFAULT
	release
CelesticTown_Ruins_EventScript_SNCharmEnd:
	return
CelesticTown_Ruins_Text_SNCharm:
	.string "Oh, you were magnificent! Aren’t you\n"
	.string "quite the Trainer?\p"
	.string "As the elder of Celestic Town, I give\n"
	.string "you my thanks.\p"
	.string "Oh? That Old Charm... May I see that,\n"
	.string "dear?\p"
	.string "... What’s that?\p"
	.string "You say Cynthia entrusted you with it\n"
	.string "to deliver to me?\p"
	.string "That Cynthia... She’s my granddaughter.$"

CelesticTown_Ruins_Text_SNCharm2:
	.string "{PLAYER} handed over the Old Charm to\n"
	.string "the elder.$"

CelesticTown_Ruins_Text_SNCharm3:
	.string "This Old Charm is something made in\n"
	.string "Celestic Town long, long ago.\p"
	.string "It was made in honor of a mythical\n"
	.string "deity said to have created Sinnoh.\p"
	.string "These Old Charms are still discovered\n"
	.string "now and again.\p"
	.string "Since you’re in Celestic Town, why not\n"
	.string "look around inside the ruins?$"

CelesticTown_Ruins_Text_SNCyrusTalk:
	.string "???: I would like to know more about\n"
	.string "that legend, if you will.\p"
	.string "Elder: Who might you be...?\p"
	.string "Cyrus: My name is Cyrus.\p"
	.string "I want to put an end to pointless\n"
	.string "strife and hostility.\p"
	.string "I am seeking the power to create the\n"
	.string "ideal world.\p"
	.string "Thus, I want you to answer.\p"
	.string "The world today can’t change because\n"
	.string "the three Pokémon keep it in balance.\p"
	.string "Is that what you are saying?\p"
	.string "Elder: I wouldn’t know. I do know the\n"
	.string "world is in balance.\p"
	.string "I’m quite satisfied with the world the\n"
	.string "way it is.\p"
	.string "I’m not interested in your question.\p"
	.string "Cyrus: ...Plead ignorance, will you? What\n"
	.string "a pointless attitude.\p"
	.string "You fail to appreciate that the world\n"
	.string "is incomplete.\p"
	.string "I will change the world.\p"
	.string "As the first step, I will destroy this\n"
	.string "cave painting that you’ve protected\p"
	.string "all these years.\p"
	.string "A new legend of a new world should take\n"
	.string "its place.\p"
	.string "Am I wrong? If you feel that way,\n"
	.string "challenge me.$"

CelesticTown_Ruins_Text_SNCyrusAsk:
	.string "Cyrus: Well? Am I wrong? If you feel\n"
	.string "that way, challenge me.$"

CelesticTown_Ruins_Text_SNCyrusCoward:
	.string "Cyrus: ...You chose to be a coward. How\n"
	.string "sensible of you.\p"
	.string "Stand aside and watch as I change the\n"
	.string "world.$"

CelesticTown_Ruins_EventScript_AoLRiftCynthiaAway:
	goto_if_set FLAG_AOL_RIFT_PALKIA_TOLD, Common_EventScript_NopReturn
	setflag FLAG_SN_HIDE_CEL_PAINT_CYN
	return

CelesticTown_Ruins_EventScript_SNVis_CEL_PAINT_CYN:
	setflag FLAG_SN_HIDE_CEL_PAINT_CYN
	goto_if_lt VAR_SINNOH_STORY, 33, CelesticTown_Ruins_EventScript_SNVis_CEL_PAINT_CYN_End
	goto_if_set FLAG_SN_CELESTIC_PAINTING, CelesticTown_Ruins_EventScript_SNVis_CEL_PAINT_CYN_End
	clearflag FLAG_SN_HIDE_CEL_PAINT_CYN
CelesticTown_Ruins_EventScript_SNVis_CEL_PAINT_CYN_End:
	return

CelesticTown_Ruins_EventScript_SNCynthiaPaint::
	lock
	faceplayer
	msgbox CelesticTown_Ruins_Text_SNPaint1, MSGBOX_DEFAULT
	msgbox CelesticTown_Ruins_Text_SNPaintAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CelesticTown_Ruins_EventScript_SNCynthiaPaint_End
	msgbox CelesticTown_Ruins_Text_SNPaint2, MSGBOX_DEFAULT
	msgbox CelesticTown_Ruins_Text_SNPaintAsk2, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CelesticTown_Ruins_EventScript_SNCynthiaPaint_End
	msgbox CelesticTown_Ruins_Text_SNPaint3, MSGBOX_DEFAULT
	setflag FLAG_SN_CELESTIC_PAINTING
CelesticTown_Ruins_EventScript_SNCynthiaPaint_End:
	msgbox CelesticTown_Ruins_Text_SNPaintBye, MSGBOX_DEFAULT
	release
	end

CelesticTown_Ruins_Text_SNPaint1:
	.string "Cynthia: This cave painting... It’s\n"
	.string "always been described this way.\p"
	.string "The light in the center represents\n"
	.string "either Dialga or Palkia appearing\p"
	.string "at the Spear Pillar.\p"
	.string "The three lights around it were\n"
	.string "thought to be Uxie, Mesprit, and\l"
	.string "Azelf.$"

CelesticTown_Ruins_Text_SNPaintAsk:
	.string "May I continue?$"

CelesticTown_Ruins_Text_SNPaint2:
	.string "Cynthia: But, then, I realized that\n"
	.string "there may be another way of\p"
	.string "interpreting this.\p"
	.string "Could this triangle of lights actually\n"
	.string "represent a different trio?\p"
	.string "Could they be Dialga, Palkia, and\n"
	.string "Giratina instead?\p"
	.string "And the large light at their center.\n"
	.string "Does it represent something else?\p"
	.string "Could it be what created this world of\n"
	.string "ours?\p"
	.string "There’s a little more, if you’ll bear\n"
	.string "with me.\p"
	.string "Do you know of the ancient Plates they\n"
	.string "find all over Sinnoh?\p"
	.string "One of them had this engraved on it.\p"
	.string "“Two beings of time and space set free\n"
	.string "from the Original One.”\p"
	.string "I think this quote, too, points to the\n"
	.string "presence of another Pokémon.\p"
	.string "A Pokémon even more powerful than\n"
	.string "Dialga or Palkia.\p"
	.string "Does that sound plausible to you?\p"
	.string "Cynthia: I’m not quite sure how\n"
	.string "Giratina fits into this scheme of\l"
	.string "things, but...\p"
	.string "It’s said that in the Distortion World,\n"
	.string "neither time nor space were stable.\p"
	.string "I think that tells us something about\n"
	.string "Giratina, the only Pokémon there.\p"
	.string "It must have been as powerful as\n"
	.string "Dialga and Palkia, the rulers of time\p"
	.string "and space.\p"
	.string "In some way, though, Giratina has to\n"
	.string "have a power opposite of theirs.$"

CelesticTown_Ruins_Text_SNPaintAsk2:
	.string "Cynthia: I’m sorry this is so long. May I\n"
	.string "say one last bit?$"

CelesticTown_Ruins_Text_SNPaint3:
	.string "Cynthia: A long time ago, I wonder what\n"
	.string "sort of person painted this?\p"
	.string "Dialga’s Roar of Time... Palkia’s\n"
	.string "Spacial Rend...\p"
	.string "To the people back then, those\n"
	.string "Pokémon really must have appeared to\l"
	.string "rule\p"
	.string "over time and space.\p"
	.string "Seeing them must have shaken the\n"
	.string "people to their very core.\p"
	.string "This painting represents those\n"
	.string "feelings of awe, wonder, and\l"
	.string "everything else.\p"
	.string "It passed that memory to countless\n"
	.string "people, eventually becoming a myth...\p"
	.string "That’s what I believe as a researcher\n"
	.string "of myths.\p"
	.string "I think I let myself get carried away\n"
	.string "and talked for far too long.\p"
	.string "I’m sorry, and thank you. Let’s meet\n"
	.string "again.$"

CelesticTown_Ruins_Text_SNPaintBye:
	.string "Cynthia: I’m so sorry. I let myself get\n"
	.string "carried away...$"

@ Age of Legends test 116: "Cynthia's grandmother tells you the legend of the three relics, and that
@ the lake spirits can wake them." It's the first you hear of them (Iron Island, Stark Mountain, Turnback Cave later).
CelesticTown_Ruins_Text_AoLLegend:
	.string "Elder: Oh my, a Trainer come to see\n"
	.string "these old ruins.\p"
	.string "Sit a moment. Let me tell you a story my\n"
	.string "own grandmother told me.\p"
	.string "When Dialga, Palkia and Giratina shaped\n"
	.string "this world, each one left a part of\l"
	.string "itself behind.\p"
	.string "The Lustrous Globe.\n"
	.string "The Adamant Crystal. The Griseous Orb.\p"
	.string "Each one still calls to its master.\p"
	.string "They were hidden far apart.\n"
	.string "One in the iron of an island...\p"
	.string "One in the fire of a mountain...\p"
	.string "And one in a cave where the world turns\n"
	.string "back on itself.\p"
	.string "The spirits of the lakes, Uxie, Mesprit\n"
	.string "and Azelf... it's said their power can\l"
	.string "wake the relics.\p"
	.string "And when the relics wake, their masters\n"
	.string "come.\p"
	.string "Hohoho! Just an old woman's story.\n"
	.string "At least, I hope so.$"
