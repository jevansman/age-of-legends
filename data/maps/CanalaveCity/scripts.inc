CanalaveCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CanalaveCity_OnTransitionSN
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CanalaveCity_OnFrameSN
	.byte 0

CanalaveCity_OnFrameSN:
	map_script_2 VAR_TEMP_2, 0, CanalaveCity_EventScript_SNOnFrame
	.2byte 0

CanalaveCity_EventScript_SNOnFrame::
	setvar VAR_TEMP_2, 1
	@ test 161: the gym-door BARRY scene is gone (Barry is cut; his hide flag was always set here anyway)
	goto_if_unset FLAG_SN_HIDE_CANAL_EXPLOSION, CanalaveCity_EventScript_SNExplosion
	end

CanalaveCity_EventScript_PtNpc1::
	lock
	faceplayer
	call CanalaveCity_EventScript_SNExploded
	goto_if_eq VAR_RESULT, TRUE, CanalaveCity_EventScript_PtNpc1_SNVar0
	msgbox CanalaveCity_Text_PtNpc1, MSGBOX_DEFAULT
	call CanalaveCity_EventScript_AoLEldritchHint
	release
	end
CanalaveCity_EventScript_PtNpc1_SNVar0:
	msgbox CanalaveCity_EventScript_PtNpc1_Text_SNVar0, MSGBOX_DEFAULT
	call CanalaveCity_EventScript_AoLEldritchHint
	release
	end

@ test 136 (play-test): Cresselia and Darkrai only roam once you've been to Fullmoon Island, which only Eldritch the
@ sailor opens, and Cresselia counts for Oak's Pokédex gift. A dockside local now points you to him.
CanalaveCity_EventScript_AoLEldritchHint:
	goto_if_set FLAG_AOL_ELDRITCH_ASKED, Common_EventScript_NopReturn
	msgbox CanalaveCity_Text_AoLEldritchHint, MSGBOX_DEFAULT
	return

CanalaveCity_Text_AoLEldritchHint:
	.string "Say, have you met Eldritch? He's the\n"
	.string "sailor down by his boat.\p"
	.string "His little boy's been having awful\n"
	.string "nightmares. Poor fella looks like\l"
	.string "he hasn't slept in weeks.$"

CanalaveCity_Text_PtNpc1:
	.string "What's up? Your clothes look damp.\p"
	.string "Maybe you took the boat to Iron Island\n"
	.string "to get a Technical Machine, right?$"

CanalaveCity_EventScript_PtNpc2::
	lock
	faceplayer
	call CanalaveCity_EventScript_SNExploded
	goto_if_eq VAR_RESULT, TRUE, CanalaveCity_EventScript_PtNpc2_SNVar0
	msgbox CanalaveCity_Text_PtNpc2, MSGBOX_DEFAULT
	release
	end
CanalaveCity_EventScript_PtNpc2_SNVar0:
	msgbox CanalaveCity_EventScript_PtNpc2_Text_SNVar0, MSGBOX_DEFAULT
	release
	end

CanalaveCity_Text_PtNpc2:
	.string "My Psyduck is very close to me. That\n"
	.string "makes its Return move powerful!$"

CanalaveCity_EventScript_PtNpc3::
	lock
	faceplayer
	call CanalaveCity_EventScript_SNExploded
	goto_if_eq VAR_RESULT, TRUE, CanalaveCity_EventScript_PtNpc3_SNVar0
	goto_if_unset FLAG_BADGE06_GET, CanalaveCity_EventScript_PtNpc3_Base
	goto_if_lt VAR_SINNOH_STORY, 31, CanalaveCity_EventScript_PtNpc3_SNVar1
CanalaveCity_EventScript_PtNpc3_Base:
	msgbox CanalaveCity_Text_PtNpc3, MSGBOX_DEFAULT
	release
	end
CanalaveCity_EventScript_PtNpc3_SNVar0:
	msgbox CanalaveCity_EventScript_PtNpc3_Text_SNVar0, MSGBOX_DEFAULT
	release
	end
