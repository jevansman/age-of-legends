#ifndef GUARD_POKEMON_STORAGE_SYSTEM_H
#define GUARD_POKEMON_STORAGE_SYSTEM_H

// Age of Legends: 3 more boxes. Boxes 1-14 stay in the PC's save sectors (old saves
// load unchanged); boxes 15-17 live in gAoLExtraBoxes, saved in the two spare special sectors (src/aol_extra_boxes.c).
#define AOL_SAVED_BOXES_COUNT   14
#define AOL_EXTRA_BOXES_COUNT   3
#define TOTAL_BOXES_COUNT       (AOL_SAVED_BOXES_COUNT + AOL_EXTRA_BOXES_COUNT)
#define IN_BOX_ROWS             5 // Number of rows, 6 Pokémon per row
#define IN_BOX_COLUMNS          6 // Number of columns, 5 Pokémon per column
#define IN_BOX_COUNT            (IN_BOX_ROWS * IN_BOX_COLUMNS)
#define BOX_NAME_LENGTH         8
#define MAX_FUSION_STORAGE      4

#define AOL_TEAM_PHOTOS_COUNT 7

// One Pokemon of a winning team, as its picture needs it
struct AoLPhotoMon
{
    u16 species:11;
    u16 isShiny:1;
    u16 isFemale:1;
    u16 unused:3;
} __attribute__((packed, aligned(2)));
STATIC_ASSERT(sizeof(struct AoLPhotoMon) == 2, AoLPhotoMonIsTwoBytes);

/*
            COLUMNS
ROWS        0   1   2   3   4   5
            6   7   8   9   10  11
            12  13  14  15  16  17
            18  19  20  21  22  23
            24  25  26  27  28  29
*/

struct PokemonStorage
{
    /*0x0000*/ u8 currentBox;
    /*0x0001*/ struct BoxPokemon boxes[AOL_SAVED_BOXES_COUNT][IN_BOX_COUNT];
    /*0x8344*/ u8 boxNames[AOL_SAVED_BOXES_COUNT][BOX_NAME_LENGTH + 1];
    /*0x83C2*/ u8 boxWallpapers[AOL_SAVED_BOXES_COUNT];
    /*0x8432*/ struct Pokemon fusions[MAX_FUSION_STORAGE];
    // Age of Legends: bigger Items and TM/HM pockets. Appended so old saves load these as zero
    // and FourRegions_MigrateBag moves the old SaveBlock1 pockets in.
    struct ItemSlot aolBagItemsV2[BAG_ITEMS_COUNT_V2]; // tests 136-192; moved into aolBagItems once (version 3)
    struct ItemSlot aolBagTMsHMs[BAG_TMHM_COUNT_V1]; // test 136-146 saves; moved into aolTMHMBits once (version 2)
    u8 aolBagVersion;
    // Age of Legends test 147: one bit per TM/HM owned (index from GetItemTMHMIndex - 1). TMs never run out,
    // so the TM pocket is rebuilt from these bits on loading and kept in RAM (gAoLTMHMPocket).
    u8 aolTMHMBits[AOL_TMHM_BITS_BYTES];
    // Age of Legends test 148: game rules (aol_rules.h) and the Nuzlocke record. Older saves read these as 0.
    u32 aolRules;
    u16 aolMemorialBoxes;                 // boxes the Nuzlocke made MEMORIAL boxes
    u8 aolNuzAreas[AOL_NUZ_AREA_BYTES];   // one bit per map section: its one catch is used
    u32 aolHisuiFamilies;                 // weekend playtest: Hisuian / normal family caught bits (src/aol_hisui.c)
    // Age of Legends test 193: the Items pocket, 90 slots (appended; older saves read it as zero and migrate)
    struct ItemSlot aolBagItems[BAG_ITEMS_MAIN_COUNT]; // the rest of the pocket: gSaveBlock1Ptr->bag.itemsExtra
    // The Badge Box's team photos (include/badge_box.h). Appended, so older saves have none (AoL_FindOldTeamPhotos).
    struct AoLPhotoMon aolTeamPhotos[AOL_TEAM_PHOTOS_COUNT][PARTY_SIZE];
};

