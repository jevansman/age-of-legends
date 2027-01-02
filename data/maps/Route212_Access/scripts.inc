Route212_Access_MapScripts::
	.byte 0

Route212_Access_EventScript_PtNpc1::
	msgbox Route212_Access_Text_PtNpc1, MSGBOX_NPC
	end

Route212_Access_Text_PtNpc1:
	.string "I traveled a long way to see the\n"
	.string "Contests. And now the Hall's closed!$"

Route212_Access_Text_PtNpc2_0:
	.string "My Pokémon and I practiced our Contest\n"
	.string "moves for months.\p"
	.string "Oh well. There's always Amity Square!$"

Route212_Access_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox Route212_Access_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end
