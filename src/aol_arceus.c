// Test 138: the wild ARCEUS now follows the same rule as yours below: it changes
// type only when it uses JUDGMENT (taking the type that hits your POKeMON hardest, my call), and every other move
// keeps its own type and leaves ARCEUS the type it is. The test 123 notes below describe the old every-move rule.
// Age of Legends test 123: ARCEUS in the HALL OF ORIGIN, called with the AZURE FLUTE once
// every other POKeMON has been obtained, with "Absolute Multitype":
//  - before EVERY move ARCEUS uses, it picks one of the 18 types at random (repeats allowed) and becomes that
//    single type, with a battle message; the type stays until its next move, so it also decides how your
//    attacks hit it (weaknesses, resistances, immunities);
//  - the move is used with that type and STAB (my call: damaging moves take the new type, like JUDGMENT with
//    a PLATE; status moves keep their own; see AOL_MULTITYPE_MOVES_TAKE_TYPE below);
//  - once per move: multi-hit loops, called moves and the like never pick twice (one pick per action);
//  - only in phase 2 (FLAG_AOL_ARCEUS_PHASE2, set by the HALL OF ORIGIN script just for that battle).
// The picture follows the type too: ARCEUS's battle sprite takes that type's colours.
// (7 Dec 10:20pm: one battle only, Absolute Multitype from its first move; the "phase 2" names stayed.)
//
// The player's OWN ARCEUS. Test 137: "this only works when
// arceus is holding the legend plate, otherwise it's just regular normal type arceus or whatever type plate it's
// holding", and the form only changes when it uses JUDGMENT. So: holding the LEGEND PLATE, choosing JUDGMENT opens a
// small picker in the move menu's PP/TYPE box (src/battle_controller_player.c), starting on the type that hits the
// foe hardest; ARCEUS becomes that one type, JUDGMENT takes it with STAB, the colours follow, and it stays that type
// (every other move, PROTECT included, leaves it alone and keeps its own type) until its next JUDGMENT or it leaves
// the field. Without the LEGEND PLATE it's the ordinary ARCEUS: its held Plate's form, or Normal.
// My calls: no message when you pick the type it already is; no menu (so no change) when the game picks JUDGMENT
// for you (ENCORE and the like): it keeps the type it has.
#include "global.h"
#include "aol_arceus.h"
#include "battle.h"
#include "battle_controllers.h"
#include "battle_main.h"
#include "battle_util.h"
#include "event_data.h"
#include "item.h"
#include "pokedex.h"
#include "pokemon.h"
#include "random.h"
#include "string_util.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/moves.h"
#include "constants/species.h"

// TRUE: ARCEUS's damaging moves become the type it just picked (and get STAB from it). FALSE: its moves keep
// their own types and only ARCEUS's own type changes (STAB only when a move happens to match).
#define AOL_MULTITYPE_MOVES_TAKE_TYPE TRUE


static const struct
{
    enum Type type;
    enum Species form;  // the ARCEUS form with that type's colours (same stats; only its palette is used)
    enum Item plate;    // ITEM_NONE for NORMAL
} sMultitypes[] =
{
    { TYPE_NORMAL,   SPECIES_ARCEUS_NORMAL,   ITEM_NONE },
    { TYPE_FIGHTING, SPECIES_ARCEUS_FIGHTING, ITEM_FIST_PLATE },
    { TYPE_FLYING,   SPECIES_ARCEUS_FLYING,   ITEM_SKY_PLATE },
    { TYPE_POISON,   SPECIES_ARCEUS_POISON,   ITEM_TOXIC_PLATE },
    { TYPE_GROUND,   SPECIES_ARCEUS_GROUND,   ITEM_EARTH_PLATE },
    { TYPE_ROCK,     SPECIES_ARCEUS_ROCK,     ITEM_STONE_PLATE },
    { TYPE_BUG,      SPECIES_ARCEUS_BUG,      ITEM_INSECT_PLATE },
    { TYPE_GHOST,    SPECIES_ARCEUS_GHOST,    ITEM_SPOOKY_PLATE },
    { TYPE_STEEL,    SPECIES_ARCEUS_STEEL,    ITEM_IRON_PLATE },
    { TYPE_FIRE,     SPECIES_ARCEUS_FIRE,     ITEM_FLAME_PLATE },
    { TYPE_WATER,    SPECIES_ARCEUS_WATER,    ITEM_SPLASH_PLATE },
    { TYPE_GRASS,    SPECIES_ARCEUS_GRASS,    ITEM_MEADOW_PLATE },
    { TYPE_ELECTRIC, SPECIES_ARCEUS_ELECTRIC, ITEM_ZAP_PLATE },
    { TYPE_PSYCHIC,  SPECIES_ARCEUS_PSYCHIC,  ITEM_MIND_PLATE },
    { TYPE_ICE,      SPECIES_ARCEUS_ICE,      ITEM_ICICLE_PLATE },
    { TYPE_DRAGON,   SPECIES_ARCEUS_DRAGON,   ITEM_DRACO_PLATE },
    { TYPE_DARK,     SPECIES_ARCEUS_DARK,     ITEM_DREAD_PLATE },
    { TYPE_FAIRY,    SPECIES_ARCEUS_FAIRY,    ITEM_PIXIE_PLATE },
};

