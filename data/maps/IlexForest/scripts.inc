IlexForest_MapScripts::
	.byte 0

IlexForest_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_IlexForest_Text_Lass, MSGBOX_DEFAULT
	release
	end

IlexForest_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_WAYNE, Johto_IlexForest_Text_BugCatcherWayneSeen, Johto_IlexForest_Text_BugCatcherWayneBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, IlexForest_EventScript_Trainer2_Rematch
	msgbox Johto_IlexForest_Text_BugCatcherWayneAfter, MSGBOX_AUTOCLOSE
	end

IlexForest_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_WAYNE, Johto_IlexForest_Text_BugCatcherWayneSeen, Johto_IlexForest_Text_BugCatcherWayneBeaten
	msgbox Johto_IlexForest_Text_BugCatcherWayneAfter, MSGBOX_AUTOCLOSE
	end

Johto_IlexForest_Text_Lass:
	.string "Did something happen to the\n"
	.string "forest's guardian?$"

Johto_IlexForest_Text_BugCatcherWayneAfter:
	.string "A Pokémon I've never seen before\n"
	.string "fell out of the tree when I used\l"
	.string "Headbutt.\p"
	.string "I ought to use Headbutt in other\n"
	.string "places too.$"

Johto_IlexForest_Text_BugCatcherWayneSeen:
	.string "Don't sneak up on me like that!\p"
	.string "You frightened a Pokémon away!$"

Johto_IlexForest_Text_BugCatcherWayneBeaten:
	.string "I hadn't seen that Pokémon before…$"

