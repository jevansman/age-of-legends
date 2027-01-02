EternaCity_CycleShop_MapScripts::
	.byte 0

EternaCity_CycleShop_EventScript_Clerk::
	goto_if_set FLAG_HIDE_ETERNA_GALACTIC, EternaCity_CycleShop_EventScript_ClerkAfter
	msgbox EternaCity_CycleShop_Text_Clerk, MSGBOX_NPC
	end

EternaCity_CycleShop_EventScript_ClerkAfter::
	msgbox EternaCity_CycleShop_Text_ClerkAfter, MSGBOX_NPC
	end

EternaCity_CycleShop_Text_ClerkAfter:
	.string "Welcome to Rad Rickshaw! Our bikes\n"
	.string "are the best in Sinnoh!$"

EternaCity_CycleShop_Text_Clerk:
	.string "Welcome to Rad Rickshaw! Our bikes\n"
	.string "are the best in Sinnoh!$"

EternaCity_CycleShop_EventScript_PtNpc1::
	msgbox EternaCity_CycleShop_Text_PtNpc1, MSGBOX_NPC
	end

EternaCity_CycleShop_Text_PtNpc1:
	.string "I'm saving up for the newest model.\n"
	.string "Fourth gear is SO fast!$"

EternaCity_CycleShop_EventScript_Owner::
	lock
	faceplayer
	@ Age of Legends test 114: no bike from him (you brought yours from KANTO)
	msgbox EternaCity_CycleShop_Text_AoLOwner, MSGBOX_DEFAULT
	release
	end

EternaCity_CycleShop_EventScript_Clefairy::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CLEFAIRY, CRY_MODE_NORMAL
	msgbox EternaCity_CycleShop_Text_Clefairy, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EternaCity_CycleShop_Text_Clefairy:
	.string "Clefairy: Pip piih!$"

EternaCity_CycleShop_Text_AoLOwner:
	.string "Oh, that's a Kanto bike you've got!\n"
	.string "Nice and sturdy.\p"
	.string "Take it up Cycling Road on Route 206.\n"
	.string "It's one long downhill. You'll love it!$"
