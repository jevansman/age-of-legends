SolaceonTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SolaceonTown_OnTransitionSN
	.byte 0

SolaceonTown_EventScript_PtNpc1::
	lock
	faceplayer
	goto_if_set FLAG_BADGE03_GET, SolaceonTown_EventScript_PtNpc1_SNVar0
	msgbox SolaceonTown_Text_PtNpc1, MSGBOX_DEFAULT
	release
	end
SolaceonTown_EventScript_PtNpc1_SNVar0:
	msgbox SolaceonTown_Text_PtNpc1_SNVar0, MSGBOX_DEFAULT
	release
	end

SolaceonTown_Text_PtNpc1:
	.string "Howdy, traveling Trainer. Take it easy,\n"
	.string "slow, and casual.$"

SolaceonTown_EventScript_PtNpc2::
	msgbox SolaceonTown_Text_PtNpc2, MSGBOX_NPC
	end

SolaceonTown_Text_PtNpc2:
	.string "I'm too little, so I don't know how to\n"
	.string "battle very good.\p"
	.string "The nice Day-Care Lady is raising my\n"
	.string "Pokémon for me.$"

SolaceonTown_EventScript_PtNpc3::
	msgbox SolaceonTown_Text_PtNpc3, MSGBOX_NPC
	end

SolaceonTown_Text_PtNpc3:
	.string "Breathing in this refreshing air... It\n"
	.string "perks up Pokémon, don't you think?$"

SolaceonTown_EventScript_PtNpc4::
	msgbox SolaceonTown_Text_PtNpc4, MSGBOX_NPC
	end

SolaceonTown_Text_PtNpc4:
	.string "Every Sunday, I visit the Lost Tower...$"

SolaceonTown_EventScript_PtNpc5::
	msgbox SolaceonTown_Text_PtNpc5, MSGBOX_NPC
	end

SolaceonTown_Text_PtNpc5:
	.string "Your encounters with Pokémon can be\n"
	.string "considered your shared history.\p"
	.string "This here's a PokéNav app called\n"
	.string "Pokémon History.\p"
	.string "Use it to see your history of Pokémon\n"
	.string "catches.$"

SolaceonTown_EventScript_PtNpc6::
	msgbox SolaceonTown_Text_PtNpc6, MSGBOX_NPC
	end

SolaceonTown_Text_PtNpc6:
	.string "There used to be nothing here but a\n"
	.string "road that went straight through.\p"
	.string "Over time, Pokémon and people just\n"
	.string "gathered, and the town came to be.$"

SolaceonTown_EventScript_PtSign1::
	msgbox SolaceonTown_Text_PtSign1, MSGBOX_SIGN
	end

SolaceonTown_Text_PtSign1:
	.string "Solaceon Town\p"
	.string "Free of Worry!$"

SolaceonTown_EventScript_PtSign2::
	msgbox SolaceonTown_Text_PtSign2, MSGBOX_SIGN
	end

SolaceonTown_Text_PtSign2:
	.string "Pokémon Day Care\p"
	.string "Let Us Raise Your Pokémon$"

SolaceonTown_EventScript_PtSign3::
	msgbox SolaceonTown_Text_PtSign3, MSGBOX_SIGN
	end

SolaceonTown_Text_PtSign3:
	.string "Pokémon News Press\p"
	.string "Wanted: Pro Pokémon Catcher!$"



SolaceonTown_EventScript_SNMon1Buneary::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BUNEARY, CRY_MODE_NORMAL
	msgbox SolaceonTown_EventScript_SNMon1Buneary_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SolaceonTown_EventScript_SNMon1Buneary_Text:
	.string "Buneary: Bun! Buneary!$"

SolaceonTown_EventScript_SNMon2Buneary::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BUNEARY, CRY_MODE_NORMAL
	msgbox SolaceonTown_EventScript_SNMon2Buneary_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SolaceonTown_EventScript_SNMon2Buneary_Text:
	.string "Buneary: Bun! Buneary!$"

SolaceonTown_EventScript_SNMonPachirisu::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PACHIRISU, CRY_MODE_NORMAL
	msgbox SolaceonTown_EventScript_SNMonPachirisu_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SolaceonTown_EventScript_SNMonPachirisu_Text:
	.string "Pachirisu: Pachi! Pachiri!$"

SolaceonTown_OnTransitionSN:
	call SolaceonTown_EventScript_SNVis_SOL_BARRY
	end

SolaceonTown_EventScript_SNVis_SOL_BARRY:
	setflag FLAG_SN_HIDE_SOL_BARRY
	goto_if_set FLAG_SN_SOLACEON_BARRY, SolaceonTown_EventScript_SNVis_SOL_BARRY_End
SolaceonTown_EventScript_SNVis_SOL_BARRY_End:
	return











SolaceonTown_Text_PtNpc1_SNVar0:
	.string "Howdy, traveling Trainer. There’s\n"
	.string "nothing here.\p"
	.string "Well, nothing but plenty of time to\n"
	.string "think, anyway.\p"
	.string "Oh, right. We have the ruins here. Why\n"
	.string "not take a tour through that?$"
