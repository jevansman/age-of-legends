@ Four Regions: ferries between the regions' ports.
@   Kanto:  Vermilion City (ferry sailor at the dock)
@   Johto:  Olivine City port (ferry sailor by the ship)
@   Hoenn:  arrivals at Mr. Briney's dock on Route 104 (Age of Legends);
@           departures from Slateport City Harbor (ferry attendant)
@   Sinnoh: arrivals at Sandgem's southern dock on Route 219 (Age of
@           Legends); the Route 218 pier by Jubilife also sails;
@           Eldritch in Canalave City also sails to the other regions
@ The ferry at a port is open from the first time the player reaches it.
@
@ FourRegions_EventScript_PushFerryDestinations adds every other region's
@ port to a dynmulti menu. Call it with VAR_0x8008 = this port's region
@ (FR_REGION_*), then show the menu with dynmultistack and pass VAR_RESULT
@ to FourRegions_EventScript_TrySailToRegion.

@ Age of Legends: the menu lists ports, not regions. A region's
@ first port opens with the region; Slateport, Canalave and Snowpoint appear
@ once you've been there. Ports in the region you're standing in aren't listed.
FourRegions_EventScript_PushFerryDestinations::
	call FourRegions_EventScript_PushKanto
	call FourRegions_EventScript_PushJohto
	call FourRegions_EventScript_PushHoenn
	call FourRegions_EventScript_PushSlateport
	call FourRegions_EventScript_PushSinnoh
	call FourRegions_EventScript_PushCanalave
	call FourRegions_EventScript_PushSnowpoint
	call FourRegions_EventScript_PushTournament
	return

FourRegions_EventScript_PushKanto:
	setvar VAR_0x8005, FR_FERRY_TO_KANTO
	specialvar VAR_RESULT, FourRegions_IsFerryPortOpen
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	dynmultipush FourRegions_Text_Kanto, FR_FERRY_TO_KANTO
	return

FourRegions_EventScript_PushJohto:
	setvar VAR_0x8005, FR_FERRY_TO_JOHTO
	specialvar VAR_RESULT, FourRegions_IsFerryPortOpen
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	dynmultipush FourRegions_Text_Johto, FR_FERRY_TO_JOHTO
	return

FourRegions_EventScript_PushHoenn:
	setvar VAR_0x8005, FR_FERRY_TO_HOENN
	specialvar VAR_RESULT, FourRegions_IsFerryPortOpen
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	dynmultipush FourRegions_Text_Hoenn, FR_FERRY_TO_HOENN
	return

FourRegions_EventScript_PushSlateport:
	setvar VAR_0x8005, FR_FERRY_TO_SLATEPORT
	specialvar VAR_RESULT, FourRegions_IsFerryPortOpen
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	dynmultipush FourRegions_Text_Slateport, FR_FERRY_TO_SLATEPORT
	return

FourRegions_EventScript_PushSinnoh:
	setvar VAR_0x8005, FR_FERRY_TO_SINNOH
	specialvar VAR_RESULT, FourRegions_IsFerryPortOpen
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	dynmultipush FourRegions_Text_Sinnoh, FR_FERRY_TO_SINNOH
	return

FourRegions_EventScript_PushCanalave:
	setvar VAR_0x8005, FR_FERRY_TO_CANALAVE
	specialvar VAR_RESULT, FourRegions_IsFerryPortOpen
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	dynmultipush FourRegions_Text_Canalave, FR_FERRY_TO_CANALAVE
	return

FourRegions_EventScript_PushSnowpoint:
	setvar VAR_0x8005, FR_FERRY_TO_SNOWPOINT
	specialvar VAR_RESULT, FourRegions_IsFerryPortOpen
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	dynmultipush FourRegions_Text_Snowpoint, FR_FERRY_TO_SNOWPOINT
	return

FourRegions_EventScript_PushTournament:
	setvar VAR_0x8005, FR_FERRY_TO_TOURNAMENT
	specialvar VAR_RESULT, FourRegions_IsFerryPortOpen
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	dynmultipush FourRegions_Text_Tournament, FR_FERRY_TO_TOURNAMENT
	return

