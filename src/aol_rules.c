#include "global.h"
#include "aol_hisui.h"
#include "aol_rules.h"
#include "battle.h"
#include "caps.h"
#include "event_data.h"
#include "four_regions.h"
#include "party_menu.h"
#include "main.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "save.h"
#include "script_pokemon_util.h"
#include "string_util.h"
#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/region_map_sections.h"

// Age of Legends test 148: game rules and the two Nuzlocke modes.
//
// Saved in struct PokemonStorage (aolRules, aolMemorialBoxes, aolNuzAreas). Saves made before test 148
// read those as 0, which is every rule at the way the game played until then.

STATIC_ASSERT(MAPSEC_COUNT <= AOL_NUZ_AREA_BYTES * 8, AoLNuzAreasFit);
#define AOL_MEMORIAL_BOX_LIMIT (TOTAL_BOXES_COUNT < 16 ? TOTAL_BOXES_COUNT : 16)   // u16 mask: boxes 1-16 can be MEMORIAL

#define RULE_BITS(rule)   ((rule) * 2)
#define NUZ_ENDED_BIT     (1u << 30)   // the run was lost with nothing left: rules lifted early

// The intro's rules screen runs before NewGameInitData clears the save, so its picks wait here.
EWRAM_DATA static u32 sIntroRules = 0;
EWRAM_DATA static bool8 sIntroRulesPending = FALSE;
EWRAM_DATA static bool8 sIntroExpShare = FALSE;

// One battle's Nuzlocke state
enum
{
    NUZ_BATTLE_NONE,        // trainer battle, or rules off
    NUZ_BATTLE_CATCHABLE,   // this is the area's one encounter
    NUZ_BATTLE_BLOCKED,     // area already used, or a dupe
};
EWRAM_DATA static u8 sNuzBattle = 0;
EWRAM_DATA static bool8 sNuzWhiteOut = FALSE;
EWRAM_DATA static u8 sNuzFallenCount = 0;
EWRAM_DATA static u32 sNuzFallen[PARTY_SIZE * 2][2] = {0}; // personality, OT id
EWRAM_DATA static u8 sNuzMoved = 0; // moved to the Memorial, not told yet
EWRAM_DATA static u8 sNuzMovedName[POKEMON_NAME_BUFFER_SIZE] = {0};

static const u8 sValueCounts[AOL_RULE_COUNT] =
{
    [AOL_RULE_BAG_IN_BATTLE]  = 2,
    [AOL_RULE_LEVEL_CAPS]     = 3,
    [AOL_RULE_HARD_MODE]      = 2,
    [AOL_RULE_EXP_SHARE]      = 2,
    [AOL_RULE_FAST_BATTLES]   = 2,
    [AOL_RULE_SHINY_ODDS]     = 2,
    [AOL_RULE_HIDDEN_ABILITY] = 2,
    [AOL_RULE_AUTO_RUN]       = 2,
    [AOL_RULE_ENCOUNTERS]     = 3,
    [AOL_RULE_TEXT_SPEED]     = 4,
    [AOL_RULE_NUZLOCKE]       = 3,
};

u32 AoL_RuleValueCount(enum AoLRule rule)
{
    return sValueCounts[rule];
}

static u32 *RulesWord(void)
{
    if (sIntroRulesPending)
        return &sIntroRules;
    return &gPokemonStoragePtr->aolRules;
}

u32 AoL_GetRule(enum AoLRule rule)
{
    switch (rule)
    {
    case AOL_RULE_EXP_SHARE:
        return sIntroRulesPending ? sIntroExpShare : FlagGet(FLAG_EXP_SHARE_ON);
    case AOL_RULE_TEXT_SPEED:
        return gSaveBlock2Ptr->optionsTextSpeed > OPTIONS_TEXT_SPEED_INSTANT ? OPTIONS_TEXT_SPEED_MID : gSaveBlock2Ptr->optionsTextSpeed;
    default:
    {
        u32 value = (*RulesWord() >> RULE_BITS(rule)) & 3;
        return value < sValueCounts[rule] ? value : 0;
    }
    }
}

