IndigoPlateau_PokemonCenter_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, IndigoPlateau_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

IndigoPlateau_PokemonCenter_1F_OnTransition::
	setrespawn HEAL_LOCATION_INDIGO_PLATEAU
	@ Age of Legends: FireRed's Sevii lock on the League door is gone; the shared-League rule
	@ (closed between Kanto's Hall of Fame and Johto's 8th badge) lives in the first room and at the gate.
	end

IndigoPlateau_PokemonCenter_1F_EventScript_DoorGuard::
	lock
	faceplayer
	msgbox IndigoPlateau_PokemonCenter_1F_Text_FaceEliteFourGoodLuck
	release
	end

IndigoPlateau_PokemonCenter_1F_EventScript_GymGuy::
	msgbox IndigoPlateau_PokemonCenter_1F_Text_GymGuyAdvice, MSGBOX_NPC
	end

IndigoPlateau_PokemonCenter_1F_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart IndigoPlateau_PokemonCenter_1F_Items
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
IndigoPlateau_PokemonCenter_1F_Items::
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_MAX_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_NONE
	release
	end

IndigoPlateau_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

IndigoPlateau_PokemonCenter_1F_Text_GymGuyAdvice::
	.string "Yo!\n"
	.string "Champ in the making!\p"
	.string "At the Pokémon League, you will\n"
	.string "face the Elite Four all in a row.\p"
	.string "If you lose, you have to start all\n"
	.string "over again!\p"
	.string "This is it!\n"
	.string "Go for it!$"

IndigoPlateau_PokemonCenter_1F_Text_FaceEliteFourGoodLuck::
	.string "From here on, you face the\n"
	.string "Elite Four one by one.\p"
	.string "If you win, a door opens to the\n"
	.string "next Trainer. Good luck!$"

IndigoPlateau_PokemonCenter_1F_Text_AgathaWhuppedUs::
	.string "Agatha's Ghost-type Pokémon are\n"
	.string "horrifically terrifying in toughness.\p"
	.string "I took my Fighting-type Pokémon\n"
	.string "and raised them to the max.\p"
	.string "I went at Agatha feeling pretty\n"
	.string "confident, but she whupped us.\p"
	.string "That old lady's also got a really\n"
	.string "short fuse, too.\p"
	.string "It doesn't take anything to get\n"
	.string "that scary lady hollering.$"

IndigoPlateau_PokemonCenter_1F_Text_LancesCousinGymLeaderFarAway::
	.string "Maybe becoming an Elite Four\n"
	.string "member is in the blood.\p"
	.string "From what I've heard, Lance has\n"
	.string "a cousin who's a Gym Leader\l"
	.string "somewhere far away.$"


@ Playtest change: NPCs in the League lobby each warn you about one member's ace.
IndigoPlateau_PokemonCenter_1F_EventScript_AceTipLOREI::
	lock
	faceplayer
	specialvar VAR_RESULT, FourRegions_IsKantoChampionDefeated
	goto_if_eq VAR_RESULT, TRUE, IndigoPlateau_PokemonCenter_1F_EventScript_AceTipLOREIJohto
	msgbox IndigoPlateau_PokemonCenter_1F_EventScript_AceTipLOREI_Text, MSGBOX_DEFAULT
	release
	end

IndigoPlateau_PokemonCenter_1F_EventScript_AceTipLOREIJohto:
	msgbox IndigoPlateau_PokemonCenter_1F_EventScript_AceTipLOREI_TextJohto, MSGBOX_DEFAULT
	release
	end

IndigoPlateau_PokemonCenter_1F_EventScript_AceTipLOREI_Text:
	.string "Lorelei keeps her Lapras for last.\n"
	.string "Water Absorb soaks up Water moves,\p"
	.string "and her Cloyster can break its shell\n"
	.string "and sweep if you give it a free turn.$"

IndigoPlateau_PokemonCenter_1F_EventScript_AceTipLOREI_TextJohto:
	.string "Will's Xatu has Magic Bounce, so\n"
	.string "status moves bounce straight back.\p"
	.string "It heals itself with Roost, too.\n"
	.string "Hit it hard and hit it fast.$"

IndigoPlateau_PokemonCenter_1F_EventScript_AceTipBRUNO::
	lock
	faceplayer
	specialvar VAR_RESULT, FourRegions_IsKantoChampionDefeated
	goto_if_eq VAR_RESULT, TRUE, IndigoPlateau_PokemonCenter_1F_EventScript_AceTipBRUNOJohto
	msgbox IndigoPlateau_PokemonCenter_1F_EventScript_AceTipBRUNO_Text, MSGBOX_DEFAULT
	release
	end

IndigoPlateau_PokemonCenter_1F_EventScript_AceTipBRUNOJohto:
	msgbox IndigoPlateau_PokemonCenter_1F_EventScript_AceTipBRUNO_TextJohto, MSGBOX_DEFAULT
	release
	end

