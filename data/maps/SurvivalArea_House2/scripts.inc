SurvivalArea_House2_MapScripts::
	.byte 0

SurvivalArea_House2_Text_PtNpc1_0:
	.string "There’s a move that makes the user\n"
	.string "faint, but it hits harder than almost\l"
	.string "anything.\p"
	.string "I’ve got the Technical Machine for it\n"
	.string "right here. You want it?$"

SurvivalArea_House2_Text_PtNpc1_1:
	.string "Self-Destruct’s a good move for a\n"
	.string "Pokémon that’s about to go down\l"
	.string "anyway.\p"
	.string "Take the foe down with it!$"

SurvivalArea_House2_EventScript_PtNpc1::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_SN_SURVIVAL_AREA_SOUTH_HOUSE_TM42, SurvivalArea_House2_EventScript_PtNpc1_ExplainFacade
	msgbox SurvivalArea_House2_Text_PtNpc1_0, MSGBOX_DEFAULT
	giveitem ITEM_TM_SELF_DESTRUCT, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_SN_SURVIVAL_AREA_SOUTH_HOUSE_TM42
	goto SurvivalArea_House2_EventScript_PtNpc1_ExplainFacade

SurvivalArea_House2_EventScript_PtNpc1_ExplainFacade:
	msgbox SurvivalArea_House2_Text_PtNpc1_1, MSGBOX_DEFAULT
	release
	end
