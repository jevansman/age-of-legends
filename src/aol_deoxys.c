// Age of Legends test 171. (design note)
// while battling you at will depending on what makes the most sense at the time similar to [Arceus'] type changing
// mechanic. I want this mechanic to be implemented into it when you own it too". 12:26pm: "Must be holding the
// meteorite holding item to make this feature work on deoxys only."
//
// DEOXYS (any forme) holding the METEORITE can take any of its four Formes each turn, before anyone moves (like Mega
// Evolution, so Speed Forme really does move first that turn): "Deoxys's Meteorite is glowing!", the change, "Deoxys
// shifted into its Attack Forme!". Nothing happens when it keeps the forme it has.
//  - Yours: choosing any move opens a small FORME picker in the move menu's PP/TYPE box (like the Legend Plate's
//    TYPE picker for Arceus), starting on the forme it's in. B goes back to the moves. src/battle_controller_player.c
//  - The wild one (and any foe's): it picks what suits the moment (AoL_DeoxysChooseForme below).
// After the battle it goes back to the forme it started in (the game's usual end-of-battle form revert).
#include "global.h"
#include "aol_deoxys.h"
#include "battle.h"
#include "battle_main.h"
#include "battle_scripts.h"
#include "battle_util.h"
#include "battle_ai_util.h"
#include "pokemon.h"
#include "constants/battle.h"
#include "constants/items.h"
#include "constants/species.h"

static const u16 sDeoxysFormes[AOL_DEOXYS_FORMES] = {
    SPECIES_DEOXYS_NORMAL, SPECIES_DEOXYS_ATTACK, SPECIES_DEOXYS_DEFENSE, SPECIES_DEOXYS_SPEED,
};


s32 AoL_DeoxysFormeIndex(u16 species)
{
    u32 i;
    for (i = 0; i < AOL_DEOXYS_FORMES; i++)
        if (sDeoxysFormes[i] == species)
            return i;
    return -1;
}

u16 AoL_DeoxysFormeSpecies(u32 index)
{
    return sDeoxysFormes[index < AOL_DEOXYS_FORMES ? index : 0];
}

const u8 *AoL_DeoxysFormeName(u32 index)
{
    static const u8 *const names[AOL_DEOXYS_FORMES] = {
        COMPOUND_STRING("Normal"), COMPOUND_STRING("Attack"), COMPOUND_STRING("Defense"), COMPOUND_STRING("Speed"),
    };
    return names[index < AOL_DEOXYS_FORMES ? index : 0];
}

bool32 AoL_IsMeteoriteDeoxys(enum BattlerId battler)
{
    return battler < gBattlersCount
        && AoL_DeoxysFormeIndex(gBattleMons[battler].species) >= 0
        && gBattleMons[battler].item == ITEM_METEORITE;
}

bool32 AoL_PlayerPicksDeoxysForme(enum BattlerId battler)
{
    return IsOnPlayerSide(battler) && AoL_IsMeteoriteDeoxys(battler);
}

u32 AoL_DeoxysMenuStartIndex(enum BattlerId battler)
{
    s32 i = AoL_DeoxysFormeIndex(gBattleMons[battler].species);
    return i < 0 ? 0 : i;
}

// this battler's raw stat in another forme (same level, IVs, EVs and nature)
static u32 FormeStat(enum BattlerId battler, u16 species, enum Stat stat)
{
    struct Pokemon *mon = GetBattlerMon(battler);
    u32 base, iv, ev, level = gBattleMons[battler].level, value;

    switch (stat)
    {
    case STAT_ATK:   base = gSpeciesInfo[species].baseAttack;    iv = GetMonData(mon, MON_DATA_ATK_IV);   ev = GetMonData(mon, MON_DATA_ATK_EV);   break;
    case STAT_DEF:   base = gSpeciesInfo[species].baseDefense;   iv = GetMonData(mon, MON_DATA_DEF_IV);   ev = GetMonData(mon, MON_DATA_DEF_EV);   break;
    case STAT_SPEED: base = gSpeciesInfo[species].baseSpeed;     iv = GetMonData(mon, MON_DATA_SPEED_IV); ev = GetMonData(mon, MON_DATA_SPEED_EV); break;
    case STAT_SPATK: base = gSpeciesInfo[species].baseSpAttack;  iv = GetMonData(mon, MON_DATA_SPATK_IV); ev = GetMonData(mon, MON_DATA_SPATK_EV); break;
    default:         base = gSpeciesInfo[species].baseSpDefense; iv = GetMonData(mon, MON_DATA_SPDEF_IV); ev = GetMonData(mon, MON_DATA_SPDEF_EV); break;
    }
    value = (((2 * base + iv + ev / 4) * level) / 100) + 5;
    return ModifyStatByNature(GetNature(mon), value, stat);
}

// how fast it would really be in that forme this turn (its speed stage, paralysis, items and all)
static u32 FormeSpeed(enum BattlerId battler, u16 species)
{
    u16 saved = gBattleMons[battler].speed;
    u32 speed;

    gBattleMons[battler].speed = FormeStat(battler, species, STAT_SPEED);
    speed = GetBattlerTotalSpeedStat(battler, GetBattlerAbility(battler), GetBattlerHoldEffect(battler));
    gBattleMons[battler].speed = saved;
    return speed;
}

static enum BattlerId FoeOf(enum BattlerId battler)
{
    enum BattlerId target = gBattleStruct->moveTarget[battler];

    if (target < gBattlersCount && !IsBattlerAlly(battler, target) && IsBattlerAlive(target))
        return target;
    target = GetOppositeBattler(battler);
    if (!IsBattlerAlive(target))
        target = GetPartnerBattler(target);
    return target;
}

// (design note) Would it live through the foe's best hit in the given
// Forme? The AI's damage figures are for the forme it's in now, so scale them by that forme's Defense and Sp. Def
// (taking the worse of the two, so it doesn't count on surviving a hit it might not).
static bool32 FormeSurvives(enum BattlerId battler, enum BattlerId foe, u16 species)
{
    u32 dmg = GetBestDmgFromBattler(foe, battler, AI_DEFENDING);
    u32 nowDef = gBattleMons[battler].defense, nowSpDef = gBattleMons[battler].spDefense;
    u32 def = FormeStat(battler, species, STAT_DEF);
    u32 spDef = FormeStat(battler, species, STAT_SPDEF);
    u32 scaledPhys = def ? dmg * nowDef / def : dmg;
    u32 scaledSpec = spDef ? dmg * nowSpDef / spDef : dmg;

    return max(scaledPhys, scaledSpec) < gBattleMons[battler].hp;
}

