EcruteakCity_SageOffice1_MapScripts::
	.byte 0

EcruteakCity_SageOffice1_EventScript_Chat1::
	lock
	faceplayer
	goto_if_unset FLAG_AOL_SPROUT_DONE, EcruteakCity_SageOffice1_EventScript_Sage
	goto_if_unset FLAG_AOL_GOLD_BELL_CALLED, AoL_EventScript_SageLetter
EcruteakCity_SageOffice1_EventScript_Sage:
	msgbox Johto_EcruteakTinTowerEntrance_Text_WanderingSage, MSGBOX_DEFAULT
	release
	end

EcruteakCity_SageOffice1_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_EcruteakTinTowerEntrance_Text_Gramps, MSGBOX_DEFAULT
	release
	end

EcruteakCity_SageOffice1_EventScript_Sign3::
	msgbox Johto_EcruteakCity_SageOffice1_Text_Sign, MSGBOX_SIGN
	end

Johto_EcruteakTinTowerEntrance_Text_WanderingSage:
	.string "The Bell Tower ahead is a nine-\n"
	.string "tier tower of divine beauty.\p"
	.string "It soothes the soul of all who\n"
	.string "see it.$"

Johto_EcruteakTinTowerEntrance_Text_Gramps:
	.string "Two towers… Two Pokémon…\p"
	.string "But when one burned down, both\n"
	.string "Pokémon flew away, never to return.$"

Johto_EcruteakCity_SageOffice1_Text_Sign:
	.string "The bell of tin rings clearly for\n"
	.string "those under the tower's wing.$"

