@ Test 224: people who stood about saying nothing at all.

AoL_EventScript_Station_Engineer::
	msgbox AoL_Text_Station_Engineer, MSGBOX_NPC
	end

AoL_Text_Station_Engineer:
	.string "All aboard for Saffron City!\p"
	.string "Well, as soon as the signals come\n"
	.string "back on…$"

AoL_EventScript_Station_BlackBelt::
	msgbox AoL_Text_Station_BlackBelt, MSGBOX_NPC
	end

AoL_Text_Station_BlackBelt:
	.string "I'm off to train at the Dojo in\n"
	.string "Saffron City!\p"
	.string "If this train ever leaves…$"

AoL_EventScript_Station_Woman::
	msgbox AoL_Text_Station_Woman, MSGBOX_NPC
	end

AoL_Text_Station_Woman:
	.string "My sister works at Silph Co. in\n"
	.string "Saffron City.\p"
	.string "I take the train over to see her\n"
	.string "whenever I can.$"

AoL_EventScript_Station_OldWoman::
	msgbox AoL_Text_Station_OldWoman, MSGBOX_NPC
	end

AoL_Text_Station_OldWoman:
	.string "In my day we crossed Tohjo Falls\n"
	.string "on foot, dear.$"

AoL_EventScript_Route38_TwinA::
	msgbox AoL_Text_Route38_TwinA, MSGBOX_NPC
	end

AoL_Text_Route38_TwinA:
	.string "The wheat's taller than I am!$"

AoL_EventScript_Route38_TwinB::
	msgbox AoL_Text_Route38_TwinB, MSGBOX_NPC
	end

AoL_Text_Route38_TwinB:
	.string "We help out at the farm down the\n"
	.string "road.\p"
	.string "Miltank only gives milk when she's\n"
	.string "happy, you know!$"

AoL_EventScript_Olivine_Woman::
	msgbox AoL_Text_Olivine_Woman, MSGBOX_NPC
	end

AoL_Text_Olivine_Woman:
	.string "The sea breeze here makes my hair go\n"
	.string "everywhere…\p"
	.string "I still wouldn't live anywhere else.$"


@ ------------------------------------------------------------------ ECRUTEAK'S DANCE THEATER (five battles, then the stones and an Eevee)

AoL_EventScript_Kimono_Zuki::
	trainerbattle_single TRAINER_JOHTO_AOL_KIMONO_ZUKI, AoL_Text_Kimono_Zuki_Intro, AoL_Text_Kimono_Zuki_Defeat
	msgbox AoL_Text_Kimono_Zuki_After, MSGBOX_AUTOCLOSE
	end

AoL_EventScript_Kimono_Naoko::
	trainerbattle_single TRAINER_JOHTO_AOL_KIMONO_NAOKO, AoL_Text_Kimono_Naoko_Intro, AoL_Text_Kimono_Naoko_Defeat
	msgbox AoL_Text_Kimono_Naoko_After, MSGBOX_AUTOCLOSE
	end

AoL_EventScript_Kimono_Miki::
	trainerbattle_single TRAINER_JOHTO_AOL_KIMONO_MIKI, AoL_Text_Kimono_Miki_Intro, AoL_Text_Kimono_Miki_Defeat
	msgbox AoL_Text_Kimono_Miki_After, MSGBOX_AUTOCLOSE
	end

AoL_EventScript_Kimono_Sayo::
	trainerbattle_single TRAINER_JOHTO_AOL_KIMONO_SAYO, AoL_Text_Kimono_Sayo_Intro, AoL_Text_Kimono_Sayo_Defeat
	msgbox AoL_Text_Kimono_Sayo_After, MSGBOX_AUTOCLOSE
	end

AoL_EventScript_Kimono_Kuni::
	trainerbattle_single TRAINER_JOHTO_AOL_KIMONO_KUNI, AoL_Text_Kimono_Kuni_Intro, AoL_Text_Kimono_Kuni_Defeat
	msgbox AoL_Text_Kimono_Kuni_After, MSGBOX_AUTOCLOSE
	end

