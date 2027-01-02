NewBarkTown_Lab_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, NewBarkTown_Lab_OnFrame
	.byte 0

@ Age of Legends: Elm drives you here from the Reception Gate on your first
@ day in Johto (VAR_FR_ARRIVAL_SCENE = FR_REGION_JOHTO).
NewBarkTown_Lab_OnFrame:
	map_script_2 VAR_FR_ARRIVAL_SCENE, FR_REGION_JOHTO, AoL_EventScript_ElmLabStarter
	.2byte 0

NewBarkTown_Lab_EventScript_Elm::
	lock
	faceplayer
	msgbox AoL_Text_ElmLabChat, MSGBOX_DEFAULT
	release
	end

NewBarkTown_Lab_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_NewBarkTown_Lab_Text_AideSave, MSGBOX_DEFAULT
	release
	end

NewBarkTown_Lab_EventScript_Sign2::
	msgbox Johto_LittlerootTown_ProfessorBirchsLab_Text_PCUsedForResearch, MSGBOX_SIGN
	end

NewBarkTown_Lab_EventScript_Sign3::
	msgbox Johto_LittlerootTown_ProfessorBirchsLab_Text_PCUsedForResearch, MSGBOX_SIGN
	end

NewBarkTown_Lab_EventScript_Sign4::
	msgbox Johto_LittlerootTown_ProfessorBirchsLab_Text_SeriousLookingMachine, MSGBOX_SIGN
	end

NewBarkTown_Lab_EventScript_Sign5::
	msgbox Johto_LittlerootTown_ProfessorBirchsLab_Text_SeriousLookingMachine, MSGBOX_SIGN
	end

NewBarkTown_Lab_EventScript_Sign6::
	msgbox Johto_LittlerootTown_ProfessorBirchsLab_Text_CrammedWithBooksOnPokemon, MSGBOX_SIGN
	end

NewBarkTown_Lab_EventScript_Sign7::
	msgbox Johto_LittlerootTown_ProfessorBirchsLab_Text_CrammedWithBooksOnPokemon, MSGBOX_SIGN
	end

NewBarkTown_Lab_EventScript_Sign8::
	msgbox Johto_LittlerootTown_ProfessorBirchsLab_Text_CrammedWithBooksOnPokemon, MSGBOX_SIGN
	end

NewBarkTown_Lab_EventScript_Sign9::
	msgbox Johto_LittlerootTown_ProfessorBirchsLab_Text_CrammedWithBooksOnPokemon, MSGBOX_SIGN
	end

NewBarkTown_Lab_EventScript_Sign10::
	msgbox Johto_LittlerootTown_ProfessorBirchsLab_Text_CrammedWithBooksOnPokemon, MSGBOX_SIGN
	end

NewBarkTown_Lab_EventScript_Sign11::
	msgbox Johto_LittlerootTown_ProfessorBirchsLab_Text_CrammedWithBooksOnPokemon, MSGBOX_SIGN
	end

NewBarkTown_Lab_EventScript_Sign12::
	msgbox Johto_LittlerootTown_ProfessorBirchsLab_Text_CrammedWithBooksOnPokemon, MSGBOX_SIGN
	end

NewBarkTown_Lab_EventScript_Sign13::
	msgbox Johto_LittlerootTown_ProfessorBirchsLab_Text_CrammedWithBooksOnPokemon, MSGBOX_SIGN
	end

NewBarkTown_Lab_EventScript_Sign14::
	msgbox Johto_LittlerootTown_ProfessorBirchsLab_Text_CrammedWithBooksOnPokemon, MSGBOX_SIGN
	end

NewBarkTown_Lab_EventScript_Sign15::
	msgbox Johto_LittlerootTown_ProfessorBirchsLab_Text_CrammedWithBooksOnPokemon, MSGBOX_SIGN
	end

NewBarkTown_Lab_EventScript_Sign16::
	msgbox Johto_LittlerootTown_ProfessorBirchsLab_Text_CrammedWithBooksOnPokemon, MSGBOX_SIGN
	end

NewBarkTown_Lab_EventScript_Sign17::
	msgbox Johto_LittlerootTown_ProfessorBirchsLab_Text_CrammedWithBooksOnPokemon, MSGBOX_SIGN
	end

NewBarkTown_Lab_EventScript_Sign18::
	msgbox Johto_Text_EmptyTrashCan, MSGBOX_SIGN
	end

Johto_NewBarkTown_Lab_Text_AideSave:
	.string "The professor's been up all night\n"
	.string "reading about the Plates.\p"
	.string "Old stone tablets, each holding the\n"
	.string "power of one type.\p"
	.string "Why would Team Rocket want all of them?$"

Johto_LittlerootTown_ProfessorBirchsLab_Text_PCUsedForResearch:
	.string "It's a PC used for research.\n"
	.string "Better not mess around with it.$"

Johto_LittlerootTown_ProfessorBirchsLab_Text_SeriousLookingMachine:
	.string "It's a serious-looking machine.\n"
	.string "The Prof must use this for research.$"

Johto_LittlerootTown_ProfessorBirchsLab_Text_CrammedWithBooksOnPokemon:
	.string "It's crammed with books on Pokémon.$"

