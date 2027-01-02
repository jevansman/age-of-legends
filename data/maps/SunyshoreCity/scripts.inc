SunyshoreCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SunyshoreCity_OnTransitionSN
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SunyshoreCity_OnFrameSN
	.byte 0

SunyshoreCity_OnFrameSN:
	map_script_2 VAR_TEMP_3, 1, SunyshoreCity_EventScript_SNBadge8Scene
	.2byte 0

SunyshoreCity_EventScript_PtNpc1::
	msgbox SunyshoreCity_Text_PtNpc1, MSGBOX_NPC
	end

SunyshoreCity_Text_PtNpc1:
	.string "That giant rock... Isn't it really a\n"
	.string "Pokémon?$"

SunyshoreCity_EventScript_PtNpc2::
	msgbox SunyshoreCity_Text_PtNpc2, MSGBOX_NPC
	end

SunyshoreCity_Text_PtNpc2:
	.string "The city uses a lot of electricity,\n"
	.string "especially the lighthouse and the Gym.\p"
	.string "They finally decided to turn all the\n"
	.string "city's roads into giant solar panels.\p"
	.string "Sunyshore is the Sunshine City, so\n"
	.string "the system works perfectly.$"

SunyshoreCity_EventScript_PtNpc3::
	msgbox SunyshoreCity_Text_PtNpc3, MSGBOX_NPC
	end

SunyshoreCity_Text_PtNpc3:
	.string "This is a major port town. And...\p"
	.string "It's the gateway to the Pokémon\n"
	.string "League.$"

SunyshoreCity_EventScript_PtNpc4::
	msgbox SunyshoreCity_Text_PtNpc4, MSGBOX_NPC
	end

SunyshoreCity_Text_PtNpc4:
	.string "The Gym Leader uses too much\n"
	.string "electricity!\p"
	.string "He needs to think about the city's\n"
	.string "power needs, too!$"

SunyshoreCity_EventScript_PtNpc5::
	msgbox SunyshoreCity_Text_PtNpc5, MSGBOX_NPC
	end

SunyshoreCity_Text_PtNpc5:
	.string "Whatever the environment, people and\n"
	.string "Pokémon adapt to live there.\p"
	.string "That's what we all do to survive.$"

SunyshoreCity_EventScript_PtSign1::
	msgbox SunyshoreCity_Text_PtSign1, MSGBOX_SIGN
	end

SunyshoreCity_Text_PtSign1:
	.string "Sunyshore Market\n"
	.string "Goods from All over the World$"

SunyshoreCity_EventScript_PtSign2::
	msgbox SunyshoreCity_Text_PtSign2, MSGBOX_SIGN
	end

SunyshoreCity_Text_PtSign2:
	.string "Sunyshore City Pokémon Gym\n"
	.string "Leader: Volkner\p"
	.string "The Shining, Shocking Star$"

SunyshoreCity_EventScript_PtSign3::
	msgbox SunyshoreCity_Text_PtSign3, MSGBOX_SIGN
	end

SunyshoreCity_Text_PtSign3:
	.string "It's a blank sign painted white.$"

SunyshoreCity_OnTransitionSN:
	call SunyshoreCity_EventScript_SNVis_SUNY_BARRY
	call SunyshoreCity_EventScript_SNVis_FLINT
	call SunyshoreCity_EventScript_SNVis_JASMINE
	setvar VAR_TEMP_3, 0
	goto_if_unset FLAG_BADGE08_GET, SunyshoreCity_OnTransitionSN_End
	goto_if_set FLAG_SN_SUNYSHORE_BARRY, SunyshoreCity_OnTransitionSN_End
	setvar VAR_TEMP_3, 1
	@ Age of Legends test 111: JASMINE waits by the GYM instead of up at (29,7). From there she was too far
	@ from the GYM door to be loaded, so she never walked over and only her words appeared.
	setobjectxyperm LOCALID_SN_SUNY_JASMINE, 22, 11
	setobjectmovementtype LOCALID_SN_SUNY_JASMINE, MOVEMENT_TYPE_FACE_LEFT
SunyshoreCity_OnTransitionSN_End:
	end

SunyshoreCity_EventScript_SNVis_JASMINE:
	setflag FLAG_SN_HIDE_JASMINE
	goto_if_unset FLAG_BADGE08_GET, SunyshoreCity_EventScript_SNVis_JASMINE_End
	goto_if_set FLAG_SN_RECEIVED_HM_WATERFALL, SunyshoreCity_EventScript_SNVis_JASMINE_End
	clearflag FLAG_SN_HIDE_JASMINE
SunyshoreCity_EventScript_SNVis_JASMINE_End:
	return

SunyshoreCity_EventScript_SNJasmine::
	lock
	faceplayer
	msgbox SunyshoreCity_EventScript_SNJasmine_T1, MSGBOX_DEFAULT
@ Age of Legends test 131: one copy of each HM in the whole game, so this one gives a TM instead
	giveitem ITEM_TM_STEEL_BEAM
	setflag FLAG_SN_RECEIVED_HM_WATERFALL
	msgbox SunyshoreCity_EventScript_SNJasmine_T2, MSGBOX_DEFAULT
	closemessage
	sn_walkto VAR_LAST_TALKED, 17, 9, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement VAR_LAST_TALKED
	removeobject VAR_LAST_TALKED
	setflag FLAG_SN_HIDE_JASMINE
	release
	end
