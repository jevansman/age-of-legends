RuinsOfAlph_B1F_MapScripts::
	.byte 0

RuinsOfAlph_B1F_EventScript_Chat1::
	lock
	faceplayer
	msgbox Johto_RuinsOfAlph_B1F_Text_Hiker, MSGBOX_DEFAULT
	release
	end

RuinsOfAlph_B1F_EventScript_Chat2::
	lock
	faceplayer
	msgbox Johto_RuinsOfAlph_B1F_Text_Gramps, MSGBOX_DEFAULT
	release
	end

RuinsOfAlph_B1F_EventScript_Chat3::
	lock
	faceplayer
	msgbox Johto_RuinsOfAlph_B1F_Text_Teacher, MSGBOX_DEFAULT
	release
	end

Johto_RuinsOfAlph_B1F_Text_Hiker:
	.string "This is a big room, but there's\n"
	.string "nothing here.$"

Johto_RuinsOfAlph_B1F_Text_Gramps:
	.string "Ancient buildings are often\n"
	.string "tombs of kings.\p"
	.string "Like the pyramids, for\n"
	.string "instance.$"

Johto_RuinsOfAlph_B1F_Text_Teacher:
	.string "This place has a mystical\n"
	.string "quality to it.\p"
	.string "It feels sort of ethereal\n"
	.string "even.$"

