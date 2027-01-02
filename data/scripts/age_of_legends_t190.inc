@ Age of Legends test 190: "I'd really like to see it so the flute to play and the stairs to
@ come down from the heavens more like the original games, not just you walk through some door at the back of
@ spear pillars".
@ Spear Pillar's carved door never opens now. A WORLD CHAMPION with every other POKeMON plays the AZURE FLUTE on
@ the summit (on the altar, or from the BAG anywhere up there) and a stairway of light comes down out of the sky
@ over the cliff (tools/aol190/stairs.py). It stays (FLAG_AOL_HEAVEN_STAIRS). Climb it to the HALL OF ORIGIN's own
@ long stair; ARCEUS comes down as you reach the top, without a second tune (the dais and the flute still call it
@ back if it left).
	.include "data/scripts/age_of_legends_t190_stairs.inc"

@ Spear Pillar ON_LOAD
AoL_EventScript_HeavenStairsOnLoad::
	goto_if_unset FLAG_AOL_HEAVEN_STAIRS, Common_EventScript_NopReturn
	call AoL_EventScript_HeavenStairsPlace
	return

@ Spear Pillar ON_RESUME after the war: a save made on the summit keeps the map as it looked (test 189's open door),
@ so the door is shut again here, or the stairway put back
AoL_EventScript_HeavenStairsOnResume::
	goto_if_set FLAG_AOL_HEAVEN_STAIRS, AoL_EventScript_HeavenStairsOnResumePlace
	setmetatile 21, 2, 0x20C, TRUE
	setmetatile 22, 2, 0x20D, TRUE
	setmetatile 23, 2, 0x20E, TRUE
	setmetatile 21, 3, 0x217, TRUE
	setmetatile 22, 3, 0x218, TRUE
	setmetatile 23, 3, 0x219, TRUE
	setmetatile 21, 4, 0x225, TRUE
	setmetatile 22, 4, 0x226, TRUE
	setmetatile 23, 4, 0x227, TRUE
	end
AoL_EventScript_HeavenStairsOnResumePlace:
	call AoL_EventScript_HeavenStairsPlace
	end

@ coord event on the altar (22,8)
SpearPillar_EventScript_Altar::
	goto_if_set FLAG_AOL_HEAVEN_STAIRS, SpearPillar_EventScript_AltarEnd
	goto_if_unset FLAG_AOL_WORLD_CHAMPION, SpearPillar_EventScript_AltarEnd
	checkitem ITEM_AZURE_FLUTE
	goto_if_eq VAR_RESULT, FALSE, SpearPillar_EventScript_AltarEnd
	specialvar VAR_RESULT, AoL_HasAllCatchableMons
	goto_if_eq VAR_RESULT, FALSE, SpearPillar_EventScript_AltarEnd
	lockall
	msgbox SpearPillar_Text_AltarPlay, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SpearPillar_EventScript_PlayAzureFlute
	releaseall
SpearPillar_EventScript_AltarEnd:
	end

@ the AZURE FLUTE used from the BAG on the summit (src/item_use.c)
SpearPillar_EventScript_AzureFluteFromBag::
	lockall
SpearPillar_EventScript_PlayAzureFlute:
	hidefollower 0
	sn_walkto LOCALID_PLAYER, 22, 8, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	msgbox SpearPillar_Text_PlayFlute, MSGBOX_DEFAULT
	closemessage
	@ the whole tune, the way CYRUS played it here
	playbgm MUS_AOL_AZURE_FLUTE, FALSE
	aol_fx_sparkles 22, 8, 8, -12, 1, 2, 12, AOL_AZURE_FLUTE_FRAMES, 5
	delay 60
	aol_fx_tint 2, 6, 60, 200, 40
	delay (AOL_AZURE_FLUTE_FRAMES - 60)
	@ the sky answers: the camera lifts to the cliff, the summit shakes, a column of light, and the stairs come down
	aol_campan 0, -3, 2
	delay 20
	playse SE_M_STRENGTH
	aol_fx_shake 2, 16, 3
	delay 50
	playse SE_M_MORNING_SUN
	aol_fx_beam 22, 4, 8, 16, 2, 50, 160
	aol_fx_tint 2, 8, 20, 60, 40
	delay 110
	aol_fx_sparkles 22, 2, 8, 0, 2, 1, 40, 240, 3
	call AoL_EventScript_HeavenStairsDescend
	setflag FLAG_AOL_HEAVEN_STAIRS
	aol_fx_wait
	delay 30
	msgbox SpearPillar_Text_StairsCame, MSGBOX_DEFAULT
	closemessage
	aol_campan 0, 3, 2
	fadedefaultbgm
	releaseall
	end

@ coord events on the bottom step (21-23,4): up into the light
SpearPillar_EventScript_ClimbHeavenStairs::
	goto_if_unset FLAG_AOL_HEAVEN_STAIRS, SpearPillar_EventScript_AltarEnd
	lockall
	hidefollower 0
	playse SE_M_MORNING_SUN
	applymovement LOCALID_PLAYER, SpearPillar_Movement_ClimbHeavenStairs
	delay 24
	fadescreenspeed FADE_TO_WHITE, 4
	waitmovement 0
	warpwhitefade MAP_HALL_OF_ORIGIN, 8, 30
	waitstate
	releaseall
	end

SpearPillar_Movement_ClimbHeavenStairs:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

SpearPillar_Text_AltarPlay:
	.string "The Azure Flute is trembling in\n"
	.string "your Bag…\p"
	.string "Play the Azure Flute?$"

SpearPillar_Text_PlayFlute:
	.string "{PLAYER} played the Azure Flute…$"

SpearPillar_Text_StairsCame:
	.string "A stairway of light came down\n"
	.string "from the heavens!$"

@ ---------------------------------------------------------------- the Hall of Origin: the top of the stair
@ coord events (7-9,13). Once per visit (VAR_TEMP_1): ARCEUS comes down to meet you.
HallOfOrigin_EventScript_Arrive::
	goto_if_ne VAR_TEMP_1, 0, HallOfOrigin_EventScript_ArriveEnd
	setvar VAR_TEMP_1, 1
	goto_if_set FLAG_SN_DONE_ARCEUS, HallOfOrigin_EventScript_ArriveEnd
	goto_if_unset FLAG_AOL_WORLD_CHAMPION, HallOfOrigin_EventScript_ArriveEnd
	specialvar VAR_RESULT, AoL_HasAllCatchableMons
	goto_if_eq VAR_RESULT, FALSE, HallOfOrigin_EventScript_ArriveEnd
	lockall
	hidefollower 0
	sn_walkto LOCALID_PLAYER, 8, 8, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	delay 40
	aol_fx_tint 2, 6, 40, 120, 40
	aol_fx_sparkles 8, 4, 8, 0, 2, 1, 64, 0, 3
	delay 80
	goto HallOfOrigin_EventScript_ArceusComesDown
HallOfOrigin_EventScript_ArriveEnd:
	end
