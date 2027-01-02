@ Age of Legends test 129: trainers who give you an item after you first beat them (tools/four_regions/trainer_gifts.py).

AoL_Text_TrainerGift_0:
	.string "Nice battle! Here, I want you\nto have this.$"

AoL_Text_TrainerGift_1:
	.string "You earned this. Take it!$"

AoL_Text_TrainerGift_2:
	.string "I won't need these as much as\nyou will. Here!$"

AoL_Text_TrainerGift_2One:
	.string "I won't need this as much as\nyou will. Here!$"

AoL_Text_TrainerGift_3:
	.string "Not bad at all! This should\nhelp you out.$"

AoL_EventScript_TrainerGift_HOENN_CHARLIE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_REPEL, 2
	release
	end

AoL_EventScript_TrainerGift_HOENN_GARRISON::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_LUM_BERRY, 1
	release
	end

AoL_EventScript_TrainerGift_HOENN_MARK::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_ULTRA_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_HOENN_TASHA::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_ETHER, 2
	release
	end

AoL_EventScript_TrainerGift_HOENN_LYLE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_HOENN_ANDREW::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_ANTIDOTE, 2
	release
	end

AoL_EventScript_TrainerGift_HOENN_BILLY::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_HOENN_LUIS::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_ETHER, 2
	release
	end

AoL_EventScript_TrainerGift_HOENN_CAMRON::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_ULTRA_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_HOENN_JEROME::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_NET_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_HOENN_ALICE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_POTION, 3
	release
	end

AoL_EventScript_TrainerGift_HOENN_DALE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_GREAT_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_HOENN_JASMINE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_BURN_HEAL, 2
	release
	end

AoL_EventScript_TrainerGift_HOENN_ROBIN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE, 1
	release
	end

AoL_EventScript_TrainerGift_HOENN_JUSTIN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_SITRUS_BERRY, 2
	release
	end

AoL_EventScript_TrainerGift_HOENN_SEBASTIAN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_ETHER, 2
	release
	end

AoL_EventScript_TrainerGift_HOENN_JOSHUA::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE, 3
	release
	end

AoL_EventScript_TrainerGift_HOENN_HAYDEN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_X_ATTACK, 2
	release
	end

AoL_EventScript_TrainerGift_HOENN_LARRY::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_SITRUS_BERRY, 2
	release
	end

AoL_EventScript_TrainerGift_HOENN_COBY::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_REPEL, 2
	release
	end

AoL_EventScript_TrainerGift_HOENN_NANCY::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_SITRUS_BERRY, 2
	release
	end

AoL_EventScript_TrainerGift_HOENN_KOICHI::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_REPEL, 2
	release
	end

AoL_EventScript_TrainerGift_HOENN_DAWSON::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_NUGGET, 1
	release
	end

AoL_EventScript_TrainerGift_HOENN_AISHA::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_REPEL, 2
	release
	end

AoL_EventScript_TrainerGift_HOENN_DEANDRE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_LUM_BERRY, 1
	release
	end

AoL_EventScript_TrainerGift_HOENN_GREG::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_NET_BALL, 2
	release
	end

AoL_EventScript_TrainerGift_HOENN_BRENT::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_ETHER, 2
	release
	end

AoL_EventScript_TrainerGift_HOENN_COLIN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE, 2
	release
	end

AoL_EventScript_TrainerGift_HOENN_VANESSA::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE, 2
	release
	end

AoL_EventScript_TrainerGift_HOENN_ED::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_ULTRA_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_HOENN_BRAXTON::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE, 2
	release
	end

AoL_EventScript_TrainerGift_HOENN_ISABELLA::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2One, MSGBOX_DEFAULT
	giveitem ITEM_LUM_BERRY, 1
	release
	end

AoL_EventScript_TrainerGift_HOENN_NOLEN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2One, MSGBOX_DEFAULT
	giveitem ITEM_PP_UP, 1
	release
	end

AoL_EventScript_TrainerGift_HOENN_ISOBEL::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE, 3
	release
	end

AoL_EventScript_TrainerGift_HOENN_DONNY::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_DIVE_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_HOENN_HARRISON::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_DIVE_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_HOENN_ALLISON::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2One, MSGBOX_DEFAULT
	giveitem ITEM_FULL_RESTORE, 1
	release
	end

AoL_EventScript_TrainerGift_HOENN_KEVIN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_ULTRA_BALL, 5
	release
	end

