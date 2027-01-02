// Age of Legends: decorative crowds.
// The engine only allows 16 real characters (object events) on screen. A "crowd" here is a table of
// plain sprites pinned to map tiles: no collision, no scripts, no shadow. They are created as the camera
// brings them into view and destroyed (with their palette, if nothing else is using it) as they leave,
// so a scene can hold far more people than the object event limit.
#include "global.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "sprite.h"
#include "event_data.h"
#include "constants/event_objects.h"
#include "constants/maps.h"
#include "aol_crowd.h"
#include "field_effect.h"
#include "field_weather.h"
#include "field_player_avatar.h"
#include "constants/weather.h"
#include "field_camera.h"
#include "aol_fx.h"

struct CrowdMember
{
    u16 gfx;
    u8 x;
    u8 y;
    u8 dir;
    u8 fromRound; // only shown once the crowd's var has reached this (0 = always)
    u8 untilRound; // and only while it is below this (0 = no limit)
    u16 whileSet;   // test 103: and only while this flag is set (0 = no condition); e.g. a real character's
                    // hide flag, so the stand-in is there exactly while the character itself isn't
    u16 whileClear; // and only while this flag is clear (0 = no condition)
};

struct CrowdDef
{
    u16 map;
    const struct CrowdMember *members;
    u8 count;
    u8 paletteReserve; // palette slots always left free for real characters
    bool8 tournamentRoom; // starts by itself whenever a World Tournament match is on in this map
    u16 var; // the var fromRound/untilRound are checked against (0 = VAR_AOL_WT)
};

#include "data/aol_crowds.h"

#define MAX_CROWD 128
#define CROWD_ELEVATION 3
#define SPRITE_RESERVE 6
#define CROWD_TILE_RESERVE 160

#define sMapX   data[0]
#define sMapY   data[1]
#define sMember data[2]

static EWRAM_DATA u8 sCrowdId = 0;                // 0 = none, else index + 1 into sCrowds
static EWRAM_DATA u8 sCrowdSprite[MAX_CROWD] = {0}; // sprite id + 1, 0 = not on screen
static EWRAM_DATA bool8 sSpawning = FALSE;
// test 103: work done at most once a frame. Checking every waiting member against every palette and sprite each frame
// (when the palettes were full) cost enough time that the war ran at half speed in its busiest scenes.
static EWRAM_DATA u8 sFrameTried = 0;   // FRAME_FREED_UNUSED, FRAME_EVICT_FAILED
static EWRAM_DATA u8 sFreeSprites = 0;  // free sprite slots, counted once a frame
// Set when a real character or an effect had to push the crowd out of a palette slot. While it runs down, the
// crowd's named stand-ins don't take the last free slots back, or they and an effect that keeps spawning sparkles
// would swap the slot every few frames (rebuilding sprites each time: slowdown).
static EWRAM_DATA u8 sGiveWayTimer = 0;
#define GIVE_WAY_FRAMES 90
static EWRAM_DATA s16 sLastCamX = 0, sLastCamY = 0;
static EWRAM_DATA u8 sTick = 0;
#define FRAME_FREED_UNUSED  (1 << 0)
#define FRAME_EVICT_FAILED  (1 << 1)

// test 105 ( (design note)
// admins blips in"): the war is short of sprite palettes, so nothing may hold one while it's off the screen.
// The part of the map the screen shows, in map pixels: 15 columns, and 10 rows drawn 8 px down (so half a row at the top
// and bottom). Mid-step the row or column sliding off behind the camera is still showing; a shaking camera shows a
// few pixels past every edge.
EWRAM_DATA bool8 gAoLTightObjectView = FALSE;
// special AoL_CrowdHold (VAR_0x8004 1/0): while held, people leaving the screen go but nobody new comes in. For a camera
// move behind a black screen: the crowd fills in at the end, all at once, instead of grabbing palettes on the way.
static EWRAM_DATA bool8 sCrowdHeld = FALSE;
static EWRAM_DATA bool8 sTightWasMoving = FALSE;

