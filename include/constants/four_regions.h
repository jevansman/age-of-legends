#ifndef GUARD_CONSTANTS_FOUR_REGIONS_H
#define GUARD_CONSTANTS_FOUR_REGIONS_H

// Four Regions: Kanto, Johto, Hoenn and Sinnoh in one game.
// Region numbers usable from event scripts (they match enum Region in
// constants/regions.h, which scripts can't read).
#define FR_REGION_KANTO   1
#define FR_REGION_JOHTO   2
#define FR_REGION_HOENN   3
#define FR_REGION_SINNOH  4

// Ferry menu ids (10 + region). They sit after the ids each port uses for
// its own local boats (Canalave uses 0-3). Plain numbers, because script
// macros split their arguments on spaces.
#define FR_FERRY_TO_KANTO   11
#define FR_FERRY_TO_JOHTO   12
#define FR_FERRY_TO_HOENN   13
#define FR_FERRY_TO_SINNOH  14
// Age of Legends: extra ports. A region's first port (the four
// above) opens with the region; these only appear once you've been there.
#define FR_FERRY_TO_SLATEPORT  15
#define FR_FERRY_TO_CANALAVE   16
#define FR_FERRY_TO_SNOWPOINT  17
#define FR_FERRY_TO_TOURNAMENT 18 // the World Tournament grounds (Hoenn's old Battle Frontier), after Steven's funeral
#define FR_FERRY_CANCEL     99

// VAR_FR_ARRIVAL_SCENE value while Rowan walks you from the dock into his lab
#define FR_ARRIVAL_ROWAN_LAB 14

// FourRegions_CheckFerryParty results
#define FR_FERRY_OK         0
#define FR_FERRY_DEPOSIT    1
#define FR_FERRY_NO_MONS    2
#define FR_FERRY_PC_FULL    3

#endif // GUARD_CONSTANTS_FOUR_REGIONS_H
