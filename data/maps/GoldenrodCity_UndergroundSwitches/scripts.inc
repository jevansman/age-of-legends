GoldenrodCity_UndergroundSwitches_MapScripts::
	.byte 0

GoldenrodCity_UndergroundSwitches_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_DUNCAN, Johto_GoldenrodUnderground_Text_BurglarDuncanSeen, Johto_GoldenrodUnderground_Text_BurglarDuncanBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, GoldenrodCity_UndergroundSwitches_EventScript_Trainer1_Rematch
	msgbox Johto_GoldenrodUnderground_Text_BurglarDuncanAfter, MSGBOX_AUTOCLOSE
	end

GoldenrodCity_UndergroundSwitches_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_DUNCAN, Johto_GoldenrodUnderground_Text_BurglarDuncanSeen, Johto_GoldenrodUnderground_Text_BurglarDuncanBeaten
	msgbox Johto_GoldenrodUnderground_Text_BurglarDuncanAfter, MSGBOX_AUTOCLOSE
	end

GoldenrodCity_UndergroundSwitches_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_EDDIE, Johto_GoldenrodUnderground_Text_BurglarEddieSeen, Johto_GoldenrodUnderground_Text_BurglarEddieBeaten, AoL_EventScript_TrainerGift_JOHTO_EDDIE
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, GoldenrodCity_UndergroundSwitches_EventScript_Trainer2_Rematch
	msgbox Johto_GoldenrodUnderground_Text_BurglarEddieAfter, MSGBOX_AUTOCLOSE
	end

GoldenrodCity_UndergroundSwitches_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_EDDIE, Johto_GoldenrodUnderground_Text_BurglarEddieSeen, Johto_GoldenrodUnderground_Text_BurglarEddieBeaten
	msgbox Johto_GoldenrodUnderground_Text_BurglarEddieAfter, MSGBOX_AUTOCLOSE
	end

Johto_GoldenrodUnderground_Text_BurglarDuncanAfter:
	.string "Steal and sell! That's basic in\n"
	.string "crime, kid!$"

Johto_GoldenrodUnderground_Text_BurglarDuncanSeen:
	.string "Fork over your goodies!$"

Johto_GoldenrodUnderground_Text_BurglarDuncanBeaten:
	.string "Mercy!$"

Johto_GoldenrodUnderground_Text_BurglarEddieAfter:
	.string "Underground Warehouse?\p"
	.string "What do you want to go there for?\p"
	.string "There's nothing down there.$"

Johto_GoldenrodUnderground_Text_BurglarEddieSeen:
	.string "They ditched this project before they\n"
	.string "finished.\p"
	.string "I'm searching for leftover loot.$"

Johto_GoldenrodUnderground_Text_BurglarEddieBeaten:
	.string "Over the top!$"


@ Playtest fix (weekend playtest, test 188): this HeartGold room's shutters are closed tiles with no switch
@ scripts, so the warehouse (the real Director and the Card Key) could not be reached. The middle shutters
@ (15,7)-(15,8) and (15,11)-(15,12) are open floor in the layout now (map.bin); the other shutters stay shut.