void AoL_SetRule(enum AoLRule rule, u32 value)
{
    if (value >= sValueCounts[rule])
        value = 0;
    switch (rule)
    {
    case AOL_RULE_EXP_SHARE:
        if (sIntroRulesPending)
            sIntroExpShare = value;
        else if (value)
            FlagSet(FLAG_EXP_SHARE_ON);
        else
            FlagClear(FLAG_EXP_SHARE_ON);
        break;
    case AOL_RULE_TEXT_SPEED:
        gSaveBlock2Ptr->optionsTextSpeed = value;
        break;
    default:
        *RulesWord() = (*RulesWord() & ~(3u << RULE_BITS(rule))) | (value << RULE_BITS(rule));
        break;
    }
}

// The intro screen writes into sIntroRules; NewGameInitData then clears the save and calls this.
void AoL_BeginIntroRules(void)
{
    sIntroRules = 0;
    sIntroExpShare = FALSE;
    sIntroRulesPending = TRUE;
}

void AoL_ApplyIntroRules(void)
{
    if (!sIntroRulesPending)
        return;
    sIntroRulesPending = FALSE;
    gPokemonStoragePtr->aolRules = sIntroRules;
    gPokemonStoragePtr->aolMemorialBoxes = 0;
    memset(gPokemonStoragePtr->aolNuzAreas, 0, sizeof(gPokemonStoragePtr->aolNuzAreas));
    AoL_SetRule(AOL_RULE_EXP_SHARE, sIntroExpShare);
}

// ---------------------------------------------------------------------------
// What the rules mean for the rest of the game
// ---------------------------------------------------------------------------

bool32 AoL_NuzlockeActive(void)
{
    if (sIntroRulesPending)
        return FALSE;
    if (AoL_GetRule(AOL_RULE_NUZLOCKE) == AOL_NUZLOCKE_OFF)
        return FALSE;
    if (gPokemonStoragePtr->aolRules & NUZ_ENDED_BIT)
        return FALSE;
    return !FlagGet(FLAG_AOL_WORLD_CHAMPION);
}

bool32 AoL_HardcoreActive(void)
{
    return AoL_NuzlockeActive() && AoL_GetRule(AOL_RULE_NUZLOCKE) == AOL_NUZLOCKE_HARDCORE;
}

bool32 AoL_PlayerCanUseBagInBattle(void)
{
    if (AoL_HardcoreActive())
        return FALSE;
    return AoL_GetRule(AOL_RULE_BAG_IN_BATTLE);
}

bool32 AoL_TrainersUseBagItems(void)
{
    return AoL_GetRule(AOL_RULE_BAG_IN_BATTLE);
}

bool32 AoL_LevelCapsHard(void)
{
    return AoL_HardcoreActive() || AoL_GetRule(AOL_RULE_LEVEL_CAPS) == AOL_LEVEL_CAPS_HARD;
}

u32 AoL_ExpCapType(void)
{
    if (AoL_LevelCapsHard())
        return EXP_CAP_HARD;
    if (AoL_GetRule(AOL_RULE_LEVEL_CAPS) == AOL_LEVEL_CAPS_SOFT)
        return EXP_CAP_SOFT;
    return EXP_CAP_NONE;
}

bool32 AoL_HardMode(void)
{
    return AoL_GetRule(AOL_RULE_HARD_MODE);
}

bool32 AoL_FastBattles(void)
{
    return AoL_GetRule(AOL_RULE_FAST_BATTLES);
}

// Boosted: 16 rolls in all, so about 1 in 512; normal is 2, 1 in 4096 (each roll is 1 in 8192).
u32 AoL_ExtraShinyRolls(void)
{
    return AoL_GetRule(AOL_RULE_SHINY_ODDS) ? 15 : 1;    // test 214: was 7 / 0, half of what the rules screen says
}

bool32 AoL_WildHiddenAbilities(void)
{
    return AoL_GetRule(AOL_RULE_HIDDEN_ABILITY);
}