SunyshoreCity_EventScript_SNJasmine_T1:
	.string "Jasmine: Oh… {PLAYER}!\n"
	.string "I didn't think I'd see you out here.\p"
	.string "I'm on a little holiday from Olivine.\n"
	.string "The sea here is so blue…\p"
	.string "…Um, Volkner asked me to hold on to\n"
	.string "this for whoever beat him.\p"
	.string "I think that should be you.$"

SunyshoreCity_EventScript_SNJasmine_T2:
	.string "That TM holds Steel Beam.\p"
	.string "Steelix taught me how strong it is…\p"
	.string "…Um… Good luck, {PLAYER}.$"

SunyshoreCity_EventScript_SNVis_FLINT:
	setflag FLAG_SN_HIDE_FLINT
	goto_if_set FLAG_BADGE08_GET, SunyshoreCity_EventScript_SNVis_FLINT_End
	clearflag FLAG_SN_HIDE_FLINT
SunyshoreCity_EventScript_SNVis_FLINT_End:
	return

@ Chapter 4 notes: "flint doesn't need to be here at all. And volkner could be attending
@ the blackouts due to giovanis pylons yeah." Flint's spot by the Gym is a sailor now, who points you at the
@ lighthouse, where Volkner is keeping the power on.
SunyshoreCity_EventScript_SNFlint::
	lock
	faceplayer
	goto_if_set FLAG_SN_MET_VOLKNER, SunyshoreCity_EventScript_SNFlint_Back
	msgbox SunyshoreCity_EventScript_SNFlint_T1, MSGBOX_DEFAULT
	setflag FLAG_SN_MET_FLINT
	release
	end
SunyshoreCity_EventScript_SNFlint_Back:
	msgbox SunyshoreCity_EventScript_SNFlint_T4, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_EventScript_SNFlint_T1:
	.string "Here for the Gym? Volkner's not in.\p"
	.string "The power's been cutting out all over\n"
	.string "town since those big metal pylons went\l"
	.string "up on the hills.\p"
	.string "Volkner's up the Vista Lighthouse,\n"
	.string "trying to keep the lights on.$"



SunyshoreCity_EventScript_SNFlint_T4:
	.string "The lights are holding for now.\n"
	.string "Volkner's back at the Gym!$"

SunyshoreCity_EventScript_SNVis_SUNY_BARRY:
	setflag FLAG_SN_HIDE_SUNY_BARRY
	goto_if_unset FLAG_BADGE08_GET, SunyshoreCity_EventScript_SNVis_SUNY_BARRY_End
	goto_if_set FLAG_SN_SUNYSHORE_BARRY, SunyshoreCity_EventScript_SNVis_SUNY_BARRY_End
SunyshoreCity_EventScript_SNVis_SUNY_BARRY_End:
	return

SunyshoreCity_EventScript_SNBadge8Scene::
	lockall
	setvar VAR_TEMP_3, 0
	@ Age of Legends test 111: BARRY isn't in this story (FLAG_AOL_HIDE_BARRY), and this scene used to play
	@ with him invisible: an "!" over nobody, then JASMINE asking "Was that your friend?". Straight to JASMINE.
	setflag FLAG_SN_SUNYSHORE_BARRY
	goto SunyshoreCity_EventScript_SNBadge8Jasmine
SunyshoreCity_EventScript_SNBadge8Jasmine:
	goto_if_set FLAG_SN_RECEIVED_HM_WATERFALL, SunyshoreCity_EventScript_SNBadge8Scene_End
	sn_walktoplayer LOCALID_SN_SUNY_JASMINE, SN_SPEED_NORMAL, 0, 0
	waitmovement LOCALID_SN_SUNY_JASMINE
	sn_playerface LOCALID_SN_SUNY_JASMINE, 1
	waitmovement OBJ_EVENT_ID_PLAYER
	msgbox SunyshoreCity_Text_SNJasmineThanks, MSGBOX_DEFAULT
@ Age of Legends test 131: one copy of each HM in the whole game, so this one gives a TM instead
	giveitem ITEM_TM_STEEL_BEAM
	setflag FLAG_SN_RECEIVED_HM_WATERFALL
	msgbox SunyshoreCity_EventScript_SNJasmine_T2, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_SN_SUNY_JASMINE, 30, 13, SN_SPEED_NORMAL, DIR_SOUTH, 0, 0
	waitmovement LOCALID_SN_SUNY_JASMINE
SunyshoreCity_EventScript_SNBadge8Scene_End:
	releaseall
	end






SunyshoreCity_Text_SNJasmineThanks:
	.string "Jasmine: {PLAYER}! You beat Volkner?\n"
	.string "I watched from the doorway…\p"
	.string "I'm on a little holiday from Olivine.\n"
	.string "The sea here is so blue…\p"
	.string "…Um, Volkner asked me to hold on to\n"
	.string "this for whoever beat him.\p"
	.string "I think that should be you.$"
