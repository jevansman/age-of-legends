@ Age of Legends: chapter cards. Chapter 1 is shown by the intro itself
@ (src/rowan_intro.c, where the TV scene used to be). Chapters 2-4 are a black screen with the chapter
@ number and name the first time you reach Johto, Hoenn and Sinnoh. Chapter 5 (test 178) comes up in the black
@ straight after the war (age_of_legends_war.inc, before the funeral).
@ special AoL_ShowChapterCard: VAR_0x8004 = chapter, VAR_0x8005 = 1 to leave the screen black afterwards
@ (a warp follows). The chapter names are easy to change here.

gText_AoL_Chapter1::
	.string "CHAPTER 1$"
gText_AoL_Chapter1Name::
	.string "The Road from Pallet$"
gText_AoL_Chapter2::
	.string "CHAPTER 2$"
gText_AoL_Chapter2Name::
	.string "The Sacred Fire$"   @ test 178
gText_AoL_Chapter3::
	.string "CHAPTER 3$"
gText_AoL_Chapter3Name::
	.string "The Gathering Storm$"
gText_AoL_Chapter4::
	.string "CHAPTER 4$"
gText_AoL_Chapter4Name::
	.string "Judgment$"   @ test 178
gText_AoL_Chapter5::
	.string "CHAPTER 5$"
gText_AoL_Chapter5Name::
	.string "Age of Legends$"   @ test 178: after the war, to the end of the game

@ On the ferry, after the voyage's fade to black and before the warp.
AoL_EventScript_ChapterOnFerry::
	goto_if_eq VAR_0x8009, FR_REGION_JOHTO, AoL_EventScript_ChapterFerry2
	goto_if_eq VAR_0x8009, FR_REGION_HOENN, AoL_EventScript_ChapterFerry3
	goto_if_eq VAR_0x8009, FR_REGION_SINNOH, AoL_EventScript_ChapterFerry4
	return
AoL_EventScript_ChapterFerry2:
	goto_if_set FLAG_AOL_CHAPTER2, AoL_EventScript_ChapterReturn
	goto_if_set FLAG_JOHTO_STARTER_RECEIVED, AoL_EventScript_ChapterReturn
	setflag FLAG_AOL_CHAPTER2
	setvar VAR_0x8004, 2
	goto AoL_EventScript_ChapterFerryShow
AoL_EventScript_ChapterFerry3:
	goto_if_set FLAG_AOL_CHAPTER3, AoL_EventScript_ChapterReturn
	goto_if_set FLAG_HOENN_STARTER_RECEIVED, AoL_EventScript_ChapterReturn
	setflag FLAG_AOL_CHAPTER3
	setvar VAR_0x8004, 3
	goto AoL_EventScript_ChapterFerryShow
AoL_EventScript_ChapterFerry4:
	goto_if_set FLAG_AOL_CHAPTER4, AoL_EventScript_ChapterReturn
	goto_if_set FLAG_SINNOH_STARTER_RECEIVED, AoL_EventScript_ChapterReturn
	setflag FLAG_AOL_CHAPTER4
	setvar VAR_0x8004, 4
AoL_EventScript_ChapterFerryShow:
	setvar VAR_0x8005, 1
	special AoL_ShowChapterCard
	waitstate
AoL_EventScript_ChapterReturn:
	return

@ On foot (or any other way in): from FourRegions_GetPendingStoryScript the first time you stand on a
@ map of the region.
AoL_EventScript_Chapter2Field::
	lockall
	setflag FLAG_AOL_CHAPTER2
	setvar VAR_0x8004, 2
	goto AoL_EventScript_ChapterFieldShow
AoL_EventScript_Chapter3Field::
	lockall
	setflag FLAG_AOL_CHAPTER3
	setvar VAR_0x8004, 3
	goto AoL_EventScript_ChapterFieldShow
AoL_EventScript_Chapter4Field::
	lockall
	setflag FLAG_AOL_CHAPTER4
	setvar VAR_0x8004, 4
AoL_EventScript_ChapterFieldShow:
	setvar VAR_0x8005, 0
	special AoL_ShowChapterCard
	waitstate
	releaseall
	end
