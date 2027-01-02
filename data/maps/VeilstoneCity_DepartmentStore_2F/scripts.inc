VeilstoneCity_DepartmentStore_2F_MapScripts::
	.byte 0

VeilstoneCity_DepartmentStore_2F_Text_PtNpc1_0:
	.string "Where can I find matching dresses for\n"
	.string "myself and my dear Pokémon?$"

VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox VeilstoneCity_DepartmentStore_2F_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_DepartmentStore_2F_Text_PtNpc2_0:
	.string "I’m going to give an HP Up to my\n"
	.string "Kricketot.\p"
	.string "This is going to raise its HP, huh?$"

VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox VeilstoneCity_DepartmentStore_2F_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_DepartmentStore_2F_Text_PtNpc3:
	.string "I hope that Counter app I gave you is\n"
	.string "useful.$"

VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc3::
	msgbox VeilstoneCity_DepartmentStore_2F_Text_PtNpc3, MSGBOX_NPC
	end

VeilstoneCity_DepartmentStore_2F_Text_PtNpc4:
	.string "Hello, {PLAYER}. May I help you with\n"
	.string "anything?$"

VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc4::
	msgbox VeilstoneCity_DepartmentStore_2F_Text_PtNpc4, MSGBOX_NPC
	end

VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc5::
	lock
	faceplayer
	goto Sinnoh_EventScript_GenericMart
	release
	end

VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc6::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart VeilstoneCity_DepartmentStore_2F_Pokemart_AoLEvolution
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

@ Age of Legends: there's no trading, so trade evolutions (Kadabra, Machoke,
@ Graveler, Haunter) use a Linking Cord. Each region's department store sells one.
	.align 2
VeilstoneCity_DepartmentStore_2F_Pokemart_AoLEvolution:
	.2byte ITEM_LINKING_CORD
	.2byte ITEM_KINGS_ROCK  @ test 224: what this region's own Pokemon evolve with, at the Linking Cord's price
	.2byte ITEM_METAL_COAT
	.2byte ITEM_DEEP_SEA_TOOTH
	.2byte ITEM_DEEP_SEA_SCALE
	.2byte ITEM_PRISM_SCALE
	.2byte ITEM_ICE_STONE
	.2byte ITEM_FIRE_STONE  @ test 224: every Eevee evolution in every region
	.2byte ITEM_WATER_STONE
	.2byte ITEM_THUNDER_STONE
	.2byte ITEM_LEAF_STONE
	.2byte ITEM_MOON_STONE  @ test 242: evolution items that were only ever lying around, so selling yours can't close the Pokedex
	.2byte ITEM_OVAL_STONE
	.2byte ITEM_BLACK_AUGURITE
	.2byte ITEM_PEAT_BLOCK
	.2byte ITEM_UPGRADE
	.2byte ITEM_DUBIOUS_DISC
	.2byte ITEM_SUN_STONE  @ test 243: everything this region's own Pokemon evolve with is sold here
	.2byte ITEM_SHINY_STONE
	.2byte ITEM_DUSK_STONE
	.2byte ITEM_DAWN_STONE
	.2byte ITEM_DRAGON_SCALE
	.2byte ITEM_ELECTIRIZER
	.2byte ITEM_MAGMARIZER
	.2byte ITEM_PROTECTOR
	.2byte ITEM_RAZOR_CLAW
	.2byte ITEM_RAZOR_FANG
	.2byte ITEM_REAPER_CLOTH
	.2byte ITEM_FOCUS_SASH
	.2byte ITEM_ELECTRIC_SEED
	.2byte ITEM_TERRAIN_EXTENDER
	.2byte ITEM_COVERT_CLOAK
	pokemartlistend

VeilstoneCity_DepartmentStore_2F_Text_PtNpc7_0:
	.string "I’m getting the Carbos! I should get a\n"
	.string "Protein instead, maybe.\p"
	.string "But Iron’s not bad, either.$"

VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc7::
	lock
	faceplayer
	msgbox VeilstoneCity_DepartmentStore_2F_Text_PtNpc7_0, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_DepartmentStore_2F_EventScript_PtSign1::
	msgbox VeilstoneCity_DepartmentStore_2F_Text_PtSign1, MSGBOX_SIGN
	end

VeilstoneCity_DepartmentStore_2F_Text_PtSign1:
	.string "B1F: Food & Produce\p"
	.string "1F: Trainers’ Zone\p"
	.string "2F: Battle Collection\p"
	.string "3F: TM Corner\p"
	.string "4F: Poké Dolls & Goods\p"
	.string "5F: Rooftop Plaza$"