bool32 AoL_AutoRun(void)
{
    return AoL_GetRule(AOL_RULE_AUTO_RUN);
}

u32 AoL_ScaleEncounterRate(u32 rate)
{
    switch (AoL_GetRule(AOL_RULE_ENCOUNTERS))
    {
    case AOL_ENCOUNTERS_LOW:
        return rate / 2;
    case AOL_ENCOUNTERS_HIGH:
        return rate * 2;
    }
    return rate;
}

bool32 AoL_ForceSetBattleStyle(void)
{
    return AoL_HardcoreActive();
}

// ---------------------------------------------------------------------------
// Nuzlocke: one catch per area
// ---------------------------------------------------------------------------

static u32 CurrentArea(void)
{
    return gMapHeader.regionMapSectionId;
}

static bool32 IsAreaUsed(u32 area)
{
    if (area >= MAPSEC_COUNT)
        return FALSE;
    return (gPokemonStoragePtr->aolNuzAreas[area / 8] >> (area % 8)) & 1;
}

static void UseArea(u32 area)
{
    if (area < MAPSEC_COUNT)
        gPokemonStoragePtr->aolNuzAreas[area / 8] |= 1 << (area % 8);
}

static bool32 IsCaught(enum Species species)
{
    return GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT);
}

// specialvar VAR_RESULT: Nuzlocke rules are on and this area's one Pokemon is still to come (test 220: sellers warn you)
bool32 AoL_NuzlockeAreaOpen(void)
{
    return AoL_NuzlockeActive() && !IsAreaUsed(CurrentArea());
}

// Dupes clause: a species whose evolution family you've already caught doesn't use the area.
static bool32 FamilyCaught(enum Species species)
{
    enum Species stack[24];
    u32 n = 0, guard = 0;
    enum Species base = species, pre;

    while ((pre = GetSpeciesPreEvolution(base)) != SPECIES_NONE && guard++ < 4)
        base = pre;

    stack[n++] = base;
    while (n > 0)
    {
        enum Species s = stack[--n];
        const struct Evolution *evos;
        u32 i;

        if (IsCaught(s))
            return TRUE;
        evos = GetSpeciesEvolutions(s);
        if (evos == NULL)
            continue;
        for (i = 0; evos[i].method != EVOLUTIONS_END; i++)
        {
            if (evos[i].method == EVO_NONE)
                continue;
            if (n < ARRAY_COUNT(stack) && evos[i].targetSpecies != s)
                stack[n++] = evos[i].targetSpecies;
        }
    }
    return FALSE;
}

// weekend playtest: a Hisuian family and the normal one are different Pokemon for the dupes clause
// (Hisuian Sneasel / Sneasel, Hisuian Cyndaquil caught in Sinnoh / Cyndaquil from Johto)
static bool32 DupeCaught(struct Pokemon *wild, enum Species species)
{
    s32 h = AoL_HisuiFamilyCaught(species, AoL_IsWildMonHisuian(wild));
    if (h >= 0)
        return h;
    return FamilyCaught(species);
}

static bool32 AnyFoeShiny(void)
{
    u32 i;
    for (i = 0; i < 2; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && IsMonShiny(mon))
            return TRUE;
    }
    return FALSE;
}

// Rocket's signal makes the Lake of Rage's Magikarp and Gyarados shiny 1 time in 8 (CreateWildMon), so the shiny
// clause alone would hand a Nuzlocke as many red Gyarados as it likes. The first one you catch there counts;
// after that they're dupes like any other.
static bool32 IsLakeOfRageShiny(enum Species species)
{
    return (species == SPECIES_MAGIKARP || species == SPECIES_GYARADOS)
        && gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_LAKE_OF_RAGE)
        && (gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_LAKE_OF_RAGE) || gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_LAKE_OF_RAGE_LOW_TIDE));
}

