// Age of Legends: every roaming Pokemon shows itself on the map before its battle.
// When a roamer is met, AoL_TryStartRoamerScene runs AoL_EventScript_RoamerAppear instead of starting the
// battle at once. A flier passes high over you, wheels round and swoops down to hover in front of you; a
// runner (the beasts, Shaymin) races in from off screen; the Regis stomp in, shaking the ground; Manaphy
// and Phione swim up through the water. Then its cry, and the battle starts with it still on the map.
// The object is cleared once the battle is over (AoL_RoamerSceneBattleEnded), so it doesn't come back.
#include "global.h"
#include "battle_setup.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "field_effect.h"
#include "field_effect_helpers.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "metatile_behavior.h"
#include "pokemon.h"
#include "random.h"
#include "script.h"
#include "sound.h"
#include "task.h"
#include "trig.h"
#include "four_regions.h"
#include "constants/event_objects.h"
#include "constants/event_object_movement.h"
#include "constants/field_effects.h"
#include "constants/songs.h"

#define LOCALID_AOL_ROAMER 230

enum { STYLE_FLY, STYLE_RUN, STYLE_STOMP, STYLE_SWIM };

extern const u8 AoL_EventScript_RoamerAppear[];

static EWRAM_DATA struct {
    u16 species;
    bool8 vanilla;   // a save-slot roamer (BATTLE_TYPE_ROAMER), not one of four_regions.c's
    bool8 active;    // the object is out
    u8 mapNum, mapGroup;
} sScene = {0};

static EWRAM_DATA struct {
    u8 objId, style, dir, phase;   // dir: where it comes from, seen from you
    u8 dist, steps;
    s8 side;
    bool8 big, failed;
    u16 timer;
    s16 relX, relY;                // the landing tile, in pixels from you
} sAnim = {0};

static const s8 sDirX[] = {0, 0, 0, -1, 1};
static const s8 sDirY[] = {0, 1, -1, 0, 0};

static u32 GetStyle(u16 species, bool32 surfing)
{
    switch (species)
    {
    case SPECIES_ARTICUNO: case SPECIES_ZAPDOS: case SPECIES_MOLTRES:
    case SPECIES_LUGIA: case SPECIES_HO_OH: case SPECIES_CELEBI:
    case SPECIES_LATIAS: case SPECIES_LATIOS: case SPECIES_RAYQUAZA:
    case SPECIES_CRESSELIA: case SPECIES_MESPRIT: case SPECIES_UXIE: case SPECIES_AZELF:
    case SPECIES_SPIRITOMB:
    case SPECIES_DARKRAI: case SPECIES_MEW: case SPECIES_JIRACHI: case SPECIES_DEOXYS:
        return STYLE_FLY;
    case SPECIES_REGIROCK: case SPECIES_REGICE: case SPECIES_REGISTEEL: case SPECIES_REGIGIGAS:
        return surfing ? STYLE_SWIM : STYLE_STOMP;
    case SPECIES_MANAPHY: case SPECIES_PHIONE:
        return STYLE_SWIM;
    default:
        return surfing ? STYLE_SWIM : STYLE_RUN;
    }
}

// A roamer has just been met and its Pokemon is in the enemy party: show it on the map first.
bool32 AoL_TryStartRoamerScene(bool32 vanilla)
{
    if (ScriptContext_IsEnabled())
        return FALSE;
    sScene.species = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES);
    sScene.vanilla = vanilla;
    ScriptContext_SetupScript(AoL_EventScript_RoamerAppear);
    return TRUE;
}

// the author: Mew's own approach. Called from a script that has already put the wild mon in
// gEnemyParty (AoL_PrepareMewBattle), so the scene is set up without starting a new script.
void AoL_RoamerScenePrepare(bool32 vanilla)
{
    sScene.species = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES);
    sScene.vanilla = vanilla;
}

// special AoL_RoamerBattle (after the scene)
void AoL_RoamerBattle(void)
{
    if (sScene.vanilla)
        BattleSetup_StartRoamerBattle();
    else
        BattleSetup_StartWildBattle();
}

// From the end of every battle: the roamer's object goes (the field sprites are already gone, so only
// the object slot is freed; it would otherwise be put back on the map when the field returns).
void AoL_RoamerSceneBattleEnded(void)
{
    u8 id;

    if (!sScene.active)
        return;
    sScene.active = FALSE;
    if (!TryGetObjectEventIdByLocalIdAndMap(LOCALID_AOL_ROAMER, sScene.mapNum, sScene.mapGroup, &id))
        gObjectEvents[id].active = FALSE;
}

