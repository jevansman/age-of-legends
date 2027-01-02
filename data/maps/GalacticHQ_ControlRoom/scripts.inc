GalacticHQ_ControlRoom_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GalacticHQ_ControlRoom_OnTransitionSN
	.byte 0

GalacticHQ_ControlRoom_Text_PtNpc2:
	.string "Charon: You again. You do get around.\p"
	.string "The machines are empty and the Red\n"
	.string "Chain is made. My work here is done.\p"
	.string "Cyrus gets his new world. Giovanni\n"
	.string "gets his power.\p"
	.string "And me? I get paid either way.\n"
	.string "Fufufu!$"

GalacticHQ_ControlRoom_EventScript_PtNpc2::
	goto_if_set FLAG_AOL_WAR_OVER, GalacticHQ_ControlRoom_EventScript_CharonAfterWar
	msgbox GalacticHQ_ControlRoom_Text_PtNpc2, MSGBOX_NPC
	end

GalacticHQ_ControlRoom_EventScript_CharonAfterWar:
	msgbox GalacticHQ_ControlRoom_Text_CharonAfterWar, MSGBOX_NPC
	end

GalacticHQ_ControlRoom_Text_CharonAfterWar:
	.string "Charon: Cyrus is gone. Giovanni is\n"
	.string "gone.\p"
	.string "And neither of them paid my bill!\p"
	.string "I don't suppose you need a drill?\n"
	.string "Only used once.$"

GalacticHQ_ControlRoom_EventScript_PtSign1::
	msgbox GalacticHQ_ControlRoom_Text_PtSign1, MSGBOX_SIGN
	end

GalacticHQ_ControlRoom_Text_PtSign1:
	.string "It’s Team Galactic’s sinister machine.\n"
	.string "Uxie was held inside. It’s empty.$"

GalacticHQ_ControlRoom_EventScript_PtSign2::
	msgbox GalacticHQ_ControlRoom_Text_PtSign2, MSGBOX_SIGN
	end

GalacticHQ_ControlRoom_Text_PtSign2:
	.string "It’s Team Galactic’s sinister machine.\n"
	.string "Mesprit was held inside. It’s empty.$"

GalacticHQ_ControlRoom_EventScript_PtSign3::
	msgbox GalacticHQ_ControlRoom_Text_PtSign3, MSGBOX_SIGN
	end

GalacticHQ_ControlRoom_Text_PtSign3:
	.string "It’s Team Galactic’s sinister machine.\n"
	.string "Azelf was held inside. It’s empty.$"

GalacticHQ_ControlRoom_EventScript_PtSign4::
	msgbox GalacticHQ_ControlRoom_Text_PtSign4, MSGBOX_SIGN
	end

GalacticHQ_ControlRoom_Text_PtSign4:
	.string "It’s the machines’ control panel.\n"
	.string "There’s nothing left to set free.$"

GalacticHQ_ControlRoom_OnTransitionSN:
	call GalacticHQ_ControlRoom_EventScript_SNVis_HQ_SATURN
	end

GalacticHQ_ControlRoom_EventScript_SNVis_HQ_SATURN:
	setflag FLAG_SN_HIDE_HQ_SATURN
	goto_if_lt VAR_SINNOH_STORY, 31, GalacticHQ_ControlRoom_EventScript_SNVis_HQ_SATURN_End
	goto_if_defeated TRAINER_ABIGAIL_4, GalacticHQ_ControlRoom_EventScript_SNVis_HQ_SATURN_End
	clearflag FLAG_SN_HIDE_HQ_SATURN
GalacticHQ_ControlRoom_EventScript_SNVis_HQ_SATURN_End:
	return

GalacticHQ_ControlRoom_EventScript_SNSaturn::
	trainerbattle_single TRAINER_ABIGAIL_4, GalacticHQ_ControlRoom_EventScript_SNSaturn_Intro, GalacticHQ_ControlRoom_EventScript_SNSaturn_Defeat, GalacticHQ_ControlRoom_EventScript_SNSaturn_Won
	msgbox GalacticHQ_ControlRoom_Text_SNPressButton, MSGBOX_NPC
	end

GalacticHQ_ControlRoom_EventScript_SNSaturn_Won:
	lock
	msgbox GalacticHQ_ControlRoom_Text_SNRedChain, MSGBOX_DEFAULT
	@ Age of Legends test 108: CHARON's "where do you suppose they would go?" is cut (they're not freed here)
	msgbox GalacticHQ_ControlRoom_Text_SNCharon2, MSGBOX_DEFAULT
	msgbox GalacticHQ_ControlRoom_EventScript_SNSaturn_Post, MSGBOX_DEFAULT
	release
	end
GalacticHQ_ControlRoom_EventScript_SNSaturn_Intro:
	.string "Saturn: You... You came all the way here\n"
	.string "just to save some Pokémon?\p"
	.string "...Though it’s nothing new, I can’t say I\n"
	.string "understand our boss...\p"
	.string "Why would he let a kid like you come and\n"
	.string "go freely...?\p"
	.string "We, Team Galactic, take all that we\n"
	.string "need, and eliminate what we do not.\p"
	.string "But anyway. You’ve taken the trouble\n"
	.string "to come. Let me welcome you!\p"
	.string "Consider it payback for your insulting\n"
	.string "me at the lake.$"

GalacticHQ_ControlRoom_EventScript_SNSaturn_Defeat:
	.string "Saturn: ...I see. So that is your power.$"

GalacticHQ_ControlRoom_EventScript_SNSaturn_Post:
	.string "Saturn: Go on, then. Mt. Coronet.\p"
	.string "If you make it back down, tell me one\n"
	.string "thing.\p"
	.string "Was his new world worth it?$"

GalacticHQ_ControlRoom_Text_SNRedChain:
	.string "Saturn: ...Gah! What makes you so\n"
	.string "tough?\p"
	.string "Hah. You're too late anyway.\n"
	.string "The three went to Mt. Coronet.\p"
	.string "Our boss handed them to his new\n"
	.string "allies himself.\p"
	.string "He made a Red Chain from crystals he\n"
	.string "took from them.\p"
	.string "It's meant to shackle something on\n"
	.string "Mt. Coronet. That's all I know.$"

GalacticHQ_ControlRoom_Text_SNCharon2:
	.string "Charon: Fufufu. The hard part of that\n"
	.string "Chain was mine, of course.\p"
	.string "Cyrus talks about a world without\n"
	.string "spirit. Giovanni talks about power.\p"
	.string "I only ask who's paying.\p"
	.string "Saturn: Gramps.\p"
	.string "You're not helping.$"

GalacticHQ_ControlRoom_Text_SNPressButton:
	.string "They’re gone, I said. Go and look\n"
	.string "on Mt. Coronet if you’re so worried.$"
