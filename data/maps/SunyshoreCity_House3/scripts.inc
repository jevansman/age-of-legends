SunyshoreCity_House3_MapScripts::
	.byte 0

SunyshoreCity_House3_Text_PtNpc1_0:
	.string "Have you met the Underground Man over\n"
	.string "in Eterna City?\p"
	.string "He's closed his tunnels to visitors\n"
	.string "for now. I don't know what to do with\l"
	.string "myself!$"

SunyshoreCity_House3_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox SunyshoreCity_House3_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_House3_Text_PtNpc2_0:
	.string "The Spheres we used to find down in\n"
	.string "the tunnels were like gems.\p"
	.string "I kept the prettiest one. No, you\n"
	.string "can't see it.$"

SunyshoreCity_House3_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox SunyshoreCity_House3_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_House3_Text_PtNpc3_0:
	.string "Those tunnels were full of traps!\p"
	.string "I walked into every single one of\n"
	.string "them.$"

SunyshoreCity_House3_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox SunyshoreCity_House3_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_House3_Text_PtNpc4_0:
	.string "The Underground Man in Eterna and\n"
	.string "Byron of Canalave are related.\p"
	.string "Add Byron’s son Roark, and you have a\n"
	.string "trio of dedicated diggers.$"

SunyshoreCity_House3_EventScript_PtNpc4::
	lock
	faceplayer
	msgbox SunyshoreCity_House3_Text_PtNpc4_0, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_House3_Text_PtNpc5_0:
	.string "If you buried a Sphere, it grew a little\n"
	.string "every day.\p"
	.string "They were really weird that way.\p"
	.string "Oh, no! I still had some buried when\n"
	.string "the tunnels closed!$"

SunyshoreCity_House3_EventScript_PtNpc5::
	lock
	faceplayer
	msgbox SunyshoreCity_House3_Text_PtNpc5_0, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_House3_Text_PtNpc6_0:
	.string "We had a Secret Base down there, my\n"
	.string "friends and me.\p"
	.string "It was hidden so well that sometimes\n"
	.string "even I couldn’t find it!$"

SunyshoreCity_House3_EventScript_PtNpc6::
	lock
	faceplayer
	msgbox SunyshoreCity_House3_Text_PtNpc6_0, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_House3_Text_PtNpc7_0:
	.string "When the tunnels open again, go and\n"
	.string "have fun down there. Make it an\l"
	.string "adventure!$"

SunyshoreCity_House3_EventScript_PtNpc7::
	lock
	faceplayer
	msgbox SunyshoreCity_House3_Text_PtNpc7_0, MSGBOX_DEFAULT
	release
	end