CanalaveCity_EventScript_PtNpc3_SNVar1:
	msgbox CanalaveCity_EventScript_PtNpc3_Text_SNVar1, MSGBOX_DEFAULT
	release
	end

CanalaveCity_Text_PtNpc3:
	.string "Welcome to Canalave City, the Canal\n"
	.string "City!\p"
	.string "In the old days, this port used to be a\n"
	.string "hub of cargo transportation.$"

CanalaveCity_EventScript_PtNpc4::
	lock
	faceplayer
	call CanalaveCity_EventScript_SNExploded
	goto_if_eq VAR_RESULT, TRUE, CanalaveCity_EventScript_PtNpc4_SNVar0
	msgbox CanalaveCity_Text_PtNpc4, MSGBOX_DEFAULT
	release
	end
CanalaveCity_EventScript_PtNpc4_SNVar0:
	msgbox CanalaveCity_EventScript_PtNpc4_Text_SNVar0, MSGBOX_DEFAULT
	release
	end

CanalaveCity_Text_PtNpc4:
	.string "I'm going to study at the library.\p"
	.string "I've taken an interest in the subject\n"
	.string "of time and space.$"

CanalaveCity_EventScript_PtNpc5::
	lock
	faceplayer
	call CanalaveCity_EventScript_SNExploded
	goto_if_eq VAR_RESULT, TRUE, CanalaveCity_EventScript_PtNpc5_SNVar0
	msgbox CanalaveCity_Text_PtNpc5, MSGBOX_DEFAULT
	release
	end
CanalaveCity_EventScript_PtNpc5_SNVar0:
	msgbox CanalaveCity_EventScript_PtNpc5_Text_SNVar0, MSGBOX_DEFAULT
	release
	end

CanalaveCity_Text_PtNpc5:
	.string "The Gym Leader and Trainers of this\n"
	.string "Gym often go out to Iron Island.\p"
	.string "They not only train their Pokémon, but\n"
	.string "they work out as well.$"

CanalaveCity_EventScript_PtSign1::
	msgbox CanalaveCity_Text_PtSign1, MSGBOX_SIGN
	end

CanalaveCity_Text_PtSign1:
	.string "Canalave Library$"

CanalaveCity_EventScript_PtSign2::
	msgbox CanalaveCity_Text_PtSign2, MSGBOX_SIGN
	end

CanalaveCity_Text_PtSign2:
	.string "Canalave City Pokémon Gym\n"
	.string "Leader: Byron\p"
	.string "The Man with the Steel Body!$"

CanalaveCity_EventScript_PtSign3::
	msgbox CanalaveCity_Text_PtSign3, MSGBOX_SIGN
	end

CanalaveCity_Text_PtSign3:
	.string "Canalave Dock$"

CanalaveCity_EventScript_PtSign4::
	msgbox CanalaveCity_Text_PtSign4, MSGBOX_SIGN
	end

CanalaveCity_Text_PtSign4:
	.string "Canalave City\p"
	.string "Cargo Port$"

CanalaveCity_EventScript_PtSign5::
	msgbox CanalaveCity_Text_PtSign5, MSGBOX_SIGN
	end

CanalaveCity_Text_PtSign5:
	.string "Sailor Eldritch's House$"

CanalaveCity_EventScript_PtSign6::
	msgbox CanalaveCity_Text_PtSign6, MSGBOX_SIGN
	end

CanalaveCity_Text_PtSign6:
	.string "Harbor Inn\p"
	.string "A Roost for Restless Sailors\p"
	.string "“Enjoy sweet dreams in our sumptuous\n"
	.string "beds!”$"

CanalaveCity_Text_SailorAllAboard:
	.string "All right! All aboard!$"

CanalaveCity_Text_PtNpc6_0:
	.string "Psyduck: Gua?$"

CanalaveCity_Text_PtNpc6_1:
	.string "Psyduck: Gua! Gua! Gwa? Guaa!\n"
	.string "Guuagwa?!$"

