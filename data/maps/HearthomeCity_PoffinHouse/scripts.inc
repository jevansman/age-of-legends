HearthomeCity_PoffinHouse_MapScripts::
	.byte 0

HearthomeCity_PoffinHouse_Text_PtNpc1_0:
	.string "Hi there! Welcome to the kitchen!\p"
	.string "Say, look what I found at the bottom of\n"
	.string "a crate of fish from Pastoria.\p"
	.string "A Dragon Scale! It's no use to a cook\n"
	.string "like me. Here, you have it!$"

HearthomeCity_PoffinHouse_EventScript_PtNpc1::
	lock
	faceplayer
	@ Four Regions: no Contests, so no Pokeblock case. Test 137: no Pokeblock talk at all here;
	@ this cook gives you a Dragon Scale instead.
	goto_if_set FLAG_AOL_POFFIN_DRAGON_SCALE, HearthomeCity_PoffinHouse_EventScript_DragonScaleAfter
	msgbox HearthomeCity_PoffinHouse_Text_PtNpc1_0, MSGBOX_DEFAULT
	giveitem ITEM_DRAGON_SCALE
	goto_if_eq VAR_RESULT, FALSE, HearthomeCity_PoffinHouse_EventScript_DragonScaleEnd
	setflag FLAG_AOL_POFFIN_DRAGON_SCALE
HearthomeCity_PoffinHouse_EventScript_DragonScaleAfter:
	msgbox HearthomeCity_PoffinHouse_Text_DragonScaleAfter, MSGBOX_DEFAULT
HearthomeCity_PoffinHouse_EventScript_DragonScaleEnd:
	release
	end

HearthomeCity_PoffinHouse_Text_DragonScaleAfter:
	.string "Use that Dragon Scale on a Seadra and\n"
	.string "see what happens!$"

HearthomeCity_PoffinHouse_Text_PtNpc2_0:
	.string "Eating good food makes people and\n"
	.string "Pokémon more energetic and happy.\p"
	.string "In that sense, we’re exactly alike.$"

HearthomeCity_PoffinHouse_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox HearthomeCity_PoffinHouse_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

HearthomeCity_PoffinHouse_Text_PtNpc3_0:
	.string "Have you got some Berries?\p"
	.string "Give one to a Pokémon to hold.\n"
	.string "It'll eat it just when it needs it most!$"

HearthomeCity_PoffinHouse_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox HearthomeCity_PoffinHouse_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

HearthomeCity_PoffinHouse_Text_PtNpc4_0:
	.string "Hearthome is the friendliest city in\n"
	.string "Sinnoh. Everyone says so!\p"
	.string "Well, everyone from Hearthome says so.$"

HearthomeCity_PoffinHouse_EventScript_PtNpc4::
	lock
	faceplayer
	msgbox HearthomeCity_PoffinHouse_Text_PtNpc4_0, MSGBOX_DEFAULT
	release
	end

Sinnoh_EventScript_GenericMart::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	goto_if_set FLAG_BADGE05_GET, Sinnoh_EventScript_GenericMart5
	goto_if_set FLAG_BADGE03_GET, Sinnoh_EventScript_GenericMart3
	goto_if_set FLAG_BADGE01_GET, Sinnoh_EventScript_GenericMart1
	pokemart Sinnoh_Pokemart_Tier0
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end
Sinnoh_EventScript_GenericMart1:
	pokemart Sinnoh_Pokemart_Tier1
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end
Sinnoh_EventScript_GenericMart3:
	pokemart Sinnoh_Pokemart_Tier3
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end
Sinnoh_EventScript_GenericMart5:
	pokemart Sinnoh_Pokemart_Tier5
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
Sinnoh_Pokemart_Tier0:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	pokemartlistend

	.align 2
Sinnoh_Pokemart_Tier1:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	pokemartlistend

	.align 2
Sinnoh_Pokemart_Tier3:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	.2byte ITEM_SUPER_REPEL
	pokemartlistend

	.align 2
Sinnoh_Pokemart_Tier5:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_MAX_REPEL
	pokemartlistend