IndigoPlateau_PokemonCenter_1F_EventScript_AceTipBRUNO_Text:
	.string "Bruno's Machamp has No Guard.\n"
	.string "Its Dynamic Punch never misses!\p"
	.string "Bring something that can take a\n"
	.string "Fighting move, or hit it first.$"

IndigoPlateau_PokemonCenter_1F_EventScript_AceTipBRUNO_TextJohto:
	.string "Bruno's Machamp has No Guard.\n"
	.string "Its Dynamic Punch never misses!\p"
	.string "Bring something that can take a\n"
	.string "Fighting move, or hit it first.$"

IndigoPlateau_PokemonCenter_1F_EventScript_AceTipAGATHA::
	lock
	faceplayer
	specialvar VAR_RESULT, FourRegions_IsKantoChampionDefeated
	goto_if_eq VAR_RESULT, TRUE, IndigoPlateau_PokemonCenter_1F_EventScript_AceTipAGATHAJohto
	msgbox IndigoPlateau_PokemonCenter_1F_EventScript_AceTipAGATHA_Text, MSGBOX_DEFAULT
	release
	end

IndigoPlateau_PokemonCenter_1F_EventScript_AceTipAGATHAJohto:
	msgbox IndigoPlateau_PokemonCenter_1F_EventScript_AceTipAGATHA_TextJohto, MSGBOX_DEFAULT
	release
	end

IndigoPlateau_PokemonCenter_1F_EventScript_AceTipAGATHA_Text:
	.string "Agatha opens with a Gengar holding a\n"
	.string "Focus Sash. Hit it twice and it takes\p"
	.string "one of yours down with Destiny Bond.\n"
	.string "Her last Gengar boosts with Nasty Plot.$"

IndigoPlateau_PokemonCenter_1F_EventScript_AceTipAGATHA_TextJohto:
	.string "Koga's Crobat is fast and heals with\n"
	.string "Roost. Rock, Ice, Electric and Psychic\p"
	.string "moves are what you want for it.$"

IndigoPlateau_PokemonCenter_1F_EventScript_AceTipLANCE::
	lock
	faceplayer
	specialvar VAR_RESULT, FourRegions_IsKantoChampionDefeated
	goto_if_eq VAR_RESULT, TRUE, IndigoPlateau_PokemonCenter_1F_EventScript_AceTipLANCEJohto
	msgbox IndigoPlateau_PokemonCenter_1F_EventScript_AceTipLANCE_Text, MSGBOX_DEFAULT
	release
	end

IndigoPlateau_PokemonCenter_1F_EventScript_AceTipLANCEJohto:
	msgbox IndigoPlateau_PokemonCenter_1F_EventScript_AceTipLANCE_TextJohto, MSGBOX_DEFAULT
	release
	end

IndigoPlateau_PokemonCenter_1F_EventScript_AceTipLANCE_Text:
	.string "Lance's Dragonite holds a Lum Berry,\n"
	.string "and Multiscale halves the first hit.\p"
	.string "Break that with any attack, then finish\n"
	.string "it with Ice before it Dragon Dances.$"

IndigoPlateau_PokemonCenter_1F_EventScript_AceTipLANCE_TextJohto:
	.string "Karen's Houndoom soaks up Fire moves\n"
	.string "and boosts with Nasty Plot.\p"
	.string "Fighting, Water, Ground and Rock moves\n"
	.string "hit it hard.$"

IndigoPlateau_PokemonCenter_1F_EventScript_AceTipCHAMP::
	lock
	faceplayer
	specialvar VAR_RESULT, FourRegions_IsKantoChampionDefeated
	goto_if_eq VAR_RESULT, TRUE, IndigoPlateau_PokemonCenter_1F_EventScript_AceTipCHAMPJohto
	msgbox IndigoPlateau_PokemonCenter_1F_EventScript_AceTipCHAMP_Text, MSGBOX_DEFAULT
	release
	end

IndigoPlateau_PokemonCenter_1F_EventScript_AceTipCHAMPJohto:
	msgbox IndigoPlateau_PokemonCenter_1F_EventScript_AceTipCHAMP_TextJohto, MSGBOX_DEFAULT
	release
	end

IndigoPlateau_PokemonCenter_1F_EventScript_AceTipCHAMP_Text:
	.string "The Champion's Blastoise breaks its\n"
	.string "shell to get faster and stronger.\p"
	.string "Don't give it a free turn!$"

IndigoPlateau_PokemonCenter_1F_EventScript_AceTipCHAMP_TextJohto:
	.string "Lance's Dragonite holds a Lum Berry,\n"
	.string "and Multiscale halves the first hit.\p"
	.string "Break that with any attack, then finish\n"
	.string "it with Ice before it Dragon Dances.$"

