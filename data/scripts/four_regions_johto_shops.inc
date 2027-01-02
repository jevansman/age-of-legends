@ Four Regions: Johto Poke Mart clerk. Heart & Soul stocked its Marts from a list
@ that grows with your badges (src/shop.c "pokemart 0"); this does the same with
@ the badges of the region you're in.
FourRegions_EventScript_JohtoMartClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	specialvar VAR_RESULT, FourRegions_GetRegionBadgeCount
	switch VAR_RESULT
	case 0, FourRegions_EventScript_JohtoMart0
	case 1, FourRegions_EventScript_JohtoMart1
	case 2, FourRegions_EventScript_JohtoMart2
	case 3, FourRegions_EventScript_JohtoMart3
	case 4, FourRegions_EventScript_JohtoMart4
	case 5, FourRegions_EventScript_JohtoMart5
	case 6, FourRegions_EventScript_JohtoMart6
	case 7, FourRegions_EventScript_JohtoMart7
	case 8, FourRegions_EventScript_JohtoMart8
	goto FourRegions_EventScript_JohtoMart8

FourRegions_EventScript_JohtoMart0:
	pokemart FourRegions_JohtoMart_Items0
	goto FourRegions_EventScript_JohtoMartEnd

FourRegions_EventScript_JohtoMart1:
	pokemart FourRegions_JohtoMart_Items1
	goto FourRegions_EventScript_JohtoMartEnd

FourRegions_EventScript_JohtoMart2:
	pokemart FourRegions_JohtoMart_Items2
	goto FourRegions_EventScript_JohtoMartEnd

FourRegions_EventScript_JohtoMart3:
	pokemart FourRegions_JohtoMart_Items3
	goto FourRegions_EventScript_JohtoMartEnd

FourRegions_EventScript_JohtoMart4:
	pokemart FourRegions_JohtoMart_Items4
	goto FourRegions_EventScript_JohtoMartEnd

FourRegions_EventScript_JohtoMart5:
	pokemart FourRegions_JohtoMart_Items5
	goto FourRegions_EventScript_JohtoMartEnd

FourRegions_EventScript_JohtoMart6:
	pokemart FourRegions_JohtoMart_Items6
	goto FourRegions_EventScript_JohtoMartEnd

FourRegions_EventScript_JohtoMart7:
	pokemart FourRegions_JohtoMart_Items7
	goto FourRegions_EventScript_JohtoMartEnd

FourRegions_EventScript_JohtoMart8:
	pokemart FourRegions_JohtoMart_Items8
	goto FourRegions_EventScript_JohtoMartEnd

FourRegions_EventScript_JohtoMartEnd:
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
FourRegions_JohtoMart_Items0:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_REPEL
	.2byte ITEM_ESCAPE_ROPE
	pokemartlistend

	.align 2
FourRegions_JohtoMart_Items1:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_REPEL
	.2byte ITEM_ESCAPE_ROPE
	pokemartlistend

	.align 2
FourRegions_JohtoMart_Items2:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_REPEL
	.2byte ITEM_FLUFFY_TAIL
	.2byte ITEM_ESCAPE_ROPE
	pokemartlistend

	.align 2
FourRegions_JohtoMart_Items3:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_REPEL
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_FLUFFY_TAIL
	.2byte ITEM_ESCAPE_ROPE
	pokemartlistend

	.align 2
FourRegions_JohtoMart_Items4:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_REPEL
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_FLUFFY_TAIL
	.2byte ITEM_ESCAPE_ROPE
	pokemartlistend

	.align 2
FourRegions_JohtoMart_Items5:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_REPEL
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_FLUFFY_TAIL
	.2byte ITEM_ESCAPE_ROPE
	pokemartlistend

	.align 2
FourRegions_JohtoMart_Items6:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_REPEL
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_FLUFFY_TAIL
	.2byte ITEM_ESCAPE_ROPE
	pokemartlistend

	.align 2
FourRegions_JohtoMart_Items7:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_REPEL
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_FLUFFY_TAIL
	.2byte ITEM_ESCAPE_ROPE
	pokemartlistend

	.align 2
FourRegions_JohtoMart_Items8:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_REPEL
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_FLUFFY_TAIL
	.2byte ITEM_ESCAPE_ROPE
	pokemartlistend

@ One-tile jumps used by the Johto gym puzzles ported from Heart & Soul.
FourRegions_Movement_JumpUp1:
	jump_up
	step_end

FourRegions_Movement_JumpDown1:
	jump_down
	step_end