static bool32 InHallOfOrigin(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_HALL_OF_ORIGIN)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_HALL_OF_ORIGIN);
}

bool8 AoL_IsArceusPhase2(void)
{
    return FlagGet(FLAG_AOL_ARCEUS_PHASE2) && InHallOfOrigin();
}

static u32 GetMultitypeIndex(enum Type type)
{
    for (u32 i = 0; i < ARRAY_COUNT(sMultitypes); i++)
    {
        if (sMultitypes[i].type == type)
            return i;
    }
    return 0;
}

u32 AoL_MultitypeIndexOf(enum Type type)
{
    return GetMultitypeIndex(type);
}

// the wild ARCEUS in the HALL OF ORIGIN
static bool32 IsWildAbsoluteMultitype(enum BattlerId battler)
{
    if (!gMain.inBattle || battler >= gBattlersCount || !AoL_IsArceusPhase2())
        return FALSE;
    if (gBattleTypeFlags & BATTLE_TYPE_TRAINER || IsOnPlayerSide(battler))
        return FALSE;
    if (gBattleMons[battler].volatiles.transformed)
        return FALSE;
    return GET_BASE_SPECIES_ID(gBattleMons[battler].species) == SPECIES_ARCEUS;
}

// the player's own ARCEUS, out in battle under the player's control (not a partner's)
static bool32 IsPlayersOwnArceus(enum BattlerId battler)
{
    if (!gMain.inBattle || battler >= gBattlersCount)
        return FALSE;
    if (gBattlerBattleController[battler] != BATTLE_CONTROLLER_PLAYER)
        return FALSE;
    if (gBattleTypeFlags & (BATTLE_TYPE_PALACE | BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED))
        return FALSE;   // no move menu in the PALACE
    if (gBattleMons[battler].volatiles.transformed)
        return FALSE;
    if (gBattleMons[battler].item != ITEM_LEGEND_PLATE)
        return FALSE;   // test 137: only with the LEGEND PLATE
    return GET_BASE_SPECIES_ID(gBattleMons[battler].species) == SPECIES_ARCEUS;
}

bool32 AoL_IsAbsoluteMultitype(enum BattlerId battler)
{
    return IsWildAbsoluteMultitype(battler) || IsPlayersOwnArceus(battler);
}

// src/battle_controller_player.c: does choosing this move open the type picker? (test 137: JUDGMENT only)
bool32 AoL_PlayerPicksArceusType(enum BattlerId battler, enum Move move)
{
    return move == MOVE_JUDGMENT && IsPlayersOwnArceus(battler);
}

u32 AoL_MultitypeCount(void)
{
    return ARRAY_COUNT(sMultitypes);
}

enum Type AoL_MultitypeTypeAt(u32 index)
{
    return sMultitypes[index % ARRAY_COUNT(sMultitypes)].type;
}


