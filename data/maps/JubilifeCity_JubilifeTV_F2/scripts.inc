JubilifeCity_JubilifeTV_F2_MapScripts::
	.byte 0

JubilifeCity_JubilifeTV_F2_EventScript_PtNpc1::
	msgbox JubilifeCity_JubilifeTV_F2_Text_PtNpc1, MSGBOX_NPC
	end

JubilifeCity_JubilifeTV_F2_Text_PtNpc1:
	.string "La la la! I'm practicing for my\n"
	.string "big performance today!$"

JubilifeCity_JubilifeTV_F2_EventScript_PtNpc2::
	msgbox JubilifeCity_JubilifeTV_F2_Text_PtNpc2, MSGBOX_NPC
	end

JubilifeCity_JubilifeTV_F2_Text_PtNpc2:
	.string "The room at the back is our stars'\n"
	.string "dreamy fitting room.\p"
	.string "It's off limits today. The star of the\n"
	.string "show is getting changed!$"

JubilifeCity_JubilifeTV_F2_EventScript_PtNpc3::
	msgbox JubilifeCity_JubilifeTV_F2_Text_PtNpc3, MSGBOX_NPC
	end

JubilifeCity_JubilifeTV_F2_Text_PtNpc3:
	.string "I don't know what to do.\p"
	.string "What Accessories will go well with my\n"
	.string "dress today?$"

JubilifeCity_JubilifeTV_F2_Text_PtNpc4:
	.string "That's a wrap!\p"
	.string "Oh, sorry! I just love saying that.$"

JubilifeCity_JubilifeTV_F2_EventScript_PtNpc4::
	msgbox JubilifeCity_JubilifeTV_F2_Text_PtNpc4, MSGBOX_NPC
	end

JubilifeCity_JubilifeTV_F2_Text_PtNpc5:
	.string "Ooh, your Pokémon are so very\n"
	.string "charming! How enchanting!\p"
	.string "If you ever want to be on TV, darling,\n"
	.string "you come straight to me!$"

JubilifeCity_JubilifeTV_F2_EventScript_PtNpc5::
	msgbox JubilifeCity_JubilifeTV_F2_Text_PtNpc5, MSGBOX_NPC
	end

JubilifeCity_JubilifeTV_F2_Text_PtNpc6_0:
	.string "They hang up photos of everyone who\n"
	.string "has ever been on the show, right?\p"
	.string "I'm up there somewhere! I was the back\n"
	.string "half of a Rapidash.$"

JubilifeCity_JubilifeTV_F2_EventScript_PtNpc6::
	lock
	faceplayer
	msgbox JubilifeCity_JubilifeTV_F2_Text_PtNpc6_0, MSGBOX_DEFAULT
	release
	end