CanalaveCity_EventScript_PtNpc6::
	lock
	faceplayer
	goto_if_set FLAG_SN_LAKE_VALOR_EXPLODED_4, CanalaveCity_EventScript_PtNpc6_PsyduckCryGuaagwa
	msgbox CanalaveCity_Text_PtNpc6_0, MSGBOX_DEFAULT
	goto CanalaveCity_EventScript_PtNpc6_NPCEnd

CanalaveCity_EventScript_PtNpc6_PsyduckCryGuaagwa:
	msgbox CanalaveCity_Text_PtNpc6_1, MSGBOX_DEFAULT
	goto CanalaveCity_EventScript_PtNpc6_NPCEnd

CanalaveCity_EventScript_PtNpc6_NPCEnd:
	release
	end

@ Age of Legends test 112: ELDRITCH's boy is stuck in an endless nightmare from the first time you
@ reach CANALAVE (not after the LEAGUE). ELDRITCH asks you to bring the POKeMON from FULLMOON ISLAND, which he
@ thinks can undo it; that opens FULLMOON ISLAND (from CANALAVE only). Bring him a CRESSELIA in your party and
@ he takes you home to his son (CanalaveCity_House3). NEWMOON ISLAND is gone (DARKRAI roams SINNOH instead).
CanalaveCity_EventScript_SailorEldritch::
	lock
	faceplayer
	goto_if_set FLAG_AOL_ELDRITCH_SON_CURED, CanalaveCity_EventScript_AoLEldritchThanks
	goto_if_set FLAG_AOL_FULLMOON_DONE, CanalaveCity_EventScript_AoLEldritchAfterIsland
	goto_if_set FLAG_AOL_ELDRITCH_ASKED, CanalaveCity_EventScript_AoLEldritchAskedAgain
	setflag FLAG_AOL_ELDRITCH_ASKED
	msgbox CanalaveCity_Text_AoLEldritchPlea1, MSGBOX_DEFAULT
	msgbox CanalaveCity_Text_AoLEldritchPlea2, MSGBOX_DEFAULT
	msgbox CanalaveCity_Text_AoLEldritchPlea3, MSGBOX_DEFAULT
	goto CanalaveCity_EventScript_SNEldritchMenu

CanalaveCity_EventScript_AoLEldritchAskedAgain:
	msgbox CanalaveCity_Text_AoLEldritchAgain, MSGBOX_DEFAULT
	goto CanalaveCity_EventScript_SNEldritchMenu

CanalaveCity_EventScript_AoLEldritchAfterIsland:
	checkspecies SPECIES_CRESSELIA
	goto_if_eq VAR_RESULT, TRUE, CanalaveCity_EventScript_AoLEldritchCresselia
	@ the author: once he's heard it got away, it's just the boat until you bring it back
	goto_if_set FLAG_AOL_FULLMOON_TOLD, CanalaveCity_EventScript_SNEldritchMenu
	setflag FLAG_AOL_FULLMOON_TOLD
	msgbox CanalaveCity_Text_AoLEldritchHeard, MSGBOX_DEFAULT
	goto CanalaveCity_EventScript_SNEldritchMenu
CanalaveCity_EventScript_AoLEldritchCresselia:
	playse SE_PIN
	applymovement VAR_LAST_TALKED, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox CanalaveCity_Text_AoLEldritchYouCaughtIt, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_AOL_ELDRITCH_CURE_PENDING
	setflag FLAG_AOL_FULLMOON_TOLD
	warp MAP_CANALAVE_CITY_HOUSE3, 6, 4
	waitstate
	release
	end

CanalaveCity_EventScript_AoLEldritchThanks:
	msgbox CanalaveCity_Text_AoLEldritchThanks, MSGBOX_DEFAULT
	goto CanalaveCity_EventScript_SNEldritchMenu

