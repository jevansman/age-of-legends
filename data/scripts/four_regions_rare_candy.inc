@ Four Regions: the author's Rare Candy computer in Prof. Oak's lab. Tops the bag up
@ to 999 Rare Candies whenever it's used.
FourRegions_EventScript_RareCandyComputer::
	lockall
	message FourRegions_Text_RareCandyComputer
	waitmessage
	multichoicedefault 19, 8, MULTI_YESNO, 1, FALSE  @ test 220: starts on NO
	goto_if_ne VAR_RESULT, 0, FourRegions_EventScript_RareCandyEnd
	specialvar VAR_RESULT, FourRegions_TopUpRareCandies
	goto_if_eq VAR_RESULT, FALSE, FourRegions_EventScript_RareCandyFull
	playfanfare MUS_OBTAIN_ITEM
	message FourRegions_Text_RareCandyDispensed
	waitfanfare
	waitmessage
	waitbuttonpress
	releaseall
	end

FourRegions_EventScript_RareCandyFull:
	msgbox FourRegions_Text_RareCandyFull, MSGBOX_DEFAULT
FourRegions_EventScript_RareCandyEnd:
	releaseall
	end

FourRegions_Text_RareCandyComputer:
	.string "Prof. Oak's computer is running\n"
	.string "the Rare Candy Dispenser.\p"
	.string "Fill your Bag up to 999\n"
	.string "Rare Candies?$"

FourRegions_Text_RareCandyDispensed:
	.string "The computer dispensed Rare Candies!\n"
	.string "You now have 999.$"

FourRegions_Text_RareCandyFull:
	.string "You already have 999 Rare Candies.$"
