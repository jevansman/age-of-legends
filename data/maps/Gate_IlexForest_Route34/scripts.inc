Gate_IlexForest_Route34_MapScripts::
	.byte 0

Gate_IlexForest_Route34_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_Route34IlexForestGate_Text_Lass, MSGBOX_DEFAULT
	release
	end

Johto_Route34IlexForestGate_Text_Lass:
	.string "Did you see the shrine honoring\n"
	.string "the protector?\p"
	.string "It watches over the Forest from\n"
	.string "across time.\p"
	.string "I think that it must be a\n"
	.string "Grass-type Pokémon.$"

