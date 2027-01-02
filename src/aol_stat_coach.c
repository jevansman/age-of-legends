// Age of Legends: the League Stat Coach.
// One NPC in each League lobby: judges a Pokemon's IVs and EVs, Hyper Trains a stat
// to 31 for one Bottle Cap, wipes EVs, sets a preset EV spread, and pays out
// Bottle Caps earned from badges (2 per badge, all four regions).
#include "global.h"
#include "event_data.h"
#include "four_regions.h"
#include "item.h"
#include "pokemon.h"
#include "string_util.h"
#include "constants/items.h"
#include "constants/characters.h"
#include "constants/party_menu.h"
#include "constants/vars.h"

#define CAPS_PER_BADGE 2

// Menu order used by the script: HP, Attack, Defense, Sp. Atk, Sp. Def, Speed.
static const u8 sMenuToStat[NUM_STATS] = {STAT_HP, STAT_ATK, STAT_DEF, STAT_SPATK, STAT_SPDEF, STAT_SPEED};

// EV presets, in stat order HP, Atk, Def, Speed, SpAtk, SpDef.
static const u8 sPresets[][NUM_STATS] =
{
    {  4, 252,   0, 252,   0,   0}, // fast physical
    {  4,   0,   0, 252, 252,   0}, // fast special
    {252, 252,   4,   0,   0,   0}, // bulky physical
    {252,   0,   0,   0, 252,   4}, // bulky special
    {252,   0, 252,   0,   0,   4}, // physical wall
    {252,   0,   4,   0,   0, 252}, // special wall
};

static struct Pokemon *ChosenMon(void)
{
    if (gSpecialVar_0x8004 >= PARTY_SIZE)
        return NULL;
    if (GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_SPECIES) == SPECIES_NONE
     || GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_IS_EGG))
        return NULL;
    return &gPlayerParty[gSpecialVar_0x8004];
}

// Result: number of caps handed over (0 none due), 0xFFFF bag full. gStringVar1 = the number.
void AoL_StatCoach_PayCaps(void)
{
    u32 r, i, badges = 0, earned, paid;

    for (r = REGION_KANTO; r <= REGION_SINNOH; r++)
        for (i = 0; i < NUM_BADGES; i++)
            if (FlagGet(GetRegionBadgeFlag(r, i)))
                badges++;
    earned = badges * CAPS_PER_BADGE;
    paid = VarGet(VAR_AOL_STAT_COACH_CAPS);
    gSpecialVar_Result = 0;
    if (earned <= paid)
        return;
    if (!AddBagItem(ITEM_BOTTLE_CAP, earned - paid))
    {
        gSpecialVar_Result = 0xFFFF;
        return;
    }
    gSpecialVar_Result = earned - paid;
    ConvertIntToDecimalStringN(gStringVar1, earned - paid, STR_CONV_MODE_LEFT_ALIGN, 3);
    VarSet(VAR_AOL_STAT_COACH_CAPS, earned);
}

static void AppendNum(u8 *dst, const u8 *label, u32 n, bool32 last)
{
    u8 num[8];
    StringAppend(dst, label);
    ConvertIntToDecimalStringN(num, n, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringAppend(dst, num);
    if (!last)
        StringAppend(dst, COMPOUND_STRING(", "));
}

// Writes the judge's report for party slot 0x8004 into gStringVar4. Result 0 = no Pokemon.
void AoL_StatCoach_Judge(void)
{
    static const u8 *const labels[NUM_STATS] = {
        COMPOUND_STRING("HP "), COMPOUND_STRING("Atk "), COMPOUND_STRING("Def "),
        COMPOUND_STRING("SpA "), COMPOUND_STRING("SpD "), COMPOUND_STRING("Spe "),
    };
    struct Pokemon *mon = ChosenMon();
    u32 i, total = 0;
    u8 *s = gStringVar4;

    gSpecialVar_Result = 0;
    if (mon == NULL)
        return;
    gSpecialVar_Result = 1;
    s[0] = EOS;
    StringAppend(s, COMPOUND_STRING("IVs: "));
    for (i = 0; i < NUM_STATS; i++)
    {
        u32 st = sMenuToStat[i];
        u32 iv = GetMonData(mon, MON_DATA_HYPER_TRAINED_HP + st) ? MAX_PER_STAT_IVS : GetMonData(mon, MON_DATA_HP_IV + st);
        if (i == 3)
            StringAppend(s, COMPOUND_STRING("\n"));
        AppendNum(s, labels[i], iv, i == NUM_STATS - 1);
    }
    StringAppend(s, COMPOUND_STRING(".\pEVs: "));
    for (i = 0; i < NUM_STATS; i++)
    {
        u32 ev = GetMonData(mon, MON_DATA_HP_EV + sMenuToStat[i]);
        total += ev;
        if (i == 3)
            StringAppend(s, COMPOUND_STRING("\n"));
        AppendNum(s, labels[i], ev, i == NUM_STATS - 1);
    }
    StringAppend(s, COMPOUND_STRING(".\pThat's "));
    {
        u8 num[8];
        ConvertIntToDecimalStringN(num, total, STR_CONV_MODE_LEFT_ALIGN, 3);
        StringAppend(s, num);
    }
    StringAppend(s, COMPOUND_STRING(" of 510 EVs used."));
}

// 0x8004 slot, 0x8005 menu stat (0-5). Result: 0 already 31, 1 trained, 2 no Bottle Cap, 3 no Pokemon.
void AoL_StatCoach_HyperTrain(void)
{
    struct Pokemon *mon = ChosenMon();
    u32 st;
    bool8 yes = TRUE;

    if (mon == NULL || gSpecialVar_0x8005 >= NUM_STATS)
    {
        gSpecialVar_Result = 3;
        return;
    }
    st = sMenuToStat[gSpecialVar_0x8005];
    if (GetMonData(mon, MON_DATA_HYPER_TRAINED_HP + st) || GetMonData(mon, MON_DATA_HP_IV + st) >= MAX_PER_STAT_IVS)
    {
        gSpecialVar_Result = 0;
        return;
    }
    if (!CheckBagHasItem(ITEM_BOTTLE_CAP, 1))
    {
        gSpecialVar_Result = 2;
        return;
    }
    RemoveBagItem(ITEM_BOTTLE_CAP, 1);
    SetMonData(mon, MON_DATA_HYPER_TRAINED_HP + st, &yes);
    CalculateMonStats(mon);
    gSpecialVar_Result = 1;
}

// 0x8004 slot. Result 1 done, 0 no Pokemon.
void AoL_StatCoach_ResetEVs(void)
{
    struct Pokemon *mon = ChosenMon();
    u32 i;
    u8 zero = 0;

    gSpecialVar_Result = 0;
    if (mon == NULL)
        return;
    for (i = 0; i < NUM_STATS; i++)
        SetMonData(mon, MON_DATA_HP_EV + i, &zero);
    CalculateMonStats(mon);
    gSpecialVar_Result = 1;
}

// 0x8004 slot, 0x8005 preset (0-5). Result 1 done, 0 no Pokemon.
void AoL_StatCoach_SetPreset(void)
{
    struct Pokemon *mon = ChosenMon();
    u32 i;

    gSpecialVar_Result = 0;
    if (mon == NULL || gSpecialVar_0x8005 >= ARRAY_COUNT(sPresets))
        return;
    for (i = 0; i < NUM_STATS; i++)
    {
        u8 ev = sPresets[gSpecialVar_0x8005][i];
        SetMonData(mon, MON_DATA_HP_EV + i, &ev);
    }
    CalculateMonStats(mon);
    gSpecialVar_Result = 1;
}
