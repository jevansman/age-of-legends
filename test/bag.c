#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "four_regions.h"
#include "item_menu.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "test/overworld_script.h"
#include "test/test.h"

TEST("TMs and HMs are sorted correctly in the bag")
{
    struct BagPocket *pocket = &gBagPockets[POCKET_TM_HM];

    ASSUME(GetItemPocket(ITEM_HM07) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM25) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM14) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM42) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_HM05) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM05) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM01) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_HM02) == POCKET_TM_HM);

    /*
     * Note: I would add a test to make sure that TMs are sorted correctly by move name,
     * but downstream users are likely to rearrange TMs so this would just be a nuisance.
     */

    RUN_OVERWORLD_SCRIPT(
        additem ITEM_HM07;
        additem ITEM_TM25;
        additem ITEM_TM14;
        additem ITEM_TM42;
        additem ITEM_HM05;
        additem ITEM_TM05;
        additem ITEM_TM01;
        additem ITEM_HM02;
    );

    SortItemsInBag(&gBagPockets[POCKET_TM_HM], SORT_BY_INDEX);

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_TM01);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_TM05);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_TM14);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_TM25);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_TM42);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_HM02);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_HM05);
    EXPECT_EQ(pocket->itemSlots[7].itemId, ITEM_HM07);
    EXPECT_EQ(pocket->itemSlots[8].itemId, ITEM_NONE);
}

TEST("Berries are sorted correctly in the bag")
{
    struct BagPocket *pocket = &gBagPockets[POCKET_BERRIES];

    ASSUME(GetItemPocket(ITEM_POMEG_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_MAGOST_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_KELPSY_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_MICLE_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_CHARTI_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_GANLON_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_ORAN_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_CHERI_BERRY) == POCKET_BERRIES);

    RUN_OVERWORLD_SCRIPT(
        additem ITEM_POMEG_BERRY;
        additem ITEM_MAGOST_BERRY;
        additem ITEM_KELPSY_BERRY;
        additem ITEM_MICLE_BERRY;
        additem ITEM_CHARTI_BERRY;
        additem ITEM_GANLON_BERRY;
        additem ITEM_ORAN_BERRY;
        additem ITEM_CHERI_BERRY;
    );

    SortItemsInBag(&gBagPockets[POCKET_BERRIES], SORT_BY_INDEX);

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_CHERI_BERRY);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_ORAN_BERRY);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_POMEG_BERRY);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_KELPSY_BERRY);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_MAGOST_BERRY);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_CHARTI_BERRY);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_GANLON_BERRY);
    EXPECT_EQ(pocket->itemSlots[7].itemId, ITEM_MICLE_BERRY);
    EXPECT_EQ(pocket->itemSlots[8].itemId, ITEM_NONE);

    SortItemsInBag(&gBagPockets[POCKET_BERRIES], SORT_ALPHABETICALLY);

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_CHARTI_BERRY);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_CHERI_BERRY);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_GANLON_BERRY);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_KELPSY_BERRY);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_MAGOST_BERRY);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_MICLE_BERRY);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_ORAN_BERRY);
    EXPECT_EQ(pocket->itemSlots[7].itemId, ITEM_POMEG_BERRY);
    EXPECT_EQ(pocket->itemSlots[8].itemId, ITEM_NONE);
}

