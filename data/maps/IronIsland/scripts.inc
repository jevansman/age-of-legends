IronIsland_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, IronIsland_OnTransitionSN
	map_script MAP_SCRIPT_ON_FRAME_TABLE, IronIsland_OnFrameAoL
	.byte 0

@ test 163 (Plates plan): Jupiter sails away with the Lustrous Globe and the Iron Plate as your ferry comes in
IronIsland_OnFrameAoL:
	map_script_2 VAR_TEMP_1, 1, AoL_EventScript_IronJupiter
	.2byte 0

IronIsland_EventScript_SailorBack::
	lock
	faceplayer
	msgbox IronIsland_Text_SailorBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, IronIsland_EventScript_SailorBackNo
	msgbox CanalaveCity_Text_SailorAllAboard, MSGBOX_DEFAULT
	closemessage
	warp MAP_CANALAVE_CITY, 15, 47
	waitstate
	release
	end

IronIsland_EventScript_SailorBackNo::
	release
	end

IronIsland_Text_SailorBack:
	.string "Shall we head back to\n"
	.string "Canalave City?$"

IronIsland_OnTransitionSN:
	call IronIsland_EventScript_SNVis_IRON_STEVEN
	call AoL_EventScript_IronJupiterSetup
	end

IronIsland_EventScript_SNVis_IRON_STEVEN:
	setflag FLAG_SN_HIDE_IRON_STEVEN
	goto_if_set FLAG_SN_RECEIVED_HM_STRENGTH, IronIsland_EventScript_SNVis_IRON_STEVEN_End
	clearflag FLAG_SN_HIDE_IRON_STEVEN
IronIsland_EventScript_SNVis_IRON_STEVEN_End:
	return

@ Age of Legends test 112: STEVEN, not RILEY, meets you here.
IronIsland_EventScript_SNSteven::
	lock
	faceplayer
	@ Chapter 4 notes: Iron Island comes before the 6th badge, and Byron is out here with
	@ Steven, so Canalave Gym turns you away until it's done.
	@ (The after-the-temple greeting is gone: the temple can't come first now.)
	applymovement LOCALID_AOL_IRON_BYRON, Common_Movement_FacePlayer
	waitmovement 0
	msgbox IronIsland_EventScript_SNSteven_T1, MSGBOX_DEFAULT
	msgbox IronIsland_Text_AoLByron, MSGBOX_DEFAULT
@ Age of Legends test 131: one copy of each HM in the whole game, so this one gives a TM instead
	giveitem ITEM_TM_FLASH_CANNON
	setflag FLAG_SN_RECEIVED_HM_STRENGTH
	msgbox IronIsland_EventScript_SNSteven_T2, MSGBOX_DEFAULT
IronIsland_EventScript_SNSteven_Leave:
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_AOL_IRON_BYRON
	removeobject LOCALID_SN_IRON_STEVEN
	setflag FLAG_SN_HIDE_IRON_STEVEN
	fadescreen FADE_FROM_BLACK
	release
	end
IronIsland_EventScript_SNSteven_T1:
	.string "Steven: {PLAYER}! Of all the places\n"
	.string "to run into you.\p"
	.string "After our battle at Meteor Falls,\n"
	.string "I came to Sinnoh to see what Team\l"
	.string "Galactic is really up to.\p"
	.string "The sailors say Galactic grunts have\n"
	.string "been sneaking into the old mine here.\p"
	.string "I'm going in to take a look. Here,\n"
	.string "a little something from a Steel fan.$"

IronIsland_Text_AoLByron:
	.string "Byron: So you're the one Steven keeps\n"
	.string "talking about. I'm Byron, Canalave's\l"
	.string "Gym Leader.\p"
	.string "Galactic in my old mine! I dug these\n"
	.string "tunnels with my own two hands!\p"
	.string "My Gym can wait. We're clearing them\n"
	.string "out first. Gahahah!$"

IronIsland_EventScript_SNSteven_T2:
	.string "Steven: That's Flash Cannon. Steel\n"
	.string "types hit hard with it.\p"
	.string "I'll be deeper in the mine. Come and\n"
	.string "find me when you're ready.$"