@ Sails if VAR_RESULT is a ferry destination; returns otherwise.
FourRegions_EventScript_TrySailToRegion::
	goto_if_eq VAR_RESULT, FR_FERRY_TO_KANTO, FourRegions_EventScript_SailToKanto
	goto_if_eq VAR_RESULT, FR_FERRY_TO_JOHTO, FourRegions_EventScript_SailToJohto
	goto_if_eq VAR_RESULT, FR_FERRY_TO_HOENN, FourRegions_EventScript_SailToHoenn
	goto_if_eq VAR_RESULT, FR_FERRY_TO_SINNOH, FourRegions_EventScript_SailToSinnoh
	goto_if_eq VAR_RESULT, FR_FERRY_TO_SLATEPORT, FourRegions_EventScript_SailToSlateport
	goto_if_eq VAR_RESULT, FR_FERRY_TO_CANALAVE, FourRegions_EventScript_SailToCanalave
	goto_if_eq VAR_RESULT, FR_FERRY_TO_SNOWPOINT, FourRegions_EventScript_SailToSnowpoint
	goto_if_eq VAR_RESULT, FR_FERRY_TO_TOURNAMENT, FourRegions_EventScript_SailToTournament
	return

@ A port that only runs the regional ferry.
FourRegions_EventScript_RegionFerry::
	specialvar VAR_RESULT, FourRegions_AnyFerryDestinationOpen
	goto_if_eq VAR_RESULT, FALSE, FourRegions_EventScript_FerryNotYet
	message FourRegions_Text_WhereTo
	waitmessage
	call FourRegions_EventScript_PushFerryDestinations
	dynmultipush FourRegions_Text_Cancel, FR_FERRY_CANCEL
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	call FourRegions_EventScript_TrySailToRegion
	msgbox FourRegions_Text_SeeYouNextTime, MSGBOX_DEFAULT
	releaseall
	end

FourRegions_EventScript_SailToKanto::
	setvar VAR_0x8009, FR_REGION_KANTO
	call FourRegions_EventScript_FerryCapCheck
	msgbox FourRegions_Text_SailingToKanto, MSGBOX_DEFAULT
	call FourRegions_EventScript_Voyage
	setrespawn HEAL_LOCATION_VERMILION_CITY  @ a whiteout before any Pokemon Center brings you back to this region
	warp MAP_VERMILION_CITY, 23, 32
	waitstate
	release
	end

FourRegions_EventScript_SailToJohto::
	setvar VAR_0x8009, FR_REGION_JOHTO
	goto_if_unset FLAG_JOHTO_STARTER_RECEIVED, FourRegions_EventScript_FirstTripToJohto
	call FourRegions_EventScript_FerryCapCheck
FourRegions_EventScript_SailJohtoAfterChecks:
	msgbox FourRegions_Text_SailingToJohto, MSGBOX_DEFAULT
	call FourRegions_EventScript_Voyage
	call AoL_EventScript_ChapterOnFerry  @ chapter card the first time you sail here
	setrespawn HEAL_LOCATION_JOHTO_OLIVINECITY_POKEMONCENTER  @ a whiteout before any Pokemon Center brings you back to this region
	warp MAP_OLIVINE_CITY_PORT_INSIDE, 8, 16
	waitstate
	release
	end

FourRegions_EventScript_SailToHoenn::
	setvar VAR_0x8009, FR_REGION_HOENN
	goto_if_unset FLAG_HOENN_STARTER_RECEIVED, FourRegions_EventScript_FirstTripToHoenn
	call FourRegions_EventScript_FerryCapCheck
FourRegions_EventScript_SailHoennAfterChecks:
	msgbox FourRegions_Text_SailingToHoenn, MSGBOX_DEFAULT
	call FourRegions_EventScript_Voyage
	call AoL_EventScript_ChapterOnFerry  @ chapter card the first time you sail here
	setrespawn HEAL_LOCATION_PETALBURG_CITY  @ a whiteout before any Pokemon Center brings you back to this region
	warp MAP_ROUTE104, 13, 51 @ Age of Legends: Mr. Briney's dock
	waitstate
	release
	end

FourRegions_EventScript_SailToSinnoh::
	setvar VAR_0x8009, FR_REGION_SINNOH
	goto_if_unset FLAG_SINNOH_STARTER_RECEIVED, FourRegions_EventScript_FirstTripToSinnoh
	call FourRegions_EventScript_FerryCapCheck
FourRegions_EventScript_SailSinnohAfterChecks:
	msgbox FourRegions_Text_SailingToSinnoh, MSGBOX_DEFAULT
	call FourRegions_EventScript_Voyage
	call AoL_EventScript_ChapterOnFerry  @ chapter card the first time you sail here
	setrespawn HEAL_LOCATION_JUBILIFE_CITY  @ a whiteout before any Pokemon Center brings you back to this region
	warp MAP_ROUTE219, 18, 13 @ Age of Legends: on the pier at Sandgem's southern dock
	waitstate
	release
	end