// "depending on what makes the most sense at the time" (my calls, in this order):
//  - low on HP (a third or less) and about to be hit first: Speed Forme if that gets it in first, else Defense Forme;
//  - a status move (setting up, Recover, Taunt and the like): Speed Forme to get it in first while it's healthy,
//    Defense Forme once it's been hurt (half or less);
//  - an attack: Attack Forme when it's winning (the foe at half or less, or itself still healthy), Speed Forme when the
//    foe would otherwise move first and can be outsped, Normal Forme for the rest.
static u32 ChooseFormeBasic(enum BattlerId battler)
{
    enum BattlerId foe = FoeOf(battler);
    enum Move move = gChosenMoveByBattler[battler];
    u32 myHp = gBattleMons[battler].hp * 100 / gBattleMons[battler].maxHP;
    u32 foeHp = (foe < gBattlersCount && gBattleMons[foe].maxHP) ? gBattleMons[foe].hp * 100 / gBattleMons[foe].maxHP : 100;
    u32 foeSpeed = (foe < gBattlersCount) ? GetBattlerTotalSpeedStat(foe, GetBattlerAbility(foe), GetBattlerHoldEffect(foe)) : 0;
    bool32 speedFormeFirst = FormeSpeed(battler, SPECIES_DEOXYS_SPEED) > foeSpeed;
    bool32 attackFormeFirst = FormeSpeed(battler, SPECIES_DEOXYS_ATTACK) > foeSpeed;
    bool32 normalFirst = FormeSpeed(battler, SPECIES_DEOXYS_NORMAL) > foeSpeed;

    if (myHp <= 33 && !normalFirst)
        return speedFormeFirst ? AOL_DEOXYS_SPEED : AOL_DEOXYS_DEFENSE;
    if (IsBattleMoveStatus(move))
        return (myHp > 50) ? AOL_DEOXYS_SPEED : AOL_DEOXYS_DEFENSE;
    if (foeHp <= 50 || myHp >= 70)
    {
        if (attackFormeFirst || myHp >= 70 || !speedFormeFirst)
            return AOL_DEOXYS_ATTACK;
        return AOL_DEOXYS_SPEED;   // the foe's low but would hit first: get in first instead
    }
    if (!normalFirst && speedFormeFirst)
        return AOL_DEOXYS_SPEED;
    return AOL_DEOXYS_NORMAL;
}

// the author (smarter AI, my calls): first the forme the rules above want; then, if the foe could knock it
// out in that forme this turn, it goes for the knockout itself when Attack Forme gets in first and can land it;
// otherwise it hardens into Defense Forme if that lives through the hit; otherwise Speed Forme to get its move in
// first, or Attack Forme to go down swinging.
u32 AoL_DeoxysChooseForme(enum BattlerId battler)
{
    enum BattlerId foe = FoeOf(battler);
    u32 pick = ChooseFormeBasic(battler);
    u32 foeSpeed;

    if (foe >= gBattlersCount || !IsBattlerAlive(foe) || FormeSurvives(battler, foe, AoL_DeoxysFormeSpecies(pick)))
        return pick;
    foeSpeed = GetBattlerTotalSpeedStat(foe, GetBattlerAbility(foe), GetBattlerHoldEffect(foe));
    if (!IsBattleMoveStatus(gChosenMoveByBattler[battler]) && FormeSpeed(battler, SPECIES_DEOXYS_ATTACK) > foeSpeed
     && CanAIFaintTarget(battler, foe, 1))
        return AOL_DEOXYS_ATTACK;
    if (FormeSurvives(battler, foe, SPECIES_DEOXYS_DEFENSE))
        return AOL_DEOXYS_DEFENSE;
    if (FormeSpeed(battler, SPECIES_DEOXYS_SPEED) > foeSpeed)
        return AOL_DEOXYS_SPEED;
    return pick;
}

// battle_main.c TryDoGimmicksBeforeMoves, battlers fastest first. TRUE = a shift script was started.
bool32 AoL_TryDeoxysShift(enum BattlerId battler)
{
    u32 pick;
    u16 target;
    struct Pokemon *mon;

    // (called again after each shift until nothing more happens: your pick is used up, and the foe's choice doesn't
    // depend on the forme it's in now, so it settles at once)
    pick = gBattleStruct->aolDeoxysPick[battler];
    gBattleStruct->aolDeoxysPick[battler] = 0;
    if (!AoL_IsMeteoriteDeoxys(battler) || !IsBattlerAlive(battler)
     || gChosenActionByBattler[battler] != B_ACTION_USE_MOVE)
        return FALSE;

    if (IsOnPlayerSide(battler))
    {
        if (pick == 0)
            return FALSE;   // you chose nothing (the game picked the move for you): it stays as it is
        pick--;
    }
    else
    {
        // the author: the foe decides once a turn. Its knockout check depends on the forme it's in, so asking
        // again after a shift could flip it back and forth for ever (seen in the Palace replay).
        static u16 sDecidedTurn[MAX_BATTLERS_COUNT];
        static u16 sDecidedBattle[MAX_BATTLERS_COUNT];
        u16 battleId = (u16)GetMonData(&gEnemyParty[0], MON_DATA_PERSONALITY);
        if (sDecidedTurn[battler] == gBattleTurnCounter + 1 && sDecidedBattle[battler] == battleId)
            return FALSE;
        sDecidedTurn[battler] = gBattleTurnCounter + 1;
        sDecidedBattle[battler] = battleId;
        pick = AoL_DeoxysChooseForme(battler);
    }

    target = AoL_DeoxysFormeSpecies(pick);
    if (target == gBattleMons[battler].species)
        return FALSE;

    mon = GetBattlerMon(battler);
    if (GetBattlerPartyState(battler)->changedSpecies == SPECIES_NONE)
        GetBattlerPartyState(battler)->changedSpecies = gBattleMons[battler].species;
    SetMonData(mon, MON_DATA_SPECIES, &target);
    gBattleMons[battler].species = target;
    RecalcBattlerStats(battler, mon, FALSE);
    gBattleScripting.battler = battler;
    gBattleCommunication[MULTISTRING_CHOOSER] = pick;
    BattleScriptPushCursorAndCallback(BattleScript_AoLDeoxysShift);
    return TRUE;
}

