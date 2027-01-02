LavenderTown_VolunteerPokemonHouse_Frlg_MapScripts::
	.byte 0

LavenderTown_VolunteerPokemonHouse_EventScript_MrFuji::
	lock
	faceplayer
	goto_if_set FLAG_GOT_POKE_FLUTE, LavenderTown_VolunteerPokemonHouse_EventScript_AlreadyHavePokeFlute
	msgbox LavenderTown_VolunteerPokemonHouse_Text_IdLikeYouToHaveThis
	checkitemspace ITEM_POKE_FLUTE
	goto_if_eq VAR_RESULT, FALSE, LavenderTown_VolunteerPokemonHouse_EventScript_NoRoomForPokeFlute
	setflag FLAG_GOT_POKE_FLUTE
	giveitem_msg LavenderTown_VolunteerPokemonHouse_Text_ReceivedPokeFluteFromMrFuji, ITEM_POKE_FLUTE, 1, MUS_RG_OBTAIN_KEY_ITEM
	msgbox LavenderTown_VolunteerPokemonHouse_Text_ExplainPokeFlute
	release
	end

LavenderTown_VolunteerPokemonHouse_EventScript_AlreadyHavePokeFlute::
	@ Age of Legends test 116: after GIOVANNI shows MEWTWO and you rescue MEW at the
	@ POKeMON MANSION, MR. FUJI confesses he cloned MEW for GIOVANNI.
	goto_if_set FLAG_AOL_FUJI_CONFESSED, LavenderTown_VolunteerPokemonHouse_EventScript_AoLFujiAfter
	goto_if_lt VAR_AOL_KANTO_STORY, 3, LavenderTown_VolunteerPokemonHouse_EventScript_AoLFujiFlute
	playbgm MUS_RG_SLOW_PALLET, FALSE
	msgbox LavenderTown_VolunteerPokemonHouse_Text_AoLFujiConfess, MSGBOX_DEFAULT
	setflag FLAG_AOL_FUJI_CONFESSED
	fadedefaultbgm
	release
	end
LavenderTown_VolunteerPokemonHouse_EventScript_AoLFujiFlute:
	msgbox LavenderTown_VolunteerPokemonHouse_Text_HasPokeFluteHelpedYou
	release
	end
LavenderTown_VolunteerPokemonHouse_EventScript_AoLFujiAfter:
	msgbox LavenderTown_VolunteerPokemonHouse_Text_AoLFujiAfter, MSGBOX_DEFAULT
	release
	end

LavenderTown_VolunteerPokemonHouse_EventScript_NoRoomForPokeFlute::
	msgbox LavenderTown_VolunteerPokemonHouse_Text_MustMakeRoomForThis
	release
	end

LavenderTown_VolunteerPokemonHouse_EventScript_LittleGirl::
	lock
	faceplayer
	famechecker FAMECHECKER_MRFUJI, 0
	msgbox LavenderTown_VolunteerPokemonHouse_Text_MrFujiLooksAfterOrphanedMons
	release
	end

LavenderTown_VolunteerPokemonHouse_EventScript_LittleBoy::
	msgbox LavenderTown_VolunteerPokemonHouse_Text_MonsNiceToHug, MSGBOX_NPC
	end

LavenderTown_VolunteerPokemonHouse_EventScript_Youngster::
	lock
	faceplayer
	goto_if_set FLAG_RESCUED_MR_FUJI, LavenderTown_VolunteerPokemonHouse_EventScript_YoungsterFujiBack
	msgbox LavenderTown_VolunteerPokemonHouse_Text_WhereDidMrFujiGo
	release
	end

LavenderTown_VolunteerPokemonHouse_EventScript_YoungsterFujiBack::
	msgbox LavenderTown_VolunteerPokemonHouse_Text_MrFujiWasPrayingForCubonesMother
	release
	end

LavenderTown_VolunteerPokemonHouse_EventScript_Nidorino::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_NIDORINO, CRY_MODE_NORMAL
	msgbox LavenderTown_VolunteerPokemonHouse_Text_Nidorino
	waitmoncry
	release
	end

LavenderTown_VolunteerPokemonHouse_EventScript_Psyduck::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PSYDUCK, CRY_MODE_NORMAL
	msgbox LavenderTown_VolunteerPokemonHouse_Text_Psyduck
	waitmoncry
	release
	end

LavenderTown_VolunteerPokemonHouse_EventScript_PokemonFanMagazine::
	lockall
	famechecker FAMECHECKER_MRFUJI, 2
	msgbox LavenderTown_VolunteerPokemonHouse_Text_GrandPrizeDrawingClipped
	releaseall
	end

