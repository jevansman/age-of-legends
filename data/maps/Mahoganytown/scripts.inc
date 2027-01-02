Mahoganytown_MapScripts::
	.byte 0

Mahoganytown_EventScript_Chat1::
	goto_if_set FLAG_AOL_MAHOGANY_DONE, AoL_EventScript_MahoganyLakeCalm  @ test 225
	lock
	faceplayer
	msgbox Johto_MahoganyTown_Text_Gramps, MSGBOX_DEFAULT
	release
	end

Mahoganytown_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_MahoganyTown_Text_Lass, MSGBOX_DEFAULT
	release
	end

Mahoganytown_EventScript_Sign3::
	msgbox Johto_MahoganyTown_Text_Sign, MSGBOX_SIGN
	end

Mahoganytown_EventScript_Sign4::
	msgbox Johto_MahoganyTown_Text_RagecandybarSign, MSGBOX_SIGN
	end

Mahoganytown_EventScript_Sign5::
	msgbox Johto_MahoganyTown_Text_GymSign, MSGBOX_SIGN
	end

Johto_MahoganyTown_Text_Gramps:
	.string "Are you off to see the Gyarados\n"
	.string "rampage at the Lake?$"

Johto_MahoganyTown_Text_Lass:
	.string "Visit Grandma's shop. She sells\n"
	.string "stuff that nobody else has.$"

Johto_MahoganyTown_Text_Sign:
	.string "Mahogany Town\p"
	.string "Welcome to the Home of the Ninja$"

Johto_MahoganyTown_Text_RagecandybarSign:
	.string "While visiting Mahogany Town, try\n"
	.string "a Rage Candy Bar!$"

Johto_MahoganyTown_Text_GymSign:
	.string "Mahogany Town Pokémon Gym\p"
	.string "Leader: Pryce\p"
	.string "The Teacher of Winter's Harshness$"

