PastoriaCity_House1_MapScripts::
	.byte 0

PastoriaCity_House1_Text_PtNpc1_0:
	.string "Everybody goes on foot in the Great\n"
	.string "Marsh. No roads and no rails.\p"
	.string "It prevents damage to the Great\n"
	.string "Marsh’s ecosystem.$"

PastoriaCity_House1_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox PastoriaCity_House1_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

PastoriaCity_House1_Text_PtNpc2_0:
	.string "Psyduck: Gwah?!$"

PastoriaCity_House1_EventScript_PtNpc2::
	lock
	faceplayer
	playmoncry SPECIES_PSYDUCK, CRY_MODE_NORMAL
	msgbox PastoriaCity_House1_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

PastoriaCity_House1_Text_PtNpc3_0:
	.string "They call it a Safari “Game,” but the\n"
	.string "walking is anything but!\p"
	.string "I was in the Great Marsh for a whole\n"
	.string "afternoon once.$"

PastoriaCity_House1_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox PastoriaCity_House1_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end
