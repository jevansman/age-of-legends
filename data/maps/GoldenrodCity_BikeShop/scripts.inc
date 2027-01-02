GoldenrodCity_BikeShop_MapScripts::
	.byte 0

GoldenrodCity_BikeShop_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_GoldenrodCity_BikeShop_Text_Clerk2, MSGBOX_DEFAULT
	release
	end

Johto_GoldenrodCity_BikeShop_Text_Clerk2:
	.string "Riding the Bike is as simple as\n"
	.string "pressing a button if you\l"
	.string "Register it from the Bag.\p"
	.string "If you need to go faster,\n"
	.string "you first need to come to a stop!\p"
	.string "That might seem like strange\n"
	.string "advice, but you can only change\l"
	.string "gears on the Bike while stopped.\p"
	.string "Press your R button when stopped\n"
	.string "and the next time you pedal,\l"
	.string "you will reach greater speeds!$"

