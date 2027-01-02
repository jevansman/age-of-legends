// Age of Legends test 101: the war's tag-team gauntlet.
// (design note)
// ones team the next one of them jumps in with another team. me and gold will be fighting easier aponents than the
// bosses but more pokemon to take out between heals. give them a total of 24 pokemon thats 4 each that well need to
// take out against our 12". And 2:57pm: Gold's fight comes first, while the grunts hold everyone back.
//
// It is one multi battle (you and GOLD against two opponents at a time). PROTON and MARS open it; when an opponent
// runs out of POKeMON, the next villain in sGauntlet takes over that side straight away: their party is built into
// that trainer's party slots, TRAINER_BATTLE_PARAM's trainer and defeat text are switched over (so "X sent out Y",
// the slide-in picture and the end-of-battle lines are theirs), and their picture slides in with a line before they
// send out their first POKeMON. The battle ends when the last pair is out.
//
// Hooks (src/battle_util.c, HandleFaintedMonActions): AoL_GauntletRefill at the start of every pass, before the
// game decides who has POKeMON left; AoL_GauntletTagIn just before a fainted opponent is replaced.

#include "global.h"
#include "battle.h"
#include "aol_gauntlet.h"
#include "battle_scripts.h"
#include "battle_setup.h"
#include "battle_controllers.h"
#include "battle_util.h"
#include "data.h"
#include "pokemon.h"
#include "constants/battle.h"
#include "constants/opponents.h"
#include "constants/species.h"

struct GauntletEntry
{
    u16 trainerId;
    const u8 *jumpIn;       // the line they slide in with (the two who open it don't need one)
    const u8 *defeat;       // shown at the end if they're one of the last two
};

static const u8 sText_ProtonDefeat[] = _("Seriously?! Two kids?!");
static const u8 sText_MarsDefeat[] = _("Ugh! Not again!");
static const u8 sText_ArianaIn[] = _("Ariana: Out of my way!\nTeam Rocket isn't done!");
static const u8 sText_ArianaDefeat[] = _("Hmph… Not bad.");
static const u8 sText_JupiterIn[] = _("Jupiter: My turn. Let's\nsee how long you last!");
static const u8 sText_JupiterDefeat[] = _("Tch. You got lucky.");
static const u8 sText_ArcherIn[] = _("Archer: Enough games.\nI'll finish this myself!");
static const u8 sText_ArcherDefeat[] = _("This can't be happening…");
static const u8 sText_SaturnIn[] = _("Saturn: Galactic's last\nstand. Bring it on!");
static const u8 sText_SaturnDefeat[] = _("So this is how it ends…");

static const struct GauntletEntry sGauntlet[] =
{
    {TRAINER_JOHTO_AOL_WAR_PROTON,  NULL,             sText_ProtonDefeat},
    {TRAINER_JOHTO_AOL_WAR_MARS,    NULL,             sText_MarsDefeat},
    {TRAINER_JOHTO_AOL_WAR_ARIANA,  sText_ArianaIn,   sText_ArianaDefeat},
    {TRAINER_JOHTO_AOL_WAR_JUPITER, sText_JupiterIn,  sText_JupiterDefeat},
    {TRAINER_JOHTO_AOL_WAR_ARCHER,  sText_ArcherIn,   sText_ArcherDefeat},
    {TRAINER_JOHTO_AOL_WAR_SATURN,  sText_SaturnIn,   sText_SaturnDefeat},
};

static EWRAM_DATA u8 sGauntletNext = 0;     // the next villain to jump in; 0 = no gauntlet running
static EWRAM_DATA u8 sGauntletPending = 0;  // battlers whose new villain still has to slide in

static const struct GauntletEntry *FindEntry(u32 trainerId)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sGauntlet); i++)
    {
        if (sGauntlet[i].trainerId == trainerId)
            return &sGauntlet[i];
    }
    return NULL;
}

// The gauntlet is only live while both opponents are gauntlet villains (so a whiteout halfway through can't leak
// into some other battle later).
static bool32 GauntletLive(void)
{
    return sGauntletNext != 0
        && (gBattleTypeFlags & BATTLE_TYPE_TWO_OPPONENTS)
        && FindEntry(TRAINER_BATTLE_PARAM.opponentA) != NULL
        && FindEntry(TRAINER_BATTLE_PARAM.opponentB) != NULL;
}

// special AoL_GauntletStart, before the battle: the two openers are the first two entries
void AoL_GauntletStart(void)
{
    sGauntletNext = 2;
    sGauntletPending = 0;
}

void AoL_GauntletEnd(void)
{
    sGauntletNext = 0;
    sGauntletPending = 0;
}

static bool32 PartyHasAliveMon(struct Pokemon *party)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 species = GetMonData(&party[i], MON_DATA_SPECIES);
        if (species != SPECIES_NONE && species != SPECIES_EGG && GetMonData(&party[i], MON_DATA_HP) != 0)
            return TRUE;
    }
    return FALSE;
}

