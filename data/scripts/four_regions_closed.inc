@ Four Regions: Contests, Secret Bases, the Battle Frontier, Battle Tents and the
@ Trick House are left out so every region plays by the same rules.

FourRegions_EventScript_ContestClosed::
	msgbox FourRegions_Text_ContestClosed, MSGBOX_NPC
	end

FourRegions_EventScript_BlenderClosed::
	msgbox FourRegions_Text_BlenderClosed, MSGBOX_NPC
	end

FourRegions_EventScript_BattleTentClosed::
	msgbox FourRegions_Text_BattleTentClosed, MSGBOX_NPC
	end

FourRegions_EventScript_FrontierClosed::
	msgbox FourRegions_Text_FrontierClosed, MSGBOX_SIGN
	end

FourRegions_Text_FrontierClosed:
	.string "The Battle Frontier is closed.$"

FourRegions_Text_ContestClosed:
	.string "Contest entries are for registered\n"
	.string "Coordinators only.\p"
	.string "Sorry about that!$"

FourRegions_Text_BlenderClosed:
	.string "The Berry Blenders are for registered\n"
	.string "Coordinators only. Sorry!$"

FourRegions_Text_BattleTentClosed:
	.string "This Battle Tent is closed.\n"
	.string "Sorry about that!$"

@ Four Regions: a Day Care with nobody outside (Kanto's Route 5) hands over Eggs
@ itself; otherwise it's the shared Day Care lady.
FourRegions_EventScript_DaycareAttendant::
	special GetDaycareMonNicknames
	specialvar VAR_RESULT, GetDaycareState
	goto_if_eq VAR_RESULT, DAYCARE_EGG_WAITING, Route117_EventScript_DaycareMan
	goto Route117_PokemonDayCare_EventScript_DaycareWoman
