@ Age of Legends: the League Stat Coach, one in each League lobby.
@ Pays Bottle Caps for badges (2 each), judges IVs/EVs, Hyper Trains a stat for a Bottle Cap,
@ resets EVs or sets a preset spread for free, and sells mints, vitamins, feathers and EV berries.

AoL_EventScript_StatCoach::
	lock
	faceplayer
	msgbox AoL_StatCoach_Text_Intro, MSGBOX_DEFAULT
	special AoL_StatCoach_PayCaps
	goto_if_eq VAR_RESULT, 0xFFFF, AoL_StatCoach_EventScript_BagFull
	goto_if_eq VAR_RESULT, 0, AoL_StatCoach_EventScript_Menu
	msgbox AoL_StatCoach_Text_HereAreCaps, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	goto AoL_StatCoach_EventScript_Menu
	end

AoL_StatCoach_EventScript_BagFull::
	msgbox AoL_StatCoach_Text_BagFull, MSGBOX_DEFAULT
	goto AoL_StatCoach_EventScript_Menu
	end

AoL_StatCoach_EventScript_Menu::
	message AoL_StatCoach_Text_WhatToDo
	waitmessage
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, AoL_StatCoach_Text_OptJudge, AoL_StatCoach_Text_OptHyper, AoL_StatCoach_Text_OptPreset, AoL_StatCoach_Text_OptReset, AoL_StatCoach_Text_OptShop, AoL_StatCoach_Text_OptBye
	switch VAR_RESULT
	case 0, AoL_StatCoach_EventScript_Judge
	case 1, AoL_StatCoach_EventScript_Hyper
	case 2, AoL_StatCoach_EventScript_Preset
	case 3, AoL_StatCoach_EventScript_Reset
	case 4, AoL_StatCoach_EventScript_Shop
	goto AoL_StatCoach_EventScript_Bye
	end

AoL_StatCoach_EventScript_ChooseMon::
	msgbox AoL_StatCoach_Text_WhichMon, MSGBOX_DEFAULT
	special ChoosePartyMon
	waitstate
	return

AoL_StatCoach_EventScript_Judge::
	call AoL_StatCoach_EventScript_ChooseMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, AoL_StatCoach_EventScript_Menu
	special AoL_StatCoach_Judge
	goto_if_eq VAR_RESULT, 0, AoL_StatCoach_EventScript_NotThatOne
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto AoL_StatCoach_EventScript_Menu
	end

AoL_StatCoach_EventScript_Hyper::
	checkitem ITEM_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, AoL_StatCoach_EventScript_NoCap
	call AoL_StatCoach_EventScript_ChooseMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, AoL_StatCoach_EventScript_Menu
	message AoL_StatCoach_Text_WhichStat
	waitmessage
	dynmultichoice 0, 0, FALSE, 7, 0, DYN_MULTICHOICE_CB_NONE, AoL_StatCoach_Text_StatHP, AoL_StatCoach_Text_StatAtk, AoL_StatCoach_Text_StatDef, AoL_StatCoach_Text_StatSpA, AoL_StatCoach_Text_StatSpD, AoL_StatCoach_Text_StatSpe, AoL_StatCoach_Text_OptBack
	goto_if_ge VAR_RESULT, 6, AoL_StatCoach_EventScript_Menu
	copyvar VAR_0x8005, VAR_RESULT
	special AoL_StatCoach_HyperTrain
	switch VAR_RESULT
	case 0, AoL_StatCoach_EventScript_AlreadyMax
	case 2, AoL_StatCoach_EventScript_NoCap
	case 3, AoL_StatCoach_EventScript_NotThatOne
	playse SE_EXP_MAX
	msgbox AoL_StatCoach_Text_Trained, MSGBOX_DEFAULT
	goto AoL_StatCoach_EventScript_Menu
	end

AoL_StatCoach_EventScript_AlreadyMax::
	msgbox AoL_StatCoach_Text_AlreadyMax, MSGBOX_DEFAULT
	goto AoL_StatCoach_EventScript_Menu
	end

AoL_StatCoach_EventScript_NoCap::
	msgbox AoL_StatCoach_Text_NoCap, MSGBOX_DEFAULT
	goto AoL_StatCoach_EventScript_Menu
	end

