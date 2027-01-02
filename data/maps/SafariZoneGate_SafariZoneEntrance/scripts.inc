SafariZoneGate_SafariZoneEntrance_MapScripts::
	.byte 0

SafariZoneGate_SafariZoneEntrance_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_SafariZoneGate_SafariZoneEntrance_Text_Baoba, MSGBOX_DEFAULT
	release
	end

SafariZoneGate_SafariZoneEntrance_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_Route121_SafariZoneGate_SafariZoneEntrance_Text_WelcomeToSafariZone, MSGBOX_DEFAULT
	release
	end

SafariZoneGate_SafariZoneEntrance_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_SafariZoneGate_SafariZoneEntrance_Text_Boy, MSGBOX_DEFAULT
	release
	end

SafariZoneGate_SafariZoneEntrance_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_BerryBlender_Text_WhatKindOfPokeblockWillIGet, MSGBOX_DEFAULT
	release
	end

SafariZoneGate_SafariZoneEntrance_EventScript_Chat5::
	lock
	faceplayer
	msgbox Johto_BerryBlender_Text_LetsGetBlendingAlready, MSGBOX_DEFAULT
	release
	end

SafariZoneGate_SafariZoneEntrance_EventScript_Chat6::
	lock
	faceplayer
	msgbox Johto_BerryBlender_Text_LookGoodAtBlendingJoinUs, MSGBOX_DEFAULT
	release
	end

SafariZoneGate_SafariZoneEntrance_EventScript_Chat7::
	lock
	faceplayer
	msgbox Johto_BerryBlender_Text_SetNewBlenderRecord, MSGBOX_DEFAULT
	release
	end

SafariZoneGate_SafariZoneEntrance_EventScript_Chat8::
	lock
	faceplayer
	msgbox Johto_BerryBlender_Text_MakeDeliciousPokeblocks, MSGBOX_DEFAULT
	release
	end

Johto_SafariZoneGate_SafariZoneEntrance_Text_Baoba:
	.string "Hi {PLAYER}!\p"
	.string "How are you enjoying the Safari\n"
	.string "Zone?$"

Johto_Route121_SafariZoneGate_SafariZoneEntrance_Text_WelcomeToSafariZone:
	.string "Welcome to the Safari Zone!\p"
	.string "Here, you may witness many kinds of\n"
	.string "Pokémon rarely seen in Johto.\p"
	.string "And, you'll see them in their wild,\n"
	.string "untamed state in natural habitats.\p"
	.string "What's more, we've thrown open the\n"
	.string "gates to Pokémon Trainers.\p"
	.string "You're encouraged to catch Pokémon\n"
	.string "for keeps!\p"
	.string "Come in and enjoy the Safari Zone!$"

Johto_SafariZoneGate_SafariZoneEntrance_Text_Boy:
	.string "I heard the new zone they\n"
	.string "are working on has dragons!$"

Johto_BerryBlender_Text_WhatKindOfPokeblockWillIGet:
	.string "I wonder what I'll catch today?\n"
	.string "This is so exciting!$"

Johto_BerryBlender_Text_LetsGetBlendingAlready:
	.string "Come on, let's go in already!$"

Johto_BerryBlender_Text_LookGoodAtBlendingJoinUs:
	.string "Oh, dear!\n"
	.string "You look as if you're good at this.\p"
	.string "Throw Bait and they'll stick around.\n"
	.string "Throw a Rock and you'd better be quick!$"

Johto_BerryBlender_Text_SetNewBlenderRecord:
	.string "Okay! Today's going to be the day that\n"
	.string "I use every last Safari Ball!$"

Johto_BerryBlender_Text_MakeDeliciousPokeblocks:
	.string "I'm saving my Bait for something\n"
	.string "really rare.$"