LavenderTown_VolunteerPokemonHouse_EventScript_Bookshelf::
	msgbox LavenderTown_VolunteerPokemonHouse_Text_PokemonMagazinesLineShelf, MSGBOX_SIGN
	end

LavenderTown_PokemonCenter_1F_Text_HearMrFujiNotFromAroundHere::
	.string "I recently moved to this town.\p"
	.string "I hear that Mr. Fuji's not from\n"
	.string "these parts originally, either.$"

LavenderTown_VolunteerPokemonHouse_Text_WhereDidMrFujiGo::
	.string "That's odd, Mr. Fuji isn't here.\n"
	.string "Where'd he go?$"

LavenderTown_VolunteerPokemonHouse_Text_MrFujiWasPrayingForCubonesMother::
	.string "Mr. Fuji had been praying alone\n"
	.string "for Cubone's mother.$"

LavenderTown_VolunteerPokemonHouse_Text_MrFujiLooksAfterOrphanedMons::
	.string "This is really Mr. Fuji's house.\p"
	.string "He's really kind.\p"
	.string "He looks after abandoned and\n"
	.string "orphaned Pokémon.$"

LavenderTown_VolunteerPokemonHouse_Text_MonsNiceToHug::
	.string "It's so warm!\n"
	.string "Pokémon are so nice to hug.$"

LavenderTown_VolunteerPokemonHouse_Text_Nidorino::
	.string "Nidorino: Gaoo!$"

LavenderTown_VolunteerPokemonHouse_Text_Psyduck::
	.string "Psyduck: Gwappa!$"

LavenderTown_VolunteerPokemonHouse_Text_IdLikeYouToHaveThis::
	.string "Mr. Fuji: {PLAYER}…\p"
	.string "Those notes... I was young once, and\n"
	.string "clever, and a man paid me very well.\p"
	.string "I made something terrible for him.\p"
	.string "Every Pokémon I care for here is my way\n"
	.string "of trying to make up for it.\p"
	.string "...Forgive an old man. I'd like you to\n"
	.string "have this.$"

LavenderTown_VolunteerPokemonHouse_Text_ReceivedPokeFluteFromMrFuji::
	.string "{PLAYER} received a Poké Flute\n"
	.string "from Mr. Fuji.$"

LavenderTown_VolunteerPokemonHouse_Text_ExplainPokeFlute::
	.string "Upon hearing the Poké Flute,\n"
	.string "sleeping Pokémon will spring awake.\p"
	.string "Try using it on Pokémon that are\n"
	.string "sleeping obstacles.$"

LavenderTown_VolunteerPokemonHouse_Text_MustMakeRoomForThis::
	.string "You must make room for this!$"

LavenderTown_VolunteerPokemonHouse_Text_HasPokeFluteHelpedYou::
	.string "Mr. Fuji: Has my Poké Flute\n"
	.string "helped you?$"

LavenderTown_VolunteerPokemonHouse_Text_GrandPrizeDrawingClipped::
	.string "Pokémon Fan Magazine\n"
	.string "Monthly Grand Prize Drawing!\p"
	.string "The application form is…\p"
	.string "Gone! It's been clipped out.\n"
	.string "Someone must have applied already.$"

LavenderTown_VolunteerPokemonHouse_Text_PokemonMagazinesLineShelf::
	.string "Pokémon magazines line the shelf.\p"
	.string "Pokémon Insider…\p"
	.string "Pokémon Fan…$"


LavenderTown_VolunteerPokemonHouse_Text_AoLFujiConfess:
	.string "Mr. Fuji: {PLAYER}... I heard what\n"
	.string "happened at the Pokémon Mansion.\p"
	.string "So you've seen it. Mewtwo.\p"
	.string "...It was me.\p"
	.string "Years ago, on Cinnabar, Giovanni\n"
	.string "came to me with a Mew and a great\l"
	.string "deal of money.\p"
	.string "He wanted the strongest Pokémon there\n"
	.string "could ever be.\p"
	.string "And I was proud enough to make it for\n"
	.string "him. I cloned Mew, and Mewtwo was\l"
	.string "born.\p"
	.string "When I saw what it became, I ran.\n"
	.string "I burned my notes and came here.\p"
	.string "But running away doesn't undo\n"
	.string "anything.\p"
	.string "Now he has it in that armour, doing\n"
	.string "whatever he says...\p"
	.string "If anyone can stop him, I think it's\n"
	.string "you. Please.\p"
	.string "Don't let my mistake hurt anyone\n"
	.string "else.$"

LavenderTown_VolunteerPokemonHouse_Text_AoLFujiAfter:
	.string "Mr. Fuji: Mewtwo never asked to be\n"
	.string "made. None of this is its fault.\p"
	.string "Remember that, {PLAYER}.$"
