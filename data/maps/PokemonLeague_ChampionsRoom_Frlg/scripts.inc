PokemonLeague_ChampionsRoom_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AoL_EventScript_KantoNewEraObjects
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PokemonLeague_ChampionsRoom_OnWarp
	map_script MAP_SCRIPT_ON_RESUME, PokemonLeague_ChampionsRoom_OnResume
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PokemonLeague_ChampionsRoom_OnFrame
	.byte 0

PokemonLeague_ChampionsRoom_OnResume::
	setvar VAR_0x8004, 4
	call PokemonLeague_EventScript_DoLightingEffect
	call_if_eq VAR_STARTER_MON, 2, PokemonLeague_ChampionsRoom_EventScript_CheckStopTriggerSquirtle
	call_if_eq VAR_STARTER_MON, 1, PokemonLeague_ChampionsRoom_EventScript_CheckStopTriggerBulbasaur
	call_if_eq VAR_STARTER_MON, 0, PokemonLeague_ChampionsRoom_EventScript_CheckStopTriggerCharmander
	end

PokemonLeague_ChampionsRoom_EventScript_CheckStopTriggerSquirtle::
	goto_if_defeated TRAINER_CHAMPION_FIRST_SQUIRTLE, PokemonLeague_ChampionsRoom_EventScript_StopSceneTrigger
	goto_if_defeated TRAINER_CHAMPION_REMATCH_SQUIRTLE, PokemonLeague_ChampionsRoom_EventScript_StopSceneTrigger
	return

PokemonLeague_ChampionsRoom_EventScript_CheckStopTriggerBulbasaur::
	goto_if_defeated TRAINER_CHAMPION_FIRST_BULBASAUR, PokemonLeague_ChampionsRoom_EventScript_StopSceneTrigger
	goto_if_defeated TRAINER_CHAMPION_REMATCH_BULBASAUR, PokemonLeague_ChampionsRoom_EventScript_StopSceneTrigger
	return

PokemonLeague_ChampionsRoom_EventScript_CheckStopTriggerCharmander::
	goto_if_defeated TRAINER_CHAMPION_FIRST_CHARMANDER, PokemonLeague_ChampionsRoom_EventScript_StopSceneTrigger
	goto_if_defeated TRAINER_CHAMPION_REMATCH_CHARMANDER, PokemonLeague_ChampionsRoom_EventScript_StopSceneTrigger
	return

PokemonLeague_ChampionsRoom_EventScript_StopSceneTrigger::
	setvar VAR_TEMP_1, 1
	return

PokemonLeague_ChampionsRoom_OnWarp::
	map_script_2 VAR_TEMP_1, 0, PokemonLeague_ChampionsRoom_EventScript_TurnPlayerNorth
	.2byte 0

PokemonLeague_ChampionsRoom_EventScript_TurnPlayerNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

PokemonLeague_ChampionsRoom_OnFrame::
	map_script_2 VAR_TEMP_1, 0, PokemonLeague_ChampionsRoom_EventScript_EnterRoom
	.2byte 0

PokemonLeague_ChampionsRoom_EventScript_EnterRoom::
	goto_if_set FLAG_AOL_KANTO_NEW_ERA, AoL_EventScript_ChampionLance
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	setflag FLAG_TEMP_2
	applymovement LOCALID_PLAYER, PokemonLeague_ChampionsRoom_Movement_PlayerEnter
	waitmovement 0
	delay 20
	call_if_unset FLAG_KANTO_GAME_CLEAR, PokemonLeague_ChampionsRoom_EventScript_Intro
	call_if_set FLAG_KANTO_GAME_CLEAR, PokemonLeague_ChampionsRoom_EventScript_RematchIntro
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	savebgm MUS_VICTORY_GYM_LEADER
	call_if_unset FLAG_IS_CHAMPION, PokemonLeague_ChampionsRoom_EventScript_Battle
	call_if_set FLAG_IS_CHAMPION, PokemonLeague_ChampionsRoom_EventScript_Rematch
	setflag FLAG_TEMP_4
	clearflag FLAG_TEMP_5
	setflag FLAG_DEFEATED_CHAMP
	setflag FLAG_TEMP_4
	msgbox PokemonLeague_ChampionsRoom_Text_PostBattle
	playbgm MUS_RG_SLOW_PALLET, 0
	addobject LOCALID_CHAMPIONS_ROOM_PROF_OAK
	msgbox PokemonLeague_ChampionsRoom_Text_OakPlayer
	closemessage
	applymovement LOCALID_PLAYER, PokemonLeague_ChampionsRoom_Movement_PlayerWatchOakEnter
	applymovement LOCALID_KANTO_CHAMPIONS_ROOM_RIVAL, PokemonLeague_ChampionsRoom_Movement_RivalWatchOakEnter
	applymovement LOCALID_CHAMPIONS_ROOM_PROF_OAK, PokemonLeague_ChampionsRoom_Movement_OakEnter
	waitmovement 0
	delay 25
	specialvar VAR_RESULT, FourRegions_GetKantoStarterSpecies
	bufferspeciesname STR_VAR_1, VAR_RESULT
	msgbox PokemonLeague_ChampionsRoom_Text_OakCongratulations
	applymovement LOCALID_CHAMPIONS_ROOM_PROF_OAK, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_KANTO_CHAMPIONS_ROOM_RIVAL, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox PokemonLeague_ChampionsRoom_Text_OakImDisappointedRival
	closemessage
	applymovement LOCALID_CHAMPIONS_ROOM_PROF_OAK, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 20
	msgbox PokemonLeague_ChampionsRoom_Text_OakPlayerComeWithMe
	closemessage
	delay 13
	applymovement LOCALID_CHAMPIONS_ROOM_PROF_OAK, PokemonLeague_ChampionsRoom_Movement_OakExit
	applymovement LOCALID_PLAYER, PokemonLeague_ChampionsRoom_Movement_PlayerExit
	waitmovement 0
	setvar VAR_TEMP_1, 1
	warp MAP_POKEMON_LEAGUE_HALL_OF_FAME, 5, 12
	waitstate
	releaseall
	end