// ===================================================================================================================
// The sky battle over Birth Island ( (design note)
// rayquaza which breaks out of its ball to battle deoxys. After a bit of awesome overworld flying around and battling
// deoxys comes down to you and commences a battle ... Remember to have rayquazas flying sprite for this overworld sky
// battle between them. The camera can even pan up into the clouds for it. I want it to be long and epic.")
//
// special AoL_DeoxysSkyBattle (then waitstate), started with the screen faded to white after the island part of the
// scene (data/scripts/age_of_legends_t171.inc). A sky over the whole screen on the text layer (so the island and
// everyone on it are hidden), clouds, Rayquaza (its flying overworld picture) and Deoxys (half as big again, changing
// Forme as it fights), and the war's move effects drawn on top. It runs off a timeline (sSkyEvents) and ends faded
// to white again; the script brings the island back.
// ===================================================================================================================
#include "bg.h"
#include "event_data.h"
#include "malloc.h"
#include "aol_fx.h"
#include "event_object_movement.h"
#include "palette.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "trig.h"
#include "constants/event_objects.h"
#include "constants/event_object_movement.h"
#include "constants/rgb.h"
#include "constants/songs.h"

extern const u8 gWeatherCloudTiles[];

#define TAG_SKYB_CLOUD   0x5A90
#define SKYB_CLOUDS      8
#define SKYB_SKY_PAL     14
#define SKYB_SCALE       0xAA    // Deoxys drawn half as big again (1 / 1.5 in 8.8)

enum { SKY_R, SKY_D, SKY_ACTORS };
#define SKY_NONE 0xFF

enum {
    EV_MOVE,     // actor, x, y, frames, ease (0 linear, 1 out, 2 in, 3 in-out), keep facing
    EV_ORBIT,    // actor, cx, cy, rx, ry, start angle (0-255), sweep (signed, 256 = one turn), frames
    EV_FACE,     // actor, dir (0 south, 1 north, 2 west, 3 east, 4 the other actor)
    EV_FORME,    // Deoxys takes forme a0 (AOL_DEOXYS_*), with a burst of pink sparkles and the shimmer
    EV_CRY,      // actor, mode
    EV_SE,       // song
    EV_CLOUDS,   // vx, vy (1/16 px a frame), frames to change over
    EV_SHAKE,    // amplitude, frames
    EV_FLASH,    // 1 long, 0 short
    EV_BURST,    // at actor (or absolute) + offset; kind
    EV_RINGS,    // at actor + offset; colour, shrink, count, every, big
    EV_SPARKS,   // at actor + offset; colour, mode, radius, frames
    EV_PSYCHIC,  // from actor + offset to actor2 + offset
    EV_STREAM,   // from actor + offset to actor2 + offset; kind, frames
    EV_CHARGE,   // at actor + offset; frames, colour
    EV_SCATTER,  // at actor + offset; what, count
    EV_END,
};

struct SkyEvent
{
    u16 frame;
    u8 type;
    u8 actor;   // SKY_R / SKY_D / SKY_NONE (absolute)
    u8 actor2;
    s16 x, y, x2, y2;
    s16 p[5];
};

#define MOVE(f, a, x, y, n, e)               {f, EV_MOVE, a, SKY_NONE, x, y, 0, 0, {n, e, 0}}
#define MOVEK(f, a, x, y, n, e)              {f, EV_MOVE, a, SKY_NONE, x, y, 0, 0, {n, e, 1}}
#define ORBIT(f, a, cx, cy, rx, ry, s, w, n) {f, EV_ORBIT, a, SKY_NONE, cx, cy, 0, 0, {rx, ry, s, w, n}}
#define FACE(f, a, d)                        {f, EV_FACE, a, SKY_NONE, 0, 0, 0, 0, {d}}
#define FORME(f, k)                          {f, EV_FORME, SKY_D, SKY_NONE, 0, 0, 0, 0, {k}}
#define CRY(f, a, m)                         {f, EV_CRY, a, SKY_NONE, 0, 0, 0, 0, {m}}
#define SE(f, s)                             {f, EV_SE, SKY_NONE, SKY_NONE, 0, 0, 0, 0, {s}}
#define CLOUDS(f, vx, vy, n)                 {f, EV_CLOUDS, SKY_NONE, SKY_NONE, 0, 0, 0, 0, {vx, vy, n}}
#define SHAKE(f, amp, n)                     {f, EV_SHAKE, SKY_NONE, SKY_NONE, 0, 0, 0, 0, {amp, n}}
#define FLASH(f, l)                          {f, EV_FLASH, SKY_NONE, SKY_NONE, 0, 0, 0, 0, {l}}
#define BURST(f, a, x, y, k)                 {f, EV_BURST, a, SKY_NONE, x, y, 0, 0, {k}}
#define RINGS(f, a, x, y, c, sh, n, ev, big) {f, EV_RINGS, a, SKY_NONE, x, y, 0, 0, {c, sh, n, ev, big}}
#define SPARKS(f, a, x, y, c, m, r, n)       {f, EV_SPARKS, a, SKY_NONE, x, y, 0, 0, {c, m, r, n}}
#define PSYCHIC(f, a, x, y, b, x2, y2)       {f, EV_PSYCHIC, a, b, x, y, x2, y2, {0}}
#define STREAM(f, a, x, y, b, x2, y2, k, n)  {f, EV_STREAM, a, b, x, y, x2, y2, {k, n}}
#define CHARGE(f, a, x, y, n, c)             {f, EV_CHARGE, a, SKY_NONE, x, y, 0, 0, {n, c}}
#define SCATTER(f, a, x, y, w, n)            {f, EV_SCATTER, a, SKY_NONE, x, y, 0, 0, {w, n}}
#define END(f)                               {f, EV_END, SKY_NONE, SKY_NONE, 0, 0, 0, 0, {0}}

