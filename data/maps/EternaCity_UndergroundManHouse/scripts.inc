EternaCity_UndergroundManHouse_MapScripts::
	.byte 0

EternaCity_UndergroundManHouse_EventScript_PtNpc1::
	msgbox EternaCity_UndergroundManHouse_Text_PtNpc1, MSGBOX_NPC
	end

EternaCity_UndergroundManHouse_Text_PtNpc1:
	.string "The underground tunnels go\n"
	.string "everywhere!\p"
	.string "I got lost down there for two whole\n"
	.string "days. Best two days of my life!$"

EternaCity_UndergroundManHouse_EventScript_PtNpc2::
	msgbox EternaCity_UndergroundManHouse_Text_PtNpc2, MSGBOX_NPC
	end

EternaCity_UndergroundManHouse_Text_PtNpc2:
	.string "We study the fossils found\n"
	.string "underground.$"

EternaCity_UndergroundManHouse_EventScript_PtNpc3::
	msgbox EternaCity_UndergroundManHouse_Text_PtNpc3, MSGBOX_NPC
	end

EternaCity_UndergroundManHouse_Text_PtNpc3:
	.string "The Underground is full of\n"
	.string "treasure, if you know where to\l"
	.string "dig.$"

EternaCity_UndergroundManHouse_EventScript_PtNpc4::
	msgbox EternaCity_UndergroundManHouse_Text_PtNpc4, MSGBOX_NPC
	end

EternaCity_UndergroundManHouse_Text_PtNpc4:
	.string "All I ever unearth are Armor Fossils.\n"
	.string "My buddy only digs up Skull Fossils.\p"
	.string "I wonder why that happens?\p"
	.string "It doesn't matter though. I can just\n"
	.string "swap them with my buddy.\p"
	.string "I simply let a Pokémon hold an Armor\n"
	.string "Fossil and trade it to him.$"

EternaCity_UndergroundManHouse_EventScript_UndergroundMan::
	goto EternaCity_UndergroundManHouse_EventScript_SNFossilGift
	msgbox EternaCity_UndergroundManHouse_Text_Man, MSGBOX_NPC
	end

EternaCity_UndergroundManHouse_Text_Man:
	.string "Underground Man: Hohoh! I've dug\n"
	.string "tunnels under all of Sinnoh!\p"
	.string "The Underground is closed to\n"
	.string "visitors for now, but come back\l"
	.string "someday. There are treasures down\n"
	.string "there!$"

EternaCity_UndergroundManHouse_EventScript_SNFossilGift::
	@ Age of Legends test 114: "the guy saying he goes underground a lot and he offers you to pick either
	@ of the 2 sinnoh fossils, you can get the other fossil from him after the elite 4 in sinnoh."
	@ After both, his old daily find carries on (any FOSSIL) - my call.
	lock
	faceplayer
	goto_if_set FLAG_AOL_FOSSIL_SECOND, EternaCity_UndergroundManHouse_EventScript_SNFossilGift_Fossil
	goto_if_set FLAG_AOL_FOSSIL_PICKED, EternaCity_UndergroundManHouse_EventScript_AoLSecond
	msgbox EternaCity_UndergroundManHouse_Text_AoLIntro, MSGBOX_DEFAULT
EternaCity_UndergroundManHouse_EventScript_AoLAsk:
	message EternaCity_UndergroundManHouse_Text_AoLWhich
	waitmessage
	dynmultichoice 0, 0, TRUE, 2, 0, DYN_MULTICHOICE_CB_NONE, EternaCity_UndergroundManHouse_Text_AoLSkull, EternaCity_UndergroundManHouse_Text_AoLArmor
	goto_if_eq VAR_RESULT, 1, EternaCity_UndergroundManHouse_EventScript_AoLPickArmor
	giveitem ITEM_SKULL_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, EternaCity_UndergroundManHouse_EventScript_SNFossilGift_End
	setflag FLAG_AOL_FOSSIL_PICKED
	goto EternaCity_UndergroundManHouse_EventScript_AoLPicked
EternaCity_UndergroundManHouse_EventScript_AoLPickArmor:
	giveitem ITEM_ARMOR_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, EternaCity_UndergroundManHouse_EventScript_SNFossilGift_End
	setflag FLAG_AOL_FOSSIL_PICKED
	setflag FLAG_AOL_FOSSIL_PICKED_ARMOR
EternaCity_UndergroundManHouse_EventScript_AoLPicked:
	msgbox EternaCity_UndergroundManHouse_Text_AoLPicked, MSGBOX_DEFAULT
	release
	end