@ Ports you can only sail to after reaching them on foot, so there's never a
@ first-trip arrival scene here.
FourRegions_EventScript_SailToSlateport::
	setvar VAR_0x8009, FR_REGION_HOENN
	call FourRegions_EventScript_FerryCapCheck
	msgbox FourRegions_Text_SailingToSlateport, MSGBOX_DEFAULT
	call FourRegions_EventScript_Voyage
	setrespawn HEAL_LOCATION_SLATEPORT_CITY
	warp MAP_SLATEPORT_CITY_HARBOR, 8, 11
	waitstate
	release
	end

FourRegions_EventScript_SailToCanalave::
	setvar VAR_0x8009, FR_REGION_SINNOH
	call FourRegions_EventScript_FerryCapCheck
	msgbox FourRegions_Text_SailingToCanalave, MSGBOX_DEFAULT
	call FourRegions_EventScript_Voyage
	setrespawn HEAL_LOCATION_CANALAVE_CITY
	warp MAP_CANALAVE_CITY, 15, 47
	waitstate
	release
	end

@ Age of Legends: the World Tournament grounds (Hoenn's old Battle Frontier).
@ Cynthia's warning waits at Lilycove's harbour, and sailing from Vermilion or any
@ other port went straight past it. The first trip goes by way of Lilycove now.
FourRegions_EventScript_SailToTournament::
	goto_if_set FLAG_AOL_WT_OPENED, FourRegions_EventScript_SailToTournamentGrounds
	goto_if_unset FLAG_AOL_CYNTHIA_WARNED, FourRegions_EventScript_SailToTournamentLilycove
FourRegions_EventScript_SailToTournamentGrounds:
	msgbox FourRegions_Text_SailingToTournament, MSGBOX_DEFAULT
	call FourRegions_EventScript_Voyage
	setrespawn HEAL_LOCATION_BATTLE_FRONTIER_OUTSIDE_EAST
	goto_if_unset FLAG_AOL_WT_OPENED, FourRegions_EventScript_SailToTournamentCeremony
	warp MAP_BATTLE_FRONTIER_OUTSIDE_WEST, 19, 67
	waitstate
	release
	end

@ First visit: straight to the plaza arch, where the opening ceremony is waiting.
FourRegions_EventScript_SailToTournamentCeremony::
	warp MAP_BATTLE_FRONTIER_OUTSIDE_WEST, 26, 49
	waitstate
	release
	end

FourRegions_EventScript_SailToTournamentLilycove:
	setvar VAR_0x8009, FR_REGION_HOENN
	call FourRegions_EventScript_FerryCapCheck
	msgbox FourRegions_Text_SailingToTournamentLilycove, MSGBOX_DEFAULT
	call FourRegions_EventScript_Voyage
	setrespawn HEAL_LOCATION_LILYCOVE_CITY
	warp MAP_LILYCOVE_CITY_HARBOR, 8, 12
	waitstate
	release
	end

FourRegions_EventScript_SailToSnowpoint::
	setvar VAR_0x8009, FR_REGION_SINNOH
	call FourRegions_EventScript_FerryCapCheck
	msgbox FourRegions_Text_SailingToSnowpoint, MSGBOX_DEFAULT
	call FourRegions_EventScript_Voyage
	setrespawn HEAL_LOCATION_SNOWPOINT_CITY
	warp MAP_SNOWPOINT_CITY, 5, 57
	waitstate
	release
	end

@ Age of Legends: the first trip to a region is a fresh
@ start. Your whole party goes to the PC when you land, and the region's
@ professor meets you off the ship with a level 5 starter. The ferry won't
@ sail if the PC can't take the party. Later trips: only Pokémon over that
@ region's level cap go to the PC (they can't be used there).
FourRegions_EventScript_FirstTripToJohto:
	call FourRegions_EventScript_FirstTripPCCheck
	setvar VAR_FR_ARRIVAL_SCENE, FR_REGION_JOHTO
	clearflag FLAG_HIDE_ARRIVAL_ELM  @ test 127: ELM is already waiting on the dock as you come off the ferry
	goto FourRegions_EventScript_SailJohtoAfterChecks

FourRegions_EventScript_FirstTripToHoenn:
	call FourRegions_EventScript_FirstTripPCCheck
	setvar VAR_FR_ARRIVAL_SCENE, FR_REGION_HOENN
	goto FourRegions_EventScript_SailHoennAfterChecks

FourRegions_EventScript_FirstTripToSinnoh:
	call FourRegions_EventScript_FirstTripPCCheck
	@ Age of Legends: Oak normally rings after Steven at Meteor
	@ Falls. If that call was missed, he rings as you board.
	closemessage
	call_if_unset FLAG_AOL_OAK_CALLED_SINNOH, AoL_EventScript_OakCallsAboutRowan
	setvar VAR_FR_ARRIVAL_SCENE, FR_REGION_SINNOH
	clearflag FLAG_HIDE_ARRIVAL_ROWAN  @ test 127: ROWAN is already waiting on the pier as you come off the ferry
	goto FourRegions_EventScript_SailSinnohAfterChecks

