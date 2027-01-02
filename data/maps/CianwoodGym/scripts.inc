CianwoodGym_MapScripts::
	.byte 0

@ Four Regions: CHUCK, Johto's gym leader no. 5. STORY: the author's story can add to this.
CianwoodGym_EventScript_Leader1::
	aol_rematch_check 1, AoL_EventScript_RM_CHUCK @ Age of Legends test 152
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_BADGE05_GET, CianwoodGym_EventScript_Leader1_Defeated
	msgbox Johto_CianwoodGym_Text_ChuckIntro3, MSGBOX_DEFAULT
	specialvar VAR_RESULT, FourRegions_GetRegionBadgeCount
	goto_if_ge VAR_RESULT, 6, CianwoodGym_EventScript_Leader1_Team3
	goto_if_eq VAR_RESULT, 5, CianwoodGym_EventScript_Leader1_Team2
	trainerbattle_no_intro TRAINER_JOHTO_CHUCK_1, Johto_CianwoodGym_Text_ChuckIntro2
	goto CianwoodGym_EventScript_Leader1_Won
CianwoodGym_EventScript_Leader1_Team2:
	trainerbattle_no_intro TRAINER_JOHTO_CHUCK_1_2, Johto_CianwoodGym_Text_ChuckIntro2
	goto CianwoodGym_EventScript_Leader1_Won
CianwoodGym_EventScript_Leader1_Team3:
	trainerbattle_no_intro TRAINER_JOHTO_CHUCK_1_3, Johto_CianwoodGym_Text_ChuckIntro2
CianwoodGym_EventScript_Leader1_Won:
	message CianwoodGym_EventScript_Leader1_Text_GotBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_JOHTO_BADGE05_GET
	giveitem ITEM_TM_FOCUS_PUNCH
	giveitem ITEM_HM_WHIRLPOOL @ test 131: WHIRLPOOL (HM09), the only copy; FLY was Kanto's
	msgbox CianwoodGym_EventScript_Leader1_Text_AfterBadge, MSGBOX_DEFAULT
	release
	end

CianwoodGym_EventScript_Leader1_Defeated:
	@ test 131: a save that beat CHUCK before WHIRLPOOL existed gets it now
	checkitem ITEM_HM_WHIRLPOOL
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_ChuckWhirlpoolLate
	msgbox Johto_CianwoodGym_Text_ChuckAtDojo, MSGBOX_DEFAULT
	release
	end

CianwoodGym_EventScript_Leader1_Text_GotBadge:
	.string "{PLAYER} received the Storm Badge\n"
	.string "from Chuck.$"

CianwoodGym_EventScript_Leader1_Text_AfterBadge:
	.string "Chuck: That TM is Whirlpool!\p"
	.string "With my Storm Badge, your Pokémon\n"
	.string "can calm the whirlpools out at the\l"
	.string "Whirl Islands. Wahahah!$"

CianwoodGym_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_NOB, Johto_CianwoodGym_Text_BlackbeltNobSeen, Johto_CianwoodGym_Text_BlackbeltNobBeaten
	msgbox Johto_CianwoodGym_Text_BlackbeltNobAfter, MSGBOX_AUTOCLOSE
	end

CianwoodGym_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_YOSHI, Johto_CianwoodGym_Text_BlackbeltYoshiSeen, Johto_CianwoodGym_Text_BlackbeltYoshiBeaten
	msgbox Johto_CianwoodGym_Text_BlackbeltYoshiAfter, MSGBOX_AUTOCLOSE
	end

CianwoodGym_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_LAO, Johto_CianwoodGym_Text_BlackbeltLaoSeen, Johto_CianwoodGym_Text_BlackbeltLaoBeaten
	msgbox Johto_CianwoodGym_Text_BlackbeltLaoAfter, MSGBOX_AUTOCLOSE
	end

CianwoodGym_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_LUNG, Johto_CianwoodGym_Text_BlackbeltLungSeen, Johto_CianwoodGym_Text_BlackbeltLungBeaten
	msgbox Johto_CianwoodGym_Text_BlackbeltLungAfter, MSGBOX_AUTOCLOSE
	end

Johto_CianwoodGym_Text_ChuckAtDojo:
	.string "I will see you at the Dojo!\n"
	.string "Wahahahahaha$"

Johto_CianwoodGym_Text_ChuckIntro3:
	.string "There! Scared now, are you?\p"
	.string "What? It has nothing to do with\n"
	.string "Pokémon?\p"
	.string "That's true!\p"
	.string "Come on. We shall do battle!$"

Johto_CianwoodGym_Text_ChuckIntro2:
	.string "Chuck: Urggh!\n"
	.string "…\p"
	.string "Oooarrgh!$"

@ Chapter 4 notes: "No point in anyone in the games saying what level pokemon will obey you."
Johto_CianwoodGym_Text_BlackbeltNobAfter:
	.string "I lost! I'm speechless!$"

Johto_CianwoodGym_Text_BlackbeltNobSeen:
	.string "Words are useless.\n"
	.string "Let your fists do the talking!$"

Johto_CianwoodGym_Text_BlackbeltNobBeaten:
	.string "…$"

Johto_CianwoodGym_Text_BlackbeltYoshiAfter:
	.string "You seem to have a strong bond\n"
	.string "with your Pokémon too!$"

Johto_CianwoodGym_Text_BlackbeltYoshiSeen:
	.string "My Pokémon and I are bound together by\n"
	.string "friendship.\p"
	.string "Our bond will never be broken!$"

Johto_CianwoodGym_Text_BlackbeltYoshiBeaten:
	.string "This isn't real!$"

Johto_CianwoodGym_Text_BlackbeltLaoAfter:
	.string "Fighting Pokémon are afraid of\n"
	.string "psychics…$"

Johto_CianwoodGym_Text_BlackbeltLaoSeen:
	.string "We martial artists fear nothing!$"

Johto_CianwoodGym_Text_BlackbeltLaoBeaten:
	.string "That's shocking!$"

Johto_CianwoodGym_Text_BlackbeltLungAfter:
	.string "My Pokémon lost…\n"
	.string "My… my pride is shattered…$"

Johto_CianwoodGym_Text_BlackbeltLungSeen:
	.string "My raging fists will shatter your\n"
	.string "Pokémon!$"

Johto_CianwoodGym_Text_BlackbeltLungBeaten:
	.string "I got shattered!$"


AoL_EventScript_ChuckWhirlpoolLate::
	giveitem ITEM_HM_WHIRLPOOL
	msgbox CianwoodGym_EventScript_Leader1_Text_AfterBadge, MSGBOX_DEFAULT
	release
	end
