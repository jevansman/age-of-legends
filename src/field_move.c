#include "global.h"
#include "event_data.h"
#include "field_move.h"
#include "four_regions.h"
#include "fldeff.h"
#include "fldeff_misc.h"
#include "party_menu.h"
#include "strings.h"
#include "constants/field_move.h"
#include "constants/moves.h"
#include "constants/party_menu.h"

static bool32 IsAlwaysFalse(enum FieldMove fieldMove)
{
    return FALSE;
}

static bool32 IsAlwaysTrue(enum FieldMove fieldMove)
{
    return TRUE;
}

// Four Regions: each region's own badge unlocks each field move there.
// .arg holds Sinnoh's badge; Kanto, Johto and Hoenn use their own games'
// badges. NO_REGION_BADGE: the move has no badge in that region's game.
#define NO_REGION_BADGE 0xFF

static u32 GetFieldMoveBadgeIndex(enum Region region, enum FieldMove fieldMove)
{
    switch (region)
    {
    case REGION_KANTO:
        switch (fieldMove)
        {
        case FIELD_MOVE_FLASH:      return 0; // Boulder Badge
        case FIELD_MOVE_CUT:        return 1; // Cascade Badge
        case FIELD_MOVE_FLY:        return 2; // Thunder Badge
        case FIELD_MOVE_STRENGTH:   return 3; // Rainbow Badge
        case FIELD_MOVE_SURF:       return 4; // Soul Badge
        case FIELD_MOVE_ROCK_SMASH: return 0; // Boulder Badge: BROCK gives ROCK SMASH (Age of Legends test 131)
        case FIELD_MOVE_WATERFALL:  return 6; // Volcano Badge
        default:                    return NO_REGION_BADGE;
        }
    case REGION_HOENN:
        switch (fieldMove)
        {
        case FIELD_MOVE_CUT:        return 0; // Stone Badge
        case FIELD_MOVE_FLASH:      return 1; // Knuckle Badge
        case FIELD_MOVE_ROCK_SMASH: return 2; // Dynamo Badge
        case FIELD_MOVE_STRENGTH:   return 3; // Heat Badge
        case FIELD_MOVE_SURF:       return 4; // Balance Badge
        case FIELD_MOVE_FLY:        return 5; // Feather Badge
        case FIELD_MOVE_DIVE:       return 6; // Mind Badge
        case FIELD_MOVE_WATERFALL:  return 7; // Rain Badge
        default:                    return NO_REGION_BADGE;
        }
    case REGION_JOHTO: // HeartGold/SoulSilver's badges
        switch (fieldMove)
        {
        case FIELD_MOVE_FLASH:      return 0; // Zephyr Badge
        case FIELD_MOVE_ROCK_SMASH: return 0; // Zephyr Badge
        case FIELD_MOVE_CUT:        return 1; // Hive Badge
        case FIELD_MOVE_STRENGTH:   return 2; // Plain Badge
        case FIELD_MOVE_SURF:       return 3; // Fog Badge
        case FIELD_MOVE_FLY:        return 4; // Storm Badge
        case FIELD_MOVE_WHIRLPOOL:  return 4; // Storm Badge: CHUCK gives WHIRLPOOL (Age of Legends test 131)
        case FIELD_MOVE_WATERFALL:  return 7; // Rising Badge
        default:                    return NO_REGION_BADGE;
        }
    default:
        return gFieldMoveInfo[fieldMove].arg;
    }
}

// Age of Legends: an HM unlocked in any region stays
// unlocked in every region - it never has to be unlocked a second time.
static bool32 HasBadgeForFieldMove(enum FieldMove fieldMove)
{
    enum Region region;

    for (region = REGION_KANTO; region <= REGION_SINNOH; region++)
    {
        u32 badge = GetFieldMoveBadgeIndex(region, fieldMove);
        if (badge != NO_REGION_BADGE && FlagGet(GetRegionBadgeFlag(region, badge)))
            return TRUE;
    }
    return FALSE;
}

const struct FieldMoveUnlock gFieldMoveUnlocks[FIELD_MOVE_UNLOCK_COUNT] =
{
    [CANT_UNLOCK] =
    {
        .isUnlockedFunc = IsAlwaysFalse,
        .lockedMessage = gText_EmptyString2,
    },
    [ALWAYS_UNLOCKED] =
    {
        .isUnlockedFunc = IsAlwaysTrue,
        .lockedMessage = gText_EmptyString2,
    },
    [BADGE_UNLOCK] =
    {
        .isUnlockedFunc = HasBadgeForFieldMove,
        .lockedMessage = gText_CantUseUntilNewBadge,
    },
};

#define FLAG_TO_BADGE(flag) flag - FLAG_BADGE01_GET

