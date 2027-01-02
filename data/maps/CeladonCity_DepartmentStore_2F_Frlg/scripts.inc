CeladonCity_DepartmentStore_2F_Frlg_MapScripts::
	.byte 0

CeladonCity_DepartmentStore_2F_EventScript_Lass::
	msgbox CeladonCity_DepartmentStore_2F_Text_BuyReviveForLongOutings, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_2F_EventScript_FloorSign::
	msgbox CeladonCity_DepartmentStore_2F_Text_FloorSign, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_2F_EventScript_ClerkItems::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart CeladonCity_DepartmentStore_2F_Items
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
CeladonCity_DepartmentStore_2F_Items::
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_BLACK_BELT
	.2byte ITEM_SHARP_BEAK
	.2byte ITEM_TWISTED_SPOON
	.2byte ITEM_FAIRY_FEATHER
	.2byte ITEM_BRIGHT_POWDER
	.2byte ITEM_METRONOME
	.2byte ITEM_STICKY_BARB
	.2byte ITEM_RING_TARGET
	.2byte ITEM_FLOAT_STONE
	.2byte ITEM_BERRY_JUICE
	@ AoL: Life Orb, Focus Sash, Eviolite and Choice Band sold in Kanto too
	.2byte ITEM_LIFE_ORB
	.2byte ITEM_FOCUS_SASH
	.2byte ITEM_EVIOLITE
	.2byte ITEM_CHOICE_BAND
	.2byte ITEM_NONE
	release
	end

CeladonCity_DepartmentStore_2F_EventScript_ClerkTMs::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart CeladonCity_DepartmentStore_2F_TMs
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
CeladonCity_DepartmentStore_2F_TMs::
	.2byte ITEM_TM15
	.2byte ITEM_TM_FALSE_SWIPE
	.2byte ITEM_TM_ENDURE
	.2byte ITEM_TM_CAPTIVATE
	.2byte ITEM_TM_PAY_DAY
	.2byte ITEM_TM_WATER_GUN
	.2byte ITEM_TM_MEGA_DRAIN
	.2byte ITEM_TM_DRAGON_RAGE
	.2byte ITEM_TM_FIRE_SPIN
	.2byte ITEM_TM_MIMIC
	.2byte ITEM_TM_CONFUSE_RAY
	.2byte ITEM_TM_DEFENSE_CURL
	.2byte ITEM_TM_DETECT
	.2byte ITEM_TM_CHARM
	.2byte ITEM_TM_ROLLOUT
	.2byte ITEM_TM_FURY_CUTTER
	.2byte ITEM_TM_BEAT_UP
	.2byte ITEM_TM_CHARGE
	.2byte ITEM_TM_FAKE_TEARS
	.2byte ITEM_TM_SAND_TOMB
	.2byte ITEM_TM_VACUUM_WAVE
	.2byte ITEM_TM_ECHOED_VOICE
	.2byte ITEM_TM_ALLY_SWITCH
	.2byte ITEM_TM_TAIL_SLAP
	.2byte ITEM_TM_DRAINING_KISS
	.2byte ITEM_TM_CONFIDE
	.2byte ITEM_TM_EERIE_IMPULSE
	.2byte ITEM_TM_POWER_UP_PUNCH
	.2byte ITEM_TM_SCALE_SHOT
	.2byte ITEM_TM_CHILLING_WATER
	.2byte ITEM_NONE
	release
	end

CeladonCity_DepartmentStore_2F_Text_SuperRepelMorePowerfulRepel::
	.string "Super Repel keeps weak Pokémon at\n"
	.string "bay…\p"
	.string "Hmm, it's a more powerful Repel.$"

CeladonCity_DepartmentStore_2F_Text_BuyReviveForLongOutings::
	.string "For long outings, you should buy\n"
	.string "Revive.$"

CeladonCity_DepartmentStore_2F_Text_FloorSign::
	.string "Top-Grade Items for Trainers!\p"
	.string "2F: Trainer's Market$"

CeladonCity_DepartmentStore_2F_Text_LanceComesToBuyCapes::
	.string "We have a customer, Lance, who\n"
	.string "occasionally comes.\p"
	.string "He always buys capes.\p"
	.string "I wonder… Does he have many\n"
	.string "identical capes at home?$"