void AoL_NuzlockeOnBattleStart(void)
{
    enum Species species;
    u32 area;

    sNuzBattle = NUZ_BATTLE_NONE;
    sNuzWhiteOut = FALSE;
    if (!AoL_NuzlockeActive())
        return;
    if (gBattleTypeFlags & (BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED))
        return;

    species = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES);
    area = CurrentArea();
    if (AnyFoeShiny() && !(IsLakeOfRageShiny(species) && FlagGet(FLAG_AOL_LAKE_SHINY_CAUGHT)))
        sNuzBattle = NUZ_BATTLE_CATCHABLE;     // shiny clause: always catchable, doesn't use the area
    else if (IsAreaUsed(area) || DupeCaught(&gParties[B_TRAINER_OPPONENT_A][0], species))
        sNuzBattle = NUZ_BATTLE_BLOCKED;       // area used, or a dupe (which doesn't use it up)
    else
    {
        UseArea(area);                         // this is the area's one encounter, caught or not
        sNuzBattle = NUZ_BATTLE_CATCHABLE;
    }
}

bool32 AoL_NuzlockeCanThrowBall(void)
{
    if (!AoL_NuzlockeActive())
        return TRUE;
    return sNuzBattle != NUZ_BATTLE_BLOCKED;
}

void AoL_NuzlockeOnBallCatch(struct Pokemon *mon)
{
    if (AoL_NuzlockeActive() && IsMonShiny(mon) && IsLakeOfRageShiny(GetMonData(mon, MON_DATA_SPECIES)))
        FlagSet(FLAG_AOL_LAKE_SHINY_CAUGHT);
}

// Gifts, eggs and legends that join you use up the area too.
// They still join you if the area is already used: the story needs them.
void AoL_NuzlockeOnMonGiven(void)
{
    if (gMain.inBattle || !AoL_NuzlockeActive())
        return;
    UseArea(CurrentArea());
}

// ---------------------------------------------------------------------------
// Nuzlocke: fainted = gone
// ---------------------------------------------------------------------------

void AoL_NuzlockeNoteFaint(u32 battler)
{
    struct Pokemon *mon;
    u32 personality, otId, i;

    if (!AoL_NuzlockeActive())
        return;
    if (gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED | BATTLE_TYPE_FRONTIER))
        return;
    if (!IsOnPlayerSide(battler))
        return;
    // In a battle beside a partner, only the left side is yours.
    if ((gBattleTypeFlags & BATTLE_TYPE_INGAME_PARTNER) && GetBattlerPosition(battler) != B_POSITION_PLAYER_LEFT)
        return;

    mon = &gParties[B_TRAINER_PLAYER][gBattlerPartyIndexes[battler]];
    personality = GetMonData(mon, MON_DATA_PERSONALITY);
    otId = GetMonData(mon, MON_DATA_OT_ID);
    for (i = 0; i < sNuzFallenCount; i++)
    {
        if (sNuzFallen[i][0] == personality && sNuzFallen[i][1] == otId)
            return;
    }
    if (sNuzFallenCount < ARRAY_COUNT(sNuzFallen))
    {
        sNuzFallen[sNuzFallenCount][0] = personality;
        sNuzFallen[sNuzFallenCount][1] = otId;
        sNuzFallenCount++;
    }
}

void AoL_NuzlockeOnWhiteOut(void)
{
    if (AoL_NuzlockeActive())
        sNuzWhiteOut = TRUE;
}

bool32 AoL_IsMemorialBox(u32 boxId)
{
    return boxId < AOL_MEMORIAL_BOX_LIMIT && ((gPokemonStoragePtr->aolMemorialBoxes >> boxId) & 1);
}

bool32 AoL_MemorialLocked(void)
{
    return AoL_NuzlockeActive();
}

static const u8 sText_Memorial[] = _("Memorial");

