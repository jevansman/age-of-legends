// Age of Legends test 131: every HM is needed somewhere and you only ever get each one once.
// Two of the new ones are obstacles you press A at, like a Cut tree or a Rock Smash rock:
//   WHIRLPOOL (HM09, from CHUCK): a whirlpool on the water, while surfing.
//   DEFOG (HM10, SOLACEON RUINS): fog rolled down off Mt. Coronet across Route 210's narrows and the Route 211
//   exit from the mountain (Chapter 4 replay, the author: it replaces Platinum's Psyduck, and the lake caves
//   have no fog any more). A bank can be more than one tile wide; one Defog clears all of it. Using DEFOG on a
//   foggy map (fog weather) still clears the weather, as in DPPt.
// Both can also be used from the party menu while facing one. The object vanishes on a temp flag, so it's
// back next time you come in, like a Rock Smash rock.
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "event_scripts.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "fldeff.h"
#include "party_menu.h"
#include "script.h"
#include "sound.h"
#include "task.h"
#include "constants/event_objects.h"
#include "constants/field_effects.h"
#include "constants/songs.h"

extern const u8 EventScript_AoLUseWhirlpool[];
extern const u8 EventScript_AoLUseDefogOnBank[];
extern const u8 EventScript_AoLUseDefogOnWall[];
bool32 AoL_FogTileInFront(void);

bool8 CheckObjectGraphicsInFrontOfPlayer(u16 graphicsId);

static void FieldCallback_Whirlpool(void)
{
    gFieldEffectArguments[0] = GetCursorSelectionMonId();
    ScriptContext_SetupScript(EventScript_AoLUseWhirlpool);
}

bool32 SetUpFieldMove_Whirlpool(void)
{
    if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING)
     && CheckObjectGraphicsInFrontOfPlayer(OBJ_EVENT_GFX_AOL_WHIRLPOOL) == TRUE)
    {
        gFieldCallback2 = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = FieldCallback_Whirlpool;
        return TRUE;
    }
    return FALSE;
}

static void FieldCallback_DefogBank(void)
{
    gFieldEffectArguments[0] = GetCursorSelectionMonId();
    ScriptContext_SetupScript(EventScript_AoLUseDefogOnBank);
}

static void FieldCallback_DefogWall(void)
{
    gFieldEffectArguments[0] = GetCursorSelectionMonId();
    ScriptContext_SetupScript(EventScript_AoLUseDefogOnWall);
}

// Called by SetUpFieldMove_Defog before it looks for fog weather.
bool32 AoL_SetUpDefogOnFogBank(void)
{
    if (AoL_FogTileInFront())   // the Mt. Coronet fog wall (src/aol_coronet_fog.c)
    {
        gFieldCallback2 = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = FieldCallback_DefogWall;
        return TRUE;
    }
    if (CheckObjectGraphicsInFrontOfPlayer(OBJ_EVENT_GFX_AOL_FOG) != TRUE)
        return FALSE;
    gFieldCallback2 = FieldCallback_PrepareFadeInFromMenu;
    gPostMenuFieldCallback = FieldCallback_DefogBank;
    return TRUE;
}

// The Pokemon shows itself (the usual field-move pose), then the script carries on and removes the object.
static void FieldMove_AoLWhirlpool(void)
{
    PlaySE(SE_M_WHIRLPOOL);
    FieldEffectActiveListRemove(FLDEFF_AOL_USE_WHIRLPOOL);
    ScriptContext_Enable();
}

static void FieldMove_AoLFogBank(void)
{
    PlaySE(SE_M_GUST);
    FieldEffectActiveListRemove(FLDEFF_AOL_CLEAR_FOG_BANK);
    ScriptContext_Enable();
}

bool8 FldEff_AoLUseWhirlpool(void)
{
    u8 taskId = CreateFieldMoveTask();
    gTasks[taskId].data[8] = (u32)FieldMove_AoLWhirlpool >> 16;
    gTasks[taskId].data[9] = (u32)FieldMove_AoLWhirlpool;
    return FALSE;
}

// special AoL_ClearFogBankNeighbours (before removeobject VAR_LAST_TALKED): every other fog bank touching the one
// being cleared (and the ones touching those) goes too, the same way removeobject does it (its flag is set).
void AoL_ClearFogBankNeighbours(void)
{
    u8 objId, mapNum = gSaveBlock1Ptr->location.mapNum, mapGroup = gSaveBlock1Ptr->location.mapGroup;
    s16 xs[OBJECT_EVENTS_COUNT], ys[OBJECT_EVENTS_COUNT];
    u32 n = 0, i, k;
    bool32 more = TRUE;

    if (TryGetObjectEventIdByLocalIdAndMap(gSpecialVar_LastTalked, mapNum, mapGroup, &objId))
        return;
    xs[n] = gObjectEvents[objId].currentCoords.x;
    ys[n] = gObjectEvents[objId].currentCoords.y;
    n++;
    while (more)
    {
        more = FALSE;
        for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
        {
            struct ObjectEvent *o = &gObjectEvents[i];
            if (!o->active || o->graphicsId != OBJ_EVENT_GFX_AOL_FOG || o->localId == gSpecialVar_LastTalked)
                continue;
            for (k = 0; k < n; k++)
            {
                if (abs(o->currentCoords.x - xs[k]) <= 1 && abs(o->currentCoords.y - ys[k]) <= 1)
                {
                    xs[n] = o->currentCoords.x;
                    ys[n] = o->currentCoords.y;
                    n++;
                    RemoveObjectEventByLocalIdAndMap(o->localId, mapNum, mapGroup);
                    more = TRUE;
                    break;
                }
            }
        }
    }
}

bool8 FldEff_AoLClearFogBank(void)
{
    u8 taskId = CreateFieldMoveTask();
    gTasks[taskId].data[8] = (u32)FieldMove_AoLFogBank >> 16;
    gTasks[taskId].data[9] = (u32)FieldMove_AoLFogBank;
    return FALSE;
}
