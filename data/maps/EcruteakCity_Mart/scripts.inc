EcruteakCity_Mart_MapScripts::
	.byte 0

EcruteakCity_Mart_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_EcruteakMart_Text_Granny, MSGBOX_DEFAULT
	release
	end

EcruteakCity_Mart_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_EcruteakMart_Text_SuperNerd, MSGBOX_DEFAULT
	release
	end

Johto_EcruteakMart_Text_Granny:
	.string "If you use Revive, a Pokémon that's\n"
	.string "fainted will wake right up.$"

Johto_EcruteakMart_Text_SuperNerd:
	.string "My Eevee evolved into an Espeon.\p"
	.string "But my friend's Eevee turned into\n"
	.string "an Umbreon.\p"
	.string "I wonder why? We both were raising\n"
	.string "our Eevee in the same way…$"

