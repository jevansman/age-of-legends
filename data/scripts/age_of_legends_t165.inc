@ ================================================================ Age of Legends test 165: the three rifts
@ (design note)
@ character entering giratinas portal too and see the distortion world. i want dialga palkia and giratina to heal back
@ up to max hp after hitting red health or 0 health and transform into their origin forms mid battle too ... only when
@ youre battling them to catch them. i also want route 224 to revert back to normal after defeating and obtaining
@ palkia ... the portals should not be there permanantly the whole game they should appear after obtaining mew two
@ and disappear after obtaining the pokemon inside."
@
@ - Palkia: the tear at the end of Route 224's land bridge (Flower Paradise, 15,8) -> MAP_AOL_SPACE_RIFT.
@ - Dialga (MY CALL, no spot was ever picked): Celestic Town's ruins, in front of the old painting (9,3) ->
@   MAP_AOL_TIME_RIFT.
@ - Giratina: Turnback Cave's altar room, where the boulder sits in front of the carvings (12,15) ->
@   MAP_AOL_DISTORTION_WORLD. GIRATINA no longer waits at the altar itself.
@ Open = you've been told about it and that Pokemon isn't yours yet (FLAG_SN_DONE_*). the author: Dialga
@ first: ROWAN rings once RAYQUAZA is yours and you've left Sky Pillar; with DIALGA caught CYNTHIA meets you in
@ Celestic's ruins about Route 224; with PALKIA caught LUCAS meets you on Route 224 about Turnback Cave.
@ (Was: Red has given you MEWTWO. MY CALL: Mewtwo no longer gates them; the chain starts at Rayquaza.)
@ src/aol_rifts.c swaps Route 224 / Seabreak Path / Flower Paradise to their torn layouts only while Palkia's is open.
@ The rift battles set FLAG_AOL_ORIGIN_BATTLE: at red HP (or a would-be KO) the trio takes its Origin Forme at full HP.
@ Every line here is a draft (README).

	.set AOL_RIFT_PALKIA, 0
	.set AOL_RIFT_DIALGA, 1
	.set AOL_RIFT_GIRATINA, 2

@ the battle itself (setwildbattle takes the species as a constant). Level 70; once you're World Champion every legend
@ battle is level 100 (src/aol_legend_builds.c).
	.macro aol_riftbattle species:req
	waitse
	playmoncry \species, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_AOL_ORIGIN_BATTLE
	setwildbattle \species, 70
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	waitstate
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	clearflag FLAG_AOL_ORIGIN_BATTLE
	specialvar VAR_RESULT, GetBattleOutcome
	.endm

AoL_EventScript_RiftNop::
	end

	.macro aol_ifriftshut rift:req, dest:req
	setvar VAR_0x8004, \rift
	specialvar VAR_RESULT, AoL_IsRiftOpen
	goto_if_eq VAR_RESULT, FALSE, \dest
	.endm

@ ---------------------------------------------------------------- stepping through
@ You're pulled in: the tear flares, the ground shakes, and you spin away (warpteleport spins you out and back in).
AoL_EventScript_RiftPullIn:
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	playse SE_M_TELEPORT
	aol_fx_shake 1, 14, 2
	delay 20
	return

AoL_EventScript_EnterSpaceRift::
	aol_ifriftshut AOL_RIFT_PALKIA, AoL_EventScript_RiftNop
	goto_if_unset FLAG_AOL_RIFT_PALKIA_OPENED, AoL_EventScript_RiftNop   @ test 168: its relic opens it
	lockall
	aol_fx_sparkles 15, 8, 8, 0, 0, 4, 28, 40, 3
	call AoL_EventScript_PortalPullIn   @ test 170: into the portal (age_of_legends_t169.inc)
	warpwhitefade MAP_AOL_SPACE_RIFT, 15, 35
	waitstate
	releaseall
	end