AoL_EventScript_Theater_OldMan::
	lock
	faceplayer
	goto_if_set FLAG_AOL_THEATER_PRIZE, AoL_EventScript_Theater_OldMan_After
	goto_if_not_defeated TRAINER_JOHTO_AOL_KIMONO_ZUKI, AoL_EventScript_Theater_OldMan_Intro
	goto_if_not_defeated TRAINER_JOHTO_AOL_KIMONO_NAOKO, AoL_EventScript_Theater_OldMan_Intro
	goto_if_not_defeated TRAINER_JOHTO_AOL_KIMONO_MIKI, AoL_EventScript_Theater_OldMan_Intro
	goto_if_not_defeated TRAINER_JOHTO_AOL_KIMONO_SAYO, AoL_EventScript_Theater_OldMan_Intro
	goto_if_not_defeated TRAINER_JOHTO_AOL_KIMONO_KUNI, AoL_EventScript_Theater_OldMan_Intro
	msgbox AoL_Text_Theater_OldMan_Won, MSGBOX_DEFAULT
	@ every stone has to fit before anything is handed over
	checkitemspace ITEM_FIRE_STONE
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_Theater_OldMan_BagFull
	checkitemspace ITEM_WATER_STONE
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_Theater_OldMan_BagFull
	checkitemspace ITEM_THUNDER_STONE
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_Theater_OldMan_BagFull
	checkitemspace ITEM_LEAF_STONE
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_Theater_OldMan_BagFull
	checkitemspace ITEM_ICE_STONE
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_Theater_OldMan_BagFull
	msgbox AoL_Text_Theater_OldMan_Eevee, MSGBOX_DEFAULT
	setvar VAR_TEMP_1, SPECIES_EEVEE
	givemon SPECIES_EEVEE, 20
	goto_if_eq VAR_RESULT, 0, AoL_EventScript_Theater_EeveeParty
	goto_if_eq VAR_RESULT, 1, AoL_EventScript_Theater_EeveePC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

AoL_EventScript_Theater_EeveeParty::
	setflag FLAG_AOL_THEATER_PRIZE
	playfanfare MUS_OBTAIN_ITEM
	message AoL_Text_Theater_GotEevee
	waitfanfare
	waitmessage
	bufferspeciesname STR_VAR_1, SPECIES_EEVEE
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_Theater_Stones
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto AoL_EventScript_Theater_Stones
	end

AoL_EventScript_Theater_EeveePC::
	setflag FLAG_AOL_THEATER_PRIZE
	playfanfare MUS_OBTAIN_ITEM
	message AoL_Text_Theater_GotEevee
	waitfanfare
	waitmessage
	bufferspeciesname STR_VAR_1, SPECIES_EEVEE
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_Theater_EeveeToPC
	call Common_EventScript_NameReceivedBoxMon
AoL_EventScript_Theater_EeveeToPC::
	call Common_EventScript_TransferredToPC
AoL_EventScript_Theater_Stones::
	msgbox AoL_Text_Theater_OldMan_Stones, MSGBOX_DEFAULT
	giveitem ITEM_FIRE_STONE
	giveitem ITEM_WATER_STONE
	giveitem ITEM_THUNDER_STONE
	giveitem ITEM_LEAF_STONE
	giveitem ITEM_ICE_STONE
AoL_EventScript_Theater_OldMan_After::
	msgbox AoL_Text_Theater_OldMan_After, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_Theater_OldMan_Intro::
	msgbox AoL_Text_Theater_OldMan_Intro, MSGBOX_DEFAULT
	release
	end

AoL_EventScript_Theater_OldMan_BagFull::
	msgbox AoL_Text_Theater_OldMan_BagFull, MSGBOX_DEFAULT
	release
	end

AoL_Text_Kimono_Zuki_Intro:
	.string "Umbreon dances best once the lamps\n"
	.string "are low.\p"
	.string "Shall we see if you can keep step?$"
AoL_Text_Kimono_Zuki_Defeat:
	.string "Out of step…$"
AoL_Text_Kimono_Zuki_After:
	.string "My Eevee grew close to me on our\n"
	.string "walks at night.\p"
	.string "One evening it stopped, and shone,\n"
	.string "and there was Umbreon.$"

AoL_Text_Kimono_Naoko_Intro:
	.string "Espeon knows my next step before\n"
	.string "I do.\p"
	.string "I wonder if it knows yours?$"