AoL_StatCoach_EventScript_NotThatOne::
	msgbox AoL_StatCoach_Text_NotThatOne, MSGBOX_DEFAULT
	goto AoL_StatCoach_EventScript_Menu
	end

AoL_StatCoach_EventScript_Preset::
	call AoL_StatCoach_EventScript_ChooseMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, AoL_StatCoach_EventScript_Menu
	message AoL_StatCoach_Text_WhichPreset
	waitmessage
	dynmultichoice 0, 0, FALSE, 7, 0, DYN_MULTICHOICE_CB_NONE, AoL_StatCoach_Text_PresetFastPhys, AoL_StatCoach_Text_PresetFastSpec, AoL_StatCoach_Text_PresetBulkyPhys, AoL_StatCoach_Text_PresetBulkySpec, AoL_StatCoach_Text_PresetPhysWall, AoL_StatCoach_Text_PresetSpecWall, AoL_StatCoach_Text_OptBack
	goto_if_ge VAR_RESULT, 6, AoL_StatCoach_EventScript_Menu
	copyvar VAR_0x8005, VAR_RESULT
	special AoL_StatCoach_SetPreset
	goto_if_eq VAR_RESULT, 0, AoL_StatCoach_EventScript_NotThatOne
	playse SE_EXP_MAX
	msgbox AoL_StatCoach_Text_PresetDone, MSGBOX_DEFAULT
	goto AoL_StatCoach_EventScript_Menu
	end

AoL_StatCoach_EventScript_Reset::
	call AoL_StatCoach_EventScript_ChooseMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, AoL_StatCoach_EventScript_Menu
	msgbox AoL_StatCoach_Text_ResetSure, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_StatCoach_EventScript_Menu
	special AoL_StatCoach_ResetEVs
	goto_if_eq VAR_RESULT, 0, AoL_StatCoach_EventScript_NotThatOne
	playse SE_EXP_MAX
	msgbox AoL_StatCoach_Text_ResetDone, MSGBOX_DEFAULT
	goto AoL_StatCoach_EventScript_Menu
	end

AoL_StatCoach_EventScript_Shop::
	message AoL_StatCoach_Text_Shop
	waitmessage
	pokemart AoL_StatCoach_ShopItems
	goto AoL_StatCoach_EventScript_Menu
	end

	.align 2
AoL_StatCoach_ShopItems:
	.2byte ITEM_HP_UP
	.2byte ITEM_PROTEIN
	.2byte ITEM_IRON
	.2byte ITEM_CALCIUM
	.2byte ITEM_ZINC
	.2byte ITEM_CARBOS
	.2byte ITEM_HEALTH_FEATHER
	.2byte ITEM_MUSCLE_FEATHER
	.2byte ITEM_RESIST_FEATHER
	.2byte ITEM_GENIUS_FEATHER
	.2byte ITEM_CLEVER_FEATHER
	.2byte ITEM_SWIFT_FEATHER
	.2byte ITEM_POMEG_BERRY
	.2byte ITEM_KELPSY_BERRY
	.2byte ITEM_QUALOT_BERRY
	.2byte ITEM_HONDEW_BERRY
	.2byte ITEM_GREPA_BERRY
	.2byte ITEM_TAMATO_BERRY
	.2byte ITEM_LONELY_MINT
	.2byte ITEM_ADAMANT_MINT
	.2byte ITEM_NAUGHTY_MINT
	.2byte ITEM_BRAVE_MINT
	.2byte ITEM_BOLD_MINT
	.2byte ITEM_IMPISH_MINT
	.2byte ITEM_LAX_MINT
	.2byte ITEM_RELAXED_MINT
	.2byte ITEM_MODEST_MINT
	.2byte ITEM_MILD_MINT
	.2byte ITEM_RASH_MINT
	.2byte ITEM_QUIET_MINT
	.2byte ITEM_CALM_MINT
	.2byte ITEM_GENTLE_MINT
	.2byte ITEM_CAREFUL_MINT
	.2byte ITEM_SASSY_MINT
	.2byte ITEM_TIMID_MINT
	.2byte ITEM_HASTY_MINT
	.2byte ITEM_JOLLY_MINT
	.2byte ITEM_NAIVE_MINT
	.2byte ITEM_SERIOUS_MINT
	.2byte ITEM_NONE

