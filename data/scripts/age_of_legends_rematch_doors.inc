@ Age of Legends test 153: "remember dawns and mays rematches are in the contest halls, when you try to
@ enter they come out the doors and push you back and you choose if you want to battle them."
@ Lilycove: once Wallace is beaten (test 152: "hoen gym leaders, may, the elite 4 and champion to be rematchable after
@ defeating wallace"), holding Up into the Contest Hall door runs this instead of the door warp (AoL_DoorInterceptScript in
@ src/aol_rematch.c). Before that the lobby opens as normal. May's team is her rematch pool
@ (TRAINER_JOHTO_AOL_H_MAY_REMATCH, at the rematch level). Dawn's door is in age_of_legends_ch4_scenes.inc.

AoL_EventScript_MayDoor::
	lockall
	playse SE_DOOR
	opendoor 23, 33
	waitdooranim
	clearflag FLAG_AOL_HIDE_RM_MAY_DOOR
	addobject LOCALID_AOL_DOOR_MAY
	applymovement LOCALID_AOL_DOOR_MAY, AoL_Movement_DoorNpcOut
	applymovement OBJ_EVENT_ID_PLAYER, AoL_Movement_DoorPushedBack
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_AOL_DOOR_MAY, Common_Movement_ExclamationMark
	waitmovement 0
	closedoor 23, 33
	waitdooranim
	msgbox AoL_Text_MayDoorAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AoL_EventScript_MayDoorNo
	msgbox AoL_Text_MayDoorGo, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_JOHTO_AOL_H_MAY_REMATCH, AoL_Text_MayDoorDefeat
	msgbox AoL_Text_MayDoorAfter, MSGBOX_DEFAULT
	goto AoL_EventScript_MayDoorBackIn
AoL_EventScript_MayDoorNo:
	msgbox AoL_Text_MayDoorNo, MSGBOX_DEFAULT
AoL_EventScript_MayDoorBackIn:
	closemessage
	applymovement LOCALID_AOL_DOOR_MAY, Common_Movement_FaceUp
	waitmovement 0
	opendoor 23, 33
	waitdooranim
	applymovement LOCALID_AOL_DOOR_MAY, AoL_Movement_DoorNpcIn
	waitmovement 0
	removeobject LOCALID_AOL_DOOR_MAY
	setflag FLAG_AOL_HIDE_RM_MAY_DOOR
	closedoor 23, 33
	waitdooranim
	releaseall
	end

AoL_Text_MayDoorAsk:
	.string "May: Whoa! {PLAYER}! Hoenn's new\n"
	.string "Champion!\p"
	.string "Sorry, the Contest is for registered\n"
	.string "Coordinators only.\p"
	.string "But I've got a little while before my\n"
	.string "turn on stage. Want to battle?$"

AoL_Text_MayDoorGo:
	.string "May: Great! Let's make this one\n"
	.string "beautiful!$"

AoL_Text_MayDoorDefeat:
	.string "May: Wow... I still can't beat you!$"

AoL_Text_MayDoorAfter:
	.string "May: That was so much fun!\p"
	.string "I'm here between Contests. Come back\n"
	.string "for a rematch whenever you like!$"

AoL_Text_MayDoorNo:
	.string "May: Okay! I'm here whenever you're\n"
	.string "ready.$"