AoL_Text_Kimono_Naoko_Defeat:
	.string "We didn't see that coming!$"
AoL_Text_Kimono_Naoko_After:
	.string "Zuki's Eevee loved the night, but\n"
	.string "mine loved the morning sun.\p"
	.string "It trusted me with all its heart, and\n"
	.string "it became Espeon.$"

AoL_Text_Kimono_Miki_Intro:
	.string "A slow dance? With Flareon?\n"
	.string "Never!$"
AoL_Text_Kimono_Miki_Defeat:
	.string "All burned out!$"
AoL_Text_Kimono_Miki_After:
	.string "A Fire Stone turned my Eevee into\n"
	.string "Flareon.\p"
	.string "I've not needed a coat in winter\n"
	.string "since!$"

AoL_Text_Kimono_Sayo_Intro:
	.string "Blink, and you'll miss the best\n"
	.string "part!$"
AoL_Text_Kimono_Sayo_Defeat:
	.string "You didn't blink once!$"
AoL_Text_Kimono_Sayo_After:
	.string "I gave my Eevee a Thunder Stone,\n"
	.string "and it became Jolteon.\p"
	.string "My hair stood on end for a week!$"

AoL_Text_Kimono_Kuni_Intro:
	.string "Flow like water, and never fight the\n"
	.string "current.\p"
	.string "Vaporeon taught me that. Come, let us\n"
	.string "teach you!$"
AoL_Text_Kimono_Kuni_Defeat:
	.string "Swept away…$"
AoL_Text_Kimono_Kuni_After:
	.string "My Eevee became Vaporeon with a\n"
	.string "Water Stone.\p"
	.string "They say a Leaf Stone or an Ice Stone\n"
	.string "will change an Eevee, too.\p"
	.string "I'd love to see those two dance!$"

AoL_Text_Theater_OldMan_Intro:
	.string "Welcome to the Dance Theater!\p"
	.string "These five Kimono Girls each raised an\n"
	.string "Eevee, and no two of them turned out\l"
	.string "the same.\p"
	.string "They battle as beautifully as they\n"
	.string "dance.\p"
	.string "Beat all five, and I'll give you\n"
	.string "something nice!$"
AoL_Text_Theater_OldMan_Won:
	.string "Bravo! Bravo!\p"
	.string "All these years I've sat in the front\n"
	.string "row, and I've never seen anyone beat\l"
	.string "all five!$"
AoL_Text_Theater_OldMan_Eevee:
	.string "A promise is a promise.\p"
	.string "This little one has been watching you\n"
	.string "the whole time. Go on, take it!$"
AoL_Text_Theater_GotEevee:
	.string "{PLAYER} received Eevee!$"
AoL_Text_Theater_OldMan_Stones:
	.string "You'll want these, as well. What it\n"
	.string "becomes is up to the two of you.$"
AoL_Text_Theater_OldMan_After:
	.string "Fire, Water, Thunder, Leaf or Ice…\n"
	.string "Or no stone at all!\p"
	.string "Which will your Eevee be, I wonder?$"
AoL_Text_Theater_OldMan_BagFull:
	.string "Oh, but your Bag is full to bursting!\p"
	.string "Make some room and come back. I'm not\n"
	.string "going anywhere.$"

@ ------------------------------------------------------------------ MOOMOO FARM

AoL_EventScript_Farm_Farmer::
	msgbox AoL_Text_Farm_Farmer, MSGBOX_NPC
	end

AoL_EventScript_Farm_Wife::
	lock
	faceplayer
	message AoL_Text_Farm_Wife
	waitmessage
	pokemart AoL_Mart_MoomooMilk
	msgbox AoL_Text_Farm_WifeBye, MSGBOX_DEFAULT
	release
	end

	.align 2
AoL_Mart_MoomooMilk:
	.2byte ITEM_MOOMOO_MILK
	pokemartlistend

AoL_EventScript_Farm_Moomoo::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MILTANK, CRY_MODE_NORMAL
	msgbox AoL_Text_Farm_Moomoo, MSGBOX_DEFAULT
	waitmoncry
	release
	end