TEST("Items are correctly sorted and compacted in the bag")
{
    struct BagPocket *pocket = &gBagPockets[POCKET_ITEMS];
    memset(pocket->itemSlots, 0, 30 * sizeof(struct ItemSlot));

    ASSUME(GetItemPocket(ITEM_NUGGET) == POCKET_ITEMS);
    ASSUME(GetItemPocket(ITEM_BIG_NUGGET) == POCKET_ITEMS);
    ASSUME(GetItemPocket(ITEM_TINY_MUSHROOM) == POCKET_ITEMS);
    ASSUME(GetItemPocket(ITEM_BIG_MUSHROOM) == POCKET_ITEMS);
    ASSUME(GetItemPocket(ITEM_PEARL) == POCKET_ITEMS);
    ASSUME(GetItemPocket(ITEM_BIG_PEARL) == POCKET_ITEMS);

    RUN_OVERWORLD_SCRIPT(
        additem ITEM_NUGGET;
        additem ITEM_BIG_NUGGET;
        additem ITEM_TINY_MUSHROOM;
        additem ITEM_BIG_MUSHROOM;
        additem ITEM_PEARL;
        additem ITEM_BIG_PEARL;
    );

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_NUGGET);
    EXPECT_EQ(pocket->itemSlots[0].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_BIG_NUGGET);
    EXPECT_EQ(pocket->itemSlots[1].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_TINY_MUSHROOM);
    EXPECT_EQ(pocket->itemSlots[2].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_BIG_MUSHROOM);
    EXPECT_EQ(pocket->itemSlots[3].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_PEARL);
    EXPECT_EQ(pocket->itemSlots[4].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_BIG_PEARL);
    EXPECT_EQ(pocket->itemSlots[5].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_NONE);

    SortItemsInBag(&gBagPockets[POCKET_ITEMS], SORT_ALPHABETICALLY);

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_BIG_MUSHROOM);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_BIG_NUGGET);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_BIG_PEARL);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_NUGGET);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_PEARL);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_TINY_MUSHROOM);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_NONE);

    // Try removing the big items, check that everything is compacted correctly

    RUN_OVERWORLD_SCRIPT(
        removeitem ITEM_BIG_NUGGET;
        removeitem ITEM_BIG_MUSHROOM;
        removeitem ITEM_BIG_PEARL;
    );

    CompactItemsInBagPocket(POCKET_ITEMS);

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_NUGGET);
    EXPECT_EQ(pocket->itemSlots[0].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_PEARL);
    EXPECT_EQ(pocket->itemSlots[1].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_TINY_MUSHROOM);
    EXPECT_EQ(pocket->itemSlots[2].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_NONE);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_NONE);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_NONE);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_NONE);
}

// Age of Legends test 230: the bigger pockets share the room of the old SaveBlock1 ones (see struct Bag)
static enum Item NthItemOf(enum Pocket pocketId, u32 n)
{
    for (u32 item = ITEM_NONE + 1; item < ITEMS_COUNT; item++)
    {
        if (GetItemPocket(item) == pocketId && n-- == 0)
            return item;
    }
    return ITEM_NONE;
}

TEST("AoL bag: every pocket holds what it says and no pocket writes over another")
{
    static const enum Pocket sPockets[] = {POCKET_ITEMS, POCKET_KEY_ITEMS, POCKET_POKE_BALLS, POCKET_BERRIES};
    u32 i, p, counts[ARRAY_COUNT(sPockets)];

    ClearBag();
    ApplyNewEncryptionKeyToBagItems(gSaveBlock2Ptr->encryptionKey);
    gSaveBlock2Ptr->encryptionKey = 0x1234ABCD;
    ClearBag();
    for (p = 0; p < ARRAY_COUNT(sPockets); p++)
    {
        for (i = 0; i < gBagPockets[sPockets[p]].capacity; i++)
        {
            enum Item item = NthItemOf(sPockets[p], i);
            if (item == ITEM_NONE)
                break;
            EXPECT(AddBagItem(item, 1 + i % 5));
        }
        counts[p] = i;
    }
    EXPECT_EQ(counts[0], BAG_ITEMS_COUNT);
    EXPECT_EQ(counts[1], BAG_KEYITEMS_COUNT);
    EXPECT(!AddBagItem(NthItemOf(POCKET_ITEMS, BAG_ITEMS_COUNT), 1));
    // a new encryption key reaches every slot, the far ones too
    ApplyNewEncryptionKeyToBagItems(0x55667788);
    gSaveBlock2Ptr->encryptionKey = 0x55667788;
    for (p = 0; p < ARRAY_COUNT(sPockets); p++)
    {
        for (i = 0; i < counts[p]; i++)
        {
            struct ItemSlot slot = BagPocket_GetSlotData(&gBagPockets[sPockets[p]], i);
            EXPECT_EQ(slot.itemId, NthItemOf(sPockets[p], i));
            EXPECT_EQ(slot.quantity, 1 + i % 5);
        }
    }
    // take the first one out: everything moves up over the join
    EXPECT(RemoveBagItem(NthItemOf(POCKET_ITEMS, 0), 1));
    CompactItemsInBagPocket(POCKET_ITEMS);
    for (i = 0; i < BAG_ITEMS_COUNT - 1; i++)
        EXPECT_EQ(GetBagItemId(POCKET_ITEMS, i), NthItemOf(POCKET_ITEMS, i + 1));
    EXPECT_EQ(GetBagItemId(POCKET_ITEMS, BAG_ITEMS_COUNT - 1), ITEM_NONE);
    EXPECT_EQ(GetBagItemId(POCKET_BERRIES, 0), NthItemOf(POCKET_BERRIES, 0));
    ClearBag();
}

