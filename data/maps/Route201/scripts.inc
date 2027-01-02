Route201_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route201_OnTransition
	.byte 0

Route201_OnTransition:
	call_if_eq VAR_SINNOH_HAS_POKEMON, 1, Sinnoh_EventScript_SetPokemonMenu
	aol_assistantisdawn
	goto_if_eq VAR_RESULT, MALE, Route201_EventScript_SetDawnGfx
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SINNOH_LUCAS
	end

Route201_EventScript_SetDawnGfx::
	aol_assistantisdawn
	goto_if_eq VAR_RESULT, FEMALE, Route201_EventScript_SetLucasGfx
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SINNOH_DAWN
	end
Route201_EventScript_SetLucasGfx:
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SINNOH_LUCAS
	end

Route201_EventScript_Barry::
	@ test 161: Platinum opening with BARRY (never plays: SkipSinnohIntro moves the story past it)
	goto Route201_EventScript_BarryEnd



Route201_EventScript_BarryEnd::
	releaseall
	end

Route201_EventScript_BlockSandgem::
	lockall
	msgbox Route201_Text_LakeFirst, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkLeft
	waitmovement 0
	releaseall
	end

Route201_EventScript_Clerk::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_ROUTE201_POTION, Route201_EventScript_ClerkAfter
	msgbox Route201_Text_PtPotion, MSGBOX_DEFAULT
	giveitem ITEM_POTION
	setflag FLAG_RECEIVED_ROUTE201_POTION
	release
	end
Route201_EventScript_ClerkAfter::
	msgbox Route201_Text_PtFindMarts, MSGBOX_DEFAULT
	release
	end



Route201_Text_LakeFirst:
	.string "{RIVAL} went west, toward Lake\n"
	.string "Verity. I should follow him first.$"

Route201_EventScript_NoPokemonGrass::
	lockall
	msgbox Sinnoh_Text_NoPokemonGrass, MSGBOX_DEFAULT
	closemessage
	specialvar VAR_RESULT, GetPlayerFacingDirection
	goto_if_eq VAR_RESULT, DIR_NORTH, Route201_EventScript_GrassBackDown
	goto_if_eq VAR_RESULT, DIR_SOUTH, Route201_EventScript_GrassBackUp
	goto_if_eq VAR_RESULT, DIR_WEST, Route201_EventScript_GrassBackRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkLeft
	goto Route201_EventScript_GrassBackEnd

Route201_EventScript_GrassBackDown::
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	goto Route201_EventScript_GrassBackEnd

Route201_EventScript_GrassBackUp::
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
	goto Route201_EventScript_GrassBackEnd

Route201_EventScript_GrassBackRight::
	applymovement LOCALID_PLAYER, Common_Movement_WalkRight

Route201_EventScript_GrassBackEnd::
	waitmovement 0
	releaseall
	end

Sinnoh_Text_NoPokemonGrass:
	.string "Wild Pokémon live in tall grass.\n"
	.string "It's too dangerous to go in\l"
	.string "without a Pokémon of your own!$"

Route201_EventScript_Sign1::
	msgbox Route201_Text_Sign1, MSGBOX_SIGN
	end

Route201_Text_Sign1:
	.string "Route 201\p"
	.string "West: Lake Verity\n"
	.string "South: Twinleaf Town\l"
	.string "East: Sandgem Town$"

Route201_EventScript_Sign2::
	msgbox Route201_Text_Sign2, MSGBOX_SIGN
	end

Route201_Text_Sign2:
	.string "Trainer Tips\p"
	.string "Press START to open the menu. You\n"
	.string "can check your Pokémon and your\l"
	.string "Bag there.$"

Route201_EventScript_Sign3::
	msgbox Route201_Text_Sign3, MSGBOX_SIGN
	end

Route201_Text_Sign3:
	.string "Beware of tall grass! Wild Pokémon\n"
	.string "may jump out at any time.$"

Route201_EventScript_PtNpc1::
	msgbox Route201_Text_PtNpc1, MSGBOX_NPC
	end

Route201_Text_PtNpc1:
	.string "Wild Pokémon lurk in tall grass. They\n"
	.string "can come bursting out at any time.\p"
	.string "So, if you're wanting to battle wild\n"
	.string "Pokémon, just walk in tall grass.\p"
	.string "If you want to avoid wild Pokémon,\n"
	.string "then stay out of the tall grass.$"

Route201_EventScript_PtNpc2::
	msgbox Route201_Text_PtNpc2, MSGBOX_NPC
	end

Route201_Text_PtNpc2:
	.string "That ledge is one way. Jump down for a\n"
	.string "shortcut to Twinleaf Town!$"

Route201_EventScript_PtNpc3::
	msgbox Route201_Text_PtNpc3, MSGBOX_NPC
	end

Route201_Text_PtNpc3:
	.string "If your Pokémon's health--that's its\n"
	.string "HP--is getting low, you should go home\l"
	.string "and get some rest.$"

Sinnoh_EventScript_SetPokemonMenu::
	setflag FLAG_SYS_POKEMON_GET
	return









































Route201_Text_PtPotion:
	.string "Hi! I work at a Pokémon Mart.\p"
	.string "Did you know that a Pokémon’s health is\n"
	.string "measured by Hit Points (HP)?\p"
	.string "If a Pokémon runs out of HP, it faints\n"
	.string "and can’t battle anymore.\p"
	.string "If a Pokémon’s HP gets low, you should\n"
	.string "heal it with a Potion.\p"
	.string "Here, let me give you a Potion as a free\n"
	.string "sample. First one’s free!\p"
	.string "It will automatically go in the Medicine\n"
	.string "Pocket of your Bag.$"

Route201_Text_PtFindMarts:
	.string "You can find a Pokémon Mart in cities\n"
	.string "and most major towns.$"