AoL_Text_Farm_Farmer:
	.string "Up before the sun, every single day.\n"
	.string "That's farming!\p"
	.string "But when Moomoo's happy, the milk's\n"
	.string "good, and when the milk's good, so\l"
	.string "am I.$"
AoL_Text_Farm_Wife:
	.string "Fresh Moomoo Milk! It does wonders\n"
	.string "for a tired Pokémon.$"
AoL_Text_Farm_WifeBye:
	.string "Come back any time, dear!$"
AoL_Text_Farm_Moomoo:
	.string "Moomoo: Moomoo!$"

@ ------------------------------------------------------------------ CIANWOOD PHARMACY

AoL_EventScript_CianwoodPharmacy::
	lock
	faceplayer
	message AoL_Text_CianwoodPharmacy
	waitmessage
	pokemart AoL_Mart_CianwoodPharmacy
	msgbox AoL_Text_CianwoodPharmacyBye, MSGBOX_DEFAULT
	release
	end

	.align 2
AoL_Mart_CianwoodPharmacy:
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_HEAL_POWDER
	.2byte ITEM_ENERGY_POWDER
	.2byte ITEM_ENERGY_ROOT
	pokemartlistend

AoL_Text_CianwoodPharmacy:
	.string "Welcome to the pharmacy! My family's\n"
	.string "medicine goes back 500 years.\p"
	.string "The herbs are bitter, but they work!$"
AoL_Text_CianwoodPharmacyBye:
	.string "Look after yourself out on those\n"
	.string "waves!$"

@ ------------------------------------------------------------------ ONE PERSON FOR EVERY EMPTY HOUSE

AoL_EventScript_House_Cherrygrove::
	msgbox AoL_Text_House_Cherrygrove, MSGBOX_NPC
	end
AoL_EventScript_House_Azalea::
	msgbox AoL_Text_House_Azalea, MSGBOX_NPC
	end
AoL_EventScript_House_Olivine1::
	msgbox AoL_Text_House_Olivine1, MSGBOX_NPC
	end
AoL_EventScript_House_Olivine3::
	msgbox AoL_Text_House_Olivine3, MSGBOX_NPC
	end
AoL_EventScript_House_Cianwood1::
	msgbox AoL_Text_House_Cianwood1, MSGBOX_NPC
	end
AoL_EventScript_House_Cianwood3::
	msgbox AoL_Text_House_Cianwood3, MSGBOX_NPC
	end
AoL_EventScript_House_LakeOfRage::
	msgbox AoL_Text_House_LakeOfRage, MSGBOX_NPC
	end
AoL_EventScript_House_Blackthorn2::
	msgbox AoL_Text_House_Blackthorn2, MSGBOX_NPC
	end
AoL_EventScript_House_Blackthorn3::
	msgbox AoL_Text_House_Blackthorn3, MSGBOX_NPC
	end
AoL_EventScript_House_Route30::
	msgbox AoL_Text_House_Route30, MSGBOX_NPC
	end
AoL_EventScript_House_Route27::
	msgbox AoL_Text_House_Route27, MSGBOX_NPC
	end
AoL_EventScript_House_Canalave1::
	msgbox AoL_Text_House_Canalave1, MSGBOX_NPC
	end
AoL_EventScript_House_HarborInn::
	lock
	faceplayer
	goto_if_set FLAG_AOL_ELDRITCH_SON_CURED, AoL_EventScript_House_HarborInn_Cured
	msgbox AoL_Text_House_HarborInn, MSGBOX_DEFAULT
	release
	end
AoL_EventScript_House_HarborInn_Cured::
	msgbox AoL_Text_House_HarborInn_Cured, MSGBOX_DEFAULT
	release
	end
AoL_EventScript_House_Eterna2::
	msgbox AoL_Text_House_Eterna2, MSGBOX_NPC
	end
AoL_EventScript_House_EternaGalactic::
	msgbox AoL_Text_House_EternaGalactic, MSGBOX_NPC
	end
AoL_EventScript_House_JubilifeFlat::
	msgbox AoL_Text_House_JubilifeFlat, MSGBOX_NPC
	end
AoL_EventScript_House_VeilstoneRoof::
	msgbox AoL_Text_House_VeilstoneRoof, MSGBOX_NPC
	end
