LostTower_5F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LostTower_5F_OnTransitionSN
	.byte 0

@ this tower has no fog, so nobody waits for Defog up here and the two gifts are there from the start
LostTower_5F_OnTransitionSN:
	setflag FLAG_SN_USED_DEFOG_IN_ROUTE_209_LOST_TOWER_5F
	end

LostTower_5F_Text_PtNpc1_0:
	.string "Oh! You climbed all this way to pay\n"
	.string "your respects?\p"
	.string "That does my old heart good. Don’t be\n"
	.string "shy! Take this!$"

LostTower_5F_Text_PtNpc1_2:
	.string "That Fantina... It’s hard to tell what\n"
	.string "she’s thinking.\p"
	.string "But she has a compassionate heart. You\n"
	.string "know, she’s a regular visitor.$"

LostTower_5F_EventScript_PtNpc1::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_SN_ROUTE_209_LOST_TOWER_5F_SPELL_TAG, LostTower_5F_EventScript_PtNpc1_FantinaIsARegularVisitor
	msgbox LostTower_5F_Text_PtNpc1_0, MSGBOX_DEFAULT
	giveitem ITEM_MIRROR_HERB, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_SN_ROUTE_209_LOST_TOWER_5F_SPELL_TAG
	goto LostTower_5F_EventScript_PtNpc1_FantinaIsARegularVisitor
	release
	end

LostTower_5F_EventScript_PtNpc1_FantinaIsARegularVisitor:
	msgbox LostTower_5F_Text_PtNpc1_2, MSGBOX_DEFAULT
	release
	end

LostTower_5F_Text_PtNpc2_0:
	.string "Let me make your journey out of this\n"
	.string "place less frightening. Take this.$"

LostTower_5F_Text_PtNpc2_2:
	.string "The Lost Tower is where the spirits of\n"
	.string "departed Pokémon are put to rest.\p"
	.string "Those that enjoyed long lives... Those\n"
	.string "whose times were short...\p"
	.string "All the departed Pokémon shall find\n"
	.string "solace here...$"

LostTower_5F_EventScript_PtNpc2::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_SN_ROUTE_209_LOST_TOWER_5F_CLEANSE_TAG, LostTower_5F_EventScript_PtNpc2_PokemonFindSolaceHere
	msgbox LostTower_5F_Text_PtNpc2_0, MSGBOX_DEFAULT
	giveitem ITEM_EJECT_PACK, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_SN_ROUTE_209_LOST_TOWER_5F_CLEANSE_TAG
	goto LostTower_5F_EventScript_PtNpc2_PokemonFindSolaceHere
	release
	end

LostTower_5F_EventScript_PtNpc2_PokemonFindSolaceHere:
	msgbox LostTower_5F_Text_PtNpc2_2, MSGBOX_DEFAULT
	release
	end
