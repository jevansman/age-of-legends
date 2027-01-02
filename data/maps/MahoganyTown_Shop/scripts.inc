MahoganyTown_Shop_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AoL_EventScript_MahoganyShopState
	.byte 0

MahoganyTown_Shop_EventScript_Clerk1::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart MahoganyTown_Shop_EventScript_Clerk1_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
MahoganyTown_Shop_EventScript_Clerk1_Items:
	.2byte ITEM_METAL_COAT
	.2byte ITEM_DRAGON_SCALE
	.2byte ITEM_KINGS_ROCK
	.2byte ITEM_UP_GRADE
	.2byte ITEM_SPELL_TAG
	.2byte ITEM_NEVER_MELT_ICE
	pokemartlistend


@ Playtest fix (weekend playtest, test 188): the hideout stairs behind the counter (8,4) are a plain floor
@ metatile with collision, so you could never step onto the warp, and the Mahogany hideout, Radio Tower,
@ Embedded Tower and Clair were all out of reach. The tile is walkable now and stepping on it takes the stairs.
MahoganyTown_Shop_EventScript_HideoutStairs::
	lockall
	goto_if_set FLAG_AOL_MAHOGANY_DONE, MahoganyTown_Shop_EventScript_HideoutStairsGo
	goto_if_unset FLAG_AOL_MAHOGANY_TIP, AoL_EventScript_ShopStairsShut   @ test 225: GOLD at the LAKE OF RAGE first
MahoganyTown_Shop_EventScript_HideoutStairsGo:
	playse SE_EXIT
	warp MAP_ROCKET_HIDEOUT_B1F_JOHTO, 0
	waitstate
	releaseall
	end