@ Age of Legends test 121: "make a team randomiser that allows for
@ multiple different teams of iconic blue and gary pokemon so theres different teams every time you battle him
@ sort of like were doing with red". BLASTOISE is always on the team. One in four is BLUE's team from the games,
@ one in four a classic GARY team, and the rest are drawn from the pool (BLUE and GARY Pokemon). The old
@ starter-based trainer flags are still set after a win, so everything that checks them keeps working.
PokemonLeague_ChampionsRoom_EventScript_Battle::
	@ Playtest fix: as Champion, Blue always uses his FireRed-style team with Blastoise.
	@ His random teams are for when he's a Gym Leader.
	goto PokemonLeague_ChampionsRoom_EventScript_AoLBlueGames
	random 4
	goto_if_eq VAR_RESULT, 0, PokemonLeague_ChampionsRoom_EventScript_AoLBlueGames
	goto_if_eq VAR_RESULT, 1, PokemonLeague_ChampionsRoom_EventScript_AoLBlueGarySilver
	cleartrainerflag TRAINER_JOHTO_AOL_BLUE_CHAMP_POOL
	trainerbattle_no_intro TRAINER_JOHTO_AOL_BLUE_CHAMP_POOL, PokemonLeague_ChampionsRoom_Text_Defeat
	goto PokemonLeague_ChampionsRoom_EventScript_AoLBlueWon

PokemonLeague_ChampionsRoom_EventScript_AoLBlueGames:
	cleartrainerflag TRAINER_CHAMPION_FIRST_SQUIRTLE
	trainerbattle_no_intro TRAINER_CHAMPION_FIRST_SQUIRTLE, PokemonLeague_ChampionsRoom_Text_Defeat
	goto PokemonLeague_ChampionsRoom_EventScript_AoLBlueWon

PokemonLeague_ChampionsRoom_EventScript_AoLBlueGarySilver:
	cleartrainerflag TRAINER_JOHTO_AOL_BLUE_GARY_SILVER
	trainerbattle_no_intro TRAINER_JOHTO_AOL_BLUE_GARY_SILVER, PokemonLeague_ChampionsRoom_Text_Defeat
PokemonLeague_ChampionsRoom_EventScript_AoLBlueWon:
	settrainerflag TRAINER_CHAMPION_FIRST_SQUIRTLE
	return

PokemonLeague_ChampionsRoom_EventScript_Rematch::
	@ Playtest fix: Blue's random teams are for when he's a Gym Leader
	@ (AoL_EventScript_BlueLeaderBattle). As Champion he always uses his set rematch team.
	goto PokemonLeague_ChampionsRoom_EventScript_AoLBlueGamesR
	random 4
	goto_if_eq VAR_RESULT, 0, PokemonLeague_ChampionsRoom_EventScript_AoLBlueGamesR
	goto_if_eq VAR_RESULT, 1, PokemonLeague_ChampionsRoom_EventScript_AoLBlueGarySinnoh
	cleartrainerflag TRAINER_JOHTO_AOL_BLUE_CHAMP_POOL_R
	trainerbattle_no_intro TRAINER_JOHTO_AOL_BLUE_CHAMP_POOL_R, PokemonLeague_ChampionsRoom_Text_Defeat
	goto PokemonLeague_ChampionsRoom_EventScript_AoLBlueWonR

PokemonLeague_ChampionsRoom_EventScript_AoLBlueGamesR:
	cleartrainerflag TRAINER_CHAMPION_REMATCH_SQUIRTLE
	trainerbattle_no_intro TRAINER_CHAMPION_REMATCH_SQUIRTLE, PokemonLeague_ChampionsRoom_Text_Defeat
	goto PokemonLeague_ChampionsRoom_EventScript_AoLBlueWonR

