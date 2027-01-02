MtPyre_1F_MapScripts::
	.byte 0

MtPyre_1F_EventScript_CleanseTagWoman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_CLEANSE_TAG, MtPyre_1F_EventScript_ReceivedCleanseTag
	msgbox MtPyre_1F_Text_TakeThisForYourOwnGood, MSGBOX_DEFAULT
	giveitem ITEM_SAFETY_GOGGLES
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_CLEANSE_TAG
	release
	end

MtPyre_1F_EventScript_ReceivedCleanseTag::
	msgbox MtPyre_1F_Text_ExplainCleanseTag, MSGBOX_DEFAULT
	release
	end

MtPyre_1F_EventScript_PokefanF::
	@ test 137: before the Spooky Plate scene on 4F she mentions the shovels going upstairs
	goto_if_set FLAG_AOL_PLATE_SPOOKY_SEEN, MtPyre_1F_EventScript_PokefanFNormal
	msgbox MtPyre_1F_Text_AoLShovels, MSGBOX_NPC
	end
MtPyre_1F_EventScript_PokefanFNormal:
	msgbox MtPyre_1F_Text_ComeToPayRespects, MSGBOX_NPC
	end

MtPyre_1F_Text_AoLShovels:
	.string "Did you come to pay your respects to\n"
	.string "the spirits of departed Pokémon?\p"
	.string "Not like those people in bandanas who\n"
	.string "went upstairs earlier.\l"
	.string "Who brings a shovel to a graveyard?$"

MtPyre_1F_EventScript_Man::
	msgbox MtPyre_1F_Text_RestingPlaceOfZigzagoon, MSGBOX_NPC
	end

MtPyre_1F_Text_TakeThisForYourOwnGood:
	.string "All sorts of beings wander the slopes\n"
	.string "of Mt. Pyre…\p"
	.string "There is no telling what may happen.\n"
	.string "Take this. It's for your own good.$"

MtPyre_1F_Text_ExplainCleanseTag:
	.string "Have a Pokémon wear those\n"
	.string "Safety Goggles.\p"
	.string "Weather and powder moves won't\n"
	.string "bother it one bit.$"

MtPyre_1F_Text_ComeToPayRespects:
	.string "Did you come to pay your respects to\n"
	.string "the spirits of departed Pokémon?\p"
	.string "You must care for your Pokémon a lot.$"

MtPyre_1F_Text_RestingPlaceOfZigzagoon:
	.string "This is the final resting place of my\n"
	.string "Zigzagoon. I cherished it…$"

