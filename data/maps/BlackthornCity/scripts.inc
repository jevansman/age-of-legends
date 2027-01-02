BlackthornCity_MapScripts::
	.byte 0

BlackthornCity_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_BlackthornYoungsterText, MSGBOX_DEFAULT
	release
	end

BlackthornCity_EventScript_Chat2::
	lock
	faceplayer
	goto_if_unset FLAG_JOHTO_BADGE08_GET, BlackthornCity_EventScript_AoLClairNotYet  @ test 128: only once you've beaten her
	msgbox Johto_BlackthornCity_Text_ClairIsBeaten, MSGBOX_DEFAULT
	release
	end

BlackthornCity_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_BlackthornCooltrainerF2Text, MSGBOX_DEFAULT
	release
	end

BlackthornCity_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_BlackthornCooltrainerF1Text, MSGBOX_DEFAULT
	release
	end

BlackthornCity_EventScript_Chat5::
	lock
	faceplayer
	msgbox Johto_BlackBeltText_VoicesInMyHead, MSGBOX_DEFAULT
	release
	end

BlackthornCity_EventScript_Chat6::
	lock
	faceplayer
	msgbox Johto_BlackthornGrampsGrantsEntryText, MSGBOX_DEFAULT
	release
	end

BlackthornCity_EventScript_Sign7::
	msgbox Johto_BlackthornCity_Text_DragonDenSign, MSGBOX_SIGN
	end

BlackthornCity_EventScript_Sign8::
	msgbox Johto_BlackthornGymSignText, MSGBOX_SIGN
	end

BlackthornCity_EventScript_Sign9::
	msgbox Johto_BlackthornCity_Text_MoveDeletersHouseSign, MSGBOX_SIGN
	end

BlackthornCity_EventScript_Sign10::
	msgbox Johto_BlackthornCitySignText, MSGBOX_SIGN
	end

BlackthornCity_EventScript_AoLClairNotYet::
	msgbox Johto_BlackthornCity_Text_AoLClairNotYet, MSGBOX_DEFAULT
	release
	end

Johto_BlackthornCity_Text_AoLClairNotYet:
	.string "You're taking on Clair?\p"
	.string "Good luck! I've never heard of her\n"
	.string "losing to anyone other than Lance.$"

Johto_BlackthornYoungsterText:
	.string "Dragon masters all come from the city\n"
	.string "of Blackthorn.$"

Johto_BlackthornCity_Text_ClairIsBeaten:
	.string "You defeated Clair?\p"
	.string "That's amazing!\p"
	.string "I've never heard of her losing to\n"
	.string "anyone other than Lance.$"

Johto_BlackthornCooltrainerF2Text:
	.string "Wow, you came through the Ice Path?\p"
	.string "You must be a real hotshot Trainer!$"

Johto_BlackthornCooltrainerF1Text:
	.string "Are you going to make your Pokémon\n"
	.string "remember some moves?$"

Johto_BlackBeltText_VoicesInMyHead:
	.string "Arooo! Voices in my head!\p"
	.string "Huh? I'm listening to my radio!$"

Johto_BlackthornGrampsGrantsEntryText:
	.string "If Clair allows it, her grandfather, our\n"
	.string "Master, will also.\p"
	.string "You may enter.$"

Johto_BlackthornCity_Text_DragonDenSign:
	.string "Dragon's Den Ahead$"

Johto_BlackthornGymSignText:
	.string "Blackthorn City Pokémon Gym\n"
	.string "Leader: Clair\p"
	.string "The Blessed User of Dragon Pokémon$"

Johto_BlackthornCity_Text_MoveDeletersHouseSign:
	.string "Move Bros' House$"

Johto_BlackthornCitySignText:
	.string "Blackthorn City\p"
	.string "A Quiet Mountain Retreat$"

