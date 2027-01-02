OlivineCity_Lighthouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OlivineCity_Lighthouse_OnTransition
	.byte 0

@ Test 122: TEAM ROCKET and AMPHY in the lamp room (age_of_legends_johto_t122.inc)
OlivineCity_Lighthouse_OnTransition:
	call AoL_EventScript_LighthouseSetup
	end

OlivineCity_Lighthouse_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_OlivineLighthouse_Text_1FPokefanF, MSGBOX_DEFAULT
	release
	end

OlivineCity_Lighthouse_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_OlivineLighthouse_Text_1FSailor, MSGBOX_DEFAULT
	release
	end

OlivineCity_Lighthouse_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_HUEY, Johto_OlivineLighthouse_Text_SailorHueySeen, Johto_OlivineLighthouse_Text_SailorHueyBeaten, AoL_EventScript_TrainerGift_JOHTO_HUEY
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, OlivineCity_Lighthouse_EventScript_Trainer3_Rematch
	msgbox Johto_OlivineLighthouse_Text_SailorHueyAfter, MSGBOX_AUTOCLOSE
	end

OlivineCity_Lighthouse_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_HUEY, Johto_OlivineLighthouse_Text_SailorHueySeen, Johto_OlivineLighthouse_Text_SailorHueyBeaten
	msgbox Johto_OlivineLighthouse_Text_SailorHueyAfter, MSGBOX_AUTOCLOSE
	end

OlivineCity_Lighthouse_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_ALFRED, Johto_OlivineLighthouse_Text_GentlemanAlfredSeen, Johto_OlivineLighthouse_Text_GentlemanAlfredBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, OlivineCity_Lighthouse_EventScript_Trainer4_Rematch
	msgbox Johto_OlivineLighthouse_Text_GentlemanAlfredAfter, MSGBOX_AUTOCLOSE
	end

OlivineCity_Lighthouse_EventScript_Trainer4_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_ALFRED, Johto_OlivineLighthouse_Text_GentlemanAlfredSeen, Johto_OlivineLighthouse_Text_GentlemanAlfredBeaten
	msgbox Johto_OlivineLighthouse_Text_GentlemanAlfredAfter, MSGBOX_AUTOCLOSE
	end

OlivineCity_Lighthouse_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_TERRELL, Johto_OlivineLighthouse_Text_SailorTerrellSeen, Johto_OlivineLighthouse_Text_SailorTerrellBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, OlivineCity_Lighthouse_EventScript_Trainer5_Rematch
	msgbox Johto_OlivineLighthouse_Text_SailorTerrellAfter, MSGBOX_AUTOCLOSE
	end

OlivineCity_Lighthouse_EventScript_Trainer5_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_TERRELL, Johto_OlivineLighthouse_Text_SailorTerrellSeen, Johto_OlivineLighthouse_Text_SailorTerrellBeaten
	msgbox Johto_OlivineLighthouse_Text_SailorTerrellAfter, MSGBOX_AUTOCLOSE
	end

OlivineCity_Lighthouse_EventScript_Trainer6::
	trainerbattle_single TRAINER_JOHTO_THEO, Johto_OlivineLighthouse_Text_BirdKeeperTheoSeen, Johto_OlivineLighthouse_Text_BirdKeeperTheoBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, OlivineCity_Lighthouse_EventScript_Trainer6_Rematch
	msgbox Johto_OlivineLighthouse_Text_BirdKeeperTheoAfter, MSGBOX_AUTOCLOSE
	end

OlivineCity_Lighthouse_EventScript_Trainer6_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_THEO, Johto_OlivineLighthouse_Text_BirdKeeperTheoSeen, Johto_OlivineLighthouse_Text_BirdKeeperTheoBeaten
	msgbox Johto_OlivineLighthouse_Text_BirdKeeperTheoAfter, MSGBOX_AUTOCLOSE
	end

OlivineCity_Lighthouse_EventScript_Trainer7::
	trainerbattle_single TRAINER_JOHTO_PRESTON, Johto_OlivineLighthouse_Text_GentlemanPrestonSeen, Johto_OlivineLighthouse_Text_GentlemanPrestonBeaten, AoL_EventScript_TrainerGift_JOHTO_PRESTON
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, OlivineCity_Lighthouse_EventScript_Trainer7_Rematch
	msgbox Johto_OlivineLighthouse_Text_GentlemanPrestonAfter, MSGBOX_AUTOCLOSE
	end

