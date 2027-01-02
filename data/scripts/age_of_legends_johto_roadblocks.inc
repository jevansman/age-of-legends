@ Age of Legends test 134: Johto road blocks so the gyms go in order (tools/four_regions/johto_roadblocks.py).
@ Each block lifts with the badge before it; the objects use that badge flag as their hide flag.

AoL_EventScript_JohtoBlock_Flock::
	lock
	playmoncry SPECIES_PIDGEOTTO, CRY_MODE_NORMAL
	msgbox AoL_Text_JohtoBlock_Flock, MSGBOX_DEFAULT
	waitmoncry
	release
	end

AoL_EventScript_JohtoBlock_RuinsTunnel::
	msgbox AoL_Text_JohtoBlock_RuinsTunnel, MSGBOX_NPC
	end

AoL_EventScript_JohtoBlock_BugSurvey::
	msgbox AoL_Text_JohtoBlock_BugSurvey, MSGBOX_NPC
	end

AoL_EventScript_JohtoBlock_Miltank::
	lock
	playmoncry SPECIES_MILTANK, CRY_MODE_NORMAL
	msgbox AoL_Text_JohtoBlock_Miltank, MSGBOX_DEFAULT
	waitmoncry
	release
	end

AoL_EventScript_JohtoBlock_FallenTree::
	msgbox AoL_Text_JohtoBlock_FallenTree, MSGBOX_SIGN
	end

AoL_EventScript_JohtoBlock_Woodcutter::
	msgbox AoL_Text_JohtoBlock_Woodcutter, MSGBOX_NPC
	end

AoL_EventScript_JohtoBlock_Fog::
	msgbox AoL_Text_JohtoBlock_Fog, MSGBOX_NPC
	end

AoL_EventScript_JohtoBlock_Lookout::
	msgbox AoL_Text_JohtoBlock_Lookout, MSGBOX_NPC
	end

AoL_EventScript_JohtoBlock_Herd::
	lock
	playmoncry SPECIES_PILOSWINE, CRY_MODE_NORMAL
	msgbox AoL_Text_JohtoBlock_Herd, MSGBOX_DEFAULT
	waitmoncry
	release
	end

AoL_EventScript_JohtoBlock_Landslide::
	msgbox AoL_Text_JohtoBlock_Landslide, MSGBOX_NPC
	end

AoL_EventScript_JohtoBlock_CaveIn::
	msgbox AoL_Text_JohtoBlock_CaveIn, MSGBOX_NPC
	end

AoL_Text_JohtoBlock_Flock:
	.string "A flock of Pidgey and Pidgeotto\n"
	.string "is roosting right on the path.\p"
	.string "They all wear Violet Gym bands.\n"
	.string "They won't budge for anyone but\l"
	.string "Falkner.$"

AoL_Text_JohtoBlock_RuinsTunnel:
	.string "This tunnel runs down into\n"
	.string "Union Cave.\p"
	.string "The lab is surveying it for\n"
	.string "Unown carvings. Nobody goes in\l"
	.string "until we're finished, sorry!$"

AoL_Text_JohtoBlock_BugSurvey:
	.string "Shh! Rare Bug Pokémon are\n"
	.string "hatching in Ilex Forest.\p"
	.string "Bugsy's closed the forest till\n"
	.string "his survey's done. Sorry!$"

AoL_Text_JohtoBlock_Miltank:
	.string "A Miltank is fast asleep in the\n"
	.string "doorway. Zzz... Moo...\p"
	.string "Its collar says: Whitney.$"

AoL_Text_JohtoBlock_FallenTree:
	.string "A huge tree has come down right\n"
	.string "across the path.\p"
	.string "It's far too big to move, and\n"
	.string "Cut won't get through a trunk\l"
	.string "that size.$"

AoL_Text_JohtoBlock_Woodcutter:
	.string "Huff... The storm brought this\n"
	.string "huge one down across the path.\p"
	.string "I'm sawing it up for the\n"
	.string "charcoal kiln in Azalea.\p"
	.string "It'll take me a while yet!$"

AoL_Text_JohtoBlock_Fog:
	.string "Sorry, Route 38's closed.\p"
	.string "A thick sea fog has rolled up\n"
	.string "from Olivine. You can't see your\l"
	.string "hand in front of your face.\p"
	.string "It'll clear when the weather\n"
	.string "turns, same as the storm at sea.$"