PokemonLeague_ChampionsRoom_EventScript_AoLBlueGarySinnoh:
	cleartrainerflag TRAINER_JOHTO_AOL_BLUE_GARY_SINNOH
	trainerbattle_no_intro TRAINER_JOHTO_AOL_BLUE_GARY_SINNOH, PokemonLeague_ChampionsRoom_Text_Defeat
PokemonLeague_ChampionsRoom_EventScript_AoLBlueWonR:
	settrainerflag TRAINER_CHAMPION_REMATCH_SQUIRTLE
	return

PokemonLeague_ChampionsRoom_EventScript_Intro::
	msgbox PokemonLeague_ChampionsRoom_Text_Intro
	return

PokemonLeague_ChampionsRoom_EventScript_RematchIntro::
	msgbox PokemonLeague_ChampionsRoom_Text_RematchIntro
	return

PokemonLeague_ChampionsRoom_Movement_PlayerEnter::
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

PokemonLeague_ChampionsRoom_Movement_PlayerExit::
	delay_16
	walk_left
	walk_up
	walk_up
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	delay_8
	set_invisible
	step_end

PokemonLeague_ChampionsRoom_Movement_PlayerWatchOakEnter::
	delay_8
	walk_in_place_faster_down
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

PokemonLeague_ChampionsRoom_Movement_OakEnter::
	delay_16
	delay_16
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_up
	walk_up
	walk_in_place_faster_down
	delay_16
	step_end

PokemonLeague_ChampionsRoom_Movement_OakExit::
	walk_up
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	delay_8
	set_invisible
	step_end

PokemonLeague_ChampionsRoom_Movement_RivalWatchOakEnter::
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

PokemonLeague_ChampionsRoom_Text_Intro::
	.string "Blue: So you finally made it,\n"
	.string "{PLAYER}.\p"
	.string "The new kid in Pallet Town. Moved\n"
	.string "in, got a Pokédex off Gramps and\l"
	.string "walked all the way here.\p"
	.string "I've heard all about you.\p"
	.string "Let me make one thing clear.\p"
	.string "Red walked away from this title.\n"
	.string "I didn't.\p"
	.string "I'm the Pokémon League Champion,\n"
	.string "and I've earned it every day since.\p"
	.string "Nobody gets past this room on\n"
	.string "luck.\p"
	.string "{PLAYER}! Show me what you've got!$"

PokemonLeague_ChampionsRoom_Text_RematchIntro::
	.string "Blue: Back again, {PLAYER}?\p"
	.string "Good. I've been training nonstop\n"
	.string "since last time.\p"
	.string "This time the title stays with me!$"

PokemonLeague_ChampionsRoom_Text_Defeat::
	.string "Tch…\n"
	.string "Not bad. Not bad at all.$"

PokemonLeague_ChampionsRoom_Text_PostBattle::
	.string "Blue: I lost… to you.\p"
	.string "Red would be laughing his head off\n"
	.string "right now.\p"
	.string "Fine. You're the new Pokémon\n"
	.string "League Champion.\p"
	.string "Just don't you dare walk away from\n"
	.string "it like he did.$"

PokemonLeague_ChampionsRoom_Text_OakPlayer::
	.string "Oak: {PLAYER}!$"

PokemonLeague_ChampionsRoom_Text_OakCongratulations::
	.string "Oak: So, you've won! And against\n"
	.string "my own grandson, Blue, no less!\p"
	.string "Sincerely, congratulations!\p"
	.string "You're the new Pokémon League\n"
	.string "Champion!\p"
	.string "You've grown up so much since you\n"
	.string "first left with {STR_VAR_1} to work\l"
	.string "on the Pokédex.\p"
	.string "{PLAYER}, you have come of age!$"

PokemonLeague_ChampionsRoom_Text_OakImDisappointedRival::
	.string "Oak: Blue…\n"
	.string "You're still angry with Red.\p"
	.string "Being Champion was never about\n"
	.string "proving yourself to him.\p"
	.string "{PLAYER} won through the trust\n"
	.string "they share with their Pokémon.\p"
	.string "Blue: …Yeah, yeah. I know.\p"
	.string "Viridian's Gym has had no Leader\n"
	.string "since Giovanni ran off.\p"
	.string "Maybe that's where I'm actually\n"
	.string "needed right now.$"

PokemonLeague_ChampionsRoom_Text_OakPlayerComeWithMe::
	.string "Oak: {PLAYER}.\p"
	.string "You understand that your victory\n"
	.string "was not just your own doing.\p"
	.string "The bond you share with your\n"
	.string "Pokémon is marvelous.\p"
	.string "{PLAYER}!\n"
	.string "Come with me!$"