TEST("AoL bag: a save from before the pockets grew keeps everything")
{
    struct ItemSlot *old = (struct ItemSlot *)&gSaveBlock1Ptr->bag;
    u32 i, version;
    u16 key = gSaveBlock2Ptr->encryptionKey;
    PARAMETRIZE { version = 0; }
    PARAMETRIZE { version = 3; }

    ClearBag();
    // old layout: items[30], keyItems[30], pokeBalls[16], TMsHMs[64], berries[46]
    for (i = 0; i < 30; i++)
        old[30 + i] = (struct ItemSlot) {NthItemOf(POCKET_KEY_ITEMS, i), 1 ^ key};
    for (i = 0; i < 16; i++)
        old[60 + i] = (struct ItemSlot) {NthItemOf(POCKET_POKE_BALLS, i), (3 + i) ^ key};
    for (i = 0; i < 46; i++)
        old[140 + i] = (struct ItemSlot) {NthItemOf(POCKET_BERRIES, i), (2 + i) ^ key};
    if (version == 0)
    {
        for (i = 0; i < 30; i++)
            old[i] = (struct ItemSlot) {NthItemOf(POCKET_ITEMS, i), (7 + i) ^ key};
        for (i = 0; i < 64; i++)
            old[76 + i] = (struct ItemSlot) {gTMHMItemMoveIds[i + 1].itemId, 1 ^ key};
    }
    else
    {
        for (i = 0; i < 90; i++)
            gPokemonStoragePtr->aolBagItems[i] = (struct ItemSlot) {NthItemOf(POCKET_ITEMS, i), (7 + i) ^ key};
    }
    gPokemonStoragePtr->aolBagVersion = version;

    FourRegions_MigrateBag();

    for (i = 0; i < (version == 0 ? 30 : 90); i++)
    {
        EXPECT_EQ(GetBagItemId(POCKET_ITEMS, i), NthItemOf(POCKET_ITEMS, i));
        EXPECT_EQ(GetBagItemQuantity(POCKET_ITEMS, i), 7 + i);
    }
    for (; i < BAG_ITEMS_COUNT; i++)
        EXPECT_EQ(GetBagItemId(POCKET_ITEMS, i), ITEM_NONE);
    for (i = 0; i < BAG_KEYITEMS_COUNT; i++)
        EXPECT_EQ(GetBagItemId(POCKET_KEY_ITEMS, i), i < 30 ? NthItemOf(POCKET_KEY_ITEMS, i) : ITEM_NONE);
    for (i = 0; i < BAG_POKEBALLS_COUNT; i++)
        EXPECT_EQ(GetBagItemId(POCKET_POKE_BALLS, i), i < 16 ? NthItemOf(POCKET_POKE_BALLS, i) : ITEM_NONE);
    for (i = 0; i < BAG_BERRIES_COUNT; i++)
        EXPECT_EQ(GetBagItemId(POCKET_BERRIES, i), i < 46 ? NthItemOf(POCKET_BERRIES, i) : ITEM_NONE);
    EXPECT_EQ(GetBagItemQuantity(POCKET_BERRIES, 45), 47);
    if (version == 0)
        EXPECT(CheckBagHasItem(gTMHMItemMoveIds[64].itemId, 1));
    ClearBag();
}

TEST("AoL bag: a key item lost to the old full pocket comes back")
{
    ClearBag();
    FlagSet(FLAG_SN_VEIL_STORAGE_OPEN);
    FlagClear(FLAG_AOL_GOT_AZURE_FLUTE);
    AoL_GiveBackLostKeyItems();
    EXPECT(CheckBagHasItem(ITEM_GALACTIC_KEY, 1));
    EXPECT(!CheckBagHasItem(ITEM_AZURE_FLUTE, 1));
    AoL_GiveBackLostKeyItems();
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_GALACTIC_KEY), 1);
    FlagClear(FLAG_SN_VEIL_STORAGE_OPEN);
    ClearBag();
}
