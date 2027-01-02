VioletCity_House1_MapScripts::
	.byte 0

VioletCity_House1_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_VioletCity_House1_Text_PokefanM, MSGBOX_DEFAULT
	release
	end

@ Chapter 4 notes: "No point in anyone in the games saying what level pokemon will obey you."
Johto_VioletCity_House1_Text_PokefanM:
	.string "A Pokémon you get in a trade\n"
	.string "grows quickly.$"