// The battle canceler (src/battle_move_resolution.c, CANCELER_AOL_MULTITYPE, just before "ARCEUS used X!").
// TRUE: a type was picked; gStringVar1/gStringVar2 hold the plate and the type for the battle messages.
bool32 AoL_TryAbsoluteMultitype(enum BattlerId battler, enum Move move)
{
    u16 stamp;
    u32 i;
    enum Type type;

    bool32 isPlayers = IsPlayersOwnArceus(battler);

    if (!isPlayers && !IsWildAbsoluteMultitype(battler))
        return FALSE;
    if (move != MOVE_JUDGMENT)
    {
        gBattleStruct->aolPickedType[battler] = TYPE_NONE;
        return FALSE;   // test 137 (yours) / test 138 (the wild one): only JUDGMENT changes its form
    }
    if (isPlayers && gBattleStruct->aolPickedType[battler] == TYPE_NONE)
        return FALSE;   // no menu this time (a move the game chose): it keeps the type it has
    // one pick per action: a multi-hit move, a called move (Metronome, Sleep Talk...) or anything else that runs
    // through the cancelers again inside the same action keeps the type it already has
    stamp = (gBattleTurnCounter * MAX_BATTLERS_COUNT + gCurrentTurnActionNumber) + 1;
    if (gBattleStruct->aolMultitypeStamp == stamp)
        return FALSE;
    gBattleStruct->aolMultitypeStamp = stamp;

    if (isPlayers)
    {
        type = gBattleStruct->aolPickedType[battler];   // what the player picked in the move menu
        gBattleStruct->aolPickedType[battler] = TYPE_NONE;
        i = GetMultitypeIndex(type);
    }
    else
    {
        // test 138. My call: it reads your POKeMON and takes the
        // type that hits it hardest, like the LEGEND PLATE (it was a random type before every move).
        type = AoL_LegendPlateBestType(battler, gBattlerTarget);
        i = GetMultitypeIndex(type);
    }
    bool32 changed = gBattleMons[battler].types[0] != type || gBattleMons[battler].types[1] != type
                  || gBattleMons[battler].types[2] != TYPE_MYSTERY;
    SET_BATTLER_TYPE(battler, type);            // one type only: types[0] = types[1], no third type
    if (AOL_MULTITYPE_MOVES_TAKE_TYPE && !IsBattleMoveStatus(move) && move != MOVE_STRUGGLE)
        gBattleStruct->dynamicMoveType = type;  // the move about to be used (damage, STAB, effectiveness)
    if (isPlayers && !changed)
        return FALSE;                           // my call: picking the type it already is says nothing

    if (sMultitypes[i].plate == ITEM_NONE)
    {
        StringCopy(gStringVar1, COMPOUND_STRING("The Plates fell silent!"));
    }
    else
    {
        u8 *end = StringCopy(gStringVar1, COMPOUND_STRING("The "));
        end = CopyItemName(sMultitypes[i].plate, end);
        StringCopy(end, COMPOUND_STRING(" shone!"));
    }
    StringCopy(gStringVar2, gTypesInfo[type].name);
    return TRUE;
}

// GetDynamicMoveType (src/battle_main.c): what type ARCEUS's move is between picks (the AI's guesses, displays).
enum Type AoL_AbsoluteMultitypeMoveType(enum BattlerId battler, enum Move move)
{
    if (!AOL_MULTITYPE_MOVES_TAKE_TYPE || !AoL_IsAbsoluteMultitype(battler))
        return TYPE_NONE;
    if (IsBattleMoveStatus(move) || move == MOVE_STRUGGLE)
        return TYPE_NONE;
    if (move != MOVE_JUDGMENT)
        return TYPE_NONE;   // test 137/138: ARCEUS (yours or the wild one) only gives JUDGMENT its type
    // test 164: JUDGMENT is about to take the type that hits the foe hardest (the wild one always does; yours starts
    // its menu there), so that's what the AI and the move info should expect. With its current type the wild ARCEUS's
    // AI saw a weak JUDGMENT and only ever used Calm Mind and Recover against a Legend Plate team.
    if (gBattleStruct->aolPickedType[battler] != TYPE_NONE)
        return gBattleStruct->aolPickedType[battler];
    return AoL_LegendPlateBestType(battler, MAX_BATTLERS_COUNT);
}