static void GetViewRect(s32 *l, s32 *r, s32 *t, s32 *b)
{
    s32 cx = gSaveBlock1Ptr->pos.x, cy = gSaveBlock1Ptr->pos.y, sx, sy;

    *l = (cx - 7) * 16;
    *r = (cx + 8) * 16 - 1;
    *t = cy * 16 - 72;
    *b = cy * 16 + 87;
    if (gFieldCamera.movementSpeedX < 0)
        *r += 16;
    else if (gFieldCamera.movementSpeedX > 0)
        *l -= 16;
    if (gFieldCamera.movementSpeedY < 0)
        *b += 16;
    else if (gFieldCamera.movementSpeedY > 0)
        *t -= 16;
    // a shaking camera moves the picture a few px each way (the effects' shakes only up and down)
    AoL_GetCameraShake(&sx, &sy);
    *l -= sx;
    *r += sx;
    *t -= sy;
    *b += sy;
}

// a sprite w x h px standing on map tile (x, y) the way characters do (centred on the tile, feet on its bottom edge)
bool32 AoL_SpriteOnTileInView(s32 x, s32 y, u32 w, u32 h)
{
    s32 l, r, t, b;
    s32 sl = x * 16 + 8 - (s32)(w >> 1), st = y * 16 + 16 - (s32)h;

    GetViewRect(&l, &r, &t, &b);
    return sl + (s32)w - 1 >= l && sl <= r && st + (s32)h - 1 >= t && st <= b;
}

