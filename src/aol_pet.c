// Age of Legends test 123 ( (design note)
// the overworld and always be at his side from this point onwards").
// Viridian Gym, the Mansion and Mt. Pyre have their own PERSIAN object. The war on SPEAR PILLAR and GIOVANNI's
// GYARADOS on the open sea move him through hundreds of scripted steps, so here PERSIAN is a plain sprite tied to
// GIOVANNI's object instead: every frame it takes his position (and his float offsets), copies his facing and walk
// animation, and hides or goes away with him. It takes no object slot and never blocks anyone's path.
#include "global.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "main.h"
#include "sprite.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/maps.h"

void AoL_PetUpdate(struct ObjectEvent *obj, struct Sprite *ownerSprite);

#define PET_GFX OBJ_EVENT_GFX_SPECIES(PERSIAN)

#define sAge    data[0]   // frames since GIOVANNI's object last updated it
#define sOwnerX data[1]
#define sOwnerY data[2]

static EWRAM_DATA u8 sPetSpriteId = 0;   // IsPetSprite() checks the callback, so 0 is safe

static void SpriteCB_AoLPet(struct Sprite *sprite);

static bool32 IsPetMap(void)
{
    s8 group = gSaveBlock1Ptr->location.mapGroup, num = gSaveBlock1Ptr->location.mapNum;
    return (group == MAP_GROUP(MAP_SPEAR_PILLAR) && num == MAP_NUM(MAP_SPEAR_PILLAR))
        || (group == MAP_GROUP(MAP_AOL_OPEN_SEA) && num == MAP_NUM(MAP_AOL_OPEN_SEA));
}

// where PERSIAN stands, in pixels from GIOVANNI's position (y + is down the screen)
// the top of the GYARADOS's back where PERSIAN sits, for each of its six swimming frames (from the sprite)
static const s8 sGyaradosBackY[6] = { -18, -11, -9, -14, -20, -22 };

static void GetPetOffset(struct ObjectEvent *obj, struct Sprite *ownerSprite, s16 *dx, s16 *dy)
{
    if (obj->graphicsId == OBJ_EVENT_GFX_AOL_GYARADOS_GIOVANNI)
    {
        // riding on the GYARADOS's back just behind GIOVANNI, rising and falling with its body
        *dx = (obj->facingDirection == DIR_EAST) ? -26 : 26;
        *dy = sGyaradosBackY[ownerSprite->animCmdIndex < 6 ? ownerSprite->animCmdIndex : 0];
        return;
    }
    // (design note) Beside him on his right, the side
    // away from the armoured MEWTWO (who stands on his left in the war), a touch lower so it reads as at his side
    // rather than in his face.
    *dx = 14, *dy = 3;
}

static bool32 IsPetSprite(u8 spriteId)
{
    return spriteId < MAX_SPRITES && gSprites[spriteId].inUse && gSprites[spriteId].callback == SpriteCB_AoLPet;
}

static void DestroyPet(struct Sprite *sprite)
{
    u8 paletteNum = sprite->oam.paletteNum;
    DestroySprite(sprite);
    FieldEffectFreePaletteIfUnused(paletteNum);
    sPetSpriteId = MAX_SPRITES;
}

// GIOVANNI's update resets the age every frame; once he's gone (removed, left the map, a battle) it lets go
static void SpriteCB_AoLPet(struct Sprite *sprite)
{
    if (++sprite->sAge > 3)
        DestroyPet(sprite);
}

void AoL_PetUpdate(struct ObjectEvent *obj, struct Sprite *ownerSprite)
{
    struct Sprite *pet;
    s16 dx, dy;
    u8 anim;

    if (obj->graphicsId != OBJ_EVENT_GFX_GIOVANNI && obj->graphicsId != OBJ_EVENT_GFX_AOL_GYARADOS_GIOVANNI)
        return;
    if (!IsPetMap())
        return;

    if (!IsPetSprite(sPetSpriteId))
    {
        sPetSpriteId = CreateObjectGraphicsSprite(PET_GFX, SpriteCB_AoLPet, ownerSprite->x, ownerSprite->y, 0);
        if (sPetSpriteId == MAX_SPRITES)
            return;
        pet = &gSprites[sPetSpriteId];
        pet->coordOffsetEnabled = TRUE;
        pet->sOwnerX = ownerSprite->x;
        pet->sOwnerY = ownerSprite->y;
    }
    pet = &gSprites[sPetSpriteId];
    pet->sAge = 0;

    GetPetOffset(obj, ownerSprite, &dx, &dy);
    pet->x = ownerSprite->x + dx;
    pet->y = ownerSprite->y + dy;
    pet->x2 = ownerSprite->x2;
    pet->y2 = ownerSprite->y2;
    pet->invisible = ownerSprite->invisible;
    pet->oam.priority = ownerSprite->oam.priority;
    // in front of him when lower on the screen (and always on the GYARADOS, whose sprite would hide it)
    if (obj->graphicsId == OBJ_EVENT_GFX_AOL_GYARADOS_GIOVANNI)
        pet->subpriority = 0;   // over the GYARADOS's tail half too
    else if (dy > 0)
        pet->subpriority = ownerSprite->subpriority ? ownerSprite->subpriority - 1 : 0;
    else
        pet->subpriority = ownerSprite->subpriority + 1;

    // the same facing and walk as GIOVANNI (face/walk/run animations share their numbers with the PERSIAN sprite's)
    if (obj->graphicsId == OBJ_EVENT_GFX_GIOVANNI && ownerSprite->animNum <= ANIM_STD_GO_FAST_EAST)
        anim = ownerSprite->animNum;
    else if (ownerSprite->x != pet->sOwnerX || ownerSprite->y != pet->sOwnerY)
        anim = GetMoveDirectionAnimNum(obj->facingDirection);
    else
        anim = GetFaceDirectionAnimNum(obj->facingDirection);
    StartSpriteAnimIfDifferent(pet, anim);
    pet->animPaused = ownerSprite->animPaused && obj->graphicsId == OBJ_EVENT_GFX_GIOVANNI;
    pet->sOwnerX = ownerSprite->x;
    pet->sOwnerY = ownerSprite->y;
}
