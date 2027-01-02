Route22_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route22_Frlg_OnTransitionAoL
	.byte 0

@ test 241: from here the Indigo Plateau is on Kanto's Fly map (Route 26 North: Johto's)
Route22_Frlg_OnTransitionAoL:
	setflag FLAG_AOL_INDIGO_FROM_KANTO
	end






















Route22_EventScript_LeagueGateSign::
	msgbox Route22_Text_LeagueGateSign, MSGBOX_SIGN
	end




@ Translated in RB as "{RIVAL}: What? Why do I have 2 POKéMON? You should catch some more too!"



@ Translated in RB as "{RIVAL}: Hahaha! {PLAYER}! That's your best? You're nowhere near as good as me, pal! Go train some more! You loser!"
Route22_Text_LeagueGateSign::
	.string "Pokémon League\n"
	.string "Front Gate$"