OlivineCity_Lighthouse_EventScript_Trainer7_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_PRESTON, Johto_OlivineLighthouse_Text_GentlemanPrestonSeen, Johto_OlivineLighthouse_Text_GentlemanPrestonBeaten
	msgbox Johto_OlivineLighthouse_Text_GentlemanPrestonAfter, MSGBOX_AUTOCLOSE
	end

OlivineCity_Lighthouse_EventScript_Trainer8::
	trainerbattle_single TRAINER_JOHTO_KENT, Johto_OlivineLighthouse_Text_SailorKentSeen, Johto_OlivineLighthouse_Text_SailorKentBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, OlivineCity_Lighthouse_EventScript_Trainer8_Rematch
	msgbox Johto_OlivineLighthouse_Text_SailorKentAfter, MSGBOX_AUTOCLOSE
	end

OlivineCity_Lighthouse_EventScript_Trainer8_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_KENT, Johto_OlivineLighthouse_Text_SailorKentSeen, Johto_OlivineLighthouse_Text_SailorKentBeaten
	msgbox Johto_OlivineLighthouse_Text_SailorKentAfter, MSGBOX_AUTOCLOSE
	end

OlivineCity_Lighthouse_EventScript_Trainer9::
	trainerbattle_single TRAINER_JOHTO_CONNIE, Johto_OlivineLighthouse_Text_LassConnieSeen, Johto_OlivineLighthouse_Text_LassConnieBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, OlivineCity_Lighthouse_EventScript_Trainer9_Rematch
	msgbox Johto_OlivineLighthouse_Text_LassConnieAfter, MSGBOX_AUTOCLOSE
	end

OlivineCity_Lighthouse_EventScript_Trainer9_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_CONNIE, Johto_OlivineLighthouse_Text_LassConnieSeen, Johto_OlivineLighthouse_Text_LassConnieBeaten
	msgbox Johto_OlivineLighthouse_Text_LassConnieAfter, MSGBOX_AUTOCLOSE
	end

OlivineCity_Lighthouse_EventScript_Trainer10::
	trainerbattle_single TRAINER_JOHTO_DENIS, Johto_OlivineLighthouse_Text_BirdKeeperDenisSeen, Johto_OlivineLighthouse_Text_BirdKeeperDenisBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, OlivineCity_Lighthouse_EventScript_Trainer10_Rematch
	msgbox Johto_OlivineLighthouse_Text_BirdKeeperDenisAfter, MSGBOX_AUTOCLOSE
	end

OlivineCity_Lighthouse_EventScript_Trainer10_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_DENIS, Johto_OlivineLighthouse_Text_BirdKeeperDenisSeen, Johto_OlivineLighthouse_Text_BirdKeeperDenisBeaten
	msgbox Johto_OlivineLighthouse_Text_BirdKeeperDenisAfter, MSGBOX_AUTOCLOSE
	end

OlivineCity_Lighthouse_EventScript_Trainer11::
	trainerbattle_single TRAINER_JOHTO_ERNEST, Johto_OlivineLighthouse_Text_SailorErnestSeen, Johto_OlivineLighthouse_Text_SailorErnestBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, OlivineCity_Lighthouse_EventScript_Trainer11_Rematch
	msgbox Johto_OlivineLighthouse_Text_SailorErnestAfter, MSGBOX_AUTOCLOSE
	end

OlivineCity_Lighthouse_EventScript_Trainer11_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_ERNEST, Johto_OlivineLighthouse_Text_SailorErnestSeen, Johto_OlivineLighthouse_Text_SailorErnestBeaten
	msgbox Johto_OlivineLighthouse_Text_SailorErnestAfter, MSGBOX_AUTOCLOSE
	end

Johto_OlivineLighthouse_Text_1FPokefanF:
	.string "In the past, Pokémon used to light\n"
	.string "the sea around Olivine at night.\p"
	.string "The Lighthouse was built in honor\n"
	.string "of those noble Pokémon.$"

Johto_OlivineLighthouse_Text_1FSailor:
	.string "People train at this Lighthouse.\p"
	.string "It's not easy to climb with all\n"
	.string "the Trainers waiting inside.$"

Johto_OlivineLighthouse_Text_SailorHueyAfter:
	.string "What power! How would you like\n"
	.string "to sail the seas with me?$"

Johto_OlivineLighthouse_Text_SailorHueySeen:
	.string "Men of the sea are always\n"
	.string "spoiling for a good fight!$"