enum { C_PINK, C_BLUE, C_GOLD, C_DARK, C_RED, C_WHITE };

// About 36 seconds. R = Rayquaza, D = Deoxys. The screen is 240 x 160; positions are where their middles are.
static const struct SkyEvent sSkyEvents[] =
{
    // up through the clouds: the camera climbs with them
    CLOUDS(0, 0, 88, 0),
    MOVE(0, SKY_R, 92, 104, 110, 1),
    MOVE(18, SKY_D, 168, 62, 100, 1),
    SE(10, SE_M_FLY),
    CLOUDS(110, -14, 0, 70),
    FACE(130, SKY_R, 3), FACE(130, SKY_D, 2),
    CRY(140, SKY_D, CRY_MODE_ENCOUNTER),
    RINGS(140, SKY_D, 0, 0, C_PINK, 0, 2, 10, 0),
    CRY(186, SKY_R, CRY_MODE_ROAR_1),
    SHAKE(186, 3, 40),
    RINGS(190, SKY_R, 0, -8, C_GOLD, 0, 1, 0, 1),

    // Deoxys takes its Attack Forme and comes straight at it
    FORME(250, AOL_DEOXYS_ATTACK),
    CRY(262, SKY_D, CRY_MODE_ROAR_1),
    MOVEK(300, SKY_D, 112, 96, 14, 2),
    SE(300, SE_M_TELEPORT),
    BURST(314, SKY_R, 10, -6, 0), SHAKE(314, 4, 20), FLASH(314, 0),
    SE(314, SE_M_MEGA_KICK),
    MOVEK(316, SKY_R, 58, 116, 22, 1),
    MOVEK(320, SKY_D, 172, 64, 34, 1),
    CRY(332, SKY_R, CRY_MODE_ROAR_2),

    // Rayquaza answers with Dragon Pulse; Deoxys turns Defense Forme and takes it on its shield
    STREAM(380, SKY_R, 18, -10, SKY_D, 0, 0, 2, 44),
    FORME(392, AOL_DEOXYS_DEFENSE),
    RINGS(404, SKY_D, 0, 0, C_BLUE, 0, 3, 8, 0),
    BURST(426, SKY_D, -10, 0, 0),
    MOVEK(430, SKY_D, 196, 58, 24, 1),
    SHAKE(430, 2, 20),

    // Speed Forme: it flickers all over the sky and Rayquaza chases it round
    FORME(480, AOL_DEOXYS_SPEED),
    CLOUDS(490, -40, 0, 40),
    CRY(496, SKY_D, CRY_MODE_ENCOUNTER),
    ORBIT(500, SKY_R, 120, 84, 74, 36, 192, 256, 300),
    MOVE(510, SKY_D, 40, 40, 8, 3),   SPARKS(510, SKY_D, 0, 0, C_PINK, 3, 14, 10), SE(510, SE_M_TELEPORT),
    MOVE(552, SKY_D, 200, 120, 8, 3), SPARKS(552, SKY_D, 0, 0, C_PINK, 3, 14, 10), SE(552, SE_M_TELEPORT),
    MOVE(594, SKY_D, 120, 22, 8, 3),  SPARKS(594, SKY_D, 0, 0, C_PINK, 3, 14, 10), SE(594, SE_M_TELEPORT),
    MOVE(636, SKY_D, 30, 120, 8, 3),  SPARKS(636, SKY_D, 0, 0, C_PINK, 3, 14, 10), SE(636, SE_M_TELEPORT),
    MOVE(678, SKY_D, 210, 36, 8, 3),  SPARKS(678, SKY_D, 0, 0, C_PINK, 3, 14, 10), SE(678, SE_M_TELEPORT),
    MOVE(720, SKY_D, 150, 132, 8, 3), SPARKS(720, SKY_D, 0, 0, C_PINK, 3, 14, 10), SE(720, SE_M_TELEPORT),
    CRY(760, SKY_R, CRY_MODE_ROAR_1),
    // Extreme Speed: Rayquaza catches it
    MOVEK(806, SKY_R, 140, 124, 10, 2), SE(806, SE_M_TWISTER),
    BURST(816, SKY_D, 0, 0, 2), SHAKE(816, 5, 28), FLASH(816, 0), SE(816, SE_M_EXPLOSION),
    MOVEK(818, SKY_D, 204, 52, 26, 1),
    MOVEK(822, SKY_R, 80, 100, 40, 3),
    CLOUDS(830, -12, 0, 60),

    // Attack Forme again: three Psycho Boosts, Rayquaza weaves through them
    FORME(890, AOL_DEOXYS_ATTACK),
    CHARGE(900, SKY_D, 0, 0, 50, C_PINK),
    PSYCHIC(950, SKY_D, 0, 0, SKY_R, -6, -18),
    MOVE(962, SKY_R, 70, 52, 18, 3),
    PSYCHIC(1000, SKY_D, 0, 0, SKY_R, 4, 20),
    MOVE(1012, SKY_R, 96, 126, 18, 3),
    PSYCHIC(1050, SKY_D, 0, 0, SKY_R, 0, 0),
    BURST(1076, SKY_R, 0, -8, 2), SHAKE(1076, 4, 24), SE(1076, SE_M_EXPLOSION),
    MOVEK(1078, SKY_R, 64, 132, 22, 1),
    CRY(1100, SKY_R, CRY_MODE_ROAR_2),

    // Dragon Ascent: down out of sight, then straight up through it in a column of fire
    MOVE(1140, SKY_R, 70, 220, 26, 2),
    SE(1140, SE_M_FLY),
    MOVE(1150, SKY_D, 150, 70, 30, 3),
    MOVE(1196, SKY_R, 150, 200, 1, 0),
    STREAM(1206, SKY_R, 0, -20, SKY_D, 0, 0, 0, 30),
    MOVEK(1206, SKY_R, 150, 110, 16, 2),
    FACE(1206, SKY_R, 1),
    SE(1206, SE_M_SKY_UPPERCUT),
    BURST(1222, SKY_D, 0, 0, 3), SHAKE(1222, 6, 34), FLASH(1222, 1), SE(1222, SE_M_EXPLOSION),
    MOVEK(1224, SKY_D, 196, 40, 30, 1),
    MOVE(1240, SKY_R, 76, 92, 40, 3),
    FACE(1290, SKY_R, 3), FACE(1290, SKY_D, 2),

    // the last clash: Normal Forme, both charge, both fire, and the sky goes white
    FORME(1320, AOL_DEOXYS_NORMAL),
    MOVE(1330, SKY_D, 176, 74, 30, 3),
    CHARGE(1360, SKY_D, 0, 0, 90, C_PINK),
    CHARGE(1360, SKY_R, 12, -8, 90, C_BLUE),
    SHAKE(1360, 1, 90),
    CRY(1380, SKY_D, CRY_MODE_ROAR_1),
    CRY(1420, SKY_R, CRY_MODE_ROAR_1),
    PSYCHIC(1456, SKY_D, 0, 0, SKY_NONE, 126, 84),
    STREAM(1456, SKY_R, 18, -10, SKY_NONE, 126, 84, 2, 40),
    BURST(1490, SKY_NONE, 126, 84, 3), RINGS(1490, SKY_NONE, 126, 84, C_WHITE, 0, 3, 6, 1),
    FLASH(1490, 1), SHAKE(1490, 7, 70), SE(1490, SE_M_EXPLOSION),
    MOVEK(1492, SKY_R, 40, 104, 30, 1),
    MOVEK(1492, SKY_D, 206, 58, 30, 1),
    SCATTER(1500, SKY_NONE, 126, 84, 5, 10),
    BURST(1510, SKY_NONE, 110, 70, 4), BURST(1520, SKY_NONE, 142, 96, 4), BURST(1530, SKY_NONE, 120, 100, 4),
    CLOUDS(1500, -30, 0, 20),
    CLOUDS(1560, -8, 0, 80),

    // it's had enough of the sky: Deoxys looks down at the island, and dives; Rayquaza goes after it
    CRY(1640, SKY_R, CRY_MODE_ROAR_2),
    MOVE(1660, SKY_D, 150, 88, 30, 3),
    FACE(1700, SKY_D, 0),
    CRY(1704, SKY_D, CRY_MODE_ENCOUNTER),
    RINGS(1704, SKY_D, 0, 0, C_PINK, 1, 2, 10, 0),
    MOVEK(1760, SKY_D, 150, 230, 36, 2),
    SE(1760, SE_M_FLY),
    MOVE(1776, SKY_R, 96, 236, 36, 2),
    CLOUDS(1780, 0, -96, 30),
    END(1840),
};