AoL_EventScript_TrainerGift_HOENN_DANA::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_ULTRA_BALL, 5
	release
	end

AoL_EventScript_TrainerGift_HOENN_WARREN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_DUSK_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_HOENN_LAUREL::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE, 1
	release
	end

AoL_EventScript_TrainerGift_HOENN_MIKE_2::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2One, MSGBOX_DEFAULT
	giveitem ITEM_ESCAPE_ROPE, 1
	release
	end

AoL_EventScript_TrainerGift_HOENN_COLTON::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2One, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE, 1
	release
	end

AoL_EventScript_TrainerGift_HOENN_HOPE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REPEL, 2
	release
	end

AoL_EventScript_TrainerGift_HOENN_SAMUEL::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_MAX_POTION, 2
	release
	end

AoL_EventScript_TrainerGift_HOENN_FELIX::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2One, MSGBOX_DEFAULT
	giveitem ITEM_FULL_RESTORE, 1
	release
	end

AoL_EventScript_TrainerGift_JOHTO_NARD::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_AWAKENING, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_EDDIE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_REPEL, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_TERU::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_POTION, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_ANDRE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_DIVE_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_JOHTO_T129_GIDEON::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_REPEL, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_T129_MAYA::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_T129_HOWARD::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_PP_UP, 1
	release
	end

AoL_EventScript_TrainerGift_JOHTO_T129_KAITO::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_ULTRA_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_JOHTO_T129_HANA::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_FULL_HEAL, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_JACK::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_X_ATTACK, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_HUEY::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_GREAT_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_JOHTO_PRESTON::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2One, MSGBOX_DEFAULT
	giveitem ITEM_NUGGET, 1
	release
	end

AoL_EventScript_TrainerGift_JOHTO_GAVEN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE, 1
	release
	end

AoL_EventScript_TrainerGift_JOHTO_JAKE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_PP_UP, 1
	release
	end

AoL_EventScript_TrainerGift_JOHTO_BLAKE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_PP_UP, 1
	release
	end

AoL_EventScript_TrainerGift_JOHTO_GILBERT::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_MAX_POTION, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_MIKEY::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_ORAN_BERRY, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_WADE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2One, MSGBOX_DEFAULT
	giveitem ITEM_ESCAPE_ROPE, 1
	release
	end

AoL_EventScript_TrainerGift_JOHTO_ALBERT::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_JOHTO_PETER::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_PARALYZE_HEAL, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_KATE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_GREAT_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_JOHTO_TODD::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_SITRUS_BERRY, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_IVAN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_SITRUS_BERRY, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_IRWIN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_REPEL, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_ALAN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_SITRUS_BERRY, 1
	release
	end

AoL_EventScript_TrainerGift_JOHTO_HARRY::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_DIVE_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_JOHTO_RUTH::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_NUGGET, 1
	release
	end

AoL_EventScript_TrainerGift_JOHTO_ELAINE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_REPEL, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_KARA::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_ICE_HEAL, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_MATHEW::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_SITRUS_BERRY, 1
	release
	end

AoL_EventScript_TrainerGift_JOHTO_BENJAMIN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_QUICK_BALL, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_SPENCER::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_SITRUS_BERRY, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_EDGAR::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_FULL_HEAL, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_CYBIL::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_KELLY::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_ULTRA_BALL, 5
	release
	end

AoL_EventScript_TrainerGift_JOHTO_QUENTIN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_SITRUS_BERRY, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_TED::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_FULL_RESTORE, 1
	release
	end

AoL_EventScript_TrainerGift_JOHTO_GRANT::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_SITRUS_BERRY, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_CHOW::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_ANTIDOTE, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_NEAL::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2One, MSGBOX_DEFAULT
	giveitem ITEM_ESCAPE_ROPE, 1
	release
	end

AoL_EventScript_TrainerGift_JOHTO_RAY::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_ANTIDOTE, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_CALVIN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_ICE_HEAL, 2
	release
	end

AoL_EventScript_TrainerGift_JOHTO_EMMA::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_X_ATTACK, 2
	release
	end

AoL_EventScript_TrainerGift_RUIN_MANIAC_LAWSON::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE, 3
	release
	end

AoL_EventScript_TrainerGift_BIRD_KEEPER_HAROLD::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_PP_UP, 1
	release
	end

