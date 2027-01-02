TwinleafTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TwinleafTown_OnTransitionSN
	.byte 0

TwinleafTown_EventScript_BlockNorth::
	lockall
	applymovement LOCALID_TWINLEAF_GUITARIST, TwinleafTown_Movement_SNGuitaristNotice
	waitmovement 0
	getplayerxy VAR_0x8008, VAR_0x8009
	subvar VAR_0x8009, 1
	sn_walkto_vars LOCALID_TWINLEAF_GUITARIST, SN_SPEED_FAST, DIR_SOUTH
	waitmovement 0
	applymovement LOCALID_PLAYER, TwinleafTown_Movement_SNPlayerPushedBack
	applymovement LOCALID_TWINLEAF_GUITARIST, Common_Movement_WalkDown
	waitmovement 0
	msgbox TwinleafTown_Text_PtNpc3, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_TWINLEAF_GUITARIST, 8, 4, SN_SPEED_NORMAL, DIR_SOUTH
	waitmovement 0
	releaseall
	end


TwinleafTown_EventScript_PtNpc1::
	msgbox TwinleafTown_Text_PtNpc1, MSGBOX_NPC
	end

TwinleafTown_Text_PtNpc1:
	.string "It's true that wild Pokémon do attack\n"
	.string "people sometimes...\p"
	.string "But, Pokémon also open their hearts\n"
	.string "to you, so you can become friends.$"

TwinleafTown_EventScript_PtNpc2::
	msgbox TwinleafTown_Text_PtNpc2, MSGBOX_NPC
	end

TwinleafTown_Text_PtNpc2:
	.string "Technology just blows me away!\p"
	.string "I mean, now you can play with people\n"
	.string "around the world...wirelessly!$"

TwinleafTown_EventScript_PtNpc3::
	msgbox TwinleafTown_Text_PtNpc3, MSGBOX_NPC
	end

TwinleafTown_Text_PtNpc3:
	.string "Hiya! You look like a Trainer.\p"
	.string "So is Barry, from over there. He ran\n"
	.string "out of town so fast, he nearly knocked\l"
	.string "me over!$"

TwinleafTown_EventScript_Sign1::
	msgbox TwinleafTown_Text_Sign1, MSGBOX_SIGN
	end

TwinleafTown_Text_Sign1:
	.string "Twinleaf Town\p"
	.string "Fresh and free!$"

TwinleafTown_EventScript_SNMailboxPlayer::
	msgbox TwinleafTown_Text_SNMailboxPlayer, MSGBOX_SIGN
	end

TwinleafTown_EventScript_SNMailboxRival::
	msgbox TwinleafTown_Text_SNMailboxRival, MSGBOX_SIGN
	end

TwinleafTown_Text_SNMailboxPlayer:
	.string "Lucas’ House$"

TwinleafTown_Text_SNMailboxRival:
	.string "Barry’s House$"

TwinleafTown_OnTransitionSN:
	call TwinleafTown_EventScript_SNVis_TWINLEAF_BARRY
	end

TwinleafTown_EventScript_SNVis_TWINLEAF_BARRY:
	setflag FLAG_SN_HIDE_TWINLEAF_BARRY
	goto TwinleafTown_EventScript_SNVis_TWINLEAF_BARRY_End
TwinleafTown_EventScript_SNVis_TWINLEAF_BARRY_End:
	return







TwinleafTown_Movement_SNGuitaristNotice:
	walk_in_place_fast_up
	emote_exclamation_mark
	delay_8
	delay_4
	step_end

TwinleafTown_Movement_SNPlayerPushedBack:
	lock_facing_direction
	walk_down
	unlock_facing_direction
	walk_in_place_fast_up
	step_end

