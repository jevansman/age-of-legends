@ Four Regions: each region's Safari Zone sends you back to its own gate. (These
@ were compiled for Emerald only, so Kanto's and Hoenn's Safari Zones dropped
@ you at Pastoria's Great Marsh gate in Sinnoh when time or balls ran out.)
@ Only Hoenn's gate walks you away from the Safari door, so only Hoenn sets
@ VAR_SAFARI_ZONE_STATE to 1 (Johto's and Sinnoh's left it at 1, and the next
@ visit to Hoenn's gate walked the player off the map from the Route 121 door).
SafariZone_EventScript_OutOfBallsMidBattle::
	special ExitSafariMode
	specialvar VAR_RESULT, FourRegions_GetCurrentRegion
	goto_if_eq VAR_RESULT, FR_REGION_KANTO, SafariZone_EventScript_OutOfBallsMidBattleKanto
	goto_if_eq VAR_RESULT, FR_REGION_HOENN, SafariZone_EventScript_OutOfBallsMidBattleHoenn
	goto_if_eq VAR_RESULT, FR_REGION_JOHTO, SafariZone_EventScript_OutOfBallsMidBattleJohto
	setwarp MAP_PASTORIA_CITY_GREAT_MARSH_GATE, 4, 4
	end

SafariZone_EventScript_OutOfBallsMidBattleKanto::
	setvar VAR_MAP_SCENE_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 3
	setwarp MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 4, 1
	end

SafariZone_EventScript_OutOfBallsMidBattleHoenn::
	setvar VAR_SAFARI_ZONE_STATE, 1
	setwarp MAP_ROUTE121_SAFARI_ZONE_ENTRANCE, 2, 5
	end

SafariZone_EventScript_OutOfBallsMidBattleJohto::
	setwarp MAP_SAFARI_ZONE_GATE_SAFARI_ZONE_ENTRANCE, 9, 3
	end

SafariZone_EventScript_Exit::
	special ExitSafariMode
	specialvar VAR_RESULT, FourRegions_GetCurrentRegion
	goto_if_eq VAR_RESULT, FR_REGION_KANTO, SafariZone_EventScript_ExitKanto
	goto_if_eq VAR_RESULT, FR_REGION_HOENN, SafariZone_EventScript_ExitHoenn
	goto_if_eq VAR_RESULT, FR_REGION_JOHTO, SafariZone_EventScript_ExitJohto
	warp MAP_PASTORIA_CITY_GREAT_MARSH_GATE, 4, 4
	waitstate
	end

SafariZone_EventScript_ExitKanto::
	setvar VAR_MAP_SCENE_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 1
	warp MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 4, 1
	waitstate
	end

SafariZone_EventScript_ExitHoenn::
	setvar VAR_SAFARI_ZONE_STATE, 1
	warp MAP_ROUTE121_SAFARI_ZONE_ENTRANCE, 2, 5
	waitstate
	end

SafariZone_EventScript_ExitJohto::
	warp MAP_SAFARI_ZONE_GATE_SAFARI_ZONE_ENTRANCE, 9, 3
	waitstate
	end

SafariZone_EventScript_RetirePrompt::
	lockall
	msgbox SafariZone_Text_WouldYouLikeToExit, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SafariZone_EventScript_Retire
	releaseall
	end

SafariZone_EventScript_Retire::
	goto SafariZone_EventScript_Exit

SafariZone_EventScript_TimesUp::
	lockall
	playse SE_DING_DONG
	message SafariZone_Text_TimesUp
	waitmessage
	waitbuttonpress
	releaseall
	goto SafariZone_EventScript_Exit

SafariZone_EventScript_OutOfBalls::
	lockall
	playse SE_DING_DONG
	message SafariZone_Text_OutOfBalls
	waitmessage
	waitbuttonpress
	releaseall
	goto SafariZone_EventScript_Exit

@ Age of Legends test 207: the feeders hold Bait now (no Pokeblock Case in this game). Pick a flavor: wild
@ Pokemon within five steps mostly have natures that like it, for 100 steps.
EventScript_PokeBlockFeeder::
	lockall
	special GetPokeblockFeederInFront
	goto_if_ne VAR_RESULT, 0xFFFF, SafariZone_EventScript_PokeblockPresent
	msgbox SafariZone_Text_FillFeeder, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SafariZone_EventScript_FeederDone
	message SafariZone_Text_WhichBait
	waitmessage
	dynmultipush SafariZone_Text_BaitSpicy, 0
	dynmultipush SafariZone_Text_BaitDry, 1
	dynmultipush SafariZone_Text_BaitSweet, 2
	dynmultipush SafariZone_Text_BaitBitter, 3
	dynmultipush SafariZone_Text_BaitSour, 4
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_gt VAR_RESULT, 4, SafariZone_EventScript_FeederDone
	copyvar VAR_0x8004, VAR_RESULT
	special AoL_FillFeeder
	msgbox SafariZone_Text_PokeblockWasPlaced, MSGBOX_DEFAULT
SafariZone_EventScript_FeederDone:
	releaseall
	end

SafariZone_EventScript_PokeblockPresent::
	msgbox SafariZone_Text_PokeblockStillHere, MSGBOX_DEFAULT
	releaseall
	end

SafariZone_Text_BaitSpicy:
	.string "Spicy$"
SafariZone_Text_BaitDry:
	.string "Dry$"
SafariZone_Text_BaitSweet:
	.string "Sweet$"
SafariZone_Text_BaitBitter:
	.string "Bitter$"
SafariZone_Text_BaitSour:
	.string "Sour$"

SafariZone_Text_WhichBait:
	.string "Which flavor?$"

SafariZone_Text_WouldYouLikeToExit:
	.string "Would you like to exit the Safari\n"
	.string "Zone right now?$"

SafariZone_Text_TimesUp:
	.string "Ding-dong! Time's up!\n"
	.string "Your Safari Game is over.$"

SafariZone_Text_OutOfBalls:
	.string "You've run out of Safari Balls.\n"
	.string "Your Safari Game is over.$"

SafariZone_Text_FillFeeder:
	.string "A Pokémon feeder. There's a tub of\n"
	.string "Bait beside it.\p"
	.string "Put some Bait in?$"

SafariZone_Text_PokeblockStillHere:
	.string "There's still some {STR_VAR_1} in\n"
	.string "the feeder.$"

SafariZone_Text_PokeblockWasPlaced:
	.string "You filled the feeder with\n"
	.string "{STR_VAR_1}!$"

Route121_SafariZoneEntrance_Text_WelcomeToSafariZone:
	.string "Welcome to the Safari Zone!\p"
	.string "Here, you may witness many kinds of\n"
	.string "Pokémon rarely seen in Hoenn.\p"
	.string "And, you'll see them in their wild,\n"
	.string "untamed state in natural habitats.\p"
	.string "What's more, we've thrown open the\n"
	.string "gates to Pokémon Trainers.\p"
	.string "You're encouraged to catch Pokémon\n"
	.string "for keeps!\p"
	.string "Come in and enjoy the Safari Zone!$"

Route121_SafariZoneEntrance_Text_WelcomeFirstTime:
	.string "Welcome to the Safari Zone!\n"
	.string "Is it your first time here?$"

Route121_SafariZoneEntrance_Text_ComeInAndEnjoy:
	.string "Come in and enjoy the Safari Zone!$"

Route121_SafariZoneEntrance_Text_FirstTimeInfo:
	.string "When you enter the Safari Zone, you\n"
	.string "start with 30 Safari Balls for\l"
	.string "catching Pokémon.\p"
	.string "The Safari Game is over when you run\n"
	.string "out of Safari Balls, or when you've\l"
	.string "walked 500 steps.\p"
	.string "Come in and enjoy the Safari Zone!$"

Route121_SafariZoneEntrance_Text_WouldYouLikeToPlay:
	.string "Welcome to the Safari Zone!\p"
	.string "All you can catch for just ¥500!\n"
	.string "Would you like to play a Safari Game?$"

Route121_SafariZoneEntrance_Text_PlayAnotherTime:
	.string "Okay.\n"
	.string "Please play another time!$"

Route121_SafariZoneEntrance_Text_NotEnoughMoney:
	.string "You don't have enough money.\n"
	.string "Sorry.$"

Route121_SafariZoneEntrance_Text_ThatWillBe500Please:
	.string "That will be ¥500, please.$"

Route121_SafariZoneEntrance_Text_HereAreYourSafariBalls:
	.string "Here are your Safari Balls.$"

Route121_SafariZoneEntrance_Text_Received30SafariBalls:
	.string "{PLAYER} received 30 Safari Balls.$"

Route121_SafariZoneEntrance_Text_PleaseEnjoyYourself:
	.string "We'll let you know when your game\n"
	.string "is over.\p"
	.string "So, until then, enjoy yourself, please!\n"
	.string "Off you go on your wild excursion!$"

Route121_SafariZoneEntrance_Text_PCIsFull:
	.string "Excuse me!\n"
	.string "Your PC Box is full.$"

SafariZone_South_Text_StillHaveTimeExit:
	.string "You still have time left. Would you like\n"
	.string "to exit the Safari Zone now?$"

SafariZone_South_Text_EnjoyTheRestOfYourAdventure:
	.string "Please enjoy the rest of your wild\n"
	.string "adventure!$"

SafariZone_South_Text_ExitEarlyThankYouForPlaying:
	.string "Okay.\p"
	.string "I'll take back your remaining Safari\n"
	.string "Balls.\p"
	.string "Thank you for playing.\n"
	.string "We hope to see you again.$"

SafariZone_South_Text_GoodLuck:
	.string "Good luck!\p"
	.string "If you need anything, don't hesitate\n"
	.string "to tell me, please!$"

SafariZone_South_Text_Boy:
	.string "Did you know?\p"
	.string "If you put Bait in that square box,\n"
	.string "Pokémon gather around.$"

SafariZone_South_Text_Man:
	.string "I want to keep going deeper, but I\n"
	.string "forgot to bring a Bike.\p"
	.string "Something tells me that rare Pokémon\n"
	.string "live in the outlying areas.$"

SafariZone_Southwest_Text_Woman:
	.string "Sometimes, when I fill a feeder, the\n"
	.string "Pokémon I'm after ignores it.\p"
	.string "Do Pokémon have likes and dislikes\n"
	.string "about what they eat?$"

SafariZone_Northwest_Text_Man:
	.string "Gasp… Gasp…\n"
	.string "I…made it out here…but…\p"
	.string "I'm exhausted… I don't have the\n"
	.string "energy to catch Pokémon…$"

SafariZone_North_Text_Fisherman:
	.string "I'm on a mission to find Water Pokémon\n"
	.string "you don't see in Hoenn.\p"
	.string "Do you have any idea where the lake is?$"

SafariZone_North_Text_Man:
	.string "I'm going to catch a lot of rare Pokémon\n"
	.string "here and trade them with my friends!$"

SafariZone_South_Text_Youngster:
	.string "I put some Bait in the feeder. But it\n"
	.string "seems to have disappeared.\p"
	.string "I guess Pokémon must have eaten it\n"
	.string "without me noticing.$"

Route121_SafariZoneEntrance_Text_TrainerTip:
	.string "Safari Zone Trainer Tip!\p"
	.string "Bait makes wild Pokémon less likely to\n"
	.string "flee, but harder to catch.\p"
	.string "A Rock makes them easier to catch, but\n"
	.string "quicker to flee!$"

SafariZone_Southwest_Text_RestHouseSign:
	.string "“Relieve your tired feet.”\n"
	.string "Rest House$"

SafariZone_RestHouse_Text_Youngster:
	.string "I don't use any Bait, but I caught\n"
	.string "a good number of Pokémon.\p"
	.string "You can improve your chances of making\n"
	.string "a catch by throwing a Rock before your\l"
	.string "Safari Ball. Just be quick!$"

SafariZone_RestHouse_Text_PsychicM:
	.string "If you throw Bait, wild Pokémon won't\n"
	.string "be so quick to run away.\p"
	.string "It's not much use on Pokémon that\n"
	.string "don't flee easily.$"

SafariZone_RestHouse_Text_FatMan:
	.string "If you put Bait in a feeder, Pokémon\n"
	.string "are attracted to it.\p"
	.string "I think Pokémon with the same sort of\n"
	.string "nature are drawn by the same flavor.$"

SafariZone_South_Text_AreaOffLimits1:
	.string "This area is still under construction.\n"
	.string "It's off-limits, sorry!$"

SafariZone_Southeast_Text_ExpansionIsFinished:
	.string "The Safari Zone's expansion project\n"
	.string "is finished now.\p"
	.string "We hope you will enjoy the new area.$"

SafariZone_South_Text_AreaOffLimits2:
	.string "This area is still under construction.\n"
	.string "It's off-limits, sorry!$"

SafariZone_Southeast_Text_LittleGirl:
	.string "Wow! Whee! I haven't seen any of\n"
	.string "these Pokémon before!$"

SafariZone_Southeast_Text_FatMan:
	.string "The Pokémon in this area are all\n"
	.string "new to me.\p"
	.string "And I'm allowed to catch these rare\n"
	.string "Pokémon! Too cool!$"

SafariZone_Southeast_Text_RichBoy:
	.string "The Pokémon around here seem to be\n"
	.string "from somewhere other than Hoenn.$"

SafariZone_Northeast_Text_Boy:
	.string "I only have a couple Safari Balls left.\p"
	.string "I'm having a hard time trying to\n"
	.string "decide what I should catch.$"

SafariZone_Northeast_Text_Woman:
	.string "I heard that you can see Pikachu here.\n"
	.string "Where might one be?$"

SafariZone_Northeast_Text_Girl:
	.string "Oh, boo!\n"
	.string "I can't seem to catch anything!\p"
	.string "I'll end up wasting the admission\n"
	.string "price if I don't catch something!$"