AoL_EventScript_TrainerGift_YOUNGSTER_DESTIN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_ULTRA_BALL, 5
	release
	end

AoL_EventScript_TrainerGift_CRUSH_GIRL_JOCELYN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_ULTRA_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_LASS_IRIS::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_BLACK_BELT_SHEA::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_HYPER_POTION, 2
	release
	end

AoL_EventScript_TrainerGift_YOUNGSTER_JOHNSON::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_PP_UP, 1
	release
	end

AoL_EventScript_TrainerGift_BURGLAR_SIMON::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_ETHER, 2
	release
	end

AoL_EventScript_TrainerGift_CHANNELER_HOPE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE, 1
	release
	end

AoL_EventScript_TrainerGift_CHANNELER_RUTH::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_SITRUS_BERRY, 1
	release
	end

AoL_EventScript_TrainerGift_PICNICKER_DANA::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_SITRUS_BERRY, 2
	release
	end

AoL_EventScript_TrainerGift_HIKER_ERIC::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_X_ATTACK, 2
	release
	end

AoL_EventScript_TrainerGift_POKEMANIAC_MARK::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_POTION, 2
	release
	end

AoL_EventScript_TrainerGift_ENGINEER_BRAXTON::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2One, MSGBOX_DEFAULT
	giveitem ITEM_SITRUS_BERRY, 1
	release
	end

AoL_EventScript_TrainerGift_FISHERMAN_ANDREW::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_GREAT_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_PICNICKER_SUSIE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_SITRUS_BERRY, 2
	release
	end

AoL_EventScript_TrainerGift_BIKER_GERALD::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_AWAKENING, 2
	release
	end

AoL_EventScript_TrainerGift_PICNICKER_BECKY::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_SITRUS_BERRY, 2
	release
	end

AoL_EventScript_TrainerGift_CUE_BALL_KOJI::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_HYPER_POTION, 2
	release
	end

AoL_EventScript_TrainerGift_BIKER_WILLIAM::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_PP_UP, 1
	release
	end

AoL_EventScript_TrainerGift_BIRD_KEEPER_WILTON::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_QUICK_BALL, 2
	release
	end

AoL_EventScript_TrainerGift_SWIMMER_MALE_DOUGLAS::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_PP_UP, 1
	release
	end

AoL_EventScript_TrainerGift_SWIMMER_FEMALE_NORA::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_ETHER, 2
	release
	end

AoL_EventScript_TrainerGift_SWIMMER_MALE_JACK::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_NET_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_YOUNGSTER_DAN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_REPEL, 2
	release
	end

AoL_EventScript_TrainerGift_BUG_CATCHER_COLTON::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_NET_BALL, 2
	release
	end

AoL_EventScript_TrainerGift_LASS_CRISSY::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_ANTIDOTE, 2
	release
	end

AoL_EventScript_TrainerGift_CAMPER_JEFF::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_ORAN_BERRY, 3
	release
	end

AoL_EventScript_TrainerGift_LASS_JULIA::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_POTION, 2
	release
	end

AoL_EventScript_TrainerGift_HIKER_ALAN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE, 1
	release
	end

AoL_EventScript_TrainerGift_GENTLEMAN_ARTHUR::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_NUGGET, 1
	release
	end

AoL_EventScript_TrainerGift_FISHERMAN_DALE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_NET_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_FISHERMAN_BARNY::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_DIVE_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_SAILOR_DYLAN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_NET_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_SAILOR_TREVOR::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_DIVE_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_COOLTRAINER_MICHELLE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_ELIXIR, 1
	release
	end

AoL_EventScript_TrainerGift_RUIN_MANIAC_BRANDON::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_PP_UP, 1
	release
	end

AoL_EventScript_TrainerGift_PSYCHIC_JACLYN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_DUSK_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_YOUNGSTER_NASH::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2One, MSGBOX_DEFAULT
	giveitem ITEM_FULL_RESTORE, 1
	release
	end

AoL_EventScript_TrainerGift_RUIN_MANIAC_STANLY::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_ULTRA_BALL, 5
	release
	end

AoL_EventScript_TrainerGift_HIKER_EARL::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_ULTRA_BALL, 5
	release
	end

AoL_EventScript_TrainerGift_AROMA_LADY_VIOLET::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_NUGGET, 1
	release
	end

AoL_EventScript_TrainerGift_COOLTRAINER_ROLANDO::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2One, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE, 1
	release
	end