static EWRAM_DATA struct
{
    u8 sprite[SKY_ACTORS];
    u8 matrix;
    u8 forme;
    u8 cloud[SKYB_CLOUDS];
    s32 x[SKY_ACTORS], y[SKY_ACTORS];             // 1/16 pixels
    // a move or orbit in progress
    u8 mode[SKY_ACTORS];                          // 0 still, 1 line, 2 orbit
    s32 fromX[SKY_ACTORS], fromY[SKY_ACTORS], toX[SKY_ACTORS], toY[SKY_ACTORS];
    s16 t[SKY_ACTORS], n[SKY_ACTORS], ease[SKY_ACTORS], ang[SKY_ACTORS], sweep[SKY_ACTORS], rx[SKY_ACTORS], ry[SKY_ACTORS];
    bool8 keep[SKY_ACTORS];
    s8 dir[SKY_ACTORS];
    // clouds
    s16 cvx, cvy, cvxFrom, cvyFrom, cvxTo, cvyTo, ct, cn;
    s32 cloudX[SKYB_CLOUDS], cloudY[SKYB_CLOUDS];
    // shake
    s16 shakeAmp, shakeLeft;
    u16 frame, ev;
    u16 savedPal[16];
    u8 state;
} *sSky = NULL;

static const u16 sSkyGradient[7] = {
    RGB(5, 11, 26), RGB(7, 14, 28), RGB(9, 17, 29), RGB(11, 20, 30), RGB(14, 23, 31), RGB(18, 26, 31), RGB(22, 28, 31),
};
static const u16 sSkyCloudPal[16] = {
    RGB(8, 18, 31), RGB(31, 31, 31), RGB(24, 27, 31), RGB(27, 29, 31), RGB(20, 24, 30), RGB(29, 30, 31),
};
static const struct SpriteSheet sSkyBCloudSheet = {gWeatherCloudTiles, 0x800, TAG_SKYB_CLOUD};
static const struct SpritePalette sSkyBCloudPal = {sSkyCloudPal, TAG_SKYB_CLOUD};
static const struct OamData sSkyBCloudOam = {.shape = SPRITE_SHAPE(64x64), .size = SPRITE_SIZE(64x64), .priority = 0};
static const struct SpriteTemplate sSkyBCloudTemplate = {
    .tileTag = TAG_SKYB_CLOUD, .paletteTag = TAG_SKYB_CLOUD, .oam = &sSkyBCloudOam, .anims = gDummySpriteAnimTable,
    .images = NULL, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy,
};
// x, y, front (over the two of them)?
static const s16 sSkyBClouds[SKYB_CLOUDS][3] = {
    {20, 20, 0}, {150, 36, 0}, {86, 118, 0}, {226, 100, 0}, {56, 160, 1}, {196, 168, 1}, {126, 0, 0}, {250, 150, 0},
};

static void SkyActorAnim(u32 a, u32 dir)
{
    static const u8 anims[4] = {ANIM_STD_GO_SOUTH, ANIM_STD_GO_NORTH, ANIM_STD_GO_WEST, ANIM_STD_GO_EAST};
    struct Sprite *s;

    if (sSky->sprite[a] == MAX_SPRITES || dir > 3)
        return;
    s = &gSprites[sSky->sprite[a]];
    if (a == SKY_D)
    {
        // Deoxys is drawn through its scale matrix, so east is west turned round by the matrix, not a flipped frame
        SetOamMatrix(sSky->matrix, (dir == 3) ? -SKYB_SCALE : SKYB_SCALE, 0, 0, SKYB_SCALE);
        if (dir == 3)
            dir = 2;
    }
    if (sSky->dir[a] != (s8)dir || s->animNum != anims[dir])
        StartSpriteAnim(s, anims[dir]);
    sSky->dir[a] = dir;
}

