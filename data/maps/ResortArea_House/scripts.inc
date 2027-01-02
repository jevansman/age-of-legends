ResortArea_House_MapScripts::
	.byte 0

ResortArea_House_Text_PtNpc1:
	.string "All I need to be happy is my TV. That’s\n"
	.string "all I need.\p"
	.string "I learn so much just sitting here. I\n"
	.string "absorb knowledge!\p"
	.string "I learned about the PokéNav app\n"
	.string "Marking Map, for instance.\p"
	.string "They say the Marking Map can track\n"
	.string "Pokémon that travel around.\p"
	.string "...I’ve never met any traveling Pokémon,\n"
	.string "but I’ve heard about them.$"

ResortArea_House_EventScript_PtNpc1::
	msgbox ResortArea_House_Text_PtNpc1, MSGBOX_NPC
	end

ResortArea_House_Text_PtNpc2_0:
	.string "The best Trainers from all over\n"
	.string "congregate in the Battle Zone.\p"
	.string "It’s not limited to Sinnoh, no.\p"
	.string "It must be a happy achievement to be\n"
	.string "able to win here with your favorite\p"
	.string "Pokémon you’ve caught yourself.$"

ResortArea_House_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox ResortArea_House_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

ResortArea_House_Text_PtNpc3:
	.string "Have you seen lots and lots of\n"
	.string "Pokémon? That is so cool!\p"
	.string "I’m going to travel with Pokémon when I\n"
	.string "get bigger!$"

ResortArea_House_EventScript_PtNpc3::
	msgbox ResortArea_House_Text_PtNpc3, MSGBOX_NPC
	end