// BattleLoadMonSpriteGfx / HandleSpeciesGfxDataChange: ARCEUS's battle picture in its current type's colours.
const u16 *AoL_MultitypeBattlePalette(enum BattlerId battler, bool32 isShiny, u32 personality)
{
    if (!AoL_IsAbsoluteMultitype(battler))
        return NULL;
    if (personality != gBattleMons[battler].personality)
        return NULL;    // another POKeMON's picture loading into the slot ARCEUS is leaving
    return GetMonSpritePalFromSpeciesAndPersonality(sMultitypes[GetMultitypeIndex(gBattleMons[battler].types[0])].form, isShiny, personality);
}

// The AZURE FLUTE (src/item_use.c): ARCEUS answers in the HALL OF ORIGIN, standing near the dais, for a WORLD
// CHAMPION who has every other POKeMON, until it's caught.
// Test 190: on SPEAR PILLAR the flute calls the stairway of light down (data/scripts/age_of_legends_t190.inc), once,
// for a WORLD CHAMPION who has every other POKeMON.
bool8 AoL_AzureFluteCanCallStairs(void)
{
    if (gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(MAP_SPEAR_PILLAR)
     || gSaveBlock1Ptr->location.mapNum != MAP_NUM(MAP_SPEAR_PILLAR))
        return FALSE;
    if (FlagGet(FLAG_AOL_HEAVEN_STAIRS) || !FlagGet(FLAG_AOL_WAR_OVER) || !FlagGet(FLAG_AOL_WORLD_CHAMPION))
        return FALSE;
    return AoL_HasAllCatchableMons();
}

bool8 AoL_AzureFluteCanCallArceus(void)
{
    if (!InHallOfOrigin() || FlagGet(FLAG_SN_DONE_ARCEUS))
        return FALSE;
    if (!FlagGet(FLAG_AOL_WORLD_CHAMPION) || !AoL_HasAllCatchableMons())
        return FALSE;
    return gSaveBlock1Ptr->pos.y <= 12;
}

// Age of Legends test 137: the LEGEND PLATE, ARCEUS's gift after the HALL OF ORIGIN. Held by
// ARCEUS, JUDGMENT takes the type that hits the foe hardest. Your own ARCEUS gets a type menu for JUDGMENT with
// it (see the top of this file), starting on that type. target: the foe the move is
// aimed at, or MAX_BATTLERS_COUNT for "whichever foe is in front of it" (the left one in a Double Battle).
// Ties go to the first type in the menu's order, so a foe nothing hits hard gets Normal.
enum Type AoL_LegendPlateBestType(enum BattlerId attacker, enum BattlerId target)
{
    enum Type defTypes[3];
    enum Type best = TYPE_NORMAL;
    uq4_12_t bestMod = 0;
    u32 i, j;

    if (!gMain.inBattle || attacker >= gBattlersCount)
        return TYPE_NORMAL;
    if (target >= gBattlersCount || target == attacker || IsBattlerAlly(attacker, target) || !IsBattlerAlive(target))
    {
        target = GetBattlerAtPosition(GetOppositePosition(GetBattlerPosition(attacker)));
        if (target >= gBattlersCount || !IsBattlerAlive(target))
        {
            target = GetBattlerAtPosition(GetPartnerPosition(GetOppositePosition(GetBattlerPosition(attacker))));
            if (target >= gBattlersCount || !IsBattlerAlive(target))
                return TYPE_NORMAL;
        }
    }
    GetBattlerTypes(target, FALSE, defTypes);
    for (i = 0; i < ARRAY_COUNT(sMultitypes); i++)
    {
        enum Type atk = sMultitypes[i].type;
        uq4_12_t mod = UQ_4_12(1.0);
        for (j = 0; j < 3; j++)
        {
            if (defTypes[j] == TYPE_MYSTERY || defTypes[j] == TYPE_NONE)
                continue;
            if (j > 0 && defTypes[j] == defTypes[0])
                continue;
            if (j > 1 && defTypes[j] == defTypes[1])
                continue;
            mod = uq4_12_multiply(mod, GetTypeModifier(atk, defTypes[j]));
        }
        if (mod > bestMod)
        {
            bestMod = mod;
            best = atk;
        }
    }
    return best;
}

// the type menu's starting spot for the player's ARCEUS (src/battle_controller_player.c): the LEGEND PLATE's pick
u32 AoL_ArceusMenuStartIndex(enum BattlerId battler)
{
    return AoL_MultitypeIndexOf(AoL_LegendPlateBestType(battler, MAX_BATTLERS_COUNT));
}
