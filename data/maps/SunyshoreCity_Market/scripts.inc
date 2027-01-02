SunyshoreCity_Market_MapScripts::
	.byte 0

SunyshoreCity_Market_Text_PtNpc1:
	.string "Oh! That Effort Ribbon looks good on\n"
	.string "your Pokémon!$"

SunyshoreCity_Market_EventScript_PtNpc1::
	msgbox SunyshoreCity_Market_Text_PtNpc1, MSGBOX_NPC
	end

SunyshoreCity_Market_Text_PtNpc2:
	.string "Best stall in town, that one. I should\n"
	.string "know. It's my brother's!$"

SunyshoreCity_Market_EventScript_PtNpc2::
	msgbox SunyshoreCity_Market_Text_PtNpc2, MSGBOX_NPC
	end

SunyshoreCity_Market_Text_PtNpc3_0:
	.string "Sunyshore Market is where every ship\n"
	.string "stocks up before the next long trip.$"

SunyshoreCity_Market_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox SunyshoreCity_Market_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_Market_Text_PtNpc4:
	.string "Ah, please, allow me a little of your\n"
	.string "time, if you will.\p"
	.string "...Oh, but no, no, no! I have sold\n"
	.string "everything already. Such is success!$"

SunyshoreCity_Market_EventScript_PtNpc4::
	msgbox SunyshoreCity_Market_Text_PtNpc4, MSGBOX_NPC
	end

SunyshoreCity_Market_Text_PtNpc5_0:
	.string "I come to this market every day, and I\n"
	.string "never buy a thing.\p"
	.string "I just like it here!$"

SunyshoreCity_Market_EventScript_PtNpc5::
	lock
	faceplayer
	msgbox SunyshoreCity_Market_Text_PtNpc5_0, MSGBOX_DEFAULT
	release
	end