AoL_Text_JohtoBlock_Lookout:
	.string "This is the Route 42 gate, and\n"
	.string "it's closed! Official business!\p"
	.string "...What? I'm a guard! Totally!\n"
	.string "Nothing to see here, kid.$"

AoL_Text_JohtoBlock_Herd:
	.string "A herd of Piloswine and Swinub\n"
	.string "is rooting for food in the road.\p"
	.string "They're far too heavy to push.\n"
	.string "They belong to Pryce, it seems.$"

AoL_Text_JohtoBlock_Landslide:
	.string "Whoa, hold it! The cliffs on\n"
	.string "Route 46 came down in a quake.\p"
	.string "We're clearing the path from\n"
	.string "the Blackthorn end. It'll take\l"
	.string "a good while yet.$"

AoL_Text_JohtoBlock_CaveIn:
	.string "The quake brought this tunnel\n"
	.string "down. I'm digging through to\l"
	.string "the Blackthorn side.\p"
	.string "It's slow going, though!$"

AoL_Text_JohtoBlock_FalknerWayOpen:
	.string "My flock has been roosting on\n"
	.string "Route 32. I've called them\l"
	.string "home. The road south is clear.$"

AoL_Text_JohtoBlock_BugsyWayOpen:
	.string "My survey in Ilex Forest is\n"
	.string "finished, thanks to our battle.\p"
	.string "The forest gate is open again!$"

AoL_Text_JohtoBlock_WhitneyWayOpen:
	.string "Oh! My Miltank wandered off to\n"
	.string "the Route 35 gate again.\p"
	.string "I'll go and fetch her. The way\n"
	.string "north is all yours!\p"
	.string "Oh, and they've finally sawn up\n"
	.string "that tree on Route 36.$"

AoL_Text_JohtoBlock_MortyWayOpen:
	.string "The fog that rolled up from the\n"
	.string "sea has lifted. I sensed it.\p"
	.string "The road west to Olivine is\n"
	.string "open, and the waves have dropped\l"
	.string "enough to Surf.\p"
	.string "But a storm still hangs over the\n"
	.string "Whirl Islands. Something out there\l"
	.string "is troubling the sea.$"

AoL_Text_JohtoBlock_JasmineWayOpen:
	.string "Those men in black at the Route\n"
	.string "42 gate have run off east,\l"
	.string "toward Mahogany.\p"
	.string "Please be careful...$"

AoL_Text_JohtoBlock_PryceWayOpen:
	.string "My Piloswine have wandered home\n"
	.string "from the east road.\p"
	.string "And I hear the Hikers have dug\n"
	.string "out Route 46 and Dark Cave.$"

@ test 134: the ship to OLIVINE only runs once you've walked there (FourRegions_EventScript_FerryNotYet)
AoL_Text_JohtoBlock_FerryOlivine:
	.string "The S.S. Aqua to Olivine is laid\n"
	.string "up. There's a storm off Johto's\l"
	.string "coast.\p"
	.string "Once you've made it to Olivine\n"
	.string "on foot, we'll sail there again!$"

@ test 136: Slowpoke Well could be skipped entirely, and it's
@ the only thing that sets FLAG_AOL_BEASTS_ROAMING (Raikou, Entei and Suicune roam). A Rocket grunt now stands on
@ Azalea's west gate mat, the only way on to Ilex Forest, until the Well scene sets that flag.
AoL_EventScript_AzaleaWellRocket::
	msgbox AoL_Text_AzaleaWellRocket, MSGBOX_NPC
	end

AoL_Text_AzaleaWellRocket:
	.string "Beat it, kid! Team Rocket's got\n"
	.string "business in the Slowpoke Well.\p"
	.string "Nobody goes through to Ilex Forest\n"
	.string "till we're done. Boss's orders!$"

@ test 136: the Sinnoh Cycling Road guards tell a player with no bike at all where Kanto's is
AoL_EventScript_NoBikeHint::
	checkitem ITEM_BICYCLE
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_NopReturn
	checkitem ITEM_MACH_BIKE
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_NopReturn
	checkitem ITEM_ACRO_BIKE
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_NopReturn
	msgbox AoL_Text_NoBikeHint, MSGBOX_DEFAULT
	return

AoL_Text_NoBikeHint:
	.string "No Bicycle? The Bike Shop in\n"
	.string "Cerulean City, over in Kanto, swaps\l"
	.string "Bike Vouchers for them.\p"
	.string "Bill on Route 25 might have one\n"
	.string "lying around!$"