FourRegions_EventScript_FirstTripPCCheck:
	specialvar VAR_RESULT, FourRegions_CanDepositWholeParty
	goto_if_eq VAR_RESULT, FALSE, FourRegions_EventScript_FirstTripPCFull
	msgbox FourRegions_Text_FirstTripFreshStart, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FourRegions_EventScript_FerryCancelled
	return

FourRegions_EventScript_FirstTripPCFull:
	msgbox FourRegions_Text_FirstTripPCFull, MSGBOX_DEFAULT
	releaseall
	end

@ Run from the arrival map's ON_FRAME table (VAR_FR_ARRIVAL_SCENE = region).
FourRegions_EventScript_ArrivalJohto::
	lockall
	setvar VAR_FR_ARRIVAL_SCENE, 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	call FourRegions_EventScript_ArrivalDeposit
	call FourRegions_EventScript_JohtoStarter
	closemessage
	aol_crew_out LOCALID_ARRIVAL_ELM  @ test 127: he walks off instead of vanishing
	releaseall
	end

FourRegions_EventScript_ArrivalHoenn::
	@ Age of Legends: a throwback to Emerald's opening. BIRCH is being chased by a
	@ ZIGZAGOON again; the player takes a POKéMON from his bag and saves him on the spot.
	lockall
	setvar VAR_FR_ARRIVAL_SCENE, 0
	call FourRegions_EventScript_ArrivalDeposit
	@ Test 126: you hear him first, walk towards the
	@ noise, and BIRCH runs in with the ZIGZAGOON on his heels, dropping his BAG as he goes.
	playbgm MUS_HELP, TRUE
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox Route101_Text_HelpMe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, FourRegions_Movement_HoennWalkRight4
	waitmovement 0
	setobjectxyperm LOCALID_ARRIVAL_BIRCH, 27, 51
	setobjectxyperm LOCALID_ARRIVAL_ZIGZAGOON, 27, 52
	addobject LOCALID_ARRIVAL_BIRCH
	addobject LOCALID_ARRIVAL_ZIGZAGOON
	applymovement LOCALID_ARRIVAL_BIRCH, FourRegions_Movement_BirchRunIn
	applymovement LOCALID_ARRIVAL_ZIGZAGOON, FourRegions_Movement_ZigzagoonRunIn
	waitmovement LOCALID_ARRIVAL_BIRCH
	addobject LOCALID_ARRIVAL_BAG
	playse SE_BALL_BOUNCE_1
	applymovement LOCALID_ARRIVAL_BAG, FourRegions_Movement_BagDropped
	applymovement LOCALID_ARRIVAL_BIRCH, FourRegions_Movement_BirchDodge
	applymovement LOCALID_ARRIVAL_ZIGZAGOON, FourRegions_Movement_ZigzagoonCorner
	waitmovement 0
	applymovement LOCALID_ARRIVAL_BIRCH, Common_Movement_FaceLeft
	waitmovement 0
	msgbox FourRegions_Text_BirchPanic, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, FourRegions_Movement_HoennWalkRight2
	applymovement LOCALID_ARRIVAL_ZIGZAGOON, Route101_Movement_ZigzagoonChaseInCircles
	applymovement LOCALID_ARRIVAL_BIRCH, Route101_Movement_BirchRunInCircles
	waitmovement 0
	msgbox FourRegions_Text_BirchsBag, MSGBOX_DEFAULT
	dynmultipush FourRegions_Text_Treecko, SPECIES_TREECKO
	dynmultipush FourRegions_Text_Torchic, SPECIES_TORCHIC
	dynmultipush FourRegions_Text_Mudkip, SPECIES_MUDKIP
	dynmultistack 0, 0, TRUE, 3, FALSE, SPECIES_TREECKO, DYN_MULTICHOICE_CB_NONE
	call FourRegions_EventScript_GiveStarter
	setflag FLAG_HOENN_STARTER_RECEIVED
	closemessage
	@ test 127: the BAG stays on the ground until BIRCH picks it up (it used to vanish here)
	applymovement LOCALID_ARRIVAL_ZIGZAGOON, FourRegions_Movement_ZigzagoonAttack
	waitmovement 0
	setflag B_FLAG_NO_WHITEOUT
	setwildbattle SPECIES_ZIGZAGOON, 2
	dowildbattle
	clearflag B_FLAG_NO_WHITEOUT
	special HealPlayerParty
	removeobject LOCALID_ARRIVAL_ZIGZAGOON
	fadedefaultbgm
	applymovement LOCALID_ARRIVAL_BIRCH, FourRegions_Movement_BirchToPlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	msgbox FourRegions_Text_BirchSaved, MSGBOX_DEFAULT
	call AoL_EventScript_BirchDexAndNumber
	closemessage
	@ BIRCH picks his BAG back up and walks off out of view
	applymovement LOCALID_ARRIVAL_BIRCH, FourRegions_Movement_BirchToBag
	waitmovement 0
	playse SE_RG_BAG_POCKET
	removeobject LOCALID_ARRIVAL_BAG
	delay 20
	aol_crew_out LOCALID_ARRIVAL_BIRCH
	releaseall
	end