const struct FieldMoveInfo gFieldMoveInfo[FIELD_MOVES_COUNT] =
{
    [FIELD_MOVE_CUT] =
    {
        .fieldMoveFunc = SetUpFieldMove_Cut,
        .unlockType = BADGE_UNLOCK,
        .moveID = MOVE_CUT,
        .partyMsgID = PARTY_MSG_NOTHING_TO_CUT,
        .arg = FLAG_TO_BADGE(FLAG_BADGE02_GET), // Proyecto Sinnoh: medalla de Platino
    },

    [FIELD_MOVE_FLASH] =
    {
        .fieldMoveFunc = SetUpFieldMove_Flash,
        .unlockType = BADGE_UNLOCK,
        .moveID = MOVE_FLASH,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
        .arg = FLAG_TO_BADGE(FLAG_BADGE02_GET),
    },

    [FIELD_MOVE_ROCK_SMASH] =
    {
        .fieldMoveFunc = SetUpFieldMove_RockSmash,
        .unlockType = BADGE_UNLOCK,
        .moveID = MOVE_ROCK_SMASH,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
        .arg = FLAG_TO_BADGE(FLAG_BADGE01_GET), // Proyecto Sinnoh: medalla de Platino
    },

    [FIELD_MOVE_STRENGTH] =
    {
        .fieldMoveFunc = SetUpFieldMove_Strength,
        .unlockType = BADGE_UNLOCK,
        .moveID = MOVE_STRENGTH,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
        .arg = FLAG_TO_BADGE(FLAG_BADGE06_GET), // Proyecto Sinnoh: medalla de Platino
    },

    [FIELD_MOVE_SURF] =
    {
        .fieldMoveFunc = SetUpFieldMove_Surf,
        .unlockType = BADGE_UNLOCK,
        .moveID = MOVE_SURF,
        .partyMsgID = PARTY_MSG_CANT_SURF_HERE,
        .arg = FLAG_TO_BADGE(FLAG_BADGE05_GET), // Proyecto Sinnoh: medalla de Platino
    },

    [FIELD_MOVE_FLY] =
    {
        .fieldMoveFunc = SetUpFieldMove_Fly,
        .unlockType = BADGE_UNLOCK,
        .moveID = MOVE_FLY,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
        .arg = FLAG_TO_BADGE(FLAG_BADGE03_GET), // Proyecto Sinnoh: medalla de Platino
    },

    [FIELD_MOVE_DIVE] =
    {
        .fieldMoveFunc = SetUpFieldMove_Dive,
        .unlockType = BADGE_UNLOCK,
        .moveID = MOVE_DIVE,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
        .arg = FLAG_TO_BADGE(FLAG_BADGE07_GET),
    },

    [FIELD_MOVE_WATERFALL] =
    {
        .fieldMoveFunc = SetUpFieldMove_Waterfall,
        .unlockType = BADGE_UNLOCK,
        .moveID = MOVE_WATERFALL,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
        .arg = FLAG_TO_BADGE(FLAG_BADGE08_GET), // Proyecto Sinnoh: medalla de Platino
    },

    [FIELD_MOVE_TELEPORT] =
    {
        .fieldMoveFunc = SetUpFieldMove_Teleport,
        .unlockType = ALWAYS_UNLOCKED,
        .moveID = MOVE_TELEPORT,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
    },

    [FIELD_MOVE_DIG] =
    {
        .fieldMoveFunc = SetUpFieldMove_Dig,
        .unlockType = ALWAYS_UNLOCKED,
        .moveID = MOVE_DIG,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
    },

    [FIELD_MOVE_SECRET_POWER] =
    {
        .fieldMoveFunc = SetUpFieldMove_SecretPower,
        .unlockType = ALWAYS_UNLOCKED,
        .moveID = MOVE_SECRET_POWER,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
    },

    [FIELD_MOVE_MILK_DRINK] =
    {
        .fieldMoveFunc = SetUpFieldMove_SoftBoiled,
        .unlockType = ALWAYS_UNLOCKED,
        .moveID = MOVE_MILK_DRINK,
        .partyMsgID = PARTY_MSG_NOT_ENOUGH_HP,
    },

    [FIELD_MOVE_SOFT_BOILED] =
    {
        .fieldMoveFunc = SetUpFieldMove_SoftBoiled,
        .unlockType = ALWAYS_UNLOCKED,
        .moveID = MOVE_SOFT_BOILED,
        .partyMsgID = PARTY_MSG_NOT_ENOUGH_HP,
    },

    [FIELD_MOVE_SWEET_SCENT] =
    {
        .fieldMoveFunc = SetUpFieldMove_SweetScent,
        .unlockType = ALWAYS_UNLOCKED,
        .moveID = MOVE_SWEET_SCENT,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
    },
    // Age of Legends test 131: ROCK CLIMB (HM11, from BYRON) and DEFOG (HM10, in the SOLACEON RUINS as in
    // Platinum) are needed now; Sinnoh's badges switch them on. WHIRLPOOL (HM09, from CHUCK) only has
    // Johto's badge (above), so .arg is no badge here.
    [FIELD_MOVE_ROCK_CLIMB] =
    {
        .fieldMoveFunc = SetUpFieldMove_RockClimb,
        .unlockType = BADGE_UNLOCK,
        .moveID = MOVE_ROCK_CLIMB,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
        .arg = FLAG_TO_BADGE(FLAG_BADGE06_GET), // Mine Badge
    },
    [FIELD_MOVE_DEFOG] =
    {
        .fieldMoveFunc = SetUpFieldMove_Defog,
        .unlockType = BADGE_UNLOCK,
        .moveID = MOVE_DEFOG,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
        .arg = FLAG_TO_BADGE(FLAG_BADGE05_GET), // Fen Badge
    },
    [FIELD_MOVE_WHIRLPOOL] =
    {
        .fieldMoveFunc = SetUpFieldMove_Whirlpool,
        .unlockType = BADGE_UNLOCK,
        .moveID = MOVE_WHIRLPOOL,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
        .arg = NO_REGION_BADGE,
    },
};