static s32 FindMemorialSlot(u32 *boxOut)
{
    s32 box, pos;

    // a memorial box with room, from the last box back
    for (box = AOL_MEMORIAL_BOX_LIMIT - 1; box >= 0; box--)
    {
        if (!AoL_IsMemorialBox(box))
            continue;
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
        {
            if (GetBoxMonDataAt(box, pos, MON_DATA_SPECIES) == SPECIES_NONE)
            {
                *boxOut = box;
                return pos;
            }
        }
    }
    // otherwise the last empty box becomes one
    for (box = AOL_MEMORIAL_BOX_LIMIT - 1; box >= 0; box--)
    {
        if (AoL_IsMemorialBox(box) || CountMonsInBox(box) != 0)
            continue;
        gPokemonStoragePtr->aolMemorialBoxes |= 1 << box;
        StringCopy(GetBoxNamePtr(box), sText_Memorial);
        *boxOut = box;
        return 0;
    }
    return -1;
}

static bool32 MoveToMemorial(struct Pokemon *mon)
{
    u32 box = 0;
    s32 pos = FindMemorialSlot(&box);

    if (pos < 0)
        return FALSE;
    SetBoxMonAt(box, pos, &mon->box);
    ZeroMonData(mon);
    return TRUE;
}

static bool32 IsFallen(struct Pokemon *mon)
{
    u32 personality = GetMonData(mon, MON_DATA_PERSONALITY);
    u32 otId = GetMonData(mon, MON_DATA_OT_ID);
    u32 i;

    for (i = 0; i < sNuzFallenCount; i++)
    {
        if (sNuzFallen[i][0] == personality && sNuzFallen[i][1] == otId)
            return TRUE;
    }
    return FALSE;
}

extern const u8 AoL_EventScript_NuzlockeFallenOne[];
extern const u8 AoL_EventScript_NuzlockeFallenMany[];
extern const u8 AoL_EventScript_NuzlockeFromPC[];
extern const u8 AoL_EventScript_NuzlockeRunOver[];
extern const u8 AoL_EventScript_HardcoreGameOver[];

// Brings the first Pokemon from the PC (not a memorial box) into an empty party. FALSE if there's none.
// One over this region's level cap doesn't count (losing a new region's team used to hand you
// a Lv44 from the last one at cap 15), so with nothing else left the run is over. Soft or no caps: anything counts.
static bool32 TakeFirstFromPC(void)
{
    u32 box, pos;

    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        if (AoL_IsMemorialBox(box))
            continue;
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
        {
            struct BoxPokemon *boxMon = GetBoxedMonPtr(box, pos);
            if (GetBoxMonData(boxMon, MON_DATA_SPECIES) == SPECIES_NONE || GetBoxMonData(boxMon, MON_DATA_IS_EGG))
                continue;
            if (IsBoxMonOverCurrentLevelCap(boxMon))
                continue;
            BoxMonToMon(boxMon, &gParties[B_TRAINER_PLAYER][0]);
            ZeroBoxMonData(boxMon);
            HealPokemon(&gParties[B_TRAINER_PLAYER][0]);
            GetMonNickname(&gParties[B_TRAINER_PLAYER][0], gStringVar1);
            CalculatePlayerPartyCount();
            return TRUE;
        }
    }
    return FALSE;
}

static u32 ReturnFallen(u32 n, bool32 anyLevel)
{
    u32 box, pos;

    for (box = 0; box < TOTAL_BOXES_COUNT && n < PARTY_SIZE; box++)
    {
        if (!AoL_IsMemorialBox(box))
            continue;
        for (pos = 0; pos < IN_BOX_COUNT && n < PARTY_SIZE; pos++)
        {
            struct BoxPokemon *boxMon = GetBoxedMonPtr(box, pos);
            if (GetBoxMonData(boxMon, MON_DATA_SPECIES) == SPECIES_NONE)
                continue;
            if (!anyLevel && IsBoxMonOverCurrentLevelCap(boxMon))
                continue;
            BoxMonToMon(boxMon, &gParties[B_TRAINER_PLAYER][n]);
            ZeroBoxMonData(boxMon);
            HealPokemon(&gParties[B_TRAINER_PLAYER][n]);
            n++;
        }
    }
    return n;
}

