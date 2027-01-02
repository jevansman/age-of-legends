VioletCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VioletCity_OnTransitionAoL
	.byte 0

VioletCity_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_VioletCity_Text_Lass, MSGBOX_DEFAULT
	release
	end

VioletCity_EventScript_Chat2::
	lock
	faceplayer
	goto_if_unset FLAG_AOL_HIDE_SPROUT_ROOF, AoL_EventScript_VioletBoySprout
	msgbox Johto_VioletCity_Text_Boy, MSGBOX_DEFAULT
	release
	end

VioletCity_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_VioletCity_Text_Gramps, MSGBOX_DEFAULT
	release
	end

VioletCity_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_VioletCity_Text_Youngster, MSGBOX_DEFAULT
	release
	end

VioletCity_EventScript_Sign5::
	msgbox Johto_VioletCity_Text_GymSign, MSGBOX_SIGN
	end

Johto_VioletCity_Text_Lass:
	.string "Ghosts are rumored to appear\n"
	.string "in Sprout Tower.\p"
	.string "They say that Ghost-type\n"
	.string "moves can bypass the defenses\p"
	.string "of tough Pokémon like Onix\n"
	.string "and Geodude.$"

Johto_VioletCity_Text_Boy:
	.string "Hey, you're a Pokémon Trainer?\p"
	.string "If you head to the Academy,\n"
	.string "you might learn something new!$"

Johto_VioletCity_Text_Gramps:
	.string "Falkner, from the Violet\n"
	.string "Pokémon Gym, is a fine Trainer!\p"
	.string "He inherited his father's gym\n"
	.string "and has done a great job with\l"
	.string "it.$"

Johto_VioletCity_Text_Youngster:
	.string "I saw a huge tree lying right across\n"
	.string "the path on Route 36!\p"
	.string "The storm knocked it down. Cool!$"

Johto_VioletCity_Text_GymSign:
	.string "Violet City Pokémon Gym\p"
	.string "Leader: Falkner, The Elegant\n"
	.string "Master of Flying Pokémon$"

