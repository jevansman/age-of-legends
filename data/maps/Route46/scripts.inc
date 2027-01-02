Route46_MapScripts::
	.byte 0

Route46_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_TED, Johto_Route46_Text_CamperTedSeen, Johto_Route46_Text_CamperTedBeaten, AoL_EventScript_TrainerGift_JOHTO_TED
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route46_EventScript_Trainer1_Rematch
	msgbox Johto_Route46_Text_CamperTedAfterBattle, MSGBOX_AUTOCLOSE
	end

Route46_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_TED, Johto_Route46_Text_CamperTedSeen, Johto_Route46_Text_CamperTedBeaten
	msgbox Johto_Route46_Text_CamperTedAfterBattle, MSGBOX_AUTOCLOSE
	end

Route46_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_ERIN, Johto_Route46_Text_PicnickerErinSeen, Johto_Route46_Text_PicnickerErinBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route46_EventScript_Trainer2_Rematch
	msgbox Johto_Route46_Text_PicnickerErinAfterBattle, MSGBOX_AUTOCLOSE
	end

Route46_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_ERIN, Johto_Route46_Text_PicnickerErinSeen, Johto_Route46_Text_PicnickerErinBeaten
	msgbox Johto_Route46_Text_PicnickerErinAfterBattle, MSGBOX_AUTOCLOSE
	end

Route46_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_BAILEY, Johto_Route46_Text_HikerBaileySeen, Johto_Route46_Text_HikerBaileyBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route46_EventScript_Trainer3_Rematch
	msgbox Johto_Route46_Text_HikerBaileyAfterBattle, MSGBOX_AUTOCLOSE
	end

Route46_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_BAILEY, Johto_Route46_Text_HikerBaileySeen, Johto_Route46_Text_HikerBaileyBeaten
	msgbox Johto_Route46_Text_HikerBaileyAfterBattle, MSGBOX_AUTOCLOSE
	end

Route46_EventScript_Sign4::
	msgbox Johto_Route46_Text_Sign, MSGBOX_SIGN
	end

Johto_Route46_Text_CamperTedAfterBattle:
	.string "I did my best but came up\n"
	.string "short.\p"
	.string "No excuses--I admit I lost.$"

Johto_Route46_Text_CamperTedSeen:
	.string "I'm raising Pokémon too!\p"
	.string "Will you battle with me?$"

Johto_Route46_Text_CamperTedBeaten:
	.string "Wha…?$"

Johto_Route46_Text_PicnickerErinAfterBattle:
	.string "I've been to many Gyms, but the\n"
	.string "Gym in Goldenrod is my favorite.\p"
	.string "It's filled with pretty flowers!$"

Johto_Route46_Text_PicnickerErinSeen:
	.string "I raise Pokémon too!\p"
	.string "Will you battle with me?$"

Johto_Route46_Text_PicnickerErinBeaten:
	.string "Oh, rats!$"

Johto_Route46_Text_HikerBaileyAfterBattle:
	.string "It's over. I don't mind.\n"
	.string "We Hikers are like that.$"

Johto_Route46_Text_HikerBaileySeen:
	.string "Awright! I'll show you the\n"
	.string "power of mountain Pokémon!$"

Johto_Route46_Text_HikerBaileyBeaten:
	.string "Mercy! You showed me your\n"
	.string "power!$"

Johto_Route46_Text_Sign:
	.string "Route 46\n"
	.string "Mountain Rd. Ahead$"

