// Age of Legends: 3 more PC boxes (15-17). The Age of Legends Pokedex has 517 species and the
// PC held 420 + 6 in the party, so a player finishing it had to release Pokemon. The 14 boxes in the PC sectors were
// already full of data (34,928 of 35,712 bytes), so boxes 15-17 live here and are saved in the two "special" sectors
// that Emerald used for e-Reader Trainer Hill data and Battle Frontier recorded battles (both switched off here).
// The special sectors aren't double-buffered like the main save, so they're written right after it.
#include "global.h"
#include "pokemon_storage_system.h"
#include "save.h"
#include "malloc.h"
#include "string_util.h"
#include "constants/characters.h"

static const u8 sText_Box[] = _("Box");
static const u8 sText_Memorial[] = _("Memorial");

#define AOL_EXTRA_BOXES_MAGIC 0x41584258 // "XBXA"
#define SPECIAL_PAYLOAD (SECTOR_COUNTER_OFFSET - 4)   // what Try{Read,Write}SpecialSaveSector copy, after the sentinel

EWRAM_DATA struct AoLExtraBoxes gAoLExtraBoxes = {0};

STATIC_ASSERT(sizeof(struct AoLExtraBoxes) <= 2 * SPECIAL_PAYLOAD, AoLExtraBoxesFitTwoSectors);

static void NameBox(u32 i)
{
    if (gPokemonStoragePtr->aolMemorialBoxes & (1 << (AOL_SAVED_BOXES_COUNT + i)))
    {
        StringCopy(gAoLExtraBoxes.boxNames[i], sText_Memorial);
    }
    else
    {
        u8 *dest = StringCopy(gAoLExtraBoxes.boxNames[i], sText_Box);
        ConvertIntToDecimalStringN(dest, AOL_SAVED_BOXES_COUNT + i + 1, STR_CONV_MODE_LEFT_ALIGN, 2);
    }
    gAoLExtraBoxes.boxWallpapers[i] = (AOL_SAVED_BOXES_COUNT + i) % 16;
}

static void Reset(void)
{
    u32 i;
    CpuFill32(0, &gAoLExtraBoxes, sizeof(gAoLExtraBoxes));
    gAoLExtraBoxes.magic = AOL_EXTRA_BOXES_MAGIC;
    for (i = 0; i < AOL_EXTRA_BOXES_COUNT; i++)
        NameBox(i);
}

// 1.3.18 could blank these boxes in the World Tournament. A name without an end ran on through memory when the PC
// showed it, so any box like that gets its name back.
static void MendNames(void)
{
    u32 i, j;

    for (i = 0; i < AOL_EXTRA_BOXES_COUNT; i++)
    {
        for (j = 0; j <= BOX_NAME_LENGTH && gAoLExtraBoxes.boxNames[i][j] != EOS; j++)
            ;
        if (j > BOX_NAME_LENGTH)
            NameBox(i);
    }
}

void AoL_ExtraBoxesSave(void)
{
    const u8 *src = (const u8 *)&gAoLExtraBoxes;
    u8 *buf = AllocZeroed(SECTOR_SIZE);
    if (buf == NULL)
        return;
    gAoLExtraBoxes.magic = AOL_EXTRA_BOXES_MAGIC;
    memcpy(buf, src, SPECIAL_PAYLOAD);
    TryWriteSpecialSaveSector(SECTOR_ID_TRAINER_HILL, buf);
    CpuFill32(0, buf, SECTOR_SIZE);
    memcpy(buf, src + SPECIAL_PAYLOAD, sizeof(gAoLExtraBoxes) - SPECIAL_PAYLOAD);
    TryWriteSpecialSaveSector(SECTOR_ID_RECORDED_BATTLE, buf);
    Free(buf);
}

void AoL_ExtraBoxesLoad(void)
{
    u8 *dst = (u8 *)&gAoLExtraBoxes;
    u8 *buf = AllocZeroed(SECTOR_SIZE);
    bool32 ok = FALSE;
    if (buf != NULL && TryReadSpecialSaveSector(SECTOR_ID_TRAINER_HILL, buf) == SAVE_STATUS_OK)
    {
        memcpy(dst, buf, SPECIAL_PAYLOAD);
        if (TryReadSpecialSaveSector(SECTOR_ID_RECORDED_BATTLE, buf) == SAVE_STATUS_OK)
        {
            memcpy(dst + SPECIAL_PAYLOAD, buf, sizeof(gAoLExtraBoxes) - SPECIAL_PAYLOAD);
            ok = gAoLExtraBoxes.magic == AOL_EXTRA_BOXES_MAGIC;
        }
    }
    if (buf != NULL)
        Free(buf);
    if (!ok)
        Reset();   // a save from before this, or a new game: three empty boxes
    MendNames();
}