EternaCity_UndergroundManHouse_EventScript_AoLSecond:
	goto_if_unset FLAG_SN_GAME_CLEAR, EternaCity_UndergroundManHouse_EventScript_AoLNotYet
	msgbox EternaCity_UndergroundManHouse_Text_AoLChampion, MSGBOX_DEFAULT
	goto_if_set FLAG_AOL_FOSSIL_PICKED_ARMOR, EternaCity_UndergroundManHouse_EventScript_AoLSecondSkull
	giveitem ITEM_ARMOR_FOSSIL
	goto EternaCity_UndergroundManHouse_EventScript_AoLSecondGiven
EternaCity_UndergroundManHouse_EventScript_AoLSecondSkull:
	giveitem ITEM_SKULL_FOSSIL
EternaCity_UndergroundManHouse_EventScript_AoLSecondGiven:
	goto_if_eq VAR_RESULT, FALSE, EternaCity_UndergroundManHouse_EventScript_SNFossilGift_End
	setflag FLAG_AOL_FOSSIL_SECOND
	setflag FLAG_DAILY_SN_FOSSIL
	msgbox EternaCity_UndergroundManHouse_Text_AoLSecondAfter, MSGBOX_DEFAULT
	release
	end
EternaCity_UndergroundManHouse_EventScript_AoLNotYet:
	msgbox EternaCity_UndergroundManHouse_Text_AoLNotYet, MSGBOX_DEFAULT
	release
	end
EternaCity_UndergroundManHouse_EventScript_SNFossilGift_Fossil:
	goto_if_set FLAG_DAILY_SN_FOSSIL, EternaCity_UndergroundManHouse_EventScript_SNFossilGift_Done
	msgbox EternaCity_UndergroundManHouse_EventScript_SNFossilGift_T1, MSGBOX_DEFAULT
	setvar VAR_0x8004, 1
	special SinnohRandomFossil
	copyvar VAR_0x8006, VAR_RESULT
	giveitem VAR_0x8006
	goto_if_eq VAR_RESULT, FALSE, EternaCity_UndergroundManHouse_EventScript_SNFossilGift_End
	setflag FLAG_DAILY_SN_FOSSIL
	msgbox EternaCity_UndergroundManHouse_EventScript_SNFossilGift_T2, MSGBOX_DEFAULT
EternaCity_UndergroundManHouse_EventScript_SNFossilGift_End:
	release
	end
EternaCity_UndergroundManHouse_EventScript_SNFossilGift_Done:
	msgbox EternaCity_UndergroundManHouse_EventScript_SNFossilGift_T3, MSGBOX_DEFAULT
	release
	end

EternaCity_UndergroundManHouse_Text_AoLIntro:
	.string "Underground Man: Hohoh! A new face!\n"
	.string "I'm the Underground Man!\p"
	.string "I spend more time under Sinnoh\n"
	.string "than on top of it.\p"
	.string "Look what I dug up this week.\n"
	.string "Two Fossils, both from the deep!\p"
	.string "Ancient Pokémon should be out seeing\n"
	.string "the world, not sitting on my shelf.$"

EternaCity_UndergroundManHouse_Text_AoLWhich:
	.string "Go on, pick one!$"

EternaCity_UndergroundManHouse_Text_AoLSkull:
	.string "Skull Fossil$"

EternaCity_UndergroundManHouse_Text_AoLArmor:
	.string "Armor Fossil$"

EternaCity_UndergroundManHouse_Text_AoLPicked:
	.string "The scientist at the Oreburgh Mining\n"
	.string "Museum can bring it back to life.\p"
	.string "The other one? I'll keep it safe.\n"
	.string "Beat the Sinnoh League and come\l"
	.string "back. It's yours!$"

EternaCity_UndergroundManHouse_Text_AoLNotYet:
	.string "Hohoh! Beat the Sinnoh League and\n"
	.string "the other Fossil is yours.\p"
	.string "I'm keeping it nice and safe for you!$"

EternaCity_UndergroundManHouse_Text_AoLChampion:
	.string "Hohoh! The Sinnoh Champion, in my\n"
	.string "house!\p"
	.string "A promise is a promise. Here's the\n"
	.string "other Fossil!$"

EternaCity_UndergroundManHouse_Text_AoLSecondAfter:
	.string "I'm still digging every day.\n"
	.string "Come back tomorrow and see what\l"
	.string "I've found!$"

EternaCity_UndergroundManHouse_EventScript_SNFossilGift_T1:
	.string "Hey there! I dig underground every\n"
	.string "day. Look what I found today! Here, you\l"
	.string "can have it!$"

EternaCity_UndergroundManHouse_EventScript_SNFossilGift_T2:
	.string "The scientist at the Oreburgh Mining\n"
	.string "Museum can bring Fossils back to life!$"

EternaCity_UndergroundManHouse_EventScript_SNFossilGift_T3:
	.string "I already gave you today’s find. Come\n"
	.string "back tomorrow!$"