AoL_EventScript_TrainerGift_BLACK_BELT_DAISUKE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE, 1
	release
	end

AoL_EventScript_TrainerGift_BUG_CATCHER_ANTHONY::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_HOPE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_POTION, 3
	release
	end

AoL_EventScript_TrainerGift_LOLA_5::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_QUICK_BALL, 2
	release
	end

AoL_EventScript_TrainerGift_ROSE_4::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_PP_UP, 1
	release
	end

AoL_EventScript_TrainerGift_ROSE_5::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_LUM_BERRY, 1
	release
	end

AoL_EventScript_TrainerGift_DAISY::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_ANTIDOTE, 2
	release
	end

AoL_EventScript_TrainerGift_TIMOTHY_2::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_POTION, 2
	release
	end

AoL_EventScript_TrainerGift_AUTUMN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_PARALYZE_HEAL, 2
	release
	end

AoL_EventScript_TrainerGift_MARY::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_ORAN_BERRY, 2
	release
	end

AoL_EventScript_TrainerGift_TRAVIS::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_ANTIDOTE, 2
	release
	end

AoL_EventScript_TrainerGift_MARCEL::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_POTION, 3
	release
	end

AoL_EventScript_TrainerGift_SAMUEL::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_NET_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_CHIP::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_GREAT_BALL, 1
	release
	end

AoL_EventScript_TrainerGift_GRUNT_AQUA_HIDEOUT_6::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2One, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE, 1
	release
	end

AoL_EventScript_TrainerGift_MATT::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_SITRUS_BERRY, 2
	release
	end

AoL_EventScript_TrainerGift_MELISSA::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_BURN_HEAL, 2
	release
	end

AoL_EventScript_TrainerGift_SHEILA::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2One, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE, 1
	release
	end

AoL_EventScript_TrainerGift_DARRIN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_LUM_BERRY, 1
	release
	end

AoL_EventScript_TrainerGift_JACK::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE, 1
	release
	end

AoL_EventScript_TrainerGift_DUDLEY::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_PP_UP, 1
	release
	end

AoL_EventScript_TrainerGift_BEAU::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_QUICK_BALL, 2
	release
	end

AoL_EventScript_TrainerGift_THOMAS::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_NUGGET, 1
	release
	end

AoL_EventScript_TrainerGift_QUINCY::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_NET_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_WADE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_REPEL, 2
	release
	end

AoL_EventScript_TrainerGift_CAMDEN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_GREAT_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_DONNY::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_0, MSGBOX_DEFAULT
	giveitem ITEM_HYPER_POTION, 2
	release
	end

AoL_EventScript_TrainerGift_CHESTER::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE, 2
	release
	end

AoL_EventScript_TrainerGift_LUNG::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_HYPER_POTION, 2
	release
	end

AoL_EventScript_TrainerGift_TARA::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_NET_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_BRENDA::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE, 2
	release
	end

AoL_EventScript_TrainerGift_KARA::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE, 1
	release
	end

AoL_EventScript_TrainerGift_SAWYER_1::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_PP_UP, 1
	release
	end

AoL_EventScript_TrainerGift_CAROL::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE, 3
	release
	end

AoL_EventScript_TrainerGift_MIU_AND_YUKI::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_NET_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_HECTOR::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_ULTRA_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_ROBIN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE, 2
	release
	end

AoL_EventScript_TrainerGift_HALLE::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_ETHER, 2
	release
	end

AoL_EventScript_TrainerGift_SEBASTIAN::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_ULTRA_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_JULIO::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_NET_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_JESSICA_2::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE, 3
	release
	end

AoL_EventScript_TrainerGift_WINSTON_5::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_1, MSGBOX_DEFAULT
	giveitem ITEM_ULTRA_BALL, 5
	release
	end

AoL_EventScript_TrainerGift_FERNANDO_1::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_LUM_BERRY, 1
	release
	end

AoL_EventScript_TrainerGift_DALTON_5::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_3, MSGBOX_DEFAULT
	giveitem ITEM_ULTRA_BALL, 3
	release
	end

AoL_EventScript_TrainerGift_ETHAN_1::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_HYPER_POTION, 2
	release
	end

AoL_EventScript_TrainerGift_RICKY_5::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AoL_Text_TrainerGift_2, MSGBOX_DEFAULT
	giveitem ITEM_ICE_HEAL, 2
	release
	end
