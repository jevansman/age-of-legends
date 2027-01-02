VioletCity_House2_MapScripts::
	.byte 0

VioletCity_House2_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_VioletCity_NicknameHouse_Text_Teacher, MSGBOX_DEFAULT
	release
	end

VioletCity_House2_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_VioletCity_NicknameHouse_Text_Lass, MSGBOX_DEFAULT
	release
	end

Johto_VioletCity_NicknameHouse_Text_Teacher:
	.string "She uses the names of her\n"
	.string "favorite things to eat.\p"
	.string "For the nicknames she gives to\n"
	.string "her Pokémon, I mean.$"

Johto_VioletCity_NicknameHouse_Text_Lass:
	.string "I call my Pidgey Strawberry!$"