static void SkyMakeDeoxys(u32 forme)
{
    static const u16 gfx[AOL_DEOXYS_FORMES] = {
        OBJ_EVENT_GFX_SPECIES(DEOXYS_NORMAL), OBJ_EVENT_GFX_SPECIES(DEOXYS_ATTACK),
        OBJ_EVENT_GFX_SPECIES(DEOXYS_DEFENSE), OBJ_EVENT_GFX_SPECIES(DEOXYS_SPEED),
    };
    struct Sprite *s;
    u8 id;
    s8 dir = sSky->dir[SKY_D];

    if (sSky->sprite[SKY_D] != MAX_SPRITES)
    {
        s = &gSprites[sSky->sprite[SKY_D]];
        s->oam.affineMode = ST_OAM_AFFINE_OFF;   // keep the matrix for the new one
        DestroySpriteAndFreeResources(s);
    }
    id = CreateObjectGraphicsSprite(gfx[forme], SpriteCallbackDummy, sSky->x[SKY_D] >> 4, sSky->y[SKY_D] >> 4, 4);
    sSky->sprite[SKY_D] = id;
    sSky->forme = forme;
    if (id == MAX_SPRITES)
        return;
    s = &gSprites[id];
    s->subspriteTables = NULL;
    s->subspriteMode = SUBSPRITES_OFF;
    s->oam.priority = 0;
    s->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
    s->oam.matrixNum = sSky->matrix;
    CalcCenterToCornerVec(s, s->oam.shape, s->oam.size, s->oam.affineMode);
    sSky->dir[SKY_D] = -1;
    SkyActorAnim(SKY_D, dir < 0 ? 2 : dir);
}

static void SkyPoint(u32 actor, s32 dx, s32 dy, u16 *wx, u16 *wy)
{
    s32 x = dx, y = dy;
    if (actor < SKY_ACTORS)
    {
        x += sSky->x[actor] >> 4;
        y += sSky->y[actor] >> 4;
    }
    AoL_FxScreenToWorld(x, y, wx, wy);
}

static s32 SkyEase(s32 t, s32 n, u32 ease)
{
    s32 q = n ? (t << 8) / n : 256;   // 0..256
    switch (ease)
    {
    case 1: return 256 - ((256 - q) * (256 - q) >> 8);
    case 2: return q * q >> 8;
    case 3: return (q < 128) ? (q * q >> 7) : 256 - ((256 - q) * (256 - q) >> 7);
    }
    return q;
}

static void SkyRunEvent(const struct SkyEvent *e)
{
    u32 a = e->actor;

    switch (e->type)
    {
    case EV_MOVE:
        sSky->mode[a] = 1;
        sSky->fromX[a] = sSky->x[a];
        sSky->fromY[a] = sSky->y[a];
        sSky->toX[a] = e->x << 4;
        sSky->toY[a] = e->y << 4;
        sSky->t[a] = 0;
        sSky->n[a] = e->p[0] ? e->p[0] : 1;
        sSky->ease[a] = e->p[1];
        sSky->keep[a] = e->p[2];
        if (!sSky->keep[a])
        {
            s32 dx = sSky->toX[a] - sSky->x[a], dy = sSky->toY[a] - sSky->y[a];
            if (abs(dx) >= abs(dy))
                SkyActorAnim(a, dx < 0 ? 2 : 3);
            else
                SkyActorAnim(a, dy < 0 ? 1 : 0);
        }
        break;
    case EV_ORBIT:
        sSky->mode[a] = 2;
        sSky->fromX[a] = e->x << 4;
        sSky->fromY[a] = e->y << 4;
        sSky->rx[a] = e->p[0];
        sSky->ry[a] = e->p[1];
        sSky->ang[a] = e->p[2];
        sSky->sweep[a] = e->p[3];
        sSky->n[a] = e->p[4];
        sSky->t[a] = 0;
        sSky->keep[a] = FALSE;
        break;
    case EV_FACE:
        if (e->p[0] == 4)
            SkyActorAnim(a, (sSky->x[a ^ 1] < sSky->x[a]) ? 2 : 3);
        else
            SkyActorAnim(a, e->p[0]);
        break;
    case EV_FORME:
        SkyPoint(SKY_D, 0, 0, &gSpecialVar_0x8004, &gSpecialVar_0x8005);
        gSpecialVar_0x8006 = C_PINK;
        gSpecialVar_0x8007 = 3;
        gSpecialVar_0x8008 = 20;
        gSpecialVar_0x8009 = 12;
        gSpecialVar_0x800A = 0;
        AoL_FxSparkles();
        PlaySE(SE_M_TELEPORT);
        SkyMakeDeoxys(e->p[0]);
        break;
    case EV_CRY:
        PlayCry_ByMode(a == SKY_R ? SPECIES_RAYQUAZA : AoL_DeoxysFormeSpecies(sSky->forme),
                       ((sSky->x[a] >> 4) - 120) / 2, e->p[0]);
        break;
    case EV_SE:
        PlaySE(e->p[0]);
        break;
    case EV_CLOUDS:
        sSky->cvxFrom = sSky->cvx;
        sSky->cvyFrom = sSky->cvy;
        sSky->cvxTo = e->p[0];
        sSky->cvyTo = e->p[1];
        sSky->ct = 0;
        sSky->cn = e->p[2];
        if (sSky->cn == 0)
        {
            sSky->cvx = sSky->cvxTo;
            sSky->cvy = sSky->cvyTo;
        }
        break;
    case EV_SHAKE:
        sSky->shakeAmp = e->p[0];
        sSky->shakeLeft = e->p[1];
        break;
    case EV_FLASH:
        AoL_WeatherLightning(e->p[0]);
        break;
    case EV_BURST:
        SkyPoint(a, e->x, e->y, &gSpecialVar_0x8004, &gSpecialVar_0x8005);
        gSpecialVar_0x8006 = e->p[0];
        gSpecialVar_0x8007 = 0;
        AoL_FxBurst();
        break;
    case EV_RINGS:
        SkyPoint(a, e->x, e->y, &gSpecialVar_0x8004, &gSpecialVar_0x8005);
        gSpecialVar_0x8006 = e->p[0];
        gSpecialVar_0x8007 = e->p[1];
        gSpecialVar_0x8008 = e->p[2];
        gSpecialVar_0x8009 = e->p[3];
        gSpecialVar_0x800A = e->p[4];
        gSpecialVar_0x800B = 0;
        AoL_FxRings();
        break;
    case EV_SPARKS:
        SkyPoint(a, e->x, e->y, &gSpecialVar_0x8004, &gSpecialVar_0x8005);
        gSpecialVar_0x8006 = e->p[0];
        gSpecialVar_0x8007 = e->p[1];
        gSpecialVar_0x8008 = e->p[2];
        gSpecialVar_0x8009 = e->p[3];
        gSpecialVar_0x800A = 0;
        AoL_FxSparkles();
        break;
    case EV_PSYCHIC:
        SkyPoint(a, e->x, e->y, &gSpecialVar_0x8004, &gSpecialVar_0x8005);
        SkyPoint(e->actor2, e->x2, e->y2, &gSpecialVar_0x8006, &gSpecialVar_0x8007);
        gSpecialVar_0x8008 = 0;
        gSpecialVar_0x8009 = 0;
        AoL_FxPsychic();
        break;
    case EV_STREAM:
        SkyPoint(a, e->x, e->y, &gSpecialVar_0x8004, &gSpecialVar_0x8005);
        SkyPoint(e->actor2, e->x2, e->y2, &gSpecialVar_0x8006, &gSpecialVar_0x8007);
        gSpecialVar_0x8008 = e->p[0];
        gSpecialVar_0x8009 = e->p[1];
        gSpecialVar_0x800A = 0;
        AoL_FxStream();
        break;
    case EV_CHARGE:
        SkyPoint(a, e->x, e->y, &gSpecialVar_0x8004, &gSpecialVar_0x8005);
        gSpecialVar_0x8006 = e->p[0];
        gSpecialVar_0x8007 = e->p[1];
        AoL_FxCharge();
        break;
    case EV_SCATTER:
        SkyPoint(a, e->x, e->y, &gSpecialVar_0x8004, &gSpecialVar_0x8005);
        gSpecialVar_0x8006 = e->p[0];
        gSpecialVar_0x8007 = e->p[1];
        gSpecialVar_0x8008 = 0;
        gSpecialVar_0x8009 = 40;
        AoL_FxScatter();
        break;
    }
}