static bool32 TileOk(s16 x, s16 y, bool32 water, u8 elevation)
{
    u32 behavior = MapGridGetMetatileBehaviorAt(x, y);
    u32 tileElevation = MapGridGetElevationAt(x, y);

    if (MapGridGetCollisionAt(x, y))
        return FALSE;
    if (tileElevation != 0 && tileElevation != 15 && tileElevation != elevation)
        return FALSE;
    if (GetObjectEventIdByXY(x, y) != OBJECT_EVENTS_COUNT)
        return FALSE;
    return water == (MetatileBehavior_IsSurfableWaterOrUnderwater(behavior) != FALSE);
}

static void Shake(u32 frame, u32 amount)
{
    SetCameraPanning(0, (frame & 2) ? amount : -(s32)amount);
}

// Test 229: over every layer of the map (ON), or back to its own tile's. A flier is always over it, and so is a
// runner in the very tall grass on Routes 119 and 120, which would hide all of a small one (Celebi, Shaymin).
static void DrawOverMap(struct ObjectEvent *obj, struct Sprite *sprite, bool32 on)
{
    obj->disableCoveringGroundEffects = TRUE; // every step clears it again
    obj->fixedPriority = on;
    if (on)
    {
        sprite->oam.priority = 1;
        sprite->subspriteTableNum = 2; // the whole sprite at priority 1
        if (OW_LARGE_OW_SUPPORT && !sprite->oam.affineMode)
            sprite->subspriteMode = SUBSPRITES_ON;
    }
}

static void Task_RoamerScene(u8 taskId);

// special AoL_RoamerAppear (then waitstate)
void AoL_RoamerAppear(void)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    s16 px = player->currentCoords.x, py = player->currentCoords.y;
    bool32 surfing = TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING);
    u16 gfx = sScene.species + OBJ_EVENT_MON;
    u32 i, k, best = 0, bestLen = 0, far;
    s16 x, y;
    u8 elevation;
    static const u8 sTurns[5][4] = {
        {DIR_SOUTH, DIR_WEST, DIR_EAST, DIR_NORTH},
        {DIR_SOUTH, DIR_WEST, DIR_EAST, DIR_NORTH},
        {DIR_NORTH, DIR_EAST, DIR_WEST, DIR_SOUTH},
        {DIR_WEST, DIR_NORTH, DIR_SOUTH, DIR_EAST},
        {DIR_EAST, DIR_SOUTH, DIR_NORTH, DIR_WEST},
    };

    memset(&sAnim, 0, sizeof(sAnim));
    if (GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_IS_SHINY))
        gfx |= OBJ_EVENT_MON_SHINY;
    sAnim.style = GetStyle(sScene.species, surfing);
    sAnim.big = GetObjectEventGraphicsInfo(gfx)->width > 32;
    sAnim.dist = sAnim.big ? 3 : 2;
    elevation = player->currentElevation;

    if (sAnim.style == STYLE_FLY)
    {
        // it lands (hovers) in front of you, whatever is there
        sAnim.dir = player->facingDirection;
        if (sAnim.dir < DIR_SOUTH || sAnim.dir > DIR_EAST)
            sAnim.dir = DIR_SOUTH;
        // a big one landing below you would cover you: one tile further off
        if (sAnim.big && sAnim.dir == DIR_SOUTH)
            sAnim.dist = 4;
        x = px + sDirX[sAnim.dir] * sAnim.dist;
        y = py + sDirY[sAnim.dir] * sAnim.dist;
        elevation = 13; // drawn above trees and roofs while it flies
        sAnim.side = (Random() & 1) ? 1 : -1;
    }
    else
    {
        // it comes along the clearest line to you, best of all from in front
        bool32 water = (sAnim.style == STYLE_SWIM);
        u32 facing = player->facingDirection;
        if (facing < DIR_SOUTH || facing > DIR_EAST)
            facing = DIR_SOUTH;
        for (i = 0; i < 4; i++)
        {
            u32 d = sTurns[facing][i], len = 0;
            for (k = 1; k <= 6; k++)
            {
                if (!TileOk(px + sDirX[d] * k, py + sDirY[d] * k, water, elevation))
                    break;
                len++;
            }
            if (len > bestLen)
                bestLen = len, best = d;
        }
        if (bestLen == 0)
            best = facing, bestLen = 1;
        sAnim.dir = best;
        if (bestLen < sAnim.dist)
            sAnim.dist = bestLen;
        // start just off screen
        far = (best == DIR_WEST || best == DIR_EAST) ? 9 : 6;
        x = px + sDirX[best] * far;
        y = py + sDirY[best] * far;
        sAnim.steps = far - sAnim.dist;
    }
    sAnim.relX = sDirX[sAnim.dir] * sAnim.dist * 16;
    sAnim.relY = sDirY[sAnim.dir] * sAnim.dist * 16;

    sAnim.objId = SpawnSpecialObjectEventParameterized(gfx, MOVEMENT_TYPE_NONE, LOCALID_AOL_ROAMER, x, y, elevation);
    if (sAnim.objId >= OBJECT_EVENTS_COUNT)
    {
        sAnim.failed = TRUE;
    }
    else
    {
        struct ObjectEvent *obj = &gObjectEvents[sAnim.objId];
        sScene.active = TRUE;
        sScene.mapNum = gSaveBlock1Ptr->location.mapNum;
        sScene.mapGroup = gSaveBlock1Ptr->location.mapGroup;
        UnfreezeObjectEvent(obj);
        UnfreezeObjectEvent(player); // so it can turn to look
        if (sAnim.style == STYLE_FLY)
        {
            obj->noShadow = TRUE;
            obj->triggerGroundEffectsOnMove = FALSE; // no grass closing over the tile it hovers above
            gSprites[obj->spriteId].invisible = TRUE;
            ObjectEventTurn(obj, sAnim.side > 0 ? DIR_EAST : DIR_WEST);
        }
        else
        {
            ObjectEventTurn(obj, GetOppositeDirection(sAnim.dir));
        }
    }
    FadeOutBGM(4);
    CreateTask(Task_RoamerScene, 80);
}