void AoL_GauntletRefill(void)
{
    static const u8 positions[] = {B_POSITION_OPPONENT_LEFT, B_POSITION_OPPONENT_RIGHT};
    u32 i, j;

    for (i = 0; i < ARRAY_COUNT(positions); i++)
    {
        enum BattlerId battler;
        enum BattleTrainer trainer;
        struct Pokemon *party;
        const struct GauntletEntry *entry;
        struct Pokemon fainted;
        u32 slot;

        if (!GauntletLive() || sGauntletNext >= ARRAY_COUNT(sGauntlet))
            return;
        battler = GetBattlerAtPosition(positions[i]);
        if (battler >= gBattlersCount || gBattleMons[battler].hp != 0)
            continue;
        trainer = GetBattlerTrainer(battler);
        party = gParties[trainer];
        if (PartyHasAliveMon(party))
            continue;

        entry = &sGauntlet[sGauntletNext++];
        // the fainted POKeMON stays in the battler's own slot (the game still treats that slot as the one out on
        // the field); the newcomer's team goes in around it
        slot = gBattlerPartyIndexes[battler];
        fainted = party[slot < PARTY_SIZE ? slot : 0];
        AoL_CreateTrainerParty(party, entry->trainerId);
        if (slot < PARTY_SIZE)
        {
            if (GetMonData(&party[slot], MON_DATA_SPECIES) != SPECIES_NONE)
            {
                for (j = 0; j < PARTY_SIZE; j++)
                {
                    if (j != slot && GetMonData(&party[j], MON_DATA_SPECIES) == SPECIES_NONE)
                    {
                        party[j] = party[slot];
                        break;
                    }
                }
            }
            party[slot] = fainted;
        }
        gPartiesCount[trainer] = CalculatePartyCount(trainer);
        if (trainer == B_TRAINER_OPPONENT_A)
        {
            TRAINER_BATTLE_PARAM.opponentA = entry->trainerId;
            TRAINER_BATTLE_PARAM.defeatTextA = (u8 *)entry->defeat;
            // the new POKeMON haven't given experience yet (opponent B's record is kept past the end of the
            // array by the game itself, so only A's is cleared)
            gBattleStruct->givenExpMons[0] &= (slot < PARTY_SIZE) ? (1u << slot) : 0;
        }
        else
        {
            TRAINER_BATTLE_PARAM.opponentB = entry->trainerId;
            TRAINER_BATTLE_PARAM.defeatTextB = (u8 *)entry->defeat;
        }
        sGauntletPending |= 1u << battler;
    }
}

// Before a fainted POKeMON is replaced: if a new villain has just taken over a side, they slide in with their line
// first, then BattleScript_HandleFaintedMon carries on as normal. Both sides are checked whichever battler is being
// handled, because when two POKeMON go down together the game swaps them all in from the first one's script (so the
// second side would never get its own turn here).
static u8 sSecondSlide = 0;     // the right-hand villain's battler, for BattleScript_AoLGauntletTagInBoth

static u32 TrainerIdOf(enum BattlerId battler)
{
    return (GetBattlerTrainer(battler) == B_TRAINER_OPPONENT_A) ? TRAINER_BATTLE_PARAM.opponentA : TRAINER_BATTLE_PARAM.opponentB;
}

static void SetSlide(enum BattlerId battler)
{
    gBattleStruct->trainerSlideMsg = FindEntry(TrainerIdOf(battler))->jumpIn;
    gBattleScripting.battler = battler;
}

bool32 AoL_GauntletTagIn(enum BattlerId handled)
{
    static const u8 positions[] = {B_POSITION_OPPONENT_LEFT, B_POSITION_OPPONENT_RIGHT};
    enum BattlerId slides[2];
    u32 i, count = 0;

    if (sGauntletPending == 0)
        return FALSE;
    if (!GauntletLive())
    {
        sGauntletPending = 0;
        return FALSE;
    }
    for (i = 0; i < ARRAY_COUNT(positions); i++)
    {
        enum BattlerId battler = GetBattlerAtPosition(positions[i]);
        const struct GauntletEntry *entry;

        // only a villain whose POKeMON is about to be replaced in this pass (one that fainted mid-turn waits for
        // the end of the turn, and keeps its bit until then)
        if (battler >= gBattlersCount || !(sGauntletPending & (1u << battler))
         || gBattleMons[battler].hp != 0 || (gAbsentBattlerFlags & (1u << battler)))
            continue;
        sGauntletPending &= ~(1u << battler);
        entry = FindEntry(TrainerIdOf(battler));
        if (entry != NULL && entry->jumpIn != NULL)
            slides[count++] = battler;
    }
    if (count == 0)
        return FALSE;
    (void)handled;  // gBattlerFainted stays the POKeMON being handled; the slide-ins only use the scripting battler
    SetSlide(slides[0]);
    if (count == 2)
    {
        sSecondSlide = slides[1];
        BattleScriptExecute(BattleScript_AoLGauntletTagInBoth);
    }
    else if (GetBattlerPosition(slides[0]) == B_POSITION_OPPONENT_LEFT)
    {
        BattleScriptExecute(BattleScript_AoLGauntletTagInA);
    }
    else
    {
        BattleScriptExecute(BattleScript_AoLGauntletTagInB);
    }
    return TRUE;
}

// callnative between the two slide-ins of BattleScript_AoLGauntletTagInBoth
void AoL_GauntletSecondSlide(void)
{
    SetSlide(sSecondSlide);
    gBattlescriptCurrInstr += 5;    // callnative: opcode + function pointer
}