// (only at SPEAR PILLAR: a lost battle or a warp with it still set mustn't follow you anywhere else)
bool32 AoL_TightViewActive(void)
{
    return gAoLTightObjectView
        && ((gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum) == MAP_SPEAR_PILLAR;
}

// special AoL_TightObjectView: VAR_0x8004 = 1 keeps this map's characters off the screen until they're actually on it
// (for a long camera move with nobody moving), 0 puts the engine's usual range back.
void AoL_TightObjectView(void)
{
    gAoLTightObjectView = (gSpecialVar_0x8004 != 0);
    sTightWasMoving = FALSE;
    if (gAoLTightObjectView)
        RemoveObjectEventsOutsideView();
    else
        TrySpawnObjectEvents(0, 0);
}

static void SpriteCB_Crowd(struct Sprite *sprite)
{
    s16 x = sprite->sMapX + MAP_OFFSET;
    s16 y = sprite->sMapY + MAP_OFFSET;

    SetSpritePosToOffsetMapCoords(&x, &y, 8, 16);
    sprite->x = x;
    sprite->y = y + sprite->centerToCornerVecY;
    SetObjectSubpriorityByElevation(CROWD_ELEVATION, sprite, 1);
}

static bool32 IsSharedPalette(u16 tag)
{
    return tag == OBJ_EVENT_PAL_TAG_NPC_1 || tag == OBJ_EVENT_PAL_TAG_NPC_2
        || tag == OBJ_EVENT_PAL_TAG_NPC_3 || tag == OBJ_EVENT_PAL_TAG_NPC_4;
}

// test 103: the war's mob is four teams of grunts, but the GBA has 16 sprite palettes and by the busiest scenes the
// real characters hold nearly all of them. A grunt whose team colours can't be loaded is drawn as a grunt of a team
// that is already on screen instead (so the mob never has holes in it), and the stand-ins for named characters
// (admins, heroes, MEOWTH...) may push a grunt team's colours out to make room for themselves.
static const u16 sGruntGfx[][2] =
{
    {OBJ_EVENT_GFX_ROCKET_M, OBJ_EVENT_GFX_ROCKET_F},
    {OBJ_EVENT_GFX_MAGMA_MEMBER_M, OBJ_EVENT_GFX_MAGMA_MEMBER_F},
    {OBJ_EVENT_GFX_AQUA_MEMBER_M, OBJ_EVENT_GFX_AQUA_MEMBER_F},
    {OBJ_EVENT_GFX_SINNOH_GALAXY_GRUNT_M, OBJ_EVENT_GFX_SINNOH_GALAXY_GRUNT_M},
};

static bool32 IsGrunt(u16 gfx)
{
    u32 t;
    for (t = 0; t < ARRAY_COUNT(sGruntGfx); t++)
    {
        if (gfx == sGruntGfx[t][0] || gfx == sGruntGfx[t][1])
            return TRUE;
    }
    return FALSE;
}

static bool32 IsGruntPalette(u16 tag)
{
    u32 t;
    for (t = 0; t < ARRAY_COUNT(sGruntGfx); t++)
    {
        if (GetObjectEventGraphicsInfo(sGruntGfx[t][0])->paletteTag == tag)
            return TRUE;
    }
    return FALSE;
}

// A grunt of a team whose colours are already loaded, picked by the member's number so neighbours alternate.
static u16 SubstituteGrunt(u32 i)
{
    u32 t, n = 0, teams[ARRAY_COUNT(sGruntGfx)];

    for (t = 0; t < ARRAY_COUNT(sGruntGfx); t++)
    {
        if (IndexOfSpritePaletteTag(GetObjectEventGraphicsInfo(sGruntGfx[t][0])->paletteTag) != 0xFF)
            teams[n++] = t;
    }
    if (n == 0)
        return 0xFFFF;
    return sGruntGfx[teams[i % n]][(i / n) & 1];
}

static u32 AoLCrowd_FreePaletteSlots(void)
{
    u32 i, n = 0;
    for (i = 0; i < 16; i++)
    {
        if (GetSpritePaletteTagByPaletteNum(i) == TAG_NONE)
            n++;
    }
    return n;
}

// Frees character palettes that no sprite on screen is using any more (left behind by characters
// who have gone out of view). Only touches the object event palette range.
static void FreeUnusedCharacterPalettes(void)
{
    u32 i, used = 0;

    for (i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse)
            used |= 1 << gSprites[i].oam.paletteNum;
    }
    for (i = 0; i < 16; i++)
    {
        u16 tag;

        if (used & (1 << i))
            continue;
        tag = GetSpritePaletteTagByPaletteNum(i);
        // test 105: SN_EMOTE too, and the shared NPC ones (they were never given back, so once loaded they held a slot for
        // the rest of the war even with nobody using them)
        if (tag < 0x1100 || tag > OBJ_EVENT_PAL_TAG_SN_EMOTE)
            continue;
        FreeSpritePaletteByTag(tag);
    }
}

static void DestroyMember(u32 i)
{
    u32 j;
    struct Sprite *sprite = &gSprites[sCrowdSprite[i] - 1];
    u32 palNum = sprite->oam.paletteNum;
    u16 tag = GetSpritePaletteTagByPaletteNum(palNum);

    sCrowdSprite[i] = 0;
    DestroySprite(sprite);
    if (tag == TAG_NONE)
        return;
    for (j = 0; j < MAX_SPRITES; j++)
    {
        if (gSprites[j].inUse && gSprites[j].oam.paletteNum == palNum)
            return;
    }
    FreeSpritePaletteByTag(tag);
}

static bool32 MemberIsLive(u32 i)
{
    struct Sprite *sprite;

    if (sCrowdSprite[i] == 0)
        return FALSE;
    sprite = &gSprites[sCrowdSprite[i] - 1];
    if (sprite->inUse && sprite->callback == SpriteCB_Crowd && sprite->sMember == (s16)i)
        return TRUE;
    sCrowdSprite[i] = 0; // sprites were reset behind our back (menu, battle, warp)
    return FALSE;
}

