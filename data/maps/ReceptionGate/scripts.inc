ReceptionGate_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ReceptionGate_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ReceptionGate_OnFrame
	.byte 0

@ Age of Legends: coming in from Route 22 (the east mat) is crossing into Johto.
ReceptionGate_OnTransition:
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 20, ReceptionGate_OnTransitionEnd
	goto_if_ne VAR_0x8005, 9, ReceptionGate_OnTransitionEnd
	setvar VAR_TEMP_1, 1
ReceptionGate_OnTransitionEnd:
	end

ReceptionGate_OnFrame:
	map_script_2 VAR_TEMP_1, 1, AoL_EventScript_GateFromKanto
	.2byte 0

ReceptionGate_EventScript_BorderOfficer::
	lock
	faceplayer
	msgbox AoL_Text_GateOfficerChat, MSGBOX_DEFAULT
	release
	end

ReceptionGate_EventScript_Chat1::
	lock
	faceplayer
	@ Age of Legends test 137 (K14): someone arriving from Kanto hasn't got Johto's Badges yet
	goto_if_unset FLAG_JOHTO_BADGE08_GET, ReceptionGate_EventScript_Chat1Early
	msgbox Johto_VictoryRoadGate_Text_EightBadges, MSGBOX_DEFAULT
	release
	end

ReceptionGate_EventScript_Chat1Early::
	msgbox AoL_Text_ReceptionGateHeadingIntoJohto, MSGBOX_DEFAULT
	release
	end

AoL_Text_ReceptionGateHeadingIntoJohto:
	.string "Heading into Johto?\n"
	.string "Show your Passport at the south door.$"

Johto_VictoryRoadGate_Text_EightBadges:
	.string "Oh! The eight Badges of Johto!\p"
	.string "Please, go right on through!$"

