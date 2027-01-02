.set Johto_LOCALID_HALLOFFAME_LANCE, 1

PokemonLeague_HallOfFame_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Johto_PokemonLeague_HallOfFame_OnFrame
	.byte 0

Johto_PokemonLeague_HallOfFame_OnFrame::
	map_script_2 VAR_JOHTO_LEAGUE_STATE, 6, Johto_PokemonLeague_HallOfFame_EventScript_Cutscene
	.2byte 0

Johto_PokemonLeague_HallOfFame_EventScript_Cutscene::
	lock
	applymovement Johto_LOCALID_HALLOFFAME_LANCE, Johto_PokemonLeague_HallOfFame_Movement_LanceEnter
	applymovement OBJ_EVENT_ID_PLAYER, Johto_PokemonLeague_HallOfFame_Movement_PlayerEnter
	waitmovement OBJ_EVENT_ID_PLAYER
	waitmovement Johto_LOCALID_HALLOFFAME_LANCE
	goto_if_set FLAG_JOHTO_CHAMPION_DEFEATED, Johto_PokemonLeague_HallOfFame_EventScript_Again
	msgbox Johto_PokemonLeague_HallOfFame_LanceText, MSGBOX_DEFAULT
	goto Johto_PokemonLeague_HallOfFame_EventScript_Record
Johto_PokemonLeague_HallOfFame_EventScript_Again:
	msgbox Johto_PokemonLeague_HallOfFame_Rematch_LanceText, MSGBOX_DEFAULT
Johto_PokemonLeague_HallOfFame_EventScript_Record:
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	dofieldeffect FLDEFF_HALL_OF_FAME_RECORD
	waitfieldeffect FLDEFF_HALL_OF_FAME_RECORD
	delay 40
	setflag FLAG_JOHTO_CHAMPION_DEFEATED
	setvar VAR_JOHTO_LEAGUE_STATE, 0
	msgbox Johto_PokemonLeague_HallOfFame_Text_CapLifted, MSGBOX_DEFAULT
	closemessage
	special HealPlayerParty
	warp MAP_INDIGO_PLATEAU_POKEMON_CENTER, 0
	waitstate
	release
	end

Johto_PokemonLeague_HallOfFame_Text_CapLifted:
	.string "{PLAYER} is Johto's Champion!\p"
	.string "Johto's level cap has been lifted.$"
Johto_PokemonLeague_HallOfFame_Movement_LanceEnter:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	face_left
	step_end

Johto_PokemonLeague_HallOfFame_Movement_PlayerEnter:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	face_right
	step_end

Johto_PokemonLeague_HallOfFame_LanceText:
    .string "Lance: It's been a long time since I\n"
    .string "last came here.\p"
    .string "This is where we honor the League\n"
    .string "Champions for all eternity.\p"
    .string "Their courageous Pokémon are also\n"
    .string "inducted.\p"
    .string "Here today, we witnessed the rise\n"
    .string "of a new League Champion--a\p"
    .string "Trainer who feels compassion for,\n"
    .string "and trust toward, all Pokémon.\p"
    .string "A Trainer who succeeded through\n"
    .string "perseverance and determination.\p"
    .string "The new League Champion who has\n"
    .string "all the makings of greatness!\p"
    .string "{PLAYER}, allow me to register you\n"
    .string "and your partners as Champions!$"

Johto_PokemonLeague_HallOfFame_Rematch_LanceText:
    .string "Lance: I remember, it wasn't long ago\n"
    .string "I stood here, welcoming you as\p"
    .string "the Champion of Johto.\p"
    .string "And now, here we are again, in this\n"
    .string "sacred place where we honor the very\p"
    .string "best Trainers and their Pokémon.\p"
    .string "Today, you've proven yourself not\n"
    .string "just in Johto, but in Kanto as well,\l"
    .string "besting even my strongest team.\p"
    .string "You've shown remarkable compassion\n"
    .string "and trust in your Pokémon,\l"
    .string "a bond that has carried you to\l"
    .string "victory time and again.\p"
    .string "Your journey, marked by\n"
    .string "perseverance and unwavering\l"
    .string "determination,\l"
    .string "speaks to your true spirit as a\l"
    .string "Trainer.\p"
    .string "You have all the makings of a true\n"
    .string "great, perhaps even the greatest.\p"
    .string "{PLAYER}, it is my honor to register\n"
    .string "you, and your trusted partners,\l"
    .string "as champions once again.$"