CanalaveCity_EventScript_SNEldritchMenu:
	@ Chapter 4 notes: no cheery "Ahoy!" while his boy is still stuck in the nightmare.
	goto_if_unset FLAG_AOL_ELDRITCH_ASKED, CanalaveCity_EventScript_SNEldritchAhoy
	goto_if_set FLAG_AOL_ELDRITCH_SON_CURED, CanalaveCity_EventScript_SNEldritchAhoy
	msgbox CanalaveCity_Text_AoLEldritchWhereTo, MSGBOX_DEFAULT
	goto CanalaveCity_EventScript_SNEldritchMenuList
CanalaveCity_EventScript_SNEldritchAhoy:
	msgbox CanalaveCity_Text_DoYouWannaSetSail, MSGBOX_DEFAULT
CanalaveCity_EventScript_SNEldritchMenuList:
	dynmultipush CanalaveCity_Text_DestIronIsland, 0
	goto_if_unset FLAG_AOL_ELDRITCH_ASKED, CanalaveCity_EventScript_SailorMenu
	dynmultipush CanalaveCity_Text_DestFullmoon, 1
CanalaveCity_EventScript_SailorMenu:
	@ Four Regions: Eldritch also sails to the other regions.
	setvar VAR_0x8008, FR_REGION_SINNOH
	call FourRegions_EventScript_PushFerryDestinations
	dynmultipush CanalaveCity_Text_DestCancel, 3
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	call FourRegions_EventScript_TrySailToRegion
	switch VAR_RESULT
	case 0, CanalaveCity_EventScript_SailIronIsland
	case 1, CanalaveCity_EventScript_SailFullmoon
	case 2, CanalaveCity_EventScript_SailNewmoon
	msgbox CanalaveCity_Text_TellWheneverSetSail, MSGBOX_DEFAULT
	release
	end

CanalaveCity_EventScript_SailIronIsland:
	msgbox CanalaveCity_Text_SailorAllAboard, MSGBOX_DEFAULT
	closemessage
	warp MAP_IRON_ISLAND, 4, 22
	waitstate
	release
	end

CanalaveCity_EventScript_SailFullmoon:
	msgbox CanalaveCity_Text_SailorAllAboard, MSGBOX_DEFAULT
	closemessage
	warp MAP_FULLMOON_ISLAND, 8, 20
	waitstate
	release
	end

CanalaveCity_EventScript_SailNewmoon:
	msgbox CanalaveCity_Text_SailorAllAboard, MSGBOX_DEFAULT
	closemessage
	warp MAP_NEWMOON_ISLAND, 23, 20
	waitstate
	release
	end

CanalaveCity_Text_AoLEldritchWhereTo:
	.string "Eldritch: Where do you need to go?$"

CanalaveCity_Text_DestIronIsland:
	.string "Iron Island$"

CanalaveCity_Text_DestFullmoon:
	.string "Fullmoon Island$"

CanalaveCity_Text_DestCancel:
	.string "Cancel$"
CanalaveCity_Text_DoYouWannaSetSail:
	.string "Eldritch: Ahoy! Do you wanna set\n"
	.string "sail?$"

CanalaveCity_Text_TellWheneverSetSail:
	.string "You just tell me whenever you need to\n"
	.string "set sail!$"

CanalaveCity_OnTransitionSN:
	call CanalaveCity_EventScript_SNVis_CANAL_GYM_BARRY
	call CanalaveCity_EventScript_SNVis_CANAL_EXPLOSION
	call CanalaveCity_EventScript_SNVis_CANAL_SAILOR
	call CanalaveCity_EventScript_SNVis_CANAL_BARRY
	end

CanalaveCity_EventScript_SNVis_CANAL_BARRY:
	setflag FLAG_SN_HIDE_CANAL_BARRY
	goto_if_defeated TRAINER_ELLIOT_5, CanalaveCity_EventScript_SNVis_CANAL_BARRY_End
	goto_if_defeated TRAINER_BENJAMIN_1, CanalaveCity_EventScript_SNVis_CANAL_BARRY_End
	goto_if_defeated TRAINER_BENJAMIN_2, CanalaveCity_EventScript_SNVis_CANAL_BARRY_End