AoL_EventScript_EnterTimeRift::
	aol_ifriftshut AOL_RIFT_DIALGA, AoL_EventScript_RiftNop
	goto_if_unset FLAG_AOL_RIFT_DIALGA_OPENED, AoL_EventScript_RiftNop   @ test 168: its relic opens it
	lockall
	aol_fx_sparkles 10, 3, 8, 0, 1, 4, 28, 40, 3
	call AoL_EventScript_PortalPullIn   @ test 170: into the portal (age_of_legends_t169.inc)
	warpwhitefade MAP_AOL_TIME_RIFT, 25, 104   @ test 173: plains rows +39 (one map with Spear Pillar)
	waitstate
	releaseall
	end

AoL_EventScript_EnterDistortionWorld::
	aol_ifriftshut AOL_RIFT_GIRATINA, AoL_EventScript_RiftNop
	goto_if_unset FLAG_AOL_RIFT_GIRATINA_OPENED, AoL_EventScript_RiftNop   @ test 168: its relic opens it
	lockall
	aol_fx_sparkles 12, 15, 8, 0, 3, 4, 28, 40, 3
	call AoL_EventScript_PortalPullIn   @ test 170: into the portal (age_of_legends_t169.inc)
	warpwhitefade MAP_AOL_DISTORTION_WORLD, 17, 39
	waitstate
	releaseall
	end

