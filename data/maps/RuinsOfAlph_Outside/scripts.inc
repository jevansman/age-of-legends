RuinsOfAlph_Outside_MapScripts::
	.byte 0

RuinsOfAlph_Outside_EventScript_Trainer1::
	trainerbattle_single TRAINER_JOHTO_NATHAN, Johto_RuinsOfAlph_Outside_Text_PsychicNathan_Seen, Johto_RuinsOfAlph_Outside_Text_PsychicNathan_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, RuinsOfAlph_Outside_EventScript_Trainer1_Rematch
	msgbox Johto_RuinsOfAlph_Outside_Text_PsychicNathan_After, MSGBOX_AUTOCLOSE
	end

RuinsOfAlph_Outside_EventScript_Trainer1_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_NATHAN, Johto_RuinsOfAlph_Outside_Text_PsychicNathan_Seen, Johto_RuinsOfAlph_Outside_Text_PsychicNathan_Beaten
	msgbox Johto_RuinsOfAlph_Outside_Text_PsychicNathan_After, MSGBOX_AUTOCLOSE
	end

RuinsOfAlph_Outside_EventScript_Trainer2::
	trainerbattle_single TRAINER_JOHTO_STAN, Johto_RuinsOfAlph_Outside_Text_SuperNerdStan_Seen, Johto_RuinsOfAlph_Outside_Text_SuperNerdStan_Beaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, RuinsOfAlph_Outside_EventScript_Trainer2_Rematch
	msgbox Johto_RuinsOfAlph_Outside_Text_SuperNerdStan_After, MSGBOX_AUTOCLOSE
	end

RuinsOfAlph_Outside_EventScript_Trainer2_Rematch::
	trainerbattle_rematch TRAINER_JOHTO_STAN, Johto_RuinsOfAlph_Outside_Text_SuperNerdStan_Seen, Johto_RuinsOfAlph_Outside_Text_SuperNerdStan_Beaten
	msgbox Johto_RuinsOfAlph_Outside_Text_SuperNerdStan_After, MSGBOX_AUTOCLOSE
	end

RuinsOfAlph_Outside_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_RuinsOfAlph_Outside_Text_Youngster1, MSGBOX_DEFAULT
	release
	end

RuinsOfAlph_Outside_EventScript_Chat4::
	lock
	faceplayer
	msgbox Johto_RuinsOfAlph_Outside_Text_Fisher1, MSGBOX_DEFAULT
	release
	end

RuinsOfAlph_Outside_EventScript_Chat5::
	lock
	faceplayer
	msgbox Johto_RuinsOfAlph_Outside_Text_Fisher2, MSGBOX_DEFAULT
	release
	end

RuinsOfAlph_Outside_EventScript_Chat6::
	lock
	faceplayer
	msgbox Johto_RuinsOfAlph_Outside_Text_Youngster2, MSGBOX_DEFAULT
	release
	end

RuinsOfAlph_Outside_EventScript_Sign7::
	msgbox Johto_RuinsOfAlph_Outside_Text_MainSign, MSGBOX_SIGN
	end

RuinsOfAlph_Outside_EventScript_Sign8::
	msgbox Johto_RuinsOfAlph_Outside_Text_ResearchSign, MSGBOX_SIGN
	end

RuinsOfAlph_Outside_EventScript_Sign9::
	msgbox Johto_RuinsOfAlph_Outside_Text_ResearchSign, MSGBOX_SIGN
	end

RuinsOfAlph_Outside_EventScript_Sign10::
	msgbox Johto_RuinsOfAlph_Outside_Text_MysteryChamberSign, MSGBOX_SIGN
	end

Johto_RuinsOfAlph_Outside_Text_PsychicNathan_After:
	.string "I like thinking here.$"

Johto_RuinsOfAlph_Outside_Text_PsychicNathan_Seen:
	.string "Hmmm… This is a strange place.$"

Johto_RuinsOfAlph_Outside_Text_PsychicNathan_Beaten:
	.string "…$"

Johto_RuinsOfAlph_Outside_Text_SuperNerdStan_After:
	.string "The Ruins are from about 1500\n"
	.string "years ago.\p"
	.string "Nobody knows who built them.\p"
	.string "It's also not known if the Pokémon\n"
	.string "statues have any meaning.\p"
	.string "It's all one big mystery…$"

Johto_RuinsOfAlph_Outside_Text_SuperNerdStan_Seen:
	.string "What do you want? I'm studying--\n"
	.string "don't disturb me!$"

Johto_RuinsOfAlph_Outside_Text_SuperNerdStan_Beaten:
	.string "Sorry…\n"
	.string "I'm frustrated by our lack of\p"
	.string "real understanding…$"

Johto_RuinsOfAlph_Outside_Text_Youngster1:
	.string "There are many kinds of Unown, so\n"
	.string "we use them for our secret codes.$"

Johto_RuinsOfAlph_Outside_Text_Fisher1:
	.string "While exploring the Ruins, we\n"
	.string "suddenly noticed an odd presence.\p"
	.string "We all got scared and ran away.\n"
	.string "You should be careful too.$"

Johto_RuinsOfAlph_Outside_Text_Fisher2:
	.string "The Ruins hide a huge secret!\p"
	.string "…I think…$"

Johto_RuinsOfAlph_Outside_Text_Youngster2:
	.string "A… H… E… A… D… Hmm…\p"
	.string "What?\p"
	.string "I'm decoding this message!$"

Johto_RuinsOfAlph_Outside_Text_MainSign:
	.string "Ruins of Alph\n"
	.string "Visitors Welcome$"

Johto_RuinsOfAlph_Outside_Text_ResearchSign:
	.string "Ruins of Alph Research Center\p"
	.string "THE AUTHORITY ON THE\n"
	.string "RUINS OF ALPH$"

Johto_RuinsOfAlph_Outside_Text_MysteryChamberSign:
	.string "Mystery Stone Panel Chamber$"