// The run is over and the rules lift. The fallen come back (healed), up to six: those within the level cap,
// so not an earlier region's fallen while this region's are waiting.
static void EndNuzlockeRun(void)
{
    gPokemonStoragePtr->aolRules |= NUZ_ENDED_BIT;
    if (ReturnFallen(0, FALSE) == 0)
        ReturnFallen(0, TRUE);
    CalculatePlayerPartyCount();
}

// A Hardcore whiteout ends the run before Mom or the nurse says anything (field_screen_effect.c).
const u8 *AoL_HardcoreWhiteOutScript(void)
{
    if (!sNuzWhiteOut || !AoL_HardcoreActive())
        return NULL;
    sNuzFallenCount = 0;
    sNuzWhiteOut = FALSE;
    return AoL_EventScript_HardcoreGameOver;
}

static void BuryFallen(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        if (IsFallen(mon))
        {
            if (sNuzMoved == 0)
                GetMonNickname(mon, sNuzMovedName);
            if (MoveToMemorial(mon))
                sNuzMoved++;
        }
    }
    sNuzFallenCount = 0;
    CompactPartySlots();
    CalculatePlayerPartyCount();
}

// special AoL_HealBetweenBattles: for a heal with another battle still to come in the same scene (the World
// Tournament's rounds, two Rocket Executives in a row). The field can't move the fallen until the scene is over,
// so a plain heal handed them back for the next battle. Losing everyone is left for the field.
void AoL_HealBetweenBattles(void)
{
    u32 i;

    if (AoL_NuzlockeActive() && sNuzFallenCount != 0)
    {
        for (i = 0; i < PARTY_SIZE; i++)
        {
            struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
            if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && !GetMonData(mon, MON_DATA_IS_EGG) && !IsFallen(mon))
            {
                BuryFallen();
                break;
            }
        }
    }
    HealPlayerParty();
}

// specialvar VAR_RESULT: how many went to the Memorial and haven't been told of. Their name and number for the message.
u32 AoL_NuzlockeTakeFallenCount(void)
{
    u32 moved = sNuzMoved;

    if (moved == 0) // nobody fell: the name was never set, and copying it ran on through memory and wiped every text (1.3.18)
        return 0;
    StringCopy(gStringVar2, sNuzMovedName);
    ConvertIntToDecimalStringN(gStringVar3, moved, STR_CONV_MODE_LEFT_ALIGN, 2);
    sNuzMoved = 0;
    return moved;
}

// Run from the field (FourRegions_GetPendingStoryScript) once a battle and its script are over.
const u8 *AoL_NuzlockeGetPendingScript(void)
{
    if (sNuzFallenCount == 0 && !sNuzWhiteOut && sNuzMoved == 0)
        return NULL;

    if (!AoL_NuzlockeActive())
    {
        sNuzFallenCount = 0;
        sNuzMoved = 0;
        sNuzWhiteOut = FALSE;
        return NULL;
    }

    if (sNuzWhiteOut && AoL_HardcoreActive())
    {
        sNuzFallenCount = 0;
        sNuzWhiteOut = FALSE;
        return AoL_EventScript_HardcoreGameOver;
    }

    BuryFallen();
    sNuzWhiteOut = FALSE;

    if (gPartiesCount[B_TRAINER_PLAYER] == 0 || CountPartyNonEggMons() == 0)
    {
        sNuzMoved = 0;
        if (TakeFirstFromPC())
            return AoL_EventScript_NuzlockeFromPC;
        EndNuzlockeRun();
        return AoL_EventScript_NuzlockeRunOver;
    }
    switch (AoL_NuzlockeTakeFallenCount())
    {
    case 0:
        return NULL;
    case 1:
        return AoL_EventScript_NuzlockeFallenOne;
    default:
        return AoL_EventScript_NuzlockeFallenMany;
    }
}

// special AoL_NuzlockeGameOver: Hardcore run lost. The save is erased and the game starts over.
void AoL_NuzlockeGameOver(void)
{
    ClearSaveData();
    DoSoftReset();
}
