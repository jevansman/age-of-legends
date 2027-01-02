Route210_Cafe_MapScripts::
	.byte 0

Route210_Cafe_EventScript_Fernando::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_2, Route210_Cafe_Text_FernandoIntro, Route210_Cafe_Text_FernandoDefeat
	msgbox Route210_Cafe_Text_FernandoPost, MSGBOX_AUTOCLOSE
	end

Route210_Cafe_Text_FernandoIntro:
	.string "We were having a heated discussion\n"
	.string "over Pokémon the way Collectors do.$"

Route210_Cafe_Text_FernandoDefeat:
	.string "Knowledge alone isn’t everything, you\n"
	.string "know...$"

Route210_Cafe_Text_FernandoPost:
	.string "I’m more knowledgeable than anyone\n"
	.string "else!\p"
	.string "I have a rare Pokémon!\p"
	.string "But, I’m weak at battling... That’s a\n"
	.string "Pokémon Collector for you...$"

Route210_Cafe_EventScript_Edwin::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_3, Route210_Cafe_Text_EdwinIntro, Route210_Cafe_Text_EdwinDefeat
	msgbox Route210_Cafe_Text_EdwinPost, MSGBOX_AUTOCLOSE
	end

Route210_Cafe_Text_EdwinIntro:
	.string "I’m a Collector, and I love Honey!$"

Route210_Cafe_Text_EdwinDefeat:
	.string "What’ve you done to my Pokémon?!\p"
	.string "It took me forever to catch it using\n"
	.string "Honey!$"

Route210_Cafe_Text_EdwinPost:
	.string "I went through a lot of bother to\n"
	.string "catch my Pokémon.\p"
	.string "But since I’ve not raised it, it’s as\n"
	.string "weak as when I caught it.$"

Route210_Cafe_EventScript_Kati::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_4, Route210_Cafe_Text_KatiIntro, Route210_Cafe_Text_KatiDefeat
	msgbox Route210_Cafe_Text_KatiPost, MSGBOX_AUTOCLOSE
	end

Route210_Cafe_Text_KatiIntro:
	.string "Welcome! This place is my pride and joy!$"

Route210_Cafe_Text_KatiDefeat:
	.string "I take losses with an unusually big\n"
	.string "smile! Do you find that odd at all?$"

Route210_Cafe_Text_KatiPost:
	.string "After a match, you should have some\n"
	.string "Moomoo Milk to quench your thirst!\p"
	.string "Just chug it right down! Glug glug!$"

Route210_Cafe_Text_PtNpc1_0:
	.string "Howdy, traveler!\p"
	.string "Some of our customers are rowdy types\n"
	.string "that want to battle.\p"
	.string "Do what you will with them. I don’t mind.$"

Route210_Cafe_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox Route210_Cafe_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

Route210_Cafe_Text_PtNpc2:
	.string "How are ya doing? Whatcha having?\p"
	.string "Course, all we ever have is Moomoo Milk.\p"
	.string "Moomoo Milk, $500 a bottle.\p"
	.string "Would you like to add some to your\n"
	.string "traveling supplies?$"

Route210_Cafe_EventScript_PtNpc2::
	msgbox Route210_Cafe_Text_PtNpc2, MSGBOX_NPC
	end

@ Chapter 4 replay: Platinum's Psyduck are gone; the fog off Mt. Coronet blocks the road north.
Route210_Cafe_Text_PtNpc3_0:
	.string "Have you seen the fog up the road?\p"
	.string "It rolls down off Mt. Coronet and sits\n"
	.string "right across the path to Celestic Town.\p"
	.string "You'd need a Pokémon that can blow it\n"
	.string "away. Even then, it's always back by\l"
	.string "the next time you pass.$"

Route210_Cafe_EventScript_PtNpc3::
	msgbox Route210_Cafe_Text_PtNpc3_0, MSGBOX_NPC
	end
