@ test 135: RED'S CAMP + HOT SPRING, in Heart & Soul's old Moltres room on MT. SILVER 1F.
@ (design note)
@ His dome tent (his journal inside), his campfire, and a natural hot spring that looks like
@ LAVARIDGE's. You wade in up to the waist, and stepping in heals your team. To heal again, step
@ out and back in. It doesn't count as a POKeMON CENTER visit for RED's rematch.
MtSilver_1F_RedsCamp_MapScripts::
	.byte 0

MtSilver_1F_RedsCamp_EventScript_HotSpring::
	lockall
	setvar VAR_TEMP_1, 1
	fadescreen FADE_TO_WHITE
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	fadescreen FADE_FROM_WHITE
	msgbox MtSilver_1F_RedsCamp_Text_HotSpring, MSGBOX_DEFAULT
	releaseall
	end

MtSilver_1F_RedsCamp_EventScript_LeftSpring::
	setvar VAR_TEMP_1, 0
	end

MtSilver_1F_RedsCamp_EventScript_Tent::
	lock
	faceplayer
	msgbox MtSilver_1F_RedsCamp_Text_Tent, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtSilver_1F_RedsCamp_EventScript_TentLeave
	msgbox MtSilver_1F_RedsCamp_Text_Journal1, MSGBOX_DEFAULT
	msgbox MtSilver_1F_RedsCamp_Text_Journal2, MSGBOX_DEFAULT
	msgbox MtSilver_1F_RedsCamp_Text_Journal3, MSGBOX_DEFAULT
	msgbox MtSilver_1F_RedsCamp_Text_Journal4, MSGBOX_DEFAULT
	goto_if_set FLAG_AOL_GOT_REDS_CAMP_ITEM, MtSilver_1F_RedsCamp_EventScript_TentLeave
	msgbox MtSilver_1F_RedsCamp_Text_BackCover, MSGBOX_DEFAULT
	giveitem ITEM_ABILITY_PATCH
	goto_if_eq VAR_RESULT, FALSE, MtSilver_1F_RedsCamp_EventScript_TentLeave
	setflag FLAG_AOL_GOT_REDS_CAMP_ITEM
MtSilver_1F_RedsCamp_EventScript_TentLeave::
	release
	end

MtSilver_1F_RedsCamp_Text_HotSpring:
	.string "The hot water soaks the cold away.\p"
	.string "Your Pokémon are fully healed!$"

MtSilver_1F_RedsCamp_Text_Tent:
	.string "Red's tent. His journal is lying\n"
	.string "open on the sleeping bag.\p"
	.string "Read it?$"

MtSilver_1F_RedsCamp_Text_Journal1:
	.string "“Snowed in again.\n"
	.string "Charizard keeps the fire going.”$"

MtSilver_1F_RedsCamp_Text_Journal2:
	.string "“Pikachu won't leave the spring.\n"
	.string "Can't blame him.”$"

MtSilver_1F_RedsCamp_Text_Journal3:
	.string "“Gold came up to battle. He lost.\n"
	.string "He'll be back.”$"

MtSilver_1F_RedsCamp_Text_Journal4:
	.string "“Someone's climbing.\n"
	.string "I can tell.”$"

MtSilver_1F_RedsCamp_Text_BackCover:
	.string "Something's tucked in the back\n"
	.string "cover, with a note:\p"
	.string "“Take it. You'll need it.”$"