CanalaveCity_EventScript_SNVis_CANAL_BARRY_End:
	return










CanalaveCity_EventScript_SNExplosion::
	lockall
	applymovement LOCALID_SN_CANAL_ROWAN, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox CanalaveCity_Text_SNTremor, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_SN_HIDE_CANAL_SAILOR
	aol_walk_in LOCALID_SN_CANAL_SAILOR, 8, 21, DIR_WEST, 4  @ test 127: runs in from off screen
	msgbox CanalaveCity_Text_SNExplosion, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_SN_CANAL_SAILOR, 12, 27, SN_SPEED_FAST
	waitmovement 0
	removeobject LOCALID_SN_CANAL_SAILOR
	setflag FLAG_SN_HIDE_CANAL_SAILOR
	sn_playerface LOCALID_SN_CANAL_ROWAN
	waitmovement LOCALID_PLAYER
	msgbox CanalaveCity_Text_SNNeedYouAtValor, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SN_CANAL_EXPLOSION_DONE
	releaseall
	end

CanalaveCity_EventScript_SNExpRowan::
	msgbox CanalaveCity_Text_SNRowanTalk, MSGBOX_NPC
	end

CanalaveCity_Text_SNTremor:
	.string "Rowan: ...That tremor... That wasn’t a\n"
	.string "natural occurrence.$"
CanalaveCity_Text_SNExplosion:
	.string "Hey, hey! Old dude! Kid! Did you\n"
	.string "hear?!\p"
	.string "They’re saying there was a huge\n"
	.string "explosion at Lake Acuity!\p"
	.string "But, I hear everything’s fine now. I\n"
	.string "guess it was just a lot of noise.$"
CanalaveCity_Text_SNNeedYouAtValor:
	.string "Rowan: ...Everything's fine, he says...\p"
	.string "{PLAYER}, I don't like to demand, but I\n"
	.string "need you at Lake Acuity.\p"
	.string "It's impossible for things to be OK. Not\n"
	.string "after an explosion like that. And Lucas\l"
	.string "is out there.\p"
	.string "But before you go, let me stress: don't\n"
	.string "get in over your head.$"

CanalaveCity_EventScript_SNVis_CANAL_GYM_BARRY:
	setflag FLAG_SN_HIDE_CANAL_GYM_BARRY
	goto_if_unset FLAG_BADGE06_GET, CanalaveCity_EventScript_SNVis_CANAL_GYM_BARRY_End
	goto_if_ge VAR_SINNOH_STORY, 31, CanalaveCity_EventScript_SNVis_CANAL_GYM_BARRY_End
	goto_if_set FLAG_SN_CANAL_BARRY_GYM_DONE, CanalaveCity_EventScript_SNVis_CANAL_GYM_BARRY_End
CanalaveCity_EventScript_SNVis_CANAL_GYM_BARRY_End:
	return

CanalaveCity_EventScript_SNVis_CANAL_EXPLOSION:
	setflag FLAG_SN_HIDE_CANAL_EXPLOSION
	goto_if_ne VAR_SINNOH_STORY, 31, CanalaveCity_EventScript_SNVis_CANAL_EXPLOSION_End
	goto_if_set FLAG_SN_CANAL_EXPLOSION_DONE, CanalaveCity_EventScript_SNVis_CANAL_EXPLOSION_End
	clearflag FLAG_SN_HIDE_CANAL_EXPLOSION
CanalaveCity_EventScript_SNVis_CANAL_EXPLOSION_End:
	return

CanalaveCity_EventScript_SNVis_CANAL_SAILOR:
	setflag FLAG_SN_HIDE_CANAL_SAILOR
	goto CanalaveCity_EventScript_SNVis_CANAL_SAILOR_End
	clearflag FLAG_SN_HIDE_CANAL_SAILOR
CanalaveCity_EventScript_SNVis_CANAL_SAILOR_End:
	return
