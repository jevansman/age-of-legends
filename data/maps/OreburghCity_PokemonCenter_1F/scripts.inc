OreburghCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OreburghCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

OreburghCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_OREBURGH_CITY
	end

OreburghCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_OREBURGH_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

OreburghCity_PokemonCenter_1F_EventScript_PtNpc1::
	msgbox OreburghCity_PokemonCenter_1F_Text_PtNpc1, MSGBOX_NPC
	end

OreburghCity_PokemonCenter_1F_Text_PtNpc1:
	.string "I sense a strong Trainer... Could\n"
	.string "it be you?$"

OreburghCity_PokemonCenter_1F_EventScript_PtNpc2::
	msgbox OreburghCity_PokemonCenter_1F_Text_PtNpc2, MSGBOX_NPC
	end

OreburghCity_PokemonCenter_1F_Text_PtNpc2:
	.string "Switch on the PC at any Pokémon\n"
	.string "Center.\p"
	.string "Connect to “Someone's PC” and access\n"
	.string "the Pokémon Storage System.\p"
	.string "That's all you need to do to store or\n"
	.string "bring out your Pokémon.$"

OreburghCity_PokemonCenter_1F_EventScript_PtNpc3::
	msgbox OreburghCity_PokemonCenter_1F_Text_PtNpc3, MSGBOX_NPC
	end

OreburghCity_PokemonCenter_1F_Text_PtNpc3:
	.string "Yay! My Geodude evolved!\p"
	.string "It's so heavy that I can't pick it up\n"
	.string "anymore, though…$"

OreburghCity_PokemonCenter_1F_EventScript_PtNpc4::
	lock
	faceplayer
	goto_if_set FLAG_SN_GAME_CLEAR, OreburghCity_PokemonCenter_1F_EventScript_PtNpc4_SNVar0
	msgbox OreburghCity_PokemonCenter_1F_Text_PtNpc4, MSGBOX_DEFAULT
	release
	end
OreburghCity_PokemonCenter_1F_EventScript_PtNpc4_SNVar0:
	msgbox OreburghCity_PokemonCenter_1F_Text_PtNpc4_SNVar0, MSGBOX_DEFAULT
	release
	end

OreburghCity_PokemonCenter_1F_Text_PtNpc4:
	.string "Hmmm! What, or who, is this Team\n"
	.string "Galactic?!\p"
	.string "They make wonderful claims of a dream\n"
	.string "energy source on one hand...\p"
	.string "But rumor has it, they steal Pokémon\n"
	.string "from others by force.\p"
	.string "It's a mystery! They're mysterious!\n"
	.string "Isn't anyone investigating them?$"

OreburghCity_PokemonCenter_1F_EventScript_PtNpc5::
	msgbox OreburghCity_PokemonCenter_1F_Text_PtNpc5, MSGBOX_NPC
	end

OreburghCity_PokemonCenter_1F_Text_PtNpc5:
	.string "You know how some battles are so good\n"
	.string "that you want to watch them again?\p"
	.string "I had one of those. Nobody believes\n"
	.string "me!$"

OreburghCity_PokemonCenter_1F_EventScript_PtNpc6::
	msgbox OreburghCity_PokemonCenter_1F_Text_PtNpc6, MSGBOX_NPC
	end

OreburghCity_PokemonCenter_1F_Text_PtNpc6:
	.string "Cool! You look like a real Trainer!\p"
	.string "So, did you win a great battle today?\n"
	.string "Did ya? Did ya?$"

OreburghCity_PokemonCenter_1F_Text_PtNpc4_SNVar0:
	.string "Hmmm! What, or who, is this Team\n"
	.string "Galactic?!\p"
	.string "Lately, they’ve renounced such acts as\n"
	.string "stealing Pokémon.\p"
	.string "They’re still involved in developing\n"
	.string "dream energies, but ethically now.$"
