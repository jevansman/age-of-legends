@ Four Regions: Johto's Headbutt trees (from Pokemon Heart & Soul). Like the HMs,
@ no Pokemon has to know the move: your lead Pokemon gives the tree a headbutt,
@ and whatever lives in it (the map's Rock Smash table, as in HnS) may drop out.
FourRegions_EventScript_HeadbuttTree::
	lockall
	msgbox FourRegions_Text_HeadbuttAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FourRegions_EventScript_HeadbuttEnd
	specialvar VAR_RESULT, FourRegions_GetLeadMonSlot
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	msgbox FourRegions_Text_MonUsedHeadbutt, MSGBOX_DEFAULT
	closemessage
	playse SE_M_HEADBUTT
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 4
	setvar VAR_0x8007, 2
	special ShakeCamera
	waitstate
	special RockSmashWildEncounter
	goto_if_eq VAR_RESULT, FALSE, FourRegions_EventScript_HeadbuttNothing
	waitstate
	releaseall
	end

FourRegions_EventScript_HeadbuttNothing:
	msgbox FourRegions_Text_HeadbuttNothing, MSGBOX_DEFAULT
FourRegions_EventScript_HeadbuttEnd:
	releaseall
	end

FourRegions_Text_HeadbuttAsk:
	.string "A Pokémon could be living in this\n"
	.string "tree. Give it a Headbutt?$"

FourRegions_Text_MonUsedHeadbutt:
	.string "{STR_VAR_1}, headbutt the tree!$"

FourRegions_Text_HeadbuttNothing:
	.string "Nope. Nothing...$"
