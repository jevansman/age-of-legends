NewBarkTown_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, NewBarkTown_OnFrame
	map_script MAP_SCRIPT_ON_TRANSITION, NewBarkTown_OnTransition
	.byte 0

NewBarkTown_OnTransition:
	call AoL_EventScript_ElmMeetsYouSetup
	@ Ash's arrival waits until you have your Johto starter (you now walk into town before visiting the lab)
	goto_if_ne VAR_AOL_ASH_JOHTO, 0, NewBarkTown_EventScript_TransitionEnd
	goto_if_unset FLAG_JOHTO_STARTER_RECEIVED, NewBarkTown_EventScript_TransitionEnd
	setvar VAR_TEMP_8, 1
NewBarkTown_EventScript_TransitionEnd:
	end

NewBarkTown_EventScript_AshArrives::
	setvar VAR_TEMP_8, 0
	goto AoL_EventScript_AshJNewBark

@ Age of Legends: Ash runs in from Route 29 the first time you step out of
@ Elm's lab (VAR_AOL_ASH_JOHTO 0 -> 1).
NewBarkTown_OnFrame:
	map_script_2 VAR_TEMP_8, 1, NewBarkTown_EventScript_AshArrives
	.2byte 0

NewBarkTown_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_NewBarkTown_Text_FatManState3, MSGBOX_DEFAULT
	release
	end

NewBarkTown_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_NewBarkTown_Text_LassState5, MSGBOX_DEFAULT
	release
	end

NewBarkTown_EventScript_Sign3::
	msgbox Johto_NewBarkTown_Text_Sign, MSGBOX_SIGN
	end

NewBarkTown_EventScript_Sign4::
	msgbox Johto_NewBarkTown_Text_Door, MSGBOX_SIGN
	end

NewBarkTown_EventScript_Sign5::
	msgbox Johto_NewBarkTown_Text_PlayersHouse, MSGBOX_SIGN
	end

NewBarkTown_EventScript_Sign6::
	msgbox Johto_NewBarkTown_Text_ElmsHouse, MSGBOX_SIGN
	end

NewBarkTown_EventScript_Sign7::
	msgbox Johto_NewBarkTown_Text_LabSign, MSGBOX_SIGN
	end

Johto_NewBarkTown_Text_FatManState3:
	.string "Yo! You came from Kanto?\p"
	.string "I hear Prof. Elm discovered\n"
	.string "some new Pokémon.$"

Johto_NewBarkTown_Text_LassState5:
	.string "Don't forget to call your mom\n"
	.string "and let her know how you're doing.$"

Johto_NewBarkTown_Text_Sign:
	.string "New Bark Town\p"
	.string "The Town Where the Winds of\n"
	.string "a New Beginning Blow$"

Johto_NewBarkTown_Text_Door:
	.string "The door is locked.$"

Johto_NewBarkTown_Text_PlayersHouse:
	.string "Gold's House$"

Johto_NewBarkTown_Text_ElmsHouse:
	.string "Prof. Elm's House$"

Johto_NewBarkTown_Text_LabSign:
	.string "Prof. Elm's Lab$"

