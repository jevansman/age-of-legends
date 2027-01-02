SunyshoreCity_VistaLighthouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SunyshoreCity_VistaLighthouse_OnTransitionSN
	.byte 0

SunyshoreCity_VistaLighthouse_Text_PtNpc1_0:
	.string "The Vista Lighthouse represents\n"
	.string "safety and protection to us Sailors.$"

SunyshoreCity_VistaLighthouse_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox SunyshoreCity_VistaLighthouse_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_VistaLighthouse_Text_PtNpc2_0:
	.string "I love how far away you can see with\n"
	.string "the binoculars.\p"
	.string "I’m going to go that far away with my\n"
	.string "Pokémon one day!$"

SunyshoreCity_VistaLighthouse_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox SunyshoreCity_VistaLighthouse_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_VistaLighthouse_EventScript_PtSign1::
	msgbox SunyshoreCity_VistaLighthouse_Text_PtSign1, MSGBOX_SIGN
	end

SunyshoreCity_VistaLighthouse_Text_PtSign1:
	.string "{PLAYER} took a look through the\n"
	.string "binoculars.\p"
	.string "Far across the sea, the Pokémon League\n"
	.string "can be seen!$"

SunyshoreCity_VistaLighthouse_OnTransitionSN:
	call SunyshoreCity_VistaLighthouse_EventScript_SNVis_LH_VOLKNER
	end

SunyshoreCity_VistaLighthouse_EventScript_SNVis_LH_VOLKNER:
	setflag FLAG_SN_HIDE_LH_VOLKNER
	goto_if_set FLAG_SN_MET_VOLKNER, SunyshoreCity_VistaLighthouse_EventScript_SNVis_LH_VOLKNER_End
	goto_if_set FLAG_BADGE08_GET, SunyshoreCity_VistaLighthouse_EventScript_SNVis_LH_VOLKNER_End
	clearflag FLAG_SN_HIDE_LH_VOLKNER
SunyshoreCity_VistaLighthouse_EventScript_SNVis_LH_VOLKNER_End:
	return

SunyshoreCity_VistaLighthouse_EventScript_SNVolkner::
	lock
	faceplayer
	msgbox SunyshoreCity_VistaLighthouse_EventScript_SNVolkner_T1, MSGBOX_DEFAULT
	msgbox SunyshoreCity_VistaLighthouse_EventScript_SNVolkner_T2, MSGBOX_DEFAULT
	msgbox SunyshoreCity_VistaLighthouse_EventScript_SNVolkner_T3, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SN_MET_VOLKNER
	sn_walkto LOCALID_SN_LH_VOLKNER, 6, 7, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_SN_LH_VOLKNER
	removeobject LOCALID_SN_LH_VOLKNER
	setflag FLAG_SN_HIDE_LH_VOLKNER
	release
	end

SunyshoreCity_VistaLighthouse_EventScript_SNVolkner_T1:
	.string "Volkner: ...There. That should hold\n"
	.string "the lamp for a while.\p"
	.string "...Oh. A challenger? Sorry. I've been\n"
	.string "up here for days.$"

SunyshoreCity_VistaLighthouse_EventScript_SNVolkner_T2:
	.string "Those pylons on the hills pull power\n"
	.string "off the whole grid. Team Rocket's,\l"
	.string "they say. Giovanni's.\p"
	.string "Every time they hum, Sunyshore goes\n"
	.string "dark. Even this lighthouse.\p"
	.string "Ships need this light. So I've been\n"
	.string "running wires instead of running the\l"
	.string "Gym.$"

SunyshoreCity_VistaLighthouse_EventScript_SNVolkner_T3:
	.string "The lamp's on its own line now. It'll\n"
	.string "do.\p"
	.string "Come on. Let's go to the Gym. A good\n"
	.string "battle's what I need after this.$"