// Takes one grunt team's colours off the screen (its grunts come straight back as another team). Only a palette that
// nothing but the crowd is using. Returns TRUE if a slot was freed.
static bool32 EvictGruntPalette(void)
{
    u32 i, j, nonCrowd = 0;

    for (j = 0; j < MAX_SPRITES; j++)
    {
        if (gSprites[j].inUse && gSprites[j].callback != SpriteCB_Crowd)
            nonCrowd |= 1 << gSprites[j].oam.paletteNum;
    }
    for (i = 0; i < 16; i++)
    {
        u16 tag;

        if (nonCrowd & (1 << i))
            continue;
        tag = GetSpritePaletteTagByPaletteNum(i);
        if (tag == TAG_NONE || IsSharedPalette(tag) || !IsGruntPalette(tag))
            continue;
        for (j = 0; j < MAX_CROWD; j++)
        {
            if (MemberIsLive(j) && gSprites[sCrowdSprite[j] - 1].oam.paletteNum == i)
            {
                DestroySprite(&gSprites[sCrowdSprite[j] - 1]);
                sCrowdSprite[j] = 0;
            }
        }
        FreeSpritePaletteByTag(tag);
        return TRUE;
    }
    return FALSE;
}

// (design note) The war's fighting POKEMON (crowd members drawn with
// their own colours: OBJ_EVENT_PAL_TAG_DYNAMIC, tags 0x4000 and up) used to win a palette over an admin, who then
// blinked out. Takes one fighting Pokemon's colours (and it) off the screen instead, if only the crowd uses them.
static bool32 EvictMonPalette(void)
{
    u32 i, j, nonCrowd = 0;

    for (j = 0; j < MAX_SPRITES; j++)
    {
        if (gSprites[j].inUse && gSprites[j].callback != SpriteCB_Crowd)
            nonCrowd |= 1 << gSprites[j].oam.paletteNum;
    }
    for (i = 0; i < 16; i++)
    {
        u16 tag;

        if (nonCrowd & (1 << i))
            continue;
        tag = GetSpritePaletteTagByPaletteNum(i);
        if (tag == TAG_NONE || tag < 0x4000)
            continue;
        for (j = 0; j < MAX_CROWD; j++)
        {
            if (MemberIsLive(j) && gSprites[sCrowdSprite[j] - 1].oam.paletteNum == i)
            {
                DestroySprite(&gSprites[sCrowdSprite[j] - 1]);
                sCrowdSprite[j] = 0;
            }
        }
        FreeSpritePaletteByTag(tag);
        return TRUE;
    }
    return FALSE;
}