@ ---------------------------------------------------------------- the tears on our side (open while the rift is)
@ Flower Paradise (its ON_FRAME VAR_TEMP_1 calls this; test 164's script, now only while the rift is open)
AoL_EventScript_PalkiaRiftOpen::
	setvar VAR_TEMP_1, 1
	goto AoL_EventScript_SpacePortalOurArrive   @ test 170: the portal itself is made in ON_RESUME

AoL_EventScript_CelesticRiftOpen::
	setvar VAR_TEMP_4, 1
	goto AoL_EventScript_TimePortalOurArrive   @ test 170: the portal itself is made in ON_RESUME

AoL_EventScript_TurnbackRiftOpen::
	setvar VAR_TEMP_4, 1
	goto AoL_EventScript_DistortionPortalOurArrive   @ test 170: the portal itself is made in ON_RESUME

@ Turnback Cave's ON_LOAD: the boulder in front of the carvings is gone while the portal is open
AoL_EventScript_TurnbackRiftLoad::
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_ne VAR_0x8008, 12, AoL_EventScript_TurnbackRiftLoadOpen
	goto_if_eq VAR_0x8009, 15, AoL_EventScript_TurnbackRiftLoadNoBoulder   @ test 170: you've just come back through it
AoL_EventScript_TurnbackRiftLoadOpen:
	aol_ifriftshut AOL_RIFT_GIRATINA, AoL_EventScript_RiftNop
	goto_if_unset FLAG_AOL_RIFT_GIRATINA_OPENED, AoL_EventScript_RiftNop   @ test 168: its relic opens it
AoL_EventScript_TurnbackRiftLoadNoBoulder:
	setmetatile 12, 15, 0x201, FALSE
	end

@ ---------------------------------------------------------------- the way home (always open from the inside)
AoL_EventScript_SpaceRiftOpenHome::
	setvar VAR_TEMP_4, 1
	goto AoL_EventScript_SpacePortalWorldArrive   @ test 170: the portal itself is made in ON_RESUME

AoL_EventScript_TimeRiftOpenHome::
	setvar VAR_TEMP_4, 1
	goto AoL_EventScript_TimePortalWorldArrive   @ test 170: the portal itself is made in ON_RESUME

AoL_EventScript_DistortionWorldOpenHome::
	setvar VAR_TEMP_4, 1
	goto AoL_EventScript_DistortionPortalWorldArrive   @ test 170: the portal itself is made in ON_RESUME

AoL_EventScript_SpaceRiftHome::
	lockall
	aol_fx_sparkles 15, 35, 8, 8, 0, 4, 28, 40, 3
	call AoL_EventScript_PortalPullIn   @ test 170
	warpwhitefade MAP_FLOWER_PARADISE, 15, 8
	waitstate
	releaseall
	end

@ (test 170: AoL_EventScript_SpaceRiftHomeR224 gone, Palkia's way home is always Flower Paradise)

AoL_EventScript_TimeRiftHome::
	lockall
	aol_fx_sparkles 25, 104, 8, 8, 1, 4, 28, 40, 3
	call AoL_EventScript_PortalPullIn   @ test 170
	warpwhitefade MAP_CELESTIC_TOWN_RUINS, 10, 3
	waitstate
	releaseall
	end

AoL_EventScript_DistortionHome::
	lockall
	aol_fx_sparkles 17, 39, 8, 8, 3, 4, 28, 40, 3
	call AoL_EventScript_PortalPullIn   @ test 170
	warpwhitefade MAP_TURNBACK_CAVE_GIRATINA_ROOM, 12, 15
	waitstate
	releaseall
	end

@ ---------------------------------------------------------------- arriving
AoL_EventScript_SpaceRiftOnTransition::
	clearflag FLAG_AOL_ORIGIN_BATTLE
	call_if_set FLAG_SN_DONE_PALKIA, AoL_EventScript_HideRiftPalkia
	end

AoL_EventScript_HideRiftPalkia:
	setflag FLAG_AOL_HIDE_RIFT_PALKIA
	return

AoL_EventScript_TimeRiftOnTransition::
	clearflag FLAG_AOL_ORIGIN_BATTLE
	call_if_set FLAG_SN_DONE_DIALGA, AoL_EventScript_HideRiftDialga
	end

AoL_EventScript_HideRiftDialga:
	setflag FLAG_AOL_HIDE_RIFT_DIALGA
	return

AoL_EventScript_DistortionWorldOnTransition::
	clearflag FLAG_AOL_ORIGIN_BATTLE
	call_if_set FLAG_SN_DONE_GIRATINA, AoL_EventScript_HideRiftGiratina
	end

AoL_EventScript_HideRiftGiratina:
	setflag FLAG_AOL_HIDE_RIFT_GIRATINA
	return

@ ---------------------------------------------------------------- the battles
@ Beaten, the legend accepts you (AoL_EventScript_LegendAccepts, test 138). Ran from: it stays where it is.
AoL_EventScript_RiftPalkia::
	lock
	faceplayer
	aol_riftbattle SPECIES_PALKIA
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, AoL_EventScript_RiftPalkiaJoins
	release
	end

AoL_EventScript_RiftPalkiaJoins:
	setvar VAR_0x8004, SPECIES_PALKIA
	call AoL_EventScript_LegendAccepts
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_RiftNoRoom
	setvar VAR_0x8004, ITEM_LUSTROUS_GLOBE
	setvar VAR_0x8005, SPECIES_PALKIA
	call AoL_EventScript_LegendRelic
	setflag FLAG_SN_DONE_PALKIA
	setflag FLAG_AOL_HIDE_RIFT_PALKIA
	release
	end

AoL_EventScript_RiftDialga::
	lock
	faceplayer
	aol_riftbattle SPECIES_DIALGA
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, AoL_EventScript_RiftDialgaJoins
	release
	end

AoL_EventScript_RiftDialgaJoins:
	setvar VAR_0x8004, SPECIES_DIALGA
	call AoL_EventScript_LegendAccepts
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_RiftNoRoom
	setvar VAR_0x8004, ITEM_ADAMANT_CRYSTAL
	setvar VAR_0x8005, SPECIES_DIALGA
	call AoL_EventScript_LegendRelic
	setflag FLAG_SN_DONE_DIALGA
	setflag FLAG_AOL_HIDE_RIFT_DIALGA
	release
	end

AoL_EventScript_RiftGiratina::
	lock
	faceplayer
	aol_riftbattle SPECIES_GIRATINA
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, AoL_EventScript_RiftGiratinaJoins
	release
	end

AoL_EventScript_RiftGiratinaJoins:
	setvar VAR_0x8004, SPECIES_GIRATINA
	call AoL_EventScript_LegendAccepts
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_RiftNoRoom
	setvar VAR_0x8004, ITEM_GRISEOUS_ORB
	setvar VAR_0x8005, SPECIES_GIRATINA
	call AoL_EventScript_LegendRelic
	setflag FLAG_SN_DONE_GIRATINA
	setflag FLAG_SN_HIDE_GIRATINA
	setflag FLAG_AOL_HIDE_RIFT_GIRATINA
	release
	end

@ They join in their base form, and their relic goes in the Bag: it (8004) comes off whoever has it (the lake legend, as a rule) and into the Bag, so there's still only
@ one of each. 8005 = the legend that just joined. Full Bag: Item Storage in the PC; that full too: it stays put.
AoL_EventScript_LegendRelic:
	copyvar VAR_0x8009, VAR_0x8004
	copyvar VAR_0x800A, VAR_0x8005
	bufferspeciesname STR_VAR_1, VAR_0x800A
	bufferitemname STR_VAR_2, VAR_0x8009
	msgbox AoL_Text_RelicShines, MSGBOX_DEFAULT
	checkitem VAR_0x8009
	goto_if_eq VAR_RESULT, TRUE, AoL_EventScript_LegendRelicToBag
	checkitemspace VAR_0x8009
	goto_if_eq VAR_RESULT, TRUE, AoL_EventScript_LegendRelicToBag
	addpcitem VAR_0x8009
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_LegendRelicStays
	copyvar VAR_0x8004, VAR_0x8009
	special AoL_TakeStoryItem
	msgbox AoL_Text_RelicToPC, MSGBOX_DEFAULT
	goto AoL_EventScript_LegendRelicTip

AoL_EventScript_LegendRelicToBag:
	copyvar VAR_0x8004, VAR_0x8009
	special AoL_TakeStoryItem
	giveitem VAR_0x8009
AoL_EventScript_LegendRelicTip:
	bufferspeciesname STR_VAR_1, VAR_0x800A
	bufferitemname STR_VAR_2, VAR_0x8009
	msgbox AoL_Text_RelicTip, MSGBOX_DEFAULT
	closemessage
	return

AoL_EventScript_LegendRelicStays:
	msgbox AoL_Text_RelicStays, MSGBOX_DEFAULT
	closemessage
	return

AoL_Text_RelicShines:
	.string "The {STR_VAR_2} shone brightly\n"
	.string "and came to {PLAYER}'s hand!$"

AoL_Text_RelicTip:
	.string "{STR_VAR_1} takes its Origin Forme\n"
	.string "while it holds the {STR_VAR_2}.$"

AoL_Text_RelicToPC:
	.string "The Bag is full, so the\n"
	.string "{STR_VAR_2} went to Item Storage\l"
	.string "in the PC.$"

AoL_Text_RelicStays:
	.string "But there's no room for it in the Bag\n"
	.string "or the PC, so it went back.$"

@ no room in the party or the PC: AoL_EventScript_LegendAccepts has said so; the legend stays for next time
AoL_EventScript_RiftNoRoom:
	release
	end

@ ---------------------------------------------------------------- the past: Rampardos and Bastiodon about
AoL_EventScript_TimeRiftRampardos::
	lock
	faceplayer
	playmoncry SPECIES_RAMPARDOS, CRY_MODE_NORMAL
	waitmoncry
	release
	end

AoL_EventScript_TimeRiftBastiodon::
	lock
	faceplayer
	playmoncry SPECIES_BASTIODON, CRY_MODE_NORMAL
	waitmoncry
	release
	end

@ ---------------------------------------------------------------- the stranded (drafts)
AoL_EventScript_DWMaxie::
	msgbox AoL_Text_DWMaxie, MSGBOX_NPC
	end

AoL_EventScript_DWArchie::
	msgbox AoL_Text_DWArchie, MSGBOX_NPC
	end

AoL_EventScript_DWGiovanni::
	msgbox AoL_Text_DWGiovanni, MSGBOX_NPC
	end

AoL_EventScript_DWCyrus::
	lock
	msgbox AoL_Text_DWCyrus, MSGBOX_DEFAULT
	release
	end

AoL_Text_DWMaxie:
	.string "Maxie: …There's no ground here.\n"
	.string "Not really.\p"
	.string "I spent my whole life wanting more\n"
	.string "land. Look where it got me.$"

AoL_Text_DWArchie:
	.string "Archie: Look at it. Water, running\n"
	.string "sideways, forever.\p"
	.string "It never reaches the sea.\n"
	.string "…Neither will I.$"

AoL_Text_DWGiovanni:
	.string "Giovanni: You.\p"
	.string "Come to watch, have you?\p"
	.string "Every place has a way out.\n"
	.string "I will find this one.$"

AoL_Text_DWCyrus:
	.string "Cyrus: A world without spirit.\n"
	.string "I wanted this.\p"
	.string "…It's so quiet.$"

@ ---------------------------------------------------------------- Route 224's stone, and the elder in Celestic's ruins
AoL_EventScript_R224Rift::
	aol_ifriftshut AOL_RIFT_PALKIA, AoL_EventScript_R224StoneQuiet
	msgbox AoL_Text_R224Rift, MSGBOX_SIGN
	end

AoL_EventScript_R224StoneQuiet:
	msgbox AoL_Text_R224StoneQuiet, MSGBOX_SIGN
	end

AoL_Text_R224StoneQuiet:
	.string "An old stone, worn smooth, where the\n"
	.string "sea seems to meet the sky.$"

AoL_EventScript_CelesticElderRift::
	lock
	faceplayer
	msgbox AoL_Text_CelesticElderRift, MSGBOX_DEFAULT
	release
	end

AoL_Text_CelesticElderRift:
	.string "Careful, child. Something at the end\n"
	.string "of this tunnel is pushing through\l"
	.string "from long, long ago.\p"
	.string "The stone gets older the further in\n"
	.string "you go. Then it isn't stone at all.\p"
	.string "There are bones in the walls that\n"
	.string "were never there before.\p"
	.string "And there's a beast at the far end.\n"
	.string "A Rampardos, like the old fossils…\l"
	.string "but alive.$"

@ ---------------------------------------------------------------- who tells you
AoL_EventScript_RowanCallRift::
	lockall
	delay 30
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_RowanCallRift
	call AoL_EventScript_PhoneHangUp
	setflag FLAG_AOL_RIFT_DIALGA_TOLD
	releaseall
	end

AoL_Text_RowanCallRift:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "Phone: Prof. Rowan\p"
	.string "Rowan: {PLAYER}. It's Rowan.\n"
	.string "Uxie, Mesprit and Azelf… all three\l"
	.string "chose you. Remarkable.\p"
	.string "And I don't think it's chance that\n"
	.string "something has gone wrong since.\p"
	.string "In Celestic Town. Inside the ruins,\n"
	.string "time itself is coming apart.\p"
	.string "The elder says the tunnel is older\n"
	.string "every day. Bones in the walls.\l"
	.string "Roars from the far end.\p"
	.string "Something there is trying to open,\n"
	.string "and can't.\p"
	.string "Azelf's Adamant Crystal… Take it\n"
	.string "to the end of that tunnel.\p"
	.string "I trust you. Go and see what is\n"
	.string "on the other side.$"

@ Celestic's ruins: back through the rip with DIALGA, CYNTHIA comes in from the entrance
AoL_EventScript_CelesticCynthiaCheck::
	setvar VAR_TEMP_6, 1
	goto_if_unset FLAG_SN_DONE_DIALGA, AoL_EventScript_RiftNop
	goto_if_set FLAG_AOL_RIFT_PALKIA_TOLD, AoL_EventScript_RiftNop
	lockall
	delay 30
	clearflag FLAG_AOL_HIDE_RIFT_CYNTHIA
	addobject LOCALID_AOL_RIFT_CYNTHIA
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	sn_walkto LOCALID_AOL_RIFT_CYNTHIA, 10, 5, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement LOCALID_AOL_RIFT_CYNTHIA
	msgbox AoL_Text_CelesticCynthiaRift, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_AOL_RIFT_CYNTHIA, 10, 19, SN_SPEED_NORMAL, DIR_SOUTH
	waitmovement LOCALID_AOL_RIFT_CYNTHIA
	removeobject LOCALID_AOL_RIFT_CYNTHIA
	setflag FLAG_AOL_HIDE_RIFT_CYNTHIA
	setflag FLAG_AOL_RIFT_PALKIA_TOLD
	releaseall
	end

AoL_Text_CelesticCynthiaRift:
	.string "Cynthia: {PLAYER}! Grandma said the\n"
	.string "crystal tore the air open, and you\l"
	.string "ran straight into it.\p"
	.string "…That was Dialga's roar, wasn't it?\n"
	.string "And you came back with it.\p"
	.string "Listen. There's something else.\p"
	.string "At the end of the long land bridge\n"
	.string "past Route 224, the sky's been\l"
	.string "coming apart. Space itself, torn.\p"
	.string "Mesprit's Lustrous Globe… I think\n"
	.string "that's the key to that one.$"

@ Flower Paradise: back through the rip with PALKIA, the sky mends and LUCAS runs up the path. (test 240: this
@ was on Route 224, but the land bridge goes the moment PALKIA is yours, so you were Surfing by then and LUCAS, stuck on
@ the cliffs, was never on the screen.)
AoL_EventScript_ParadiseLucasCheck::
	setvar VAR_TEMP_6, 1
	goto_if_unset FLAG_SN_DONE_PALKIA, AoL_EventScript_RiftNop
	goto_if_set FLAG_AOL_RIFT_GIRATINA_TOLD, AoL_EventScript_RiftNop
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_ge VAR_0x8009, 14, AoL_EventScript_RiftNop   @ only at the end of the path, where the rip was
	lockall
	delay 30
	clearflag FLAG_AOL_HIDE_RIFT_LUCAS
	addobject LOCALID_AOL_PARADISE_LUCAS
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	sn_walktoplayer LOCALID_AOL_PARADISE_LUCAS, SN_SPEED_FAST, 0, 0
	waitmovement LOCALID_AOL_PARADISE_LUCAS
	msgbox AoL_Text_R224LucasRift, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_AOL_PARADISE_LUCAS, 15, 17, SN_SPEED_NORMAL, DIR_SOUTH
	waitmovement LOCALID_AOL_PARADISE_LUCAS
	removeobject LOCALID_AOL_PARADISE_LUCAS
	setflag FLAG_AOL_HIDE_RIFT_LUCAS
	setflag FLAG_AOL_RIFT_GIRATINA_TOLD
	releaseall
	end

@ Route 224, for a save that had already left Flower Paradise before the change above: he rings you instead
AoL_EventScript_R224LucasCheck::
	setvar VAR_TEMP_6, 1
	goto_if_unset FLAG_SN_DONE_PALKIA, AoL_EventScript_RiftNop
	goto_if_set FLAG_AOL_RIFT_GIRATINA_TOLD, AoL_EventScript_RiftNop
	lockall
	delay 30
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_R224LucasRiftCall
	call AoL_EventScript_PhoneHangUp
	setflag FLAG_AOL_RIFT_GIRATINA_TOLD
	releaseall
	end

AoL_Text_R224LucasRiftCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "Phone: Lucas\p"
	.string "Lucas: {PLAYER}! The sky's back to\n"
	.string "normal! Was that you?\p"
	.string "…Palkia. You actually caught Palkia.\p"
	.string "OK, listen. Prof. Rowan's been\n"
	.string "getting reports from Route 214.\p"
	.string "Something's wrong in the old cave\n"
	.string "there. Turnback Cave.\p"
	.string "Hikers say it feels like the ground\n"
	.string "is pulling them down into it.\p"
	.string "Uxie had the Griseous Orb, right?\n"
	.string "Bring it. Be careful in there.$"

AoL_Text_R224LucasRift:
	.string "Lucas: {PLAYER}! The sky up here's\n"
	.string "back to normal! Was that you?\p"
	.string "…Palkia. You actually caught Palkia.\p"
	.string "OK, listen. Prof. Rowan's been\n"
	.string "getting reports from Route 214.\p"
	.string "Something's wrong in the old cave\n"
	.string "there. Turnback Cave.\p"
	.string "Hikers say it feels like the ground\n"
	.string "is pulling them down into it.\p"
	.string "Uxie had the Griseous Orb, right?\n"
	.string "Bring it. Be careful in there.$"

@ ---------------------------------------------------------------- the rest of the post-game legends
@ "we need similar hints towards all these post game legendaries" / "first time entering johto after receiving
@ mewtwo you get a story trigger leading you to go fight it and recieve it" / "same with the story trigger leading
@ you to go get hoens legendaries. (jirachi is a pure secret) deoxys requires raquaza to be brought owned and brought
@ to deoxys island which opens as a sailing point after retrieving rayquaza" / "make some cool stuff up".
@ src/four_regions.c FourRegions_GetPendingStoryScript decides when each of these plays.

@ Johto: GOLD (test 167: only once Raikou, Entei and Suicune are all caught), the first time you're out in Johto after Red gives you MEWTWO. Gold now waits on the Bell Tower roof
@ only after this call (the roof scene itself is test 138's).
AoL_EventScript_GoldCallHoOh::
	lockall
	delay 30
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_GoldCallHoOh
	call AoL_EventScript_PhoneHangUp
	setflag FLAG_AOL_HOOH_TOLD
	releaseall
	end

AoL_Text_GoldCallHoOh:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "Phone: Gold\p"
	.string "Gold: {PLAYER}! You're in Johto?\n"
	.string "Perfect timing.\p"
	.string "Last night every bell in the Bell\n"
	.string "Tower rang. Nobody touched them.\p"
	.string "This morning Ho-Oh was sitting on\n"
	.string "the roof. It hasn't moved since.\p"
	.string "It won't come to me. It just stares\n"
	.string "out past the town, waiting.\p"
	.string "Red told me about Mt. Silver. And\n"
	.string "word is you've got Raikou, Entei\l"
	.string "and Suicune now. All three.\p"
	.string "…I think it's waiting for you.\p"
	.string "Come to Ecruteak, and bring the\n"
	.string "three of them with you.\p"
	.string "The old stories say that's how\n"
	.string "it knows.$"

@ Hoenn: BRENDAN, the first time you're out in Hoenn after MEWTWO. Groudon and Kyogre only wait for you after it.
AoL_EventScript_BrendanCallTitans::
	lockall
	delay 30
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_BrendanCallTitans
	call AoL_EventScript_PhoneHangUp
	setflag FLAG_AOL_HOENN_TITANS_TOLD
	releaseall
	end

AoL_Text_BrendanCallTitans:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "Phone: Brendan\p"
	.string "Brendan: {PLAYER}! You're in Hoenn?\n"
	.string "Good. I need you.\p"
	.string "After the war, Groudon and Kyogre\n"
	.string "came home. Both of them.\p"
	.string "Mt. Chimney's been rumbling all week.\n"
	.string "Maxie's old hideout under it is full\l"
	.string "of fresh magma.\p"
	.string "And the sea over the Seafloor\n"
	.string "Cavern keeps boiling, then going\l"
	.string "still.\p"
	.string "They don't belong to anyone now.\p"
	.string "Steven would've wanted them with\n"
	.string "someone who'd never use them like\l"
	.string "Maxie and Archie did.\p"
	.string "That's you.$"

@ Hoenn: with GROUDON and KYOGRE both yours, the next time you're out in Hoenn the sky goes dark, Rayquaza roars
@ somewhere overhead, and Brendan rings straight after.
AoL_EventScript_RayquazaRoars::
	lockall
	setflag FLAG_AOL_RAYQUAZA_TOLD
	delay 20
	aol_fx_tint 3, 8, 30, 150, 40
	delay 20
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	aol_fx_shake 2, 24, 2
	waitmoncry
	delay 30
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ROAR_1
	aol_fx_shake 1, 16, 3
	waitmoncry
	delay 60
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_BrendanCallRayquaza
	call AoL_EventScript_PhoneHangUp
	releaseall
	end

AoL_Text_BrendanCallRayquaza:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "Phone: Brendan\p"
	.string "Brendan: Did you hear that?!\n"
	.string "That was Rayquaza!\p"
	.string "It always comes down when Groudon\n"
	.string "and Kyogre get close to each other.\p"
	.string "And right now they're both in your\n"
	.string "bag.\p"
	.string "It's gone to Sky Pillar. It wants\n"
	.string "a look at whoever's got them.\p"
	.string "And now there's a hurricane sitting\n"
	.string "right on top of the tower.\p"
	.string "It isn't moving. Every boat out\n"
	.string "there's turned back.\p"
	.string "That's Rayquaza. Go and see what\n"
	.string "it wants.\p"
	.string "…Better not keep it waiting.$"

@ Hoenn: with RAYQUAZA yours and Sky Pillar behind you, Brendan rings about an island past Lilycove. The harbour
@ sails there from now on (LilycoveCity_Harbor), and its triangle only answers Rayquaza in your party.
AoL_EventScript_BrendanCallDeoxys::
	lockall
	delay 30
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_BrendanCallDeoxys
	call AoL_EventScript_PhoneHangUp
	setflag FLAG_AOL_DEOXYS_TOLD
	releaseall
	end

AoL_Text_BrendanCallDeoxys:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "Phone: Brendan\p"
	.string "Brendan: {PLAYER}, the Space Center\n"
	.string "just called me.\p"
	.string "When Rayquaza came down, something\n"
	.string "far past Lilycove lit up on their\l"
	.string "screens.\p"
	.string "Same signal as the meteor that came\n"
	.string "down years ago. From an island that\l"
	.string "isn't even on the charts.\p"
	.string "Lilycove's harbour says they'll sail\n"
	.string "you out there.\p"
	.string "They think whatever's on it is\n"
	.string "answering Rayquaza.\p"
	.string "Take it with you.$"

@ Birth Island, stepping ashore with Rayquaza: its ball shakes and the triangle hums
AoL_EventScript_BirthIslandAnswers::
	setvar VAR_TEMP_7, 1
	goto_if_set FLAG_DEFEATED_DEOXYS, AoL_EventScript_RiftNop
	checkspecies SPECIES_RAYQUAZA
	goto_if_eq VAR_RESULT, FALSE, AoL_EventScript_RiftNop
	lockall
	delay 30
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_NORMAL
	aol_fx_shake 1, 12, 2
	waitmoncry
	msgbox AoL_Text_BirthIslandAnswers, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

AoL_Text_BirthIslandAnswers:
	.string "Rayquaza's Poké Ball is shaking!\p"
	.string "Something on this island is calling\n"
	.string "back to it.$"

@ Sinnoh: with DIALGA, PALKIA and GIRATINA yours, Rowan rings: the lake spirits are back, each holding a relic.
@ The lake caverns only have them after this call.
AoL_EventScript_RowanCallLakes::
	lockall
	delay 30
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_RowanCallLakes
	call AoL_EventScript_PhoneHangUp
	setflag FLAG_AOL_LAKES_TOLD
	releaseall
	end

AoL_Text_RowanCallLakes:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "Phone: Prof. Rowan\p"
	.string "Rowan: {PLAYER}. Welcome back to\n"
	.string "Sinnoh. Something is happening at\l"
	.string "the lakes.\p"
	.string "The lake spirits have come home to\n"
	.string "their caverns.\p"
	.string "Each one is holding a treasure from\n"
	.string "Spear Pillar. Uxie at Lake Acuity,\l"
	.string "Mesprit at Verity, Azelf at Valor.\p"
	.string "Since the war they have guarded\n"
	.string "those treasures for someone.\p"
	.string "I believe they are waiting for you.$"

@ Sinnoh: with the lake trio yours, Lucas rings about Regigigas (it still needs the three Regis, as before)
AoL_EventScript_LucasCallGigas::
	lockall
	delay 30
	call AoL_EventScript_PhoneRing
	pokenavcall AoL_Text_LucasCallGigas
	call AoL_EventScript_PhoneHangUp
	setflag FLAG_AOL_GIGAS_TOLD
	releaseall
	end

AoL_Text_LucasCallGigas:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "Phone: Lucas\p"
	.string "Lucas: {PLAYER}! Remember the giant\n"
	.string "that marched up Spear Pillar\l"
	.string "with us?\p"
	.string "Regigigas. Candice says it's back\n"
	.string "under Snowpoint Temple, asleep.\p"
	.string "The carvings down there say it only\n"
	.string "wakes for someone who carries\l"
	.string "Regirock, Regice and Registeel.\p"
	.string "…And you've got all three now,\n"
	.string "haven't you?\p"
	.string "I never caught it. It just fought\n"
	.string "next to us. I think it'd go\l"
	.string "with you.$"