FourRegions_Movement_BirchToBag:
	walk_right
	face_up
	step_end

FourRegions_Movement_HoennWalkRight4:
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

FourRegions_Movement_HoennWalkRight2:
	walk_right
	walk_right
	step_end

@ BIRCH runs in from (27,51) to (20,51), where his BAG falls, then ducks round to (22,52)
FourRegions_Movement_BirchRunIn:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

FourRegions_Movement_BirchDodge:
	walk_fast_down
	walk_fast_right
	walk_fast_right
	step_end

@ the ZIGZAGOON from (27,52), a moment behind him, ends at (22,53)
FourRegions_Movement_ZigzagoonRunIn:
	delay_8
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

FourRegions_Movement_ZigzagoonCorner:
	walk_fast_down
	walk_fast_left
	walk_in_place_faster_up
	step_end

FourRegions_Movement_BagDropped:
	jump_in_place_down
	step_end

FourRegions_Movement_ZigzagoonAttack:
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_in_place_faster_up
	step_end

FourRegions_Movement_BirchToPlayer:
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_up
	step_end

FourRegions_Text_BirchsBag:
	.string "Prof. Birch's Bag is lying on the\n"
	.string "ground. There are three Poké Balls\l"
	.string "inside. Which one will you grab?$"

FourRegions_Text_BirchPanic:
	@ Test 125/126: BIRCH says who he is and checks it's you, in a panic.
	.string "Prof. Birch: I'm Prof. Birch!\n"
	.string "Are you {PLAYER}?!\p"
	.string "Oh, thank goodness! I brought some\n"
	.string "starters for you to choose from, but\l"
	.string "I need you to get to my Bag and\l"
	.string "choose one NOW!!$"

FourRegions_Text_BirchSaved:
	.string "Prof. Birch: Whew… Thank you!\p"
	.string "Welcome to Hoenn, {PLAYER}! Some\n"
	.string "welcome, huh?\p"
	.string "I was bringing those starters to the\n"
	.string "dock for you, and a wild Zigzagoon\l"
	.string "jumped out at me!\p"
	.string "That's the second time a young\n"
	.string "Trainer has had to save me from a\l"
	.string "Zigzagoon.\p"
	.string "…Don't tell Brendan about this.\n"
	.string "I'd never hear the end of it.\p"
	.string "Keep that Pokémon. You've earned it.\n"
	.string "My Lab is in Littleroot, not that\l"
	.string "I'm ever in it!$"

FourRegions_EventScript_ArrivalSinnoh::
	@ Age of Legends: Rowan meets you on the Sandgem pier,
	@ welcomes you and walks you to his lab, where he gives you the starter.
	@ The walk is shown up the pier, then the screen fades to the lab.
	lockall
	setvar VAR_FR_ARRIVAL_SCENE, 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox FourRegions_Text_RowanDockWelcome, MSGBOX_DEFAULT
	call FourRegions_EventScript_ArrivalDeposit
	msgbox FourRegions_Text_RowanDockFollow, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_FOLLOW_ME, FALSE
	applymovement LOCALID_ARRIVAL_ROWAN, FourRegions_Movement_RowanLeadsUpPier
	applymovement LOCALID_PLAYER, FourRegions_Movement_PlayerFollowsUpPier
	waitmovement 0
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_ARRIVAL_ROWAN
	setvar VAR_FR_ARRIVAL_SCENE, FR_ARRIVAL_ROWAN_LAB
	warp MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 6, 12
	waitstate
	releaseall
	end

@ Rowan's lab ON_FRAME (VAR_FR_ARRIVAL_SCENE = FR_ARRIVAL_ROWAN_LAB).
FourRegions_EventScript_RowanLabStarter::
	lockall
	applymovement LOCALID_PLAYER, FourRegions_Movement_PlayerToRowanDesk
	waitmovement 0
	fadedefaultbgm
	call FourRegions_EventScript_SinnohStarter
	setvar VAR_FR_ARRIVAL_SCENE, 0
	releaseall
	end

