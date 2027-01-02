AzaleaTown_MapScripts::
	.byte 0

AzaleaTown_EventScript_Chat1::
	goto_if_ge VAR_AOL_SILVER, 2, AoL_EventScript_AzaleaSlowpokeBack  @ test 225
	lock
	faceplayer
	msgbox Johto_AzaleaTown_Text_GrampsBefore, MSGBOX_DEFAULT
	release
	end

AzaleaTown_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_AzaleaTown_Text_Youngster, MSGBOX_DEFAULT
	release
	end

AzaleaTown_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_AzaleaTown_Text_Teacher, MSGBOX_DEFAULT
	release
	end

AzaleaTown_EventScript_Sign4::
	msgbox Johto_AzaleaTown_Text_GymSign, MSGBOX_SIGN
	end

AzaleaTown_EventScript_Sign5::
	msgbox Johto_AzaleaTown_Text_KurtsHouseSign, MSGBOX_SIGN
	end

AzaleaTown_EventScript_Sign6::
	msgbox Johto_AzaleaTown_Text_IlexForestSign, MSGBOX_SIGN
	end

AzaleaTown_EventScript_Sign7::
	msgbox Johto_AzaleaTown_Text_CharcoalKilnSign, MSGBOX_SIGN
	end

AzaleaTown_EventScript_Sign8::
	msgbox Johto_AzaleaTown_Text_SlowpokeWellSign, MSGBOX_SIGN
	end

AzaleaTown_EventScript_Sign9::
	msgbox Johto_AzaleaTown_Text_Sign, MSGBOX_SIGN
	end

Johto_AzaleaTown_Text_GrampsBefore:
	.string "The Slowpoke have disappeared from\n"
	.string "town…\p"
	.string "Team Rocket is down that Well looking\n"
	.string "for something.$"

Johto_AzaleaTown_Text_Youngster:
	.string "Cut through Azalea and you'll be\n"
	.string "in Ilex Forest.\p"
	.string "But these skinny trees make it\n"
	.string "impossible to get through.\p"
	.string "The Charcoal Man's Pokémon\n"
	.string "can Cut down trees.$"

Johto_AzaleaTown_Text_Teacher:
	.string "Did you come to see Kurt?\p"
	.string "He can move your Pokémon into a fancier\n"
	.string "Ball. A lot of people come here just for\l"
	.string "that.$"

Johto_AzaleaTown_Text_GymSign:
	.string "Azalea Town\n"
	.string "Pokémon Gym\p"
	.string "Leader: Bugsy\p"
	.string "The Walking Bug Pokémon\n"
	.string "Encyclopedia$"

Johto_AzaleaTown_Text_KurtsHouseSign:
	.string "Kurt's House$"

Johto_AzaleaTown_Text_IlexForestSign:
	.string "Ilex Forest\p"
	.string "Enter through the gate.$"

Johto_AzaleaTown_Text_CharcoalKilnSign:
	.string "Charcoal Kiln$"

Johto_AzaleaTown_Text_SlowpokeWellSign:
	.string "Slowpoke Well\p"
	.string "Also known as the Rainmaker Well.\p"
	.string "Locals believe that a Slowpoke's\n"
	.string "yawn summons rain.\p"
	.string "Records show that a Slowpoke's\n"
	.string "yawn ended a drought 400 years ago.$"

Johto_AzaleaTown_Text_Sign:
	.string "Azalea Town\n"
	.string "Where People and Pokémon Live in\l"
	.string "Happy Harmony.$"

