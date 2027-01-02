LilycoveCity_DepartmentStore_4F_MapScripts::
	.byte 0

LilycoveCity_DepartmentStore_4F_EventScript_Gentleman::
	msgbox LilycoveCity_DepartmentStore_4F_Text_AttackOrDefenseTM, MSGBOX_NPC
	end

LilycoveCity_DepartmentStore_4F_EventScript_Woman::
	msgbox LilycoveCity_DepartmentStore_4F_Text_FiftyDifferentTMs, MSGBOX_NPC
	end

LilycoveCity_DepartmentStore_4F_EventScript_Youngster::
	msgbox LilycoveCity_DepartmentStore_4F_Text_PokemonOnlyHaveFourMoves, MSGBOX_NPC
	end

LilycoveCity_DepartmentStore_4F_EventScript_ClerkLeft::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart LilycoveCity_DepartmentStore_4F_Pokemart_AttackTMs
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
LilycoveCity_DepartmentStore_4F_Pokemart_AttackTMs:
	.2byte ITEM_TM_BLIZZARD
	.2byte ITEM_TM_THUNDER
	.2byte ITEM_TM_FIRE_BLAST
	.2byte ITEM_TM_HEADBUTT
	.2byte ITEM_TM_HORN_DRILL
	.2byte ITEM_TM_LOW_KICK
	.2byte ITEM_TM_SEISMIC_TOSS
	.2byte ITEM_TM_NIGHT_SHADE
	.2byte ITEM_TM_BIDE
	.2byte ITEM_TM_SUPER_FANG
	.2byte ITEM_TM_AIR_SLASH
	.2byte ITEM_TM_PSYCHO_CUT
	.2byte ITEM_TM_VENOSHOCK
	.2byte ITEM_TM_ACID_SPRAY
	.2byte ITEM_TM_STORED_POWER
	.2byte ITEM_TM_RETALIATE
	.2byte ITEM_TM_VOLT_SWITCH
	.2byte ITEM_TM_RAZOR_SHELL
	.2byte ITEM_TM_MYSTICAL_FIRE
	.2byte ITEM_TM_SMART_STRIKE
	.2byte ITEM_TM_STOMPING_TANTRUM
	.2byte ITEM_TM_GRASSY_GLIDE
	.2byte ITEM_TM_SKITTER_SMACK
	.2byte ITEM_TM_LASH_OUT
	.2byte ITEM_TM_SCORCHING_SANDS
	.2byte ITEM_TM_TEMPER_FLARE
	.2byte ITEM_TM_PSYCHIC_NOISE
	pokemartlistend

LilycoveCity_DepartmentStore_4F_EventScript_ClerkRight::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart LilycoveCity_DepartmentStore_4F_Pokemart_DefenseTMs
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
LilycoveCity_DepartmentStore_4F_Pokemart_DefenseTMs:
	.2byte ITEM_TM_COUNTER
	.2byte ITEM_TM_FISSURE
	.2byte ITEM_TM_CROSS_POISON
	.2byte ITEM_TM_BURNING_JEALOUSY
	pokemartlistend

LilycoveCity_DepartmentStore_4F_Text_AttackOrDefenseTM:
	.string "Hmm…\p"
	.string "An attacking move…\n"
	.string "Or a defensive move…\p"
	.string "It's no easy matter to decide which TM\n"
	.string "moves should be taught to Pokémon…$"

LilycoveCity_DepartmentStore_4F_Text_FiftyDifferentTMs:
	.string "There are so many different kinds of\n"
	.string "TM moves.\p"
	.string "A catalog I read said there are fifty\n"
	.string "different kinds.$"

LilycoveCity_DepartmentStore_4F_Text_PokemonOnlyHaveFourMoves:
	.string "I'd like to get all the different TMs,\n"
	.string "but a Pokémon learns only four moves.$"