FourRegions_Movement_RowanLeadsUpPier:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

FourRegions_Movement_PlayerFollowsUpPier:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

FourRegions_Movement_PlayerToRowanDesk:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

FourRegions_EventScript_ArrivalDeposit:
	special FourRegions_DepositWholeParty
	playse SE_PC_LOGIN
	msgbox FourRegions_Text_PartyToPC, MSGBOX_DEFAULT
	return

@ The level cap check before the ferry leaves (VAR_0x8009 = destination).
@ Pokémon over the destination's cap wait in the PC. The ferry won't sail
@ if that would leave no Pokémon to battle with, or if the PC is full.
FourRegions_EventScript_FerryCapCheck:
	special FourRegions_CheckFerryParty
	goto_if_eq VAR_RESULT, FR_FERRY_NO_MONS, FourRegions_EventScript_FerryNoMons
	goto_if_eq VAR_RESULT, FR_FERRY_PC_FULL, FourRegions_EventScript_FerryPCFull
	goto_if_eq VAR_RESULT, FR_FERRY_DEPOSIT, FourRegions_EventScript_FerryDeposit
	return

FourRegions_EventScript_FerryDeposit:
	msgbox FourRegions_Text_OverCapDeposit, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FourRegions_EventScript_FerryCancelled
	special FourRegions_DepositOverCapMons
	playse SE_PC_LOGIN
	msgbox FourRegions_Text_SentToPC, MSGBOX_DEFAULT
	return

FourRegions_EventScript_FerryNoMons:
	msgbox FourRegions_Text_AllOverCap, MSGBOX_DEFAULT
	releaseall
	end

FourRegions_EventScript_FerryPCFull:
	msgbox FourRegions_Text_PCFull, MSGBOX_DEFAULT
	releaseall
	end

FourRegions_EventScript_FerryCancelled:
	msgbox FourRegions_Text_SeeYouNextTime, MSGBOX_DEFAULT
	releaseall
	end

@ First trip to a region: its professor is on the ferry and gives the
@ player a local starter.
@ STORY: the author's first-visit scene for each region goes here.
FourRegions_EventScript_JohtoStarter:
	msgbox FourRegions_Text_ElmIntro, MSGBOX_DEFAULT
	dynmultipush FourRegions_Text_Chikorita, SPECIES_CHIKORITA
	dynmultipush FourRegions_Text_Cyndaquil, SPECIES_CYNDAQUIL
	dynmultipush FourRegions_Text_Totodile, SPECIES_TOTODILE
	dynmultistack 0, 0, TRUE, 3, FALSE, SPECIES_CHIKORITA, DYN_MULTICHOICE_CB_NONE
	call FourRegions_EventScript_GiveStarter
	setflag FLAG_JOHTO_STARTER_RECEIVED
	call AoL_EventScript_ElmDexAndNumber
	@ Age of Legends test 137 (J1): walking in, you usually meet Gold on Route 27 first
	goto_if_set FLAG_AOL_SHAMOUTI_MET, FourRegions_EventScript_ElmOutroMetGold
	msgbox FourRegions_Text_ElmOutro, MSGBOX_DEFAULT
	return

FourRegions_EventScript_ElmOutroMetGold:
	msgbox FourRegions_Text_ElmOutroMetGold, MSGBOX_DEFAULT
	return

FourRegions_EventScript_SinnohStarter:
	msgbox FourRegions_Text_RowanIntro, MSGBOX_DEFAULT
	dynmultipush FourRegions_Text_Turtwig, SPECIES_TURTWIG
	dynmultipush FourRegions_Text_Chimchar, SPECIES_CHIMCHAR
	dynmultipush FourRegions_Text_Piplup, SPECIES_PIPLUP
	dynmultistack 0, 0, TRUE, 3, FALSE, SPECIES_TURTWIG, DYN_MULTICHOICE_CB_NONE
	call FourRegions_EventScript_GiveStarter
	setflag FLAG_SINNOH_STARTER_RECEIVED
	call AoL_EventScript_RowanDexAndNumber
	msgbox FourRegions_Text_RowanOutro, MSGBOX_DEFAULT
	return

@ VAR_RESULT = species chosen
FourRegions_EventScript_GiveStarter:
	copyvar VAR_0x8004, VAR_RESULT
	bufferspeciesname STR_VAR_1, VAR_0x8004
	givemon VAR_0x8004, 5
	playfanfare MUS_OBTAIN_ITEM
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, FourRegions_EventScript_StarterToPC
	message FourRegions_Text_ReceivedStarter
	waitmessage
	waitfanfare
	return

