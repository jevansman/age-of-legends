RuinsOfAlph_PuzzleAndRewardChambers_MapScripts::
	.byte 0

RuinsOfAlph_PuzzleAndRewardChambers_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_RuinsOfAlph_PuzzleAndRewardChambers_Text_Receptionist1, MSGBOX_DEFAULT
	release
	end

Johto_RuinsOfAlph_PuzzleAndRewardChambers_Text_Receptionist1:
	.string "Welcome to this chamber.\p"
	.string "The stone panel shows a Pokémon drawn\n"
	.string "by the ancients.\p"
	.string "Our scientists got the inner doors\n"
	.string "open, in all four chambers.\p"
	.string "Go on through. Mind the pit at the\n"
	.string "back, though.$"

