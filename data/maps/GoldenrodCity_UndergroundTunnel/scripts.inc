GoldenrodCity_UndergroundTunnel_MapScripts::
	.byte 0

GoldenrodCity_UndergroundTunnel_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_ISSAC, Johto_GoldenrodUnderground_Text_PokemaniacIssacSeen, Johto_GoldenrodUnderground_Text_PokemaniacIssacBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, GoldenrodCity_UndergroundTunnel_EventScript_Trainer1_Rematch
	msgbox Johto_GoldenrodUnderground_Text_PokemaniacIssacAfterBattle, MSGBOX_AUTOCLOSE
	end

GoldenrodCity_UndergroundTunnel_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_ISSAC, Johto_GoldenrodUnderground_Text_PokemaniacIssacSeen, Johto_GoldenrodUnderground_Text_PokemaniacIssacBeaten
	msgbox Johto_GoldenrodUnderground_Text_PokemaniacIssacAfterBattle, MSGBOX_AUTOCLOSE
	end

GoldenrodCity_UndergroundTunnel_EventScript_Clerk2::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart GoldenrodCity_UndergroundTunnel_EventScript_Clerk2_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
GoldenrodCity_UndergroundTunnel_EventScript_Clerk2_Items:
	.2byte ITEM_ENERGY_POWDER
	.2byte ITEM_ENERGY_ROOT
	.2byte ITEM_HEAL_POWDER
	.2byte ITEM_REVIVAL_HERB
	pokemartlistend

GoldenrodCity_UndergroundTunnel_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_TERU, Johto_GoldenrodUnderground_Text_SupernerdTeruSeen, Johto_GoldenrodUnderground_Text_SupernerdTeruBeaten, AoL_EventScript_TrainerGift_JOHTO_TERU
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, GoldenrodCity_UndergroundTunnel_EventScript_Trainer3_Rematch
	msgbox Johto_GoldenrodUnderground_Text_SupernerdTeruAfterBattle, MSGBOX_AUTOCLOSE
	end

GoldenrodCity_UndergroundTunnel_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_TERU, Johto_GoldenrodUnderground_Text_SupernerdTeruSeen, Johto_GoldenrodUnderground_Text_SupernerdTeruBeaten
	msgbox Johto_GoldenrodUnderground_Text_SupernerdTeruAfterBattle, MSGBOX_AUTOCLOSE
	end

GoldenrodCity_UndergroundTunnel_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_ERIC, Johto_GoldenrodUnderground_Text_SupernerdEricSeen, Johto_GoldenrodUnderground_Text_SupernerdEricBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, GoldenrodCity_UndergroundTunnel_EventScript_Trainer4_Rematch
	msgbox Johto_GoldenrodUnderground_Text_SupernerdEricAfterBattle, MSGBOX_AUTOCLOSE
	end

GoldenrodCity_UndergroundTunnel_EventScript_Trainer4_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_ERIC, Johto_GoldenrodUnderground_Text_SupernerdEricSeen, Johto_GoldenrodUnderground_Text_SupernerdEricBeaten
	msgbox Johto_GoldenrodUnderground_Text_SupernerdEricAfterBattle, MSGBOX_AUTOCLOSE
	end

GoldenrodCity_UndergroundTunnel_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_DONALD, Johto_GoldenrodUnderground_Text_PokemaniacDonaldSeen, Johto_GoldenrodUnderground_Text_PokemaniacDonaldBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, GoldenrodCity_UndergroundTunnel_EventScript_Trainer5_Rematch
	msgbox Johto_GoldenrodUnderground_Text_PokemaniacDonaldAfterBattle, MSGBOX_AUTOCLOSE
	end

GoldenrodCity_UndergroundTunnel_EventScript_Trainer5_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_DONALD, Johto_GoldenrodUnderground_Text_PokemaniacDonaldSeen, Johto_GoldenrodUnderground_Text_PokemaniacDonaldBeaten
	msgbox Johto_GoldenrodUnderground_Text_PokemaniacDonaldAfterBattle, MSGBOX_AUTOCLOSE
	end

Johto_GoldenrodUnderground_Text_PokemaniacIssacAfterBattle:
	.string "Your Pokémon will like you more if\n"
	.string "you give them haircuts.$"

Johto_GoldenrodUnderground_Text_PokemaniacIssacSeen:
	.string "My Pokémon just got a haircut!\p"
	.string "I'll show you how strong it is!$"

Johto_GoldenrodUnderground_Text_PokemaniacIssacBeaten:
	.string "Aiyeeee!$"

Johto_GoldenrodUnderground_Text_SupernerdTeruAfterBattle:
	.string "I know my Pokémon type alignments.\p"
	.string "But I only use one type of Pokémon.$"

Johto_GoldenrodUnderground_Text_SupernerdTeruSeen:
	.string "Do you consider type alignments in\n"
	.string "battle?\p"
	.string "If you know your type advantages,\n"
	.string "you'll do better in battle.$"

Johto_GoldenrodUnderground_Text_SupernerdTeruBeaten:
	.string "Ow, ow, ow!$"

Johto_GoldenrodUnderground_Text_SupernerdEricAfterBattle:
	.string "I guess I have to do things fair and\n"
	.string "square…$"

Johto_GoldenrodUnderground_Text_SupernerdEricSeen:
	.string "I got booted out of the Game Corner.\p"
	.string "I was trying to cheat using my\n"
	.string "Pokémon…$"

Johto_GoldenrodUnderground_Text_SupernerdEricBeaten:
	.string "…Grumble…$"

Johto_GoldenrodUnderground_Text_PokemaniacDonaldAfterBattle:
	.string "When I was walking near the Bike\n"
	.string "Shop last night, I felt like I was\l"
	.string "being watched from the rooftops...$"

Johto_GoldenrodUnderground_Text_PokemaniacDonaldSeen:
	.string "I think you have some rare Pokémon\n"
	.string "with you.\p"
	.string "Let me see them!$"

Johto_GoldenrodUnderground_Text_PokemaniacDonaldBeaten:
	.string "Gaah! I lost! That makes me mad!$"


@ Playtest fix (weekend playtest, test 188): HeartGold's Basement Key door. The door tile (12,10) had collision and
@ nothing opened it (the Meowth "Director" gives no key), so the warehouse, the real Director's Card Key, the Radio
@ Tower 3F shutter and everything after were unreachable. It now opens once the fake Director has been unmasked.
GoldenrodCity_UndergroundTunnel_EventScript_WarehouseDoor::
	lockall
	goto_if_unset FLAG_AOL_RADIO_FAKE_DIRECTOR, GoldenrodCity_UndergroundTunnel_EventScript_WarehouseDoorLocked
	playse SE_DOOR
	warp MAP_GOLDENROD_CITY_UNDERGROUND_SWITCHES, 1
	waitstate
	releaseall
	end
GoldenrodCity_UndergroundTunnel_EventScript_WarehouseDoorLocked::
	msgbox GoldenrodCity_UndergroundTunnel_Text_WarehouseDoorLocked, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
	end
GoldenrodCity_UndergroundTunnel_Text_WarehouseDoorLocked:
	.string "The door is locked…$"