static void SpawnMember(u32 i, const struct CrowdMember *m, u32 reserve)
{
    u16 gfx = m->gfx;
    const struct ObjectEventGraphicsInfo *info = GetObjectEventGraphicsInfo(gfx);
    struct Sprite *sprite;
    u32 spriteId;

    if (info->paletteTag != TAG_NONE && IndexOfSpritePaletteTag(info->paletteTag) == 0xFF
     && AoLCrowd_FreePaletteSlots() <= reserve)
    {
        if (!(sFrameTried & FRAME_FREED_UNUSED))
        {
            sFrameTried |= FRAME_FREED_UNUSED;
            FreeUnusedCharacterPalettes();
        }
        if (AoLCrowd_FreePaletteSlots() <= reserve)
        {
            if (IsGrunt(gfx))
            {
                gfx = SubstituteGrunt(i);
                if (gfx == 0xFFFF)
                    gfx = m->gfx;
                info = GetObjectEventGraphicsInfo(gfx);
            }
            else if (sGiveWayTimer == 0)
            {
                // a named character's stand-in may take the last free slot (a real character or an effect that
                // needs it later pushes the crowd aside: AoLCrowd_TryFreePaletteSlot), and a grunt team can make way
                while (AoLCrowd_FreePaletteSlots() == 0 && !(sFrameTried & FRAME_EVICT_FAILED))
                {
                    if (!EvictGruntPalette() && (info->paletteTag == OBJ_EVENT_PAL_TAG_DYNAMIC || !EvictMonPalette()))
                        sFrameTried |= FRAME_EVICT_FAILED;
                }
            }
            if (IndexOfSpritePaletteTag(info->paletteTag) == 0xFF
             && AoLCrowd_FreePaletteSlots() <= ((IsGrunt(gfx) || sGiveWayTimer != 0) ? reserve : 0))
                return;
        }
    }
    // Running out of sprite slots is fatal in this engine, so always leave some for the real characters.
    if (sFreeSprites <= SPRITE_RESERVE)
        return;
    // (10 Dec) and a sheet the crowd would have to load only when there's room for it with plenty to spare: the
    // legendaries at the top of the plaza need up to 144 tiles each as they come into view
    if (info->compressed || info->tileTag != TAG_NONE)
    {
        u16 tag = info->tileTag != TAG_NONE ? info->tileTag : (u16)(COMP_OW_TILE_TAG_BASE + gfx);
        if (GetSpriteTileStartByTag(tag) == 0xFFFF && !CanAllocSpriteTiles(128 + CROWD_TILE_RESERVE))
            return;
    }
    sSpawning = TRUE;
    spriteId = CreateObjectGraphicsSprite(gfx, SpriteCB_Crowd, 0, -64, 0);
    sSpawning = FALSE;
    if (spriteId == MAX_SPRITES)
        return;
    sprite = &gSprites[spriteId];
    sprite->subspriteTables = NULL;
    sprite->subspriteMode = SUBSPRITES_OFF;
    sprite->centerToCornerVecX = -(info->width >> 1);
    sprite->centerToCornerVecY = -(info->height >> 1);
    sprite->coordOffsetEnabled = TRUE;
    sprite->oam.priority = 2;
    sprite->sMapX = m->x;
    sprite->sMapY = m->y;
    sprite->sMember = i;
    if (!info->inanimate)
        StartSpriteAnim(sprite, GetFaceDirectionAnimNum(m->dir));
    SpriteCB_Crowd(sprite);
    sCrowdSprite[i] = spriteId + 1;
    sFreeSprites--;
}

void AoLCrowd_Clear(void)
{
    u32 i;

    for (i = 0; i < MAX_CROWD; i++)
    {
        if (MemberIsLive(i))
            DestroyMember(i);
    }
    sCrowdId = 0;
    sCrowdHeld = FALSE;
}

// test 105: Lider's SN_EMOTE palette is held on every map by the warp arrow sprite (invisible except next to a warp).
// In the war every slot counts, so while a war
// crowd is up the arrow borrows the player's palette instead and SN_EMOTE is given back; emote bubbles still load it
// when they need it (freed again once they're gone). The weather's palette (PALTAG_WEATHER) stays: the characters'
// shadows are drawn with it, and without it they came out in whatever colours took its slot.
static void ReleaseFixedPalettes(void)
{
    u32 i, used = 0;
    u8 emote = IndexOfSpritePaletteTag(OBJ_EVENT_PAL_TAG_SN_EMOTE);
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];

    if (emote == 0xFF)
        return;
    if (player->warpArrowSpriteId < MAX_SPRITES && gSprites[player->warpArrowSpriteId].inUse
     && gSprites[player->warpArrowSpriteId].oam.paletteNum == emote && player->spriteId < MAX_SPRITES)
        gSprites[player->warpArrowSpriteId].oam.paletteNum = gSprites[player->spriteId].oam.paletteNum;
    for (i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse)
            used |= 1 << gSprites[i].oam.paletteNum;
    }
    if (!(used & (1 << emote)))
        FreeSpritePaletteByTag(OBJ_EVENT_PAL_TAG_SN_EMOTE);
}

static void RefreshMembers(const struct CrowdDef *def, u32 round);