FourRegions_EventScript_StarterToPC:
	message FourRegions_Text_ReceivedStarterPC
	waitmessage
	waitfanfare
	return

FourRegions_EventScript_Voyage:
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_SHIP
	waitse
	delay 60
	return

FourRegions_EventScript_FerryNotYet::
	specialvar VAR_RESULT, FourRegions_JohtoWaitsAtGate
	goto_if_eq VAR_RESULT, TRUE, FourRegions_EventScript_JohtoByFoot
	@ test 134: Johto has started but you haven't walked to OLIVINE yet
	goto_if_unset FLAG_JOHTO_STARTER_RECEIVED, FourRegions_EventScript_FerryNotYetPlain
	goto_if_set FLAG_VISITED_OLIVINE_CITY, FourRegions_EventScript_FerryNotYetPlain
	msgbox AoL_Text_JohtoBlock_FerryOlivine, MSGBOX_DEFAULT
	releaseall
	end
FourRegions_EventScript_FerryNotYetPlain:
	msgbox FourRegions_Text_FerryNotYet, MSGBOX_DEFAULT
	releaseall
	end

@ Age of Legends: the first trip to Johto is on foot.
FourRegions_EventScript_JohtoByFoot:
	msgbox FourRegions_Text_JohtoByFoot, MSGBOX_DEFAULT
	releaseall
	end

FourRegions_Text_JohtoByFoot:
	.string "Johto? The Johto League wants new\n"
	.string "Trainers to come in on foot.\p"
	.string "Head west from Viridian City along\n"
	.string "Route 22. The Pokémon League\l"
	.string "Reception Gate leads into Johto.\p"
	.string "Once you've started out there, the\n"
	.string "ship to Olivine is yours to use!$"

FourRegions_Text_FerryNotYet:
	.string "Sorry, the ships to the other\n"
	.string "regions aren't taking you yet.\p"
	.string "Come back once you've made a name\n"
	.string "for yourself here!$"

FourRegions_Text_WhereTo:
	.string "This ferry sails to the other\n"
	.string "regions. Where would you like to go?$"

FourRegions_Text_Kanto:
	.string "Kanto - Vermilion$"

FourRegions_Text_Johto:
	.string "Johto - Olivine$"

FourRegions_Text_Hoenn:
	.string "Hoenn - Route 104$"

FourRegions_Text_Sinnoh:
	.string "Sinnoh - Sandgem$"

FourRegions_Text_Slateport:
	.string "Hoenn - Slateport$"

FourRegions_Text_Canalave:
	.string "Sinnoh - Canalave$"

FourRegions_Text_Snowpoint:
	.string "Sinnoh - Snowpoint$"

FourRegions_Text_SailingToSlateport:
	.string "All aboard! Next stop:\n"
	.string "Slateport City in Hoenn.$"

FourRegions_Text_SailingToCanalave:
	.string "All aboard! Next stop:\n"
	.string "Canalave City in Sinnoh.$"

FourRegions_Text_SailingToSnowpoint:
	.string "All aboard! Next stop:\n"
	.string "Snowpoint City in Sinnoh.$"

FourRegions_Text_Tournament:
	.string "World Tournament$"

FourRegions_Text_SailingToTournamentLilycove:
	.string "The World Tournament ferry sails from\n"
	.string "Lilycove City, in Hoenn.\p"
	.string "We'll take you across to it.\n"
	.string "All aboard!$"

FourRegions_Text_SailingToTournament:
	.string "All aboard! Next stop: the World\n"
	.string "Tournament grounds.$"

FourRegions_Text_Cancel:
	.string "Cancel$"

FourRegions_Text_SeeYouNextTime:
	.string "Come back any time you want\n"
	.string "to sail.$"

FourRegions_Text_SailingToKanto:
	.string "All aboard! Next stop:\n"
	.string "Vermilion City in Kanto.$"

FourRegions_Text_SailingToJohto:
	.string "All aboard! Next stop:\n"
	.string "Olivine City in Johto.$"

FourRegions_Text_SailingToHoenn:
	.string "All aboard! Next stop: Mr. Briney's\n"
	.string "dock, on Route 104 in Hoenn.$"

FourRegions_Text_SailingToSinnoh:
	.string "All aboard! Next stop: Sandgem Town,\n"
	.string "in Sinnoh.$"

FourRegions_Text_AlsoRegionFerry::
	.string "We also run a ferry to the other\n"
	.string "regions. Want to sail to one?$"

