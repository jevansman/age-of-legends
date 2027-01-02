@ Age of Legends test 130: Kanto road blocks so you can't head for the wrong gym (tools/four_regions/kanto_roadblocks.py).
@ Each block lifts with the badge before it; the objects use that badge flag as their hide flag.

AoL_EventScript_KantoBlock_RoadWorks1::
	msgbox AoL_Text_KantoBlock_RoadWorks1, MSGBOX_NPC
	end

AoL_EventScript_KantoBlock_RoadWorks2::
	msgbox AoL_Text_KantoBlock_RoadWorks2, MSGBOX_NPC
	end

AoL_EventScript_KantoBlock_Rockslide::
	msgbox AoL_Text_KantoBlock_Rockslide, MSGBOX_SIGN
	end

AoL_EventScript_KantoBlock_Tower::
	msgbox AoL_Text_KantoBlock_Tower, MSGBOX_NPC
	end

AoL_EventScript_KantoBlock_SaffronGrunt::
	msgbox AoL_Text_KantoBlock_SaffronGrunt, MSGBOX_NPC
	end

AoL_EventScript_KantoBlock_PowerPlant::
	msgbox AoL_Text_KantoBlock_PowerPlant, MSGBOX_NPC
	end

AoL_EventScript_KantoBlock_StormTransition::
	call_if_unset FLAG_KANTO_BADGE06_GET, AoL_EventScript_KantoBlock_Storm
	end

AoL_EventScript_KantoBlock_Storm::
	setweather WEATHER_RAIN_THUNDERSTORM
	return

@ from GetInteractedWaterScript when FourRegions_SeaTooRough()
AoL_EventScript_KantoBlock_SeaTooRough::
	lockall
	msgbox AoL_Text_KantoBlock_SeaTooRough, MSGBOX_DEFAULT
	releaseall
	end

AoL_Text_KantoBlock_RoadWorks1:
	.string "Sorry, the road's closed!\p"
	.string "We're digging up the path to\n"
	.string "Route 5 to fix the drainage in\l"
	.string "the Underground Path.\p"
	.string "Should be done in a day or two.$"

AoL_Text_KantoBlock_RoadWorks2:
	.string "Mind the trench! Nobody gets\n"
	.string "past until we've finished.$"

AoL_Text_KantoBlock_Rockslide:
	.string "A rockslide has buried the road\n"
	.string "to Lavender Town.\p"
	.string "Nobody's getting through here\n"
	.string "for a while.$"

AoL_Text_KantoBlock_Tower:
	.string "The spirits in the Tower are\n"
	.string "terribly restless...\p"
	.string "No one may enter until they've\n"
	.string "been calmed.$"

AoL_Text_KantoBlock_SaffronGrunt:
	.string "Hey! Saffron City's closed.\n"
	.string "Team Rocket business.\p"
	.string "Beat it, kid!$"

AoL_Text_KantoBlock_SaffronOpen:
	.string "Those Team Rocket thugs ran off\n"
	.string "when Koga's ninja turned up.\p"
	.string "Saffron City's open again.\n"
	.string "Go right on through!$"

AoL_Text_KantoBlock_PowerPlant:
	.string "The Power Plant's shut down with\n"
	.string "an electrical fault.\p"
	.string "It's locked out and tagged out.\n"
	.string "Nobody goes in until it's safe.$"

AoL_Text_KantoBlock_SeaTooRough:
	.string "A storm is churning up the sea\n"
	.string "to the south.\p"
	.string "It's far too rough to Surf out\n"
	.string "there right now.$"

AoL_Text_KantoBlock_MistyWayOpen:
	.string "Oh, and the road crew south of\n"
	.string "town finished up today.\p"
	.string "Route 5's open, so you can head\n"
	.string "for Vermilion City!\p"
	.string "The old road's still fenced off, so\n"
	.string "cut through the house Team Rocket\l"
	.string "broke into. Its back door is open.$"

AoL_Text_KantoBlock_SurgeWayOpen:
	.string "Hey, kid! My old army buddies\n"
	.string "cleared that rockslide south of\l"
	.string "Rock Tunnel for ya.\p"
	.string "That's the way to Lavender Town\n"
	.string "and Celadon City!$"

AoL_Text_KantoBlock_ErikaWayOpen:
	.string "I'll have flowers from my garden\n"
	.string "sent to the Pokémon Tower in\l"
	.string "Lavender Town.\p"
	.string "They always calm restless\n"
	.string "spirits. You may go in now.$"

AoL_Text_KantoBlock_KogaWayOpen:
	.string "Fwahahaha! One more thing.\p"
	.string "My ninja have chased Team\n"
	.string "Rocket away from Saffron City's\l"
	.string "gates. See what they were\l"
	.string "hiding in there.$"

AoL_Text_KantoBlock_SabrinaWayOpen:
	.string "I foresaw it the moment you won.\p"
	.string "The storm over the southern sea\n"
	.string "is passing. Cinnabar Island\l"
	.string "awaits you.$"