static void Flap(struct ObjectEvent *obj, u32 dir)
{
    if (ObjectEventClearHeldMovementIfFinished(obj) || !obj->heldMovementActive)
        ObjectEventSetHeldMovement(obj, GetWalkInPlaceFastMovementAction(dir));
}

// x/y: where the flier should be drawn, in pixels from you
static void PlaceFlier(struct Sprite *sprite, s32 x, s32 y)
{
    sprite->x2 = x - sAnim.relX;
    sprite->y2 = y - sAnim.relY;
}

static void Exclaim(void)
{
    gFieldEffectArguments[0] = LOCALID_PLAYER;
    gFieldEffectArguments[1] = gSaveBlock1Ptr->location.mapNum;
    gFieldEffectArguments[2] = gSaveBlock1Ptr->location.mapGroup;
    FieldEffectStart(FLDEFF_EXCLAMATION_MARK_ICON);
    PlaySE(SE_PIN);
}

#define FLYBY_FRAMES  48
#define SWOOP_FRAMES  64

static void Task_RoamerScene(u8 taskId)
{
    struct ObjectEvent *obj = &gObjectEvents[sAnim.objId];
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    struct Sprite *sprite = &gSprites[obj->spriteId];
    u32 t = sAnim.timer++;

    if (sAnim.failed)
    {
        ScriptContext_Enable();
        DestroyTask(taskId);
        return;
    }

    DrawOverMap(obj, sprite, sAnim.style == STYLE_FLY || MetatileBehavior_IsLongGrass(obj->currentMetatileBehavior));

    if (sAnim.style == STYLE_FLY)
    {
        switch (sAnim.phase)
        {
        case 0: // high over you, across the screen
            if (t == 0)
            {
                sprite->invisible = FALSE;
                Exclaim();
            }
            PlaceFlier(sprite, sAnim.side * (-176 + (352 * (s32)t) / FLYBY_FRAMES), (sAnim.big ? -26 : -34) + Sin((t * 6) & 0xFF, 6));
            Flap(obj, sAnim.side > 0 ? DIR_EAST : DIR_WEST);
            if (t == 20)
                ObjectEventTurn(player, sAnim.side > 0 ? DIR_EAST : DIR_WEST);
            if (t >= FLYBY_FRAMES)
            {
                sprite->invisible = TRUE;
                sAnim.phase++, sAnim.timer = 0;
            }
            break;
        case 1: // gone... then back
            if (t >= 22)
            {
                sprite->invisible = FALSE;
                ObjectEventTurn(obj, sAnim.side > 0 ? DIR_WEST : DIR_EAST);
                PlaySE(SE_M_GUST2); // SE_M_GUST loops until something replaces it
                sAnim.phase++, sAnim.timer = 0;
            }
            break;
        case 2: // it wheels round and swoops down in front of you
        {
            s32 p = (t * 256) / SWOOP_FRAMES;          // 0..256
            s32 ease = 256 - ((256 - p) * (256 - p)) / 256;
            s32 x = sAnim.side * 176 + ((sAnim.relX - sAnim.side * 176) * ease) / 256;
            s32 y = -96 + ((sAnim.relY - 8 + 96) * p) / 256;
            PlaceFlier(sprite, x, y);
            Flap(obj, sAnim.side > 0 ? DIR_WEST : DIR_EAST);
            if (t == SWOOP_FRAMES / 2)
                ObjectEventTurn(player, sAnim.dir);
            if (t >= SWOOP_FRAMES)
            {
                ObjectEventTurn(obj, GetOppositeDirection(sAnim.dir));
                obj->noShadow = FALSE;
                SetUpShadow(obj);
                sAnim.phase++, sAnim.timer = 0;
            }
            break;
        }
        case 3: // hovering; then its cry
            PlaceFlier(sprite, sAnim.relX, sAnim.relY - 8 + Sin((t * 8) & 0xFF, 3));
            Flap(obj, GetOppositeDirection(sAnim.dir));
            if (t == 16)
                PlayCry_ByMode(sScene.species, 0, CRY_MODE_ENCOUNTER);
            if (t >= 16 && t < 40)
                Shake(t, sAnim.big ? 2 : 1);
            if (t == 40)
                SetCameraPanning(0, 0);
            if (t > 50 && !IsCryPlaying())
                sAnim.phase++, sAnim.timer = 0;
            break;
        default:
            PlaceFlier(sprite, sAnim.relX, sAnim.relY - 8 + Sin(((t + 60) * 8) & 0xFF, 3));
            if (t >= 12)
            {
                ScriptContext_Enable();
                DestroyTask(taskId);
            }
            break;
        }
        return;
    }

    // runners, stompers and swimmers
    switch (sAnim.phase)
    {
    case 0:
        if (t == 0)
        {
            Exclaim();
            ObjectEventTurn(player, sAnim.dir);
            if (sAnim.style == STYLE_STOMP)
                PlaySE(SE_M_STRENGTH);
        }
        if (t >= 24)
            sAnim.phase++, sAnim.timer = 0;
        break;
    case 1: // in it comes, a tile at a time
        if (ObjectEventClearHeldMovementIfFinished(obj) || !obj->heldMovementActive)
        {
            u32 toYou = GetOppositeDirection(sAnim.dir);
            if (sAnim.steps == 0)
            {
                sAnim.phase++, sAnim.timer = 0;
                ObjectEventSetHeldMovement(obj, GetJumpInPlaceMovementAction(toYou));
                if (sAnim.style == STYLE_SWIM)
                    PlaySE(SE_PUDDLE);
                break;
            }
            sAnim.steps--;
            if (sAnim.style == STYLE_STOMP)
            {
                ObjectEventSetHeldMovement(obj, GetWalkNormalMovementAction(toYou));
                PlaySE(SE_M_STRENGTH);
            }
            else if (sAnim.style == STYLE_SWIM)
            {
                ObjectEventSetHeldMovement(obj, GetWalkNormalMovementAction(toYou));
            }
            else
            {
                ObjectEventSetHeldMovement(obj, GetWalkFastMovementAction(toYou));
            }
        }
        if (sAnim.style == STYLE_STOMP)
            Shake(t, (t % 16) < 6 ? 2 : 0);
        break;
    case 2: // it pulls up in front of you and cries
        if (t == 10)
        {
            SetCameraPanning(0, 0);
            PlayCry_ByMode(sScene.species, 0, CRY_MODE_ENCOUNTER);
        }
        if (t >= 10 && t < 34 && sAnim.style != STYLE_SWIM)
            Shake(t, sAnim.style == STYLE_STOMP ? 3 : 1);
        if (t == 34)
            SetCameraPanning(0, 0);
        if (t > 44 && !IsCryPlaying())
            sAnim.phase++, sAnim.timer = 0;
        break;
    default:
        ObjectEventClearHeldMovementIfFinished(obj);
        if (t >= 12)
        {
            ScriptContext_Enable();
            DestroyTask(taskId);
        }
        break;
    }
}