// Called every overworld frame.
void AoLCrowd_Update(void)
{
    const struct CrowdDef *def;
    u32 i, round;

    // the tight object view: once the camera has stopped, drop whoever was still sliding off the edge
    if (AoL_TightViewActive())
    {
        bool32 moving = (gFieldCamera.movementSpeedX != 0 || gFieldCamera.movementSpeedY != 0);
        if (sTightWasMoving && !moving)
            RemoveObjectEventsOutsideView();
        sTightWasMoving = moving;
    }
    if (sCrowdId == 0)
    {
        u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;

        for (i = 0; i < ARRAY_COUNT(sCrowds); i++)
        {
            if (sCrowds[i].tournamentRoom && sCrowds[i].map == map && VarGet(VAR_AOL_WT_ROOM) != 0)
                sCrowdId = i + 1;
        }
        if (sCrowdId == 0)
            return;
    }
    def = &sCrowds[sCrowdId - 1];
    if (def->map != ((gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum))
    {
        AoLCrowd_Clear();
        return;
    }
    round = VarGet(def->var ? def->var : VAR_AOL_WT);
    if (def->map == MAP_SPEAR_PILLAR)
        ReleaseFixedPalettes();
    // test 103: a crowd sprite the table no longer points at is a leftover; it would stand there for good (a MAGMA
    // grunt was left in the middle of the plaza after the line broke). Take it away.
    for (i = 0; i < MAX_SPRITES; i++)
    {
        struct Sprite *s = &gSprites[i];
        if (s->inUse && s->callback == SpriteCB_Crowd
         && (s->sMember < 0 || s->sMember >= MAX_CROWD || sCrowdSprite[s->sMember] != i + 1))
            DestroySprite(s);
    }
    sFrameTried = 0;
    if (sGiveWayTimer != 0)
        sGiveWayTimer--;
    // with the camera still, the members are checked every other frame only (the busiest war scenes were slowing
    // down); a change of round or flag shows a frame later at worst
    if (!(sLastCamX == gSaveBlock1Ptr->pos.x && sLastCamY == gSaveBlock1Ptr->pos.y && (++sTick & 1)))
    {
        sLastCamX = gSaveBlock1Ptr->pos.x;
        sLastCamY = gSaveBlock1Ptr->pos.y;
        RefreshMembers(def, round);
    }
    // test 107: the war all round you (fights, explosions, shakes, the legendaries), every frame
    if (def->map == MAP_SPEAR_PILLAR)
        AoLFx_WarAmbientFrame();
}

// test 105: members are on the screen exactly while their sprites would show (they used to be kept 8 columns and 6 rows
// out, a row and a half more than the screen shows, which held palettes for people nobody could see)
static void RefreshMembers(const struct CrowdDef *def, u32 round)
{
    u32 i;

    for (i = 0, sFreeSprites = 0; i < MAX_SPRITES; i++)
    {
        if (!gSprites[i].inUse)
            sFreeSprites++;
    }
    for (i = 0; i < def->count && i < MAX_CROWD; i++)
    {
        bool32 live = MemberIsLive(i);
        const struct ObjectEventGraphicsInfo *info = GetObjectEventGraphicsInfo(def->members[i].gfx);

        if (AoL_SpriteOnTileInView(def->members[i].x, def->members[i].y, info->width, info->height)
         && round >= def->members[i].fromRound
         && (def->members[i].untilRound == 0 || round < def->members[i].untilRound)
         && (def->members[i].whileSet == 0 || FlagGet(def->members[i].whileSet))
         && (def->members[i].whileClear == 0 || !FlagGet(def->members[i].whileClear)))
        {
            if (!live && !sCrowdHeld)
                SpawnMember(i, &def->members[i], def->paletteReserve);
        }
        else if (live)
        {
            DestroyMember(i);
        }
    }
}


// ---- test 107: for the war going on all round you (src/aol_fx.c, AoLFx_WarAmbientFrame) ----

// a pixel of the map (no MAP_OFFSET) inside the screen, at least `margin` px in from every edge
bool32 AoL_MapPixelInView(s32 x, s32 y, s32 margin)
{
    s32 l, r, t, b;

    GetViewRect(&l, &r, &t, &b);
    return x >= l + margin && x <= r - margin && y >= t + margin && y <= b - margin;
}

// the screen in map pixels (no MAP_OFFSET)
void AoL_GetViewRect(s32 *l, s32 *r, s32 *t, s32 *b)
{
    GetViewRect(l, r, t, b);
}

// the sprite of a crowd member drawn on map tile (x, y) right now, or MAX_SPRITES
u8 AoLCrowd_SpriteAt(s32 x, s32 y)
{
    const struct CrowdDef *def;
    u32 i;

    if (sCrowdId == 0)
        return MAX_SPRITES;
    def = &sCrowds[sCrowdId - 1];
    for (i = 0; i < def->count && i < MAX_CROWD; i++)
    {
        if (def->members[i].x == x && def->members[i].y == y && MemberIsLive(i))
            return sCrowdSprite[i] - 1;
    }
    return MAX_SPRITES;
}

// is this still the crowd sprite for tile (x, y)? (the crowd drops and remakes sprites as the camera moves)
bool32 AoLCrowd_IsSpriteAt(u8 spriteId, s32 x, s32 y)
{
    struct Sprite *sprite;

    if (spriteId >= MAX_SPRITES)
        return FALSE;
    sprite = &gSprites[spriteId];
    return sprite->inUse && sprite->callback == SpriteCB_Crowd && sprite->sMapX == x && sprite->sMapY == y;
}

// is the war's crowd up on this map?
bool32 AoLCrowd_WarActive(void)
{
    return sCrowdId != 0 && sCrowds[sCrowdId - 1].map == MAP_SPEAR_PILLAR
        && ((gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum) == MAP_SPEAR_PILLAR;
}

void AoL_CrowdHold(void)
{
    sCrowdHeld = (gSpecialVar_0x8004 != 0);
}

// test 105: called from CameraUpdate the moment the camera starts onto a new tile (the frame's update has already run
// by then), so a row or column coming into view has its people in it from its first pixel.
void AoLCrowd_OnCameraStep(void)
{
    const struct CrowdDef *def;

    if (sCrowdId == 0)
        return;
    def = &sCrowds[sCrowdId - 1];
    if (def->map != ((gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum))
        return;
    sLastCamX = gSaveBlock1Ptr->pos.x;
    sLastCamY = gSaveBlock1Ptr->pos.y;
    RefreshMembers(def, VarGet(def->var ? def->var : VAR_AOL_WT));
}

// Called by AllocSpriteTiles when there's no room (10 Dec): takes crowd members drawn from a shared sheet (the war's
// fighting Pokemon, grunt teams) off the screen, biggest users first, and frees their sheets, until tileCount tiles
// fit. They come back once there's room. Returns TRUE if anything was freed.
bool32 AoLCrowd_TryFreeTiles(u16 tileCount)
{
    u32 i, j;
    bool32 freed = FALSE;

    if (sSpawning || sCrowdId == 0)
        return FALSE;
    for (i = 0; i < MAX_CROWD && !CanAllocSpriteTiles(tileCount); i++)
    {
        u16 start;
        if (!MemberIsLive(i))
            continue;
        if (!gSprites[sCrowdSprite[i] - 1].usingSheet)
            continue;
        start = gSprites[sCrowdSprite[i] - 1].sheetTileStart;
        // every crowd member on this sheet goes, then the sheet if nothing else uses it
        for (j = 0; j < MAX_CROWD; j++)
        {
            if (MemberIsLive(j) && gSprites[sCrowdSprite[j] - 1].usingSheet
             && gSprites[sCrowdSprite[j] - 1].sheetTileStart == start)
                DestroyMember(j);
        }
        FieldEffectFreeTilesIfUnused(start);
        freed = TRUE;
    }
    // then anyone in the crowd: their small tile blocks are what split the free space up, and a legendary needs one
    // unbroken run of up to 144 tiles
    for (i = 0; i < MAX_CROWD && !CanAllocSpriteTiles(tileCount); i++)
    {
        if (!MemberIsLive(i))
            continue;
        DestroyMember(i);
        freed = TRUE;
    }
    if (freed)
        sGiveWayTimer = GIVE_WAY_FRAMES;
    return freed;
}

// Called by LoadSpritePalette when every slot is taken (test 103). First drops character palettes nobody is
// drawing with any more; failing that, takes the crowd members of one colour off the screen (they come back
// once there's room) and gives their palette up. Returns the freed slot, or 0xFF.
u32 AoLCrowd_TryFreePaletteSlot(void)
{
    u32 i, j, best = MAX_CROWD, bestCount = 0xFF;
    u16 tag;

    if (sSpawning)
        return 0xFF;
    FreeUnusedCharacterPalettes();
    i = IndexOfSpritePaletteTag(TAG_NONE);
    if (i != 0xFF || sCrowdId == 0)
        return i;
    sGiveWayTimer = GIVE_WAY_FRAMES;
    // a grunt team first: its grunts come straight back in another team's colours
    if (EvictGruntPalette())
        return IndexOfSpritePaletteTag(TAG_NONE);
    // then a fighting POKEMON's (10 Dec: never an admin while there's one of those to go)
    if (EvictMonPalette())
        return IndexOfSpritePaletteTag(TAG_NONE);
    // the colour with the fewest crowd members on screen, as long as nothing but the crowd uses it
    for (i = 0; i < MAX_CROWD; i++)
    {
        u32 palNum, count = 0;
        bool32 crowdOnly = TRUE;

        if (!MemberIsLive(i))
            continue;
        palNum = gSprites[sCrowdSprite[i] - 1].oam.paletteNum;
        tag = GetSpritePaletteTagByPaletteNum(palNum);
        if (tag == TAG_NONE || IsSharedPalette(tag))
            continue;
        for (j = 0; j < MAX_SPRITES; j++)
        {
            if (!gSprites[j].inUse || gSprites[j].oam.paletteNum != palNum)
                continue;
            if (gSprites[j].callback != SpriteCB_Crowd)
                crowdOnly = FALSE;
            else
                count++;
        }
        if (crowdOnly && count < bestCount)
        {
            best = i;
            bestCount = count;
        }
    }
    if (best == MAX_CROWD)
        return 0xFF;
    j = gSprites[sCrowdSprite[best] - 1].oam.paletteNum;
    tag = GetSpritePaletteTagByPaletteNum(j);
    for (i = 0; i < MAX_CROWD; i++)
    {
        if (MemberIsLive(i) && gSprites[sCrowdSprite[i] - 1].oam.paletteNum == j)
        {
            DestroySprite(&gSprites[sCrowdSprite[i] - 1]);
            sCrowdSprite[i] = 0;
        }
    }
    FreeSpritePaletteByTag(tag);
    return IndexOfSpritePaletteTag(TAG_NONE);
}

// special AoL_CrowdStart: VAR_0x8004 = crowd number (1-based).
void AoL_CrowdStart(void)
{
    AoLCrowd_Clear();
    if (gSpecialVar_0x8004 >= 1 && gSpecialVar_0x8004 <= ARRAY_COUNT(sCrowds))
        sCrowdId = gSpecialVar_0x8004;
}

// test 106: special AoL_CrowdEnsure: as AoL_CrowdStart, but leaves a crowd that's already up alone. SpearPillar's
// ON_RESUME runs it: the war's crowd was only started from ON_TRANSITION, which doesn't run when you Continue a save,
// so playing the war from a save (the delivered war saves, or one made between battles) had an empty plaza.
void AoL_CrowdEnsure(void)
{
    if (sCrowdId == 0 && gSpecialVar_0x8004 >= 1 && gSpecialVar_0x8004 <= ARRAY_COUNT(sCrowds))
        sCrowdId = gSpecialVar_0x8004;
}

void AoL_CrowdStop(void)
{
    AoLCrowd_Clear();
}

// specialvar VAR_RESULT, AoL_CrowdActive
u16 AoL_CrowdActive(void)
{
    return sCrowdId != 0;
}