FourRegions_Text_OverCapDeposit:
	.string "{STR_VAR_2}'s level cap is {STR_VAR_1}.\n"
	.string "{STR_VAR_3} over it.\p"
	.string "They'll wait for you in the PC.\n"
	.string "Still want to sail?$"

FourRegions_Text_SentToPC:
	.string "Your Pokémon over the level cap\n"
	.string "were sent to the PC.$"

FourRegions_Text_AllOverCap:
	.string "{STR_VAR_2}'s level cap is {STR_VAR_1}, and\n"
	.string "all your Pokémon are over it.\p"
	.string "Bring at least one Pokémon at or\n"
	.string "under the cap, then come back.$"

FourRegions_Text_PCFull:
	.string "{STR_VAR_2}'s level cap is {STR_VAR_1}.\n"
	.string "Some of your Pokémon are over it,\p"
	.string "but your PC has no room for them.\n"
	.string "Free up {STR_VAR_3} first.$"

FourRegions_Text_ElmIntro:
	.string "Prof. Elm: Welcome to my lab!\p"
	.string "Every Trainer new to Johto gets a\n"
	.string "Pokémon from me.\l"
	.string "Which one would you like?$"

FourRegions_Text_ElmOutroMetGold:
	.string "Prof. Elm: Take good care of it!\p"
	.string "You've already met Gold?\n"
	.string "Then you know he's on it too.\p"
	.string "Johto's first Gym is in Violet City.\n"
	.string "Head west, past Cherrygrove.$"

FourRegions_Text_ElmOutro:
	.string "Prof. Elm: Take good care of it!\p"
	.string "Oh, and Gold, who used to be\n"
	.string "Johto's Champion, is looking into\l"
	.string "this too. Red already called him\l"
	.string "about Mewtwo.\p"
	.string "He'll find you when he's ready.\p"
	.string "Johto's first Gym is in Violet\n"
	.string "City. Head west, past Cherrygrove.$"

FourRegions_Text_RowanIntro:
	.string "Prof. Rowan: This is my lab.\p"
	.string "Lucas, who was Sinnoh's Champion,\n"
	.string "has told me what is coming.\p"
	.string "You will need a partner you can\n"
	.string "trust here.\p"
	.string "A Trainer new to Sinnoh should\n"
	.string "have a Pokémon of Sinnoh.\l"
	.string "Choose one.$"

FourRegions_Text_RowanOutro:
	.string "Prof. Rowan: Raise it well.\p"
	.string "Sinnoh is yours to explore now.\n"
	.string "Come back if you need my advice.$"

FourRegions_Text_RowanDockWelcome:
	.string "Prof. Rowan: You must be {PLAYER}.\n"
	.string "Oak told me to expect you.\p"
	.string "I am Rowan. I study Pokémon here\n"
	.string "in Sinnoh.\p"
	.string "Welcome to Sandgem Town.$"

FourRegions_Text_RowanDockFollow:
	.string "Prof. Rowan: They will be safe\n"
	.string "there.\p"
	.string "Come along. My lab is just up the\n"
	.string "beach.$"


FourRegions_Text_ReceivedStarter:
	.string "{PLAYER} received {STR_VAR_1}!$"

FourRegions_Text_ReceivedStarterPC:
	.string "{PLAYER} received {STR_VAR_1}!\n"
	.string "It was sent to the PC.$"

FourRegions_Text_Chikorita:
	.string "Chikorita$"

FourRegions_Text_Cyndaquil:
	.string "Cyndaquil$"

FourRegions_Text_Totodile:
	.string "Totodile$"

FourRegions_Text_Treecko:
	.string "Treecko$"

FourRegions_Text_Torchic:
	.string "Torchic$"

FourRegions_Text_Mudkip:
	.string "Mudkip$"

FourRegions_Text_Turtwig:
	.string "Turtwig$"

FourRegions_Text_Chimchar:
	.string "Chimchar$"

FourRegions_Text_Piplup:
	.string "Piplup$"

FourRegions_Text_FirstTripFreshStart:
	.string "A first trip to a new region is a\n"
	.string "fresh start. When we land, all your\l"
	.string "Pokémon go to the PC, and the local\l"
	.string "Professor gives you a new partner.\p"
	.string "Board the ship?$"

FourRegions_Text_FirstTripPCFull:
	.string "Your Pokémon go to the PC when you\n"
	.string "land, but it can't take {STR_VAR_3} more.\p"
	.string "Make some room in the PC, then come\n"
	.string "back.$"

FourRegions_Text_PartyToPC:
	.string "{PLAYER}'s Pokémon were sent to\n"
	.string "the PC.$"