static void SkyUpdateActors(s32 sx, s32 sy)
{
    u32 a;

    for (a = 0; a < SKY_ACTORS; a++)
    {
        struct Sprite *s;
        if (sSky->mode[a] == 1)
        {
            s32 q = SkyEase(++sSky->t[a], sSky->n[a], sSky->ease[a]);
            sSky->x[a] = sSky->fromX[a] + (((sSky->toX[a] - sSky->fromX[a]) * q) >> 8);
            sSky->y[a] = sSky->fromY[a] + (((sSky->toY[a] - sSky->fromY[a]) * q) >> 8);
            if (sSky->t[a] >= sSky->n[a])
                sSky->mode[a] = 0;
        }
        else if (sSky->mode[a] == 2)
        {
            s32 ang = sSky->ang[a] + sSky->sweep[a] * ++sSky->t[a] / sSky->n[a];
            s32 nx = sSky->fromX[a] + Cos(ang & 0xFF, sSky->rx[a] << 4);
            s32 ny = sSky->fromY[a] + Sin(ang & 0xFF, sSky->ry[a] << 4);
            s32 dx = nx - sSky->x[a], dy = ny - sSky->y[a];
            if (abs(dx) >= abs(dy))
                SkyActorAnim(a, dx < 0 ? 2 : 3);
            else
                SkyActorAnim(a, dy < 0 ? 1 : 0);
            sSky->x[a] = nx;
            sSky->y[a] = ny;
            if (sSky->t[a] >= sSky->n[a])
                sSky->mode[a] = 0;
        }
        if (sSky->sprite[a] == MAX_SPRITES)
            continue;
        s = &gSprites[sSky->sprite[a]];
        s->x = sSky->x[a] >> 4;
        s->y = sSky->y[a] >> 4;
        s->x2 = sx;
        // a slow bob while they hang in the air (not while they're flying somewhere)
        s->y2 = sy + ((sSky->mode[a] == 0) ? Sin((sSky->frame * 3 + a * 90) & 0xFF, 3) : 0);
    }
}

static void SkyUpdateClouds(s32 sx, s32 sy)
{
    u32 i;

    if (sSky->cn && sSky->ct < sSky->cn)
    {
        sSky->ct++;
        sSky->cvx = sSky->cvxFrom + (sSky->cvxTo - sSky->cvxFrom) * sSky->ct / sSky->cn;
        sSky->cvy = sSky->cvyFrom + (sSky->cvyTo - sSky->cvyFrom) * sSky->ct / sSky->cn;
    }
    for (i = 0; i < SKYB_CLOUDS; i++)
    {
        // the ones in front drift faster (they're nearer)
        s32 k = sSkyBClouds[i][2] ? 2 : 1;
        struct Sprite *s;

        sSky->cloudX[i] += sSky->cvx * k;
        sSky->cloudY[i] += sSky->cvy * k;
        if ((sSky->cloudX[i] >> 4) < -48)
            sSky->cloudX[i] += (240 + 96) << 4;
        else if ((sSky->cloudX[i] >> 4) > 240 + 48)
            sSky->cloudX[i] -= (240 + 96) << 4;
        if ((sSky->cloudY[i] >> 4) < -48)
            sSky->cloudY[i] += (160 + 96) << 4;
        else if ((sSky->cloudY[i] >> 4) > 160 + 48)
            sSky->cloudY[i] -= (160 + 96) << 4;
        if (sSky->cloud[i] == MAX_SPRITES)
            continue;
        s = &gSprites[sSky->cloud[i]];
        s->x = sSky->cloudX[i] >> 4;
        s->y = sSky->cloudY[i] >> 4;
        s->x2 = sx;
        s->y2 = sy;
    }
}

