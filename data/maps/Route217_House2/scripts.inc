Route217_House2_MapScripts::
	.byte 0

Route217_House2_EventScript_PtNpc1::
	@ Age of Legends test 137: the Icicle Plate is Kanto's now (Rocket digs it out of Seafoam), so this hiker
	@ just talks about the blizzard.
	lock
	faceplayer
	msgbox Route217_House2_Text_AoLIciclePlateTaken, MSGBOX_DEFAULT
	release
	end

Route217_House2_Text_AoLIciclePlateTaken:
	.string "While I was fighting my way through the\n"
	.string "blizzard, I walked in a circle for an\l"
	.string "hour without knowing it.\p"
	.string "If you're heading north to Snowpoint,\n"
	.string "stay close to the trees.\l"
	.string "They'll keep you on the path.$"
