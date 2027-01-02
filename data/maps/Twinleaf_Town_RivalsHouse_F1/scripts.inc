Twinleaf_Town_RivalsHouse_F1_MapScripts::
	.byte 0

Twinleaf_Town_RivalsHouse_F1_EventScript_PtNpc1::
	lock
	faceplayer
	goto_if_lt VAR_SINNOH_STORY, 2, Twinleaf_Town_RivalsHouse_F1_EventScript_PtNpc1_S0
	goto_if_lt VAR_SINNOH_STORY, 4, Twinleaf_Town_RivalsHouse_F1_EventScript_PtNpc1_S1
	goto_if_unset FLAG_BADGE01_GET, Twinleaf_Town_RivalsHouse_F1_EventScript_PtNpc1_S2
	msgbox Twinleaf_Town_RivalsHouse_F1_Text_SNTookOff, MSGBOX_DEFAULT
	release
	end
Twinleaf_Town_RivalsHouse_F1_EventScript_PtNpc1_S0:
	msgbox Twinleaf_Town_RivalsHouse_F1_Text_SNLooking, MSGBOX_DEFAULT
	release
	end
Twinleaf_Town_RivalsHouse_F1_EventScript_PtNpc1_S1:
	msgbox Twinleaf_Town_RivalsHouse_F1_Text_SNRocketed, MSGBOX_DEFAULT
	release
	end
Twinleaf_Town_RivalsHouse_F1_EventScript_PtNpc1_S2:
	msgbox Twinleaf_Town_RivalsHouse_F1_Text_SNFriends, MSGBOX_DEFAULT
	release
	end

Twinleaf_Town_RivalsHouse_F1_Text_SNLooking:
	.string "Barry’s mom: Oh, hi, {PLAYER}.\p"
	.string "Are you looking for Barry?\p"
	.string "He was gone for a second, but then he\n"
	.string "came running right back home.\p"
	.string "He just can’t sit still, that boy. I\n"
	.string "wonder who he takes after?$"

Twinleaf_Town_RivalsHouse_F1_Text_SNRocketed:
	.string "Barry’s mom: That kid rocketed off\n"
	.string "again like usual.\p"
	.string "I’d guess he would be out on Route 201\n"
	.string "by now?\p"
	.string "He just can’t sit still, that boy. I\n"
	.string "wonder who he takes after?$"

Twinleaf_Town_RivalsHouse_F1_Text_SNFriends:
	.string "Barry’s mom: Oh, a visitor! You have\n"
	.string "Pokémon with you, just like my Barry.$"

Twinleaf_Town_RivalsHouse_F1_Text_SNTookOff:
	.string "Barry’s mom: My Barry took\n"
	.string "off like a rocket as usual.\p"
	.string "He was shouting something about\n"
	.string "becoming the greatest Trainer ever...\p"
	.string "He just can’t sit still, that boy. I\n"
	.string "wonder who he takes after?$"