extern struct PokemonStorage *gPokemonStoragePtr;

struct AoLExtraBoxes
{
    u32 magic;
    struct BoxPokemon boxes[AOL_EXTRA_BOXES_COUNT][IN_BOX_COUNT];
    u8 boxNames[AOL_EXTRA_BOXES_COUNT][BOX_NAME_LENGTH + 1];
    u8 boxWallpapers[AOL_EXTRA_BOXES_COUNT];
};
extern struct AoLExtraBoxes gAoLExtraBoxes;
void AoL_ExtraBoxesSave(void);
void AoL_ExtraBoxesLoad(void);
#define AOL_BOXMON(box, pos) ((box) < AOL_SAVED_BOXES_COUNT ? &gPokemonStoragePtr->boxes[box][pos] : &gAoLExtraBoxes.boxes[(box) - AOL_SAVED_BOXES_COUNT][pos])

void DrawTextWindowAndBufferTiles(const u8 *string, void *dst, u8 zero1, u8 zero2, s32 bytesToBuffer);
u8 CountMonsInBox(u8 boxId);
s16 GetFirstFreeBoxSpot(u8 boxId);
u8 CountPartyAliveNonEggMonsExcept(u8 slotToIgnore);
u16 CountPartyAliveNonEggMons_IgnoreVar0x8004Slot(void);
u8 CountPartyMons(void);
u8 *StringCopyAndFillWithSpaces(u8 *dst, const u8 *src, u16 n);
void ShowPokemonStorageSystemPC(void);
void ResetPokemonStorageSystem(void);
s16 CompactPartySlots(void);
u8 StorageGetCurrentBox(void);
u32 GetBoxMonDataAt(u8 boxId, u8 boxPosition, s32 request);
void SetBoxMonDataAt(u8 boxId, u8 boxPosition, s32 request, const void *value);
u32 GetCurrentBoxMonData(u8 boxPosition, s32 request);
void SetCurrentBoxMonData(u8 boxPosition, s32 request, const void *value);
u32 GetAndCopyBoxMonDataAt(u8 boxId, u8 boxPosition, s32 request, void *dst);
void SetBoxMonAt(u8 boxId, u8 boxPosition, struct BoxPokemon *src);
void ZeroBoxMonAt(u8 boxId, u8 boxPosition);
void BoxMonAtToMon(u8 boxId, u8 boxPosition, struct Pokemon *dst);
struct BoxPokemon *GetBoxedMonPtr(u8 boxId, u8 boxPosition);
u8 *GetBoxNamePtr(u8 boxId);
s16 AdvanceStorageMonIndex(struct BoxPokemon *boxMons, u8 currIndex, u8 maxIndex, u8 mode);
bool8 CheckFreePokemonStorageSpace(void);
bool32 CheckBoxMonSanityAt(u32 boxId, u32 boxPosition);
u32 CountStorageNonEggMons(void);
bool32 AnyStorageMonWithMove(enum Move move);

void ResetWaldaWallpaper(void);
void SetWaldaWallpaperLockedOrUnlocked(bool32 unlocked);
bool32 IsWaldaWallpaperUnlocked(void);
u32 GetWaldaWallpaperPatternId(void);
void SetWaldaWallpaperPatternId(u8 id);
u32 GetWaldaWallpaperIconId(void);
void SetWaldaWallpaperIconId(u8 id);
u16 *GetWaldaWallpaperColorsPtr(void);
void SetWaldaWallpaperColors(u16 color1, u16 color2);
u8 *GetWaldaPhrasePtr(void);
void SetWaldaPhrase(const u8 *src);
bool32 IsWaldaPhraseEmpty(void);

void ChooseMonFromStorage();
u32 CountPartyNonEggMons(void);
void RemoveSelectedPcMon(struct Pokemon *mon);

#endif // GUARD_POKEMON_STORAGE_SYSTEM_H
