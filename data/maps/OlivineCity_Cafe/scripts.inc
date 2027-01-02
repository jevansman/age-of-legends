OlivineCity_Cafe_MapScripts::
	.byte 0

OlivineCity_Cafe_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_OlivineCity_Text_CafeFishingGuru, MSGBOX_DEFAULT
	release
	end

OlivineCity_Cafe_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_OlivineCity_Text_CafeSailor, MSGBOX_DEFAULT
	release
	end

Johto_OlivineCity_Text_CafeFishingGuru:
	.string "Olivine Café's menu is packed\n"
	.string "with hearty fare for beefy\l"
	.string "sailors like me!$"

Johto_OlivineCity_Text_CafeSailor:
	.string "Whenever I roll into this town,\n"
	.string "I always visit the Olivine Café.\p"
	.string "Everything on the menu makes me\n"
	.string "feel stronger. I can't stop eating!$"