AoL_StatCoach_EventScript_Bye::
	msgbox AoL_StatCoach_Text_Bye, MSGBOX_DEFAULT
	release
	end

AoL_StatCoach_Text_Intro:
	.string "I'm the League's Stat Coach.\n"
	.string "Every Trainer who reaches this door\l"
	.string "deserves a team at its best.$"

AoL_StatCoach_Text_HereAreCaps:
	.string "For the badges you've earned, here are\n"
	.string "{STR_VAR_1} Bottle Caps.\p"
	.string "One Bottle Cap Hyper Trains one stat\n"
	.string "to its full potential.$"

AoL_StatCoach_Text_BagFull:
	.string "You've earned Bottle Caps, but your\n"
	.string "Bag is full. Make room and come back.$"

AoL_StatCoach_Text_WhatToDo:
	.string "What can I do for you?$"

AoL_StatCoach_Text_OptJudge:
	.string "Judge stats$"
AoL_StatCoach_Text_OptHyper:
	.string "Hyper Train$"
AoL_StatCoach_Text_OptPreset:
	.string "Set EV spread$"
AoL_StatCoach_Text_OptReset:
	.string "Reset EVs$"
AoL_StatCoach_Text_OptShop:
	.string "Shop$"
AoL_StatCoach_Text_OptBye:
	.string "Bye$"
AoL_StatCoach_Text_OptBack:
	.string "Back$"

AoL_StatCoach_Text_WhichMon:
	.string "Which Pokémon?$"

AoL_StatCoach_Text_WhichStat:
	.string "Which stat should I Hyper Train?$"

AoL_StatCoach_Text_StatHP:
	.string "HP$"
AoL_StatCoach_Text_StatAtk:
	.string "Attack$"
AoL_StatCoach_Text_StatDef:
	.string "Defense$"
AoL_StatCoach_Text_StatSpA:
	.string "Sp. Atk$"
AoL_StatCoach_Text_StatSpD:
	.string "Sp. Def$"
AoL_StatCoach_Text_StatSpe:
	.string "Speed$"

AoL_StatCoach_Text_Trained:
	.string "Done! That stat is now as good as\n"
	.string "it can be. One Bottle Cap used.$"

AoL_StatCoach_Text_AlreadyMax:
	.string "That stat is already at its best.\n"
	.string "Keep your Bottle Cap.$"

AoL_StatCoach_Text_NoCap:
	.string "Hyper Training takes a Bottle Cap,\n"
	.string "and you don't have one.\p"
	.string "I hand out two for every badge.$"

AoL_StatCoach_Text_NotThatOne:
	.string "I can't train that one.$"

AoL_StatCoach_Text_WhichPreset:
	.string "Pick a spread. It replaces all of\n"
	.string "this Pokémon's EVs.$"

AoL_StatCoach_Text_PresetFastPhys:
	.string "Fast hitter (Atk/Spe)$"
AoL_StatCoach_Text_PresetFastSpec:
	.string "Fast caster (SpA/Spe)$"
AoL_StatCoach_Text_PresetBulkyPhys:
	.string "Bulky hitter (HP/Atk)$"
AoL_StatCoach_Text_PresetBulkySpec:
	.string "Bulky caster (HP/SpA)$"
AoL_StatCoach_Text_PresetPhysWall:
	.string "Wall (HP/Def)$"
AoL_StatCoach_Text_PresetSpecWall:
	.string "Wall (HP/SpD)$"

AoL_StatCoach_Text_PresetDone:
	.string "There! New spread set. Fine-tune it\n"
	.string "with vitamins, feathers and berries.$"

AoL_StatCoach_Text_ResetSure:
	.string "Wipe all of this Pokémon's EVs?$"

AoL_StatCoach_Text_ResetDone:
	.string "All EVs cleared. A fresh start!$"

AoL_StatCoach_Text_Shop:
	.string "Vitamins, feathers, EV berries and\n"
	.string "mints. Take your pick.$"

AoL_StatCoach_Text_Bye:
	.string "Train well. The League is waiting.$"