static void SkySetup(void)
{
    static const u8 solid[7][32] = {
        [0][0 ... 31] = 0x11, [1][0 ... 31] = 0x22, [2][0 ... 31] = 0x33, [3][0 ... 31] = 0x44,
        [4][0 ... 31] = 0x55, [5][0 ... 31] = 0x66, [6][0 ... 31] = 0x77,
    };
    u32 i, row;

    // the sky, top to bottom, on the text layer over everything
    CpuCopy16(&gPlttBufferUnfaded[BG_PLTT_ID(SKYB_SKY_PAL)], sSky->savedPal, sizeof(sSky->savedPal));
    for (i = 0; i < 7; i++)
        gPlttBufferUnfaded[BG_PLTT_ID(SKYB_SKY_PAL) + 1 + i] = sSkyGradient[i];
    CpuCopy16(&gPlttBufferUnfaded[BG_PLTT_ID(SKYB_SKY_PAL)], &gPlttBufferFaded[BG_PLTT_ID(SKYB_SKY_PAL)], 32);
    LoadBgTiles(0, solid, sizeof(solid), 1);
    for (row = 0; row < 32; row++)
        FillBgTilemapBufferRect(0, 1 + ((row < 20 ? row : 19) * 7 / 20), 0, row, 32, 1, SKYB_SKY_PAL);
    CopyBgTilemapBufferToVram(0);

    LoadSpriteSheet(&sSkyBCloudSheet);
    LoadSpritePalette(&sSkyBCloudPal);
    for (i = 0; i < SKYB_CLOUDS; i++)
    {
        sSky->cloudX[i] = sSkyBClouds[i][0] << 4;
        sSky->cloudY[i] = sSkyBClouds[i][1] << 4;
        sSky->cloud[i] = CreateSprite(&sSkyBCloudTemplate, sSkyBClouds[i][0], sSkyBClouds[i][1], sSkyBClouds[i][2] ? 1 : 30);
    }

    // Rayquaza, in its flying picture, and Deoxys (Normal Forme), both below the screen to start with
    sSky->x[SKY_R] = 92 << 4;
    sSky->y[SKY_R] = 220 << 4;
    sSky->x[SKY_D] = 168 << 4;
    sSky->y[SKY_D] = 236 << 4;
    sSky->sprite[SKY_R] = CreateObjectGraphicsSprite(OBJ_EVENT_GFX_SPECIES(RAYQUAZA), SpriteCallbackDummy, 92, 220, 8);
    if (sSky->sprite[SKY_R] != MAX_SPRITES)
        gSprites[sSky->sprite[SKY_R]].oam.priority = 0;
    sSky->dir[SKY_R] = -1;
    SkyActorAnim(SKY_R, 1);
    sSky->matrix = AllocOamMatrix();
    sSky->sprite[SKY_D] = MAX_SPRITES;
    sSky->dir[SKY_D] = 1;
    SkyMakeDeoxys(AOL_DEOXYS_NORMAL);

    AoL_FxSetOnTop(TRUE);
}

static void SkyTeardown(void)
{
    u32 i;

    gSpecialVar_0x8004 = 1;   // every effect gone, at once (the screen is white)
    AoL_FxStop();
    AoL_FxSetOnTop(FALSE);
    for (i = 0; i < SKYB_CLOUDS; i++)
        if (sSky->cloud[i] != MAX_SPRITES)
            DestroySprite(&gSprites[sSky->cloud[i]]);
    FreeSpriteTilesByTag(TAG_SKYB_CLOUD);
    FreeSpritePaletteByTag(TAG_SKYB_CLOUD);
    if (sSky->sprite[SKY_R] != MAX_SPRITES)
        DestroySpriteAndFreeResources(&gSprites[sSky->sprite[SKY_R]]);
    if (sSky->sprite[SKY_D] != MAX_SPRITES)
        DestroySpriteAndFreeResources(&gSprites[sSky->sprite[SKY_D]]);   // its matrix goes with it
    else if (sSky->matrix != 0xFF)
        FreeOamMatrix(sSky->matrix);
    FillBgTilemapBufferRect(0, 0, 0, 0, 32, 32, 0);
    CopyBgTilemapBufferToVram(0);
    CpuCopy16(sSky->savedPal, &gPlttBufferUnfaded[BG_PLTT_ID(SKYB_SKY_PAL)], sizeof(sSky->savedPal));
}

static void Task_DeoxysSkyBattle(u8 taskId)
{
    s32 sx = 0, sy = 0;

    switch (sSky->state)
    {
    case 0:
        if (gPaletteFade.active)
            return;
        SkySetup();
        BeginNormalPaletteFade(PALETTES_ALL, 1, 16, 0, RGB_WHITE);
        sSky->state++;
        break;
    case 1:
        while (sSkyEvents[sSky->ev].frame <= sSky->frame && sSkyEvents[sSky->ev].type != EV_END)
            SkyRunEvent(&sSkyEvents[sSky->ev++]);
        if (sSkyEvents[sSky->ev].type == EV_END && sSkyEvents[sSky->ev].frame <= sSky->frame)
        {
            BeginNormalPaletteFade(PALETTES_ALL, 2, 0, 16, RGB_WHITE);
            sSky->state++;
        }
        break;
    case 2:
        if (!gPaletteFade.active)
        {
            SkyTeardown();
            TRY_FREE_AND_SET_NULL(sSky);
            DestroyTask(taskId);
            ScriptContext_Enable();
            return;
        }
        break;
    }
    if (sSky->state == 0)
        return;
    if (sSky->shakeLeft)
    {
        sSky->shakeLeft--;
        sx = (sSky->frame & 2) ? sSky->shakeAmp : -sSky->shakeAmp;
        sy = (sSky->frame & 4) ? sSky->shakeAmp / 2 : -(sSky->shakeAmp / 2);
    }
    SkyUpdateActors(sx, sy);
    SkyUpdateClouds(sx, sy);
    sSky->frame++;
}

void AoL_DeoxysSkyBattle(void)
{
    sSky = AllocZeroed(sizeof(*sSky));
    if (sSky == NULL)
    {
        ScriptContext_Enable();
        return;
    }
    sSky->matrix = 0xFF;
    CreateTask(Task_DeoxysSkyBattle, 80);
}
