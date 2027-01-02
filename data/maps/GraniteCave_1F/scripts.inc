GraniteCave_1F_MapScripts::
	.byte 0

GraniteCave_1F_EventScript_Hiker::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_FLASH, GraniteCave_1F_EventScript_ReceivedFlash
	msgbox GraniteCave_1F_Text_GetsDarkAheadHereYouGo, MSGBOX_DEFAULT
	goto_if_set FLAG_AOL_SPROUT_TM, GraniteCave_1F_EventScript_HaveGleam @ test 223: the Elder of Sprout Tower gives it now
	@ Age of Legends test 131: FLASH is Kanto's HM05 now, so the HIKER hands over TM70 (DAZZLING GLEAM)
	giveitem ITEM_TM_DAZZLING_GLEAM
	setflag FLAG_RECEIVED_HM_FLASH
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_EventScript_HaveGleam:
	giveitem ITEM_BRIGHT_POWDER
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_HM_FLASH
	msgbox GraniteCave_1F_Text_ExplainBrightPowder, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_EventScript_ReceivedFlash::
	goto_if_unset FLAG_AOL_SPROUT_TM, GraniteCave_1F_EventScript_ReceivedGleam
	msgbox GraniteCave_1F_Text_ExplainDark, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_EventScript_ReceivedGleam::
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_Text_GetsDarkAheadHereYouGo:
	.string "Hey, you.\n"
	.string "It gets awfully dark ahead.\l"
	.string "It'll be tough trying to explore.\p"
	.string "That guy who came by earlier…\n"
	.string "Steven, I think it was.\p"
	.string "He knew how to use Flash, so he ought\n"
	.string "to be all right, but…\p"
	.string "You've got Flash too? Then you'll be\n"
	.string "fine. Here, take this anyway.$"

GraniteCave_1F_Text_ExplainFlash:
	.string "That TM is Dazzling Gleam.\p"
	.string "It hits with a blinding flash of\n"
	.string "light. Just the thing down here!$"

GraniteCave_1F_Text_ExplainBrightPowder:
	.string "That's Bright Powder.\p"
	.string "Give it to a Pokémon to hold. It\n"
	.string "sparkles so much that foes have a hard\l"
	.string "time aiming at it!$"

GraniteCave_1F_Text_ExplainDark:
	.string "It gets darker the deeper you go.\n"
	.string "Mind your step down there!$"