Johto_OlivineLighthouse_Text_SailorHueyBeaten:
	.string "Urf!\n"
	.string "I lose!$"

Johto_OlivineLighthouse_Text_GentlemanAlfredAfter:
	.string "Up top is a Pokémon that keeps\n"
	.string "the Lighthouse lit.\p"
	.string "But I hear that it's sick now,\n"
	.string "and can't be cured normally.$"

Johto_OlivineLighthouse_Text_GentlemanAlfredSeen:
	.string "Hm? This is no place\n"
	.string "for playing.$"

Johto_OlivineLighthouse_Text_GentlemanAlfredBeaten:
	.string "Ah! I can see that you're\n"
	.string "serious.$"

Johto_OlivineLighthouse_Text_SailorTerrellAfter:
	.string "Every time I return to Olivine,\n"
	.string "I visit the Gym.\p"
	.string "The Gym Leader’s Pokémon type\n"
	.string "changed without me noticing.$"

Johto_OlivineLighthouse_Text_SailorTerrellSeen:
	.string "Sailors are both kind and strong.\n"
	.string "How about you?$"

Johto_OlivineLighthouse_Text_SailorTerrellBeaten:
	.string "You are both kind and strong…$"

Johto_OlivineLighthouse_Text_BirdKeeperTheoAfter:
	.string "How the heck do you go up?\p"
	.string "I want to visit the sick Pokémon,\n"
	.string "but I can't get up there…$"

Johto_OlivineLighthouse_Text_BirdKeeperTheoSeen:
	.string "Why are you here? Are you just\n"
	.string "going to gawk? I suggest you leave!$"

Johto_OlivineLighthouse_Text_BirdKeeperTheoBeaten:
	.string "You really are concerned about\n"
	.string "the sick Pokémon…$"

Johto_OlivineLighthouse_Text_GentlemanPrestonAfter:
	.string "Jasmine used to use Rock-type\n"
	.string "Pokémon like Onix.$"

Johto_OlivineLighthouse_Text_GentlemanPrestonSeen:
	.string "I travel the world to train my\n"
	.string "Pokémon. I wish to battle you.$"

Johto_OlivineLighthouse_Text_GentlemanPrestonBeaten:
	.string "…sigh… I must train some more…$"

Johto_OlivineLighthouse_Text_SailorKentAfter:
	.string "Speaking of sick, I've heard there's\n"
	.string "a good Pharmacy in Cianwood.$"

Johto_OlivineLighthouse_Text_SailorKentSeen:
	.string "Jasmine must be worried sick about\n"
	.string "the Pokémon here.\p"
	.string "She won't even smile these days.$"

Johto_OlivineLighthouse_Text_SailorKentBeaten:
	.string "I can't manage a smile either…$"

Johto_OlivineLighthouse_Text_LassConnieAfter:
	.string "Right. Anybody would be worried if\n"
	.string "his or her own Pokémon were hurt.\p"
	.string "I'll pray for the Pokémon here, so\n"
	.string "Jasmine can come back to the Gym.$"

Johto_OlivineLighthouse_Text_LassConnieSeen:
	.string "Jasmine is this city's Gym Leader.\p"
	.string "I mean to bring her back with me.\p"
	.string "Nobody had better get in my way!$"

Johto_OlivineLighthouse_Text_LassConnieBeaten:
	.string "Aaack! My Pokémon!$"

Johto_OlivineLighthouse_Text_BirdKeeperDenisAfter:
	.string "My Pokémon learned how to use Fly in\n"
	.string "Cianwood.\p"
	.string "Well, since I'm a loser, I'll Fly\n"
	.string "across the sea…$"

Johto_OlivineLighthouse_Text_BirdKeeperDenisSeen:
	.string "We're pretty high up here. My bird\n"
	.string "Pokémon are in prime form.$"

Johto_OlivineLighthouse_Text_BirdKeeperDenisBeaten:
	.string "Oops… They crashed…$"

Johto_OlivineLighthouse_Text_SailorErnestAfter:
	.string "A Gym Leader isn't just about being\n"
	.string "strong.\p"
	.string "A Leader also needs to be\n"
	.string "compassionate.$"

Johto_OlivineLighthouse_Text_SailorErnestSeen:
	.string "I wanted to battle Jasmine, but she's\n"
	.string "not up to it now.\p"
	.string "So, how about you?$"

Johto_OlivineLighthouse_Text_SailorErnestBeaten:
	.string "Whoa, whoa. You're overwhelming!$"