CanalaveCity_Text_SNRowanTalk:
	.string "Rowan: Hmm...\p"
	.string "What is taking place at Lake Acuity...\n"
	.string "You must find out!\p"
	.string "But before you go, let me stress: don’t\n"
	.string "get in over your head.$"

CanalaveCity_EventScript_SNExploded::
	setvar VAR_RESULT, FALSE
	goto_if_ne VAR_SINNOH_STORY, 31, CanalaveCity_EventScript_SNExplodedEnd
	goto_if_set FLAG_SN_RECEIVED_GALACTIC_KEY, CanalaveCity_EventScript_SNExplodedEnd
	setvar VAR_RESULT, TRUE
CanalaveCity_EventScript_SNExplodedEnd:
	return

CanalaveCity_EventScript_PtNpc1_Text_SNVar0:
	.string "The tremor earlier was no quake. It\n"
	.string "seems it was a mysterious explosion!$"

CanalaveCity_EventScript_PtNpc2_Text_SNVar0:
	.string "E-even Ps-Psyduck’s Future Sight\n"
	.string "couldn’t foretell that tremor!$"

CanalaveCity_EventScript_PtNpc4_Text_SNVar0:
	.string "Hey, hey! Old dude and kids! Did you\n"
	.string "hear?!\p"
	.string "They’re saying there was a huge\n"
	.string "explosion at Lake Acuity!\p"
	.string "But, I hear everything’s fine now. I\n"
	.string "guess it was just a lot of noise.$"

CanalaveCity_EventScript_PtNpc5_Text_SNVar0:
	.string "I’m flabbergasted! What could explode\n"
	.string "at Lake Acuity?$"

CanalaveCity_EventScript_PtNpc3_Text_SNVar0:
	.string "What was that tremor? I thought Mt.\n"
	.string "Coronet erupted!$"

CanalaveCity_EventScript_PtNpc3_Text_SNVar1:
	.string "There’s a really impatient-looking boy\n"
	.string "hanging out in front of the library.\p"
	.string "He’s so jittery, just seeing him makes\n"
	.string "me feel twitchy.$"

CanalaveCity_Text_AoLEldritchPlea1:
	.string "Eldritch: Ahoy... Sorry, I'm not much\n"
	.string "of a sailor today.\p"
	.string "My boy's fallen asleep, and he won't\n"
	.string "wake up. He thrashes and mutters about\l"
	.string "something dark watching him...\p"
	.string "It's an endless nightmare. It's\n"
	.string "happened in Canalave before.$"

CanalaveCity_Text_AoLEldritchPlea2:
	.string "The old sailors say a mysterious\n"
	.string "Pokémon lives on Fullmoon Island.\p"
	.string "A Pokémon of good dreams. They say\n"
	.string "it can chase any nightmare away.\p"
	.string "I tried to get near it myself, but\n"
	.string "something in those woods drove me off.$"

CanalaveCity_Text_AoLEldritchPlea3:
	.string "Here, I've marked the island on your\n"
	.string "map. It's not far off the coast.\p"
	.string "Please... You're a real Trainer.\n"
	.string "Find that Pokémon and bring it to my\l"
	.string "boy. I'll take you there myself.$"

CanalaveCity_Text_AoLEldritchAgain:
	.string "Eldritch: Fullmoon Island, just off\n"
	.string "the coast. Please, for my boy...$"

CanalaveCity_Text_AoLEldritchHeard:
	.string "{PLAYER} told Eldritch the Pokémon\n"
	.string "got away...\p"
	.string "Eldritch: It fled, huh...\p"
	.string "Well. Hopefully some day you run into\n"
	.string "it again.$"


CanalaveCity_Text_AoLEldritchYouCaughtIt:
	.string "Eldritch: That Pokémon... It's the\n"
	.string "one from the island! You caught it!\p"
	.string "Quickly, come with me!$"

CanalaveCity_Text_AoLEldritchThanks:
	.string "Eldritch: My boy's running around like\n"
	.string "nothing ever happened. Thanks to you.$"
