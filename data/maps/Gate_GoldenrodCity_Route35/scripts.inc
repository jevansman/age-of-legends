Gate_GoldenrodCity_Route35_MapScripts::
	.byte 0

Gate_GoldenrodCity_Route35_EventScript_Chat1::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_BADGE03_GET, Gate_GoldenrodCity_Route35_EventScript_Chat1TreeGone
	msgbox Johto_Route35GoldenrodGate_Text_PokefanF_TreeBlocking, MSGBOX_DEFAULT
	release
	end

Gate_GoldenrodCity_Route35_EventScript_Chat1TreeGone:
	msgbox Johto_Route35GoldenrodGate_Text_PokefanF_TreeGone, MSGBOX_DEFAULT
	release
	end

Gate_GoldenrodCity_Route35_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_Route35GoldenrodGate_Text_Fisher, MSGBOX_DEFAULT
	release
	end

Johto_Route35GoldenrodGate_Text_PokefanF_TreeBlocking:
	.string "A huge tree is blocking the road\n"
	.string "on Route 36.\p"
	.string "The storm knocked it down. There's a\n"
	.string "man sawing it up, but it's slow work.$"

@ test 224: once the way is clear (Whitney's Badge)
Johto_Route35GoldenrodGate_Text_PokefanF_TreeGone:
	.string "They've cleared that huge tree off\n"
	.string "Route 36 at last!\p"
	.string "I can finally visit my friend in\n"
	.string "Ecruteak City.$"

Johto_Route35GoldenrodGate_Text_Fisher:
	.string "I wonder how many kinds of Pokémon\n"
	.string "there are in the world.\p"
	.string "Three years ago, Prof. Oak said that\n"
	.string "there were 150 different kinds.\p"
	.string "But recently I heard there's\n"
	.string "over 400!$"

