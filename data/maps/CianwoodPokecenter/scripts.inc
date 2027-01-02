CianwoodPokecenter_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CianwoodPokecenter_OnTransition
	.byte 0

CianwoodPokecenter_OnTransition:
	setrespawn HEAL_LOCATION_JOHTO_CIANWOODPOKECENTER
	end

CianwoodPokecenter_EventScript_Nurse1::
	setvar VAR_0x800B, LOCALID_CIANWOODPOKECENTER_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

CianwoodPokecenter_EventScript_Cry2::
	lock
	faceplayer
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox Johto_CherryGrove_Pokecenter_Text_Chansey, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CianwoodPokecenter_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_CianwoodCity_Text_PokecenterSuperNerd, MSGBOX_DEFAULT
	release
	end

CianwoodPokecenter_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_CianwoodCity_Text_GymGuide, MSGBOX_DEFAULT
	release
	end

CianwoodPokecenter_EventScript_Chat5::
	lock
	faceplayer
	msgbox Johto_CianwoodCity_Text_PokecenterLass, MSGBOX_DEFAULT
	release
	end

CianwoodPokecenter_EventScript_Sign6::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

CianwoodPokecenter_EventScript_Sign7::
	msgbox Johto_Text_BookShelf, MSGBOX_SIGN
	end

Johto_CianwoodCity_Text_PokecenterSuperNerd:
	.string "I love showing off the Pokémon\n"
	.string "that I've raised.\p"
	.string "Don't you?\p"
	.string "I'm going to get into a bunch of\n"
	.string "battles, and show off my Pokémon!$"

Johto_CianwoodCity_Text_GymGuide:
	.string "The Pokémon Gym Trainers here are\n"
	.string "macho bullies.\p"
	.string "If I stick around, they might come\n"
	.string "after me.\p"
	.string "Here's some advice: the Gym Leader uses\n"
	.string "the Fighting-type.\p"
	.string "So you should confound him with\n"
	.string "Psychic-type Pokémon.\p"
	.string "Wipe out his Pokémon before they can\n"
	.string "use their physical strength.\p"
	.string "And those boulders in the middle of the\n"
	.string "Gym?\p"
	.string "If you don't move them correctly, you\n"
	.string "won't reach the Gym Leader.\p"
	.string "If you get stuck, go outside.$"

Johto_CianwoodCity_Text_PokecenterLass:
	.string "Did you meet the Pokémaniac?\p"
	.string "He's always bragging about his\n"
	.string "rare Pokémon.$"

