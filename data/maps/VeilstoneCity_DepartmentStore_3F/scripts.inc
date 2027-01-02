VeilstoneCity_DepartmentStore_3F_MapScripts::
	.byte 0

VeilstoneCity_DepartmentStore_3F_Text_PtNpc1:
	.string "Hello, {PLAYER}. May I help you with\n"
	.string "anything?$"

VeilstoneCity_DepartmentStore_3F_EventScript_PtNpc1::
	msgbox VeilstoneCity_DepartmentStore_3F_Text_PtNpc1, MSGBOX_NPC
	end

VeilstoneCity_DepartmentStore_3F_Text_PtNpc2_0:
	.string "A friend traded me a Machoke.\p"
	.string "But instead of a Machoke, I got a\n"
	.string "different Pokémon!$"

VeilstoneCity_DepartmentStore_3F_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox VeilstoneCity_DepartmentStore_3F_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_DepartmentStore_3F_Text_PtNpc3_0:
	.string "I wrote some secrets in my Mail as a\n"
	.string "reminder...\p"
	.string "If someone reads it... I’m in deep\n"
	.string "trouble.$"

VeilstoneCity_DepartmentStore_3F_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox VeilstoneCity_DepartmentStore_3F_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_DepartmentStore_3F_EventScript_PtNpc4::
	@ Age of Legends test 147: the TM CORNER sells TMs again
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart VeilstoneCity_DepartmentStore_3F_Pokemart_AoLAttackTMs
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_DepartmentStore_3F_EventScript_PtNpc5::
	@ Age of Legends test 147: the TM CORNER sells TMs again
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart VeilstoneCity_DepartmentStore_3F_Pokemart_AoLStatusTMs
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_DepartmentStore_3F_Text_PtNpc6_0:
	.string "I would love to buy up all the\n"
	.string "merchandise here.\p"
	.string "Even once would do!$"

VeilstoneCity_DepartmentStore_3F_EventScript_PtNpc6::
	lock
	faceplayer
	msgbox VeilstoneCity_DepartmentStore_3F_Text_PtNpc6_0, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_DepartmentStore_3F_EventScript_PtSign1::
	msgbox VeilstoneCity_DepartmentStore_3F_Text_PtSign1, MSGBOX_SIGN
	end

VeilstoneCity_DepartmentStore_3F_Text_PtSign1:
	.string "B1F: Food & Produce\p"
	.string "1F: Trainers’ Zone\p"
	.string "2F: Battle Collection\p"
	.string "3F: TM Corner\p"
	.string "4F: Poké Dolls & Goods\p"
	.string "5F: Rooftop Plaza$"

	.align 2
VeilstoneCity_DepartmentStore_3F_Pokemart_AoLAttackTMs:
	.2byte ITEM_TM_TAKE_DOWN
	.2byte ITEM_TM_UPROAR
	.2byte ITEM_TM_HYPER_VOICE
	.2byte ITEM_TM_LEAF_BLADE
	.2byte ITEM_TM_FOUL_PLAY
	.2byte ITEM_TM_WILD_CHARGE
	.2byte ITEM_TM_PHANTOM_FORCE
	.2byte ITEM_TM_PETAL_BLIZZARD
	.2byte ITEM_TM_PLAY_ROUGH
	.2byte ITEM_TM_POLLEN_PUFF
	pokemartlistend

	.align 2
VeilstoneCity_DepartmentStore_3F_Pokemart_AoLStatusTMs:
	.2byte ITEM_TM_AGILITY
	.2byte ITEM_TM_AMNESIA
	.2byte ITEM_TM_CURSE
	.2byte ITEM_TM_BATON_PASS
	.2byte ITEM_TM_ENCORE
	.2byte ITEM_TM_COSMIC_POWER
	.2byte ITEM_TM_DRAGON_DANCE
	.2byte ITEM_TM_GRAVITY
	.2byte ITEM_TM_GRASSY_TERRAIN
	.2byte ITEM_TM_ELECTRIC_TERRAIN
	.2byte ITEM_TM_AURORA_VEIL
	.2byte ITEM_TM_COACHING
	.2byte ITEM_TM_DRAGON_CHEER
	pokemartlistend
