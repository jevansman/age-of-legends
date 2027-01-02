OreburghGate_1F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, OreburghGate_1F_OnLoadAoL
	map_script MAP_SCRIPT_ON_TRANSITION, OreburghGate_1F_OnTransitionAoL
	.byte 0

@ test 137: the hole Galactic dug down to the Earth Plate, and Roark's worker beside it (AoL_EventScript_OreburghGateEarth)
OreburghGate_1F_OnLoadAoL:
	setmetatile 17, 22, METATILE_Cave_CrackedFloor_Hole, TRUE
	end

OreburghGate_1F_OnTransitionAoL:
	setvar VAR_TEMP_3, 1
	goto_if_set FLAG_AOL_PLATE_EARTH_SEEN, Common_EventScript_NopReturn
	goto_if_set FLAG_BADGE01_GET, AoL_EventScript_PlateSceneTooLate_Earth
	setvar VAR_TEMP_3, 0
	end

OreburghGate_1F_EventScript_Diana::
	trainerbattle_single TRAINER_AUTUMN, OreburghGate_1F_Text_DianaIntro, OreburghGate_1F_Text_DianaDefeat, AoL_EventScript_TrainerGift_AUTUMN
	msgbox OreburghGate_1F_Text_DianaPost, MSGBOX_AUTOCLOSE
	end

OreburghGate_1F_Text_DianaIntro:
	.string "To celebrate my getting through this\n"
	.string "cave, I'm going to battle you!$"

OreburghGate_1F_Text_DianaDefeat:
	.string "Well, I guess losing is something to\n"
	.string "commemorate, too...$"

OreburghGate_1F_Text_DianaPost:
	.string "Getting through that cave feels like\n"
	.string "an adventure.$"

OreburghGate_1F_EventScript_Curtis::
	trainerbattle_single TRAINER_TED, OreburghGate_1F_Text_CurtisIntro, OreburghGate_1F_Text_CurtisDefeat
	msgbox OreburghGate_1F_Text_CurtisPost, MSGBOX_AUTOCLOSE
	end

OreburghGate_1F_Text_CurtisIntro:
	.string "We Trainers will accept challenges\n"
	.string "anywhere! It's what we do.$"

OreburghGate_1F_Text_CurtisDefeat:
	.string "Hmm... Insufficiently raised?$"

OreburghGate_1F_Text_CurtisPost:
	.string "Pokémon can appear anywhere in a\n"
	.string "cave. It's not like the tall grass by\l"
	.string "roads.$"

OreburghGate_1F_EventScript_PtNpc1::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE01_GET, OreburghGate_1F_EventScript_AoLPtNpc1NoBadge   @ he saw a badge you didn't have
	msgbox OreburghGate_1F_Text_PtNpc1, MSGBOX_DEFAULT
	release
	end

OreburghGate_1F_EventScript_AoLPtNpc1NoBadge::
	msgbox OreburghGate_1F_Text_AoLPtNpc1NoBadge, MSGBOX_DEFAULT
	release
	end

OreburghGate_1F_Text_AoLPtNpc1NoBadge:
	.string "Small boulders in your way?\p"
	.string "Win the Gym Badge in Oreburgh City,\n"
	.string "and you can use Rock Smash on them!$"

OreburghGate_1F_Text_PtNpc1:
	.string "Oh! Good golly! That's Oreburgh City's\n"
	.string "Gym Badge!\p"
	.string "All right! Now you can use Rock Smash\n"
	.string "on small boulders!$"

OreburghGate_1F_EventScript_HikerScene::
	goto_if_set FLAG_RECEIVED_OREBURGH_GATE_HM, OreburghGate_1F_EventScript_HikerScene_End
	lockall
	applymovement LOCALID_GATE_HM_HIKER, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walktoplayer LOCALID_GATE_HM_HIKER, SN_SPEED_NORMAL, 0, 0
	waitmovement LOCALID_GATE_HM_HIKER
	sn_playerface LOCALID_GATE_HM_HIKER, 1
	waitmovement OBJ_EVENT_ID_PLAYER
	msgbox OreburghGate_1F_Text_Hiker, MSGBOX_DEFAULT
@ Age of Legends test 131: one copy of each HM in the whole game, so this one gives a TM instead
	giveitem ITEM_TM_ROCK_POLISH
	setflag FLAG_RECEIVED_OREBURGH_GATE_HM
	msgbox OreburghGate_1F_Text_HikerAfter, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_GATE_HM_HIKER, 6, 18, SN_SPEED_NORMAL, DIR_SOUTH, 0, 0
	waitmovement LOCALID_GATE_HM_HIKER
	releaseall
OreburghGate_1F_EventScript_HikerScene_End:
	end

OreburghGate_1F_EventScript_HikerHM::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_OREBURGH_GATE_HM, OreburghGate_1F_EventScript_HikerAfter
	msgbox OreburghGate_1F_Text_Hiker, MSGBOX_DEFAULT
@ Age of Legends test 131: one copy of each HM in the whole game, so this one gives a TM instead
	giveitem ITEM_TM_ROCK_POLISH
	setflag FLAG_RECEIVED_OREBURGH_GATE_HM
	msgbox OreburghGate_1F_Text_HikerAfter, MSGBOX_DEFAULT
	release
	end
OreburghGate_1F_EventScript_HikerAfter::
	msgbox OreburghGate_1F_Text_HikerAfter, MSGBOX_DEFAULT
	release
	end

OreburghGate_1F_Text_Hiker:
	.string "That PokéNav's seen some travelling!\p"
	.string "Hmm... You're no new Trainer, are you?\p"
	.string "But it's all good! Any friend of Pokémon\n"
	.string "is a friend of mine!\p"
	.string "So, let me make a gift of this TM to you!$"

OreburghGate_1F_Text_HikerAfter:
	.string "That TM holds Rock Polish.\p"
	.string "A Pokémon that polishes its body\n"
	.string "gets a whole lot faster.\p"
	.string "Even a slow old rock can fly along\n"
	.string "with it!$"