AoL_EventScript_Shipyard_Scientist::
	msgbox AoL_Text_Shipyard_Scientist, MSGBOX_NPC
	end

AoL_Text_House_Cherrygrove:
	.string "I leave the window open so I can\n"
	.string "smell the sea.\p"
	.string "Cherrygrove's quiet, but I wouldn't\n"
	.string "swap it for Goldenrod. Not ever!$"
AoL_Text_House_Azalea:
	.string "I keep the hay dry in here for the\n"
	.string "town's Slowpoke.\p"
	.string "They love a soft place to nap. Then\n"
	.string "again, they'll nap anywhere.$"
AoL_Text_House_Olivine1:
	.string "My husband's at sea for weeks at a\n"
	.string "time.\p"
	.string "When the Lighthouse is shining, I know\n"
	.string "he can find his way home.$"
AoL_Text_House_Olivine3:
	.string "I built ships in my day. Wooden ones!\p"
	.string "The new ones are faster, but they\n"
	.string "don't creak like a ship should.$"
AoL_Text_House_Cianwood1:
	.string "I came here to train under Chuck.\p"
	.string "On my first day he stood me under a\n"
	.string "waterfall. My ears are still ringing!$"
AoL_Text_House_Cianwood3:
	.string "I've fished these waters all my life,\n"
	.string "and I still steer clear of the Whirl\l"
	.string "Islands.\p"
	.string "It's like something down there is\n"
	.string "stirring the sea.$"
AoL_Text_House_LakeOfRage:
	.string "There's a Magikarp in that lake as big\n"
	.string "as I am. I've seen it!\p"
	.string "Nobody ever believes me.$"
AoL_Text_House_Blackthorn2:
	.string "I've lived here seventy years, and\n"
	.string "I've walked the Ice Path more times\l"
	.string "than I can count.\p"
	.string "I've slipped every single time, too.$"
AoL_Text_House_Blackthorn3:
	.string "When I'm big I'm going to train in the\n"
	.string "Dragon's Den, just like Clair and\l"
	.string "Lance!$"
AoL_Text_House_Route30:
	.string "I talk to my plants every morning.\n"
	.string "It helps them grow!\p"
	.string "…Please don't tell anyone in town.$"
AoL_Text_House_Route27:
	.string "Everyone who walks past here is\n"
	.string "either off to the Pokémon League or\l"
	.string "on the way home from it.\p"
	.string "You can always tell which. The ones\n"
	.string "going home are a lot quieter.$"
AoL_Text_House_Canalave1:
	.string "I've read every myth in our library.\n"
	.string "Twice!\p"
	.string "The one about the three Pokémon of\n"
	.string "the lakes always makes me cry.$"
AoL_Text_House_HarborInn:
	.string "This inn used to be full every night.\p"
	.string "Then the guests all started having\n"
	.string "the same bad dream.\p"
	.string "Nobody's stayed till morning since.$"
AoL_Text_House_HarborInn_Cured:
	.string "The bad dreams have stopped! Just\n"
	.string "like that!\p"
	.string "I slept right through till morning,\n"
	.string "and I've a guest booked in for the\l"
	.string "weekend!$"
AoL_Text_House_Eterna2:
	.string "Something small and round keeps coming\n"
	.string "out of the forest and stealing my\l"
	.string "Berries.\p"
	.string "I've started leaving a few out for it.$"
AoL_Text_House_EternaGalactic:
	.string "Team Galactic had this whole building.\n"
	.string "Then one night they packed up and\l"
	.string "left!\p"
	.string "I'm meant to be cleaning up after\n"
	.string "them.\p"
	.string "If you find anything they left\n"
	.string "upstairs, keep it. Less for me to\l"
	.string "carry!$"
AoL_Text_House_JubilifeFlat:
	.string "I can see the TV station from my\n"
	.string "window!\p"
	.string "I wave at it every day, in case I'm on\n"
	.string "the news.$"
AoL_Text_House_VeilstoneRoof:
	.string "The view up here is free.\p"
	.string "It's the only thing in this store\n"
	.string "that is!$"
AoL_Text_Shipyard_Scientist:
	.string "I've drawn this ship eleven times now.\p"
	.string "Captain Stern keeps finding one more\n"
	.string "thing to fix.$"
