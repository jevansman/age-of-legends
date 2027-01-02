SafariZoneGate_MapScripts::
	.byte 0

SafariZoneGate_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_SafariZone_Text_SilentNPC, MSGBOX_DEFAULT
	release
	end

SafariZoneGate_EventScript_Clerk2::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart SafariZoneGate_EventScript_Clerk2_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
SafariZoneGate_EventScript_Clerk2_Items:
	.2byte ITEM_TM_BUG_BITE
	.2byte ITEM_TM_BULLDOZE
	.2byte ITEM_SEA_INCENSE
	.2byte ITEM_LAX_INCENSE
	pokemartlistend

SafariZoneGate_EventScript_Clerk3::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart SafariZoneGate_EventScript_Clerk3_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
SafariZoneGate_EventScript_Clerk3_Items:
	.2byte ITEM_PROTEIN
	.2byte ITEM_IRON
	.2byte ITEM_CARBOS
	.2byte ITEM_ZINC
	.2byte ITEM_CALCIUM
	.2byte ITEM_HP_UP
	pokemartlistend

SafariZoneGate_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_SafariZone_Text_SlowpokeFan, MSGBOX_DEFAULT
	release
	end

SafariZoneGate_EventScript_Chat5::
	lock
	faceplayer
	msgbox Johto_SafariZone_Text_ForeignFeeling, MSGBOX_DEFAULT
	release
	end

SafariZoneGate_EventScript_Chat6::
	lock
	faceplayer
	msgbox Johto_SafariZone_Text_FirstCatch, MSGBOX_DEFAULT
	release
	end

SafariZoneGate_EventScript_Chat7::
	lock
	faceplayer
	msgbox Johto_SafariZone_Text_JigglypuffTrainer, MSGBOX_DEFAULT
	release
	end

Johto_SafariZone_Text_SilentNPC:
	.string "..................\p"
	.string "(I am not a talker.)$"

Johto_SafariZone_Text_SlowpokeFan:
	.string "There are many Pokémon to choose from,\n"
	.string "but nothing beats the cuteness of\l"
	.string "Slowpoke.\p"
	.string "People often say that I look like one!$"

Johto_SafariZone_Text_ForeignFeeling:
	.string "Safari Zone...\n"
	.string "It makes me feel like I am in a\l"
	.string "foreign country.\p"
	.string "It brings up a strange feeling.$"

Johto_SafariZone_Text_FirstCatch:
	.string "I have always wanted to catch my first\n"
	.string "Pokémon at the Safari Zone.$"

Johto_SafariZone_Text_JigglypuffTrainer:
	.string "This Safari Zone is great!\n"
	.string "I just kept going after Pokémon!\p"
	.string "That made my Jigglypuff upset though.$"

