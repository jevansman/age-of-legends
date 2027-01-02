UnionCave_1F_MapScripts::
	.byte 0

UnionCave_1F_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_DANIEL, Johto_UnionCave_1F_Text_HikerDanielSeen, Johto_UnionCave_1F_Text_HikerDanielBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, UnionCave_1F_EventScript_Trainer1_Rematch
	msgbox Johto_UnionCave_1F_Text_HikerDanielAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_1F_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_DANIEL, Johto_UnionCave_1F_Text_HikerDanielSeen, Johto_UnionCave_1F_Text_HikerDanielBeaten
	msgbox Johto_UnionCave_1F_Text_HikerDanielAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_1F_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_RUSSELL, Johto_UnionCave_1F_Text_HikerRussellSeen, Johto_UnionCave_1F_Text_HikerRussellBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, UnionCave_1F_EventScript_Trainer2_Rematch
	msgbox Johto_UnionCave_1F_Text_HikerRussellAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_1F_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_RUSSELL, Johto_UnionCave_1F_Text_HikerRussellSeen, Johto_UnionCave_1F_Text_HikerRussellBeaten
	msgbox Johto_UnionCave_1F_Text_HikerRussellAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_1F_EventScript_Trainer3::
	trainerbattle_single TRAINER_JOHTO_BILL, Johto_UnionCave_1F_Text_FirebreatherBillSeen, Johto_UnionCave_1F_Text_FirebreatherBillBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, UnionCave_1F_EventScript_Trainer3_Rematch
	msgbox Johto_UnionCave_1F_Text_FirebreatherBillAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_1F_EventScript_Trainer3_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_BILL, Johto_UnionCave_1F_Text_FirebreatherBillSeen, Johto_UnionCave_1F_Text_FirebreatherBillBeaten
	msgbox Johto_UnionCave_1F_Text_FirebreatherBillAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_1F_EventScript_Trainer4::
	trainerbattle_single TRAINER_JOHTO_LARRY, Johto_UnionCave_1F_Text_PokemaniacLarrySeen, Johto_UnionCave_1F_Text_PokemaniacLarryBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, UnionCave_1F_EventScript_Trainer4_Rematch
	msgbox Johto_UnionCave_1F_Text_PokemaniacLarryAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_1F_EventScript_Trainer4_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_LARRY, Johto_UnionCave_1F_Text_PokemaniacLarrySeen, Johto_UnionCave_1F_Text_PokemaniacLarryBeaten
	msgbox Johto_UnionCave_1F_Text_PokemaniacLarryAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_1F_EventScript_Trainer5::
	trainerbattle_single TRAINER_JOHTO_RAY, Johto_UnionCave_1F_Text_FirebreatherRaySeen, Johto_UnionCave_1F_Text_FirebreatherRayBeaten, AoL_EventScript_TrainerGift_JOHTO_RAY
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, UnionCave_1F_EventScript_Trainer5_Rematch
	msgbox Johto_UnionCave_1F_Text_FirebreatherRayAfter, MSGBOX_AUTOCLOSE
	end

UnionCave_1F_EventScript_Trainer5_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_RAY, Johto_UnionCave_1F_Text_FirebreatherRaySeen, Johto_UnionCave_1F_Text_FirebreatherRayBeaten
	msgbox Johto_UnionCave_1F_Text_FirebreatherRayAfter, MSGBOX_AUTOCLOSE
	end

Johto_UnionCave_1F_Text_HikerDanielAfter:
	.string "I was conned into buying a\n"
	.string "Slowpoketail.\p"
	.string "I feel sorry for the poor Pokémon.$"

Johto_UnionCave_1F_Text_HikerDanielSeen:
	.string "Whoa! What a surprise!\p"
	.string "I didn't expect to see anyone here!$"

Johto_UnionCave_1F_Text_HikerDanielBeaten:
	.string "Whoa! I'm beaten big time!$"

Johto_UnionCave_1F_Text_HikerRussellAfter:
	.string "All right, then! I've decided.\p"
	.string "I'm not leaving until my Pokémon\n"
	.string "get tougher!$"

Johto_UnionCave_1F_Text_HikerRussellSeen:
	.string "You're headed to Azalea, are you?\p"
	.string "Let my Pokémon see if you are good\n"
	.string "enough to battle.$"

Johto_UnionCave_1F_Text_HikerRussellBeaten:
	.string "Oh, oh, oh!$"

Johto_UnionCave_1F_Text_FirebreatherBillAfter:
	.string "On weekends, you can hear strange\n"
	.string "roars from deep in the cave.$"

Johto_UnionCave_1F_Text_FirebreatherBillSeen:
	.string "Zubat's Supersonic keeps confusing\n"
	.string "my Pokémon.\p"
	.string "I'm seriously upset about that!$"

Johto_UnionCave_1F_Text_FirebreatherBillBeaten:
	.string "I flamed out!$"

Johto_UnionCave_1F_Text_PokemaniacLarryAfter:
	.string "Every Friday, you can hear Pokémon\n"
	.string "roars from deep inside the cave.$"

Johto_UnionCave_1F_Text_PokemaniacLarrySeen:
	.string "I roam far and wide in search of\n"
	.string "Pokémon.\p"
	.string "Are you looking for Pokémon too?\p"
	.string "Then you're my collecting rival!$"

Johto_UnionCave_1F_Text_PokemaniacLarryBeaten:
	.string "Ugh. My poor Pokémon…$"

Johto_UnionCave_1F_Text_FirebreatherRayAfter:
	.string "It's my Pokémon's fire that lights\n"
	.string "up this cave.$"

Johto_UnionCave_1F_Text_FirebreatherRaySeen:
	.string "If it's light, a cave isn't scary.\p"
	.string "If you're strong, Pokémon aren't\n"
	.string "scary.$"

Johto_UnionCave_1F_Text_FirebreatherRayBeaten:
	.string "Flash!$"

