// Age of Legends: ARCEUS is never thrown from a ball. Its back sprite has no lower legs to show in mid-air, so
// rather than fly down it appears out of thin air in a beam of light.
// The player's own ARCEUS is a friend, never caught, so it is never thrown from a ball. At the start of a battle the
// player steps aside without the throw (anim 0 while sliding off) and the Azure Flute's phrase from Pokemon Legends:
// Arceus sounds over the battle music (MUS_AOL_FLUTE_CALL, a 2.4 s sample: the first flute sound of that cue, the
// player's own phrase, not the answer that follows it in the game);
// as it fades a wide shaft of light opens over ARCEUS's place, motes of
// light drift down it, ARCEUS forms out of the light (from white to its own colours), cries, and the light narrows
// and fades. Called back, it
// dissolves into the light the same way (no flute). The war companions (Gold's Ho-Oh, Lucas's
// Regigigas, Red's Mew) keep the plain no-ball entrance in pokeball.c.
//
// The light is one 64x64 tile block (graphics/aol_fx/battle_beam.png) stacked from ARCEUS's feet to the top of the
// screen, drawn behind ARCEUS with additive blending (BLDALPHA eva over the background at 16), and stretched sideways
// with an affine matrix as it opens and closes. BLDCNT/BLDALPHA are saved and put back afterwards.
#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_controllers.h"
#include "battle_main.h"
#include "data.h"
#include "gpu_regs.h"
#include "m4a.h"
#include "main.h"
#include "palette.h"
#include "pokeball.h"
#include "random.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "test_runner.h"
#include "util.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"

#define TAG_AOL_BEAM 0xAE10

#define BEAM_SEGMENTS 3      // 64 px each: from the player's mon's feet to above the top of the screen
#define MOTES         8      // sparkles drifting down the light at once
#define T_CALL   113         // frames of the flute's phrase before the light opens (1.9 s, as its last note fades)
#define T_OPEN   16          // frames the light takes to widen and brighten
#define T_FORM   28          // frames ARCEUS takes to form out of the light (or dissolve into it)
#define T_HOLD   10          // frames the light stays after that (T_HOLD_CALL when the flute is still sounding)
#define T_HOLD_CALL 20
#define T_CLOSE  18          // frames the light takes to narrow and fade
#define EVA_MAX  12
#define WIDE     384         // the light's full width, 8.8 (1.5 x the 64 px tile)
#define NARROW   32          // its width as it opens and closes (an eighth)

static const u32 sBeamGfx[] = INCGFX_U32("graphics/aol_fx/battle_beam.png", ".4bpp");
static const u16 sBeamPal[] = INCGFX_U16("graphics/aol_fx/battle_beam.png", ".gbapal");
static const struct SpriteSheet sBeamSheet = {sBeamGfx, sizeof(sBeamGfx), TAG_AOL_BEAM};
static const struct SpritePalette sBeamPalette = {sBeamPal, TAG_AOL_BEAM};

static const struct OamData sBeamOam =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_DOUBLE,
    .objMode = ST_OAM_OBJ_BLEND,
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
    .priority = 2,
};

static const struct OamData sMoteOam =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = SPRITE_SHAPE(8x8),
    .size = SPRITE_SIZE(8x8),
    .priority = 2,
};

static const union AnimCmd sAnim_MoteStar[] = { ANIMCMD_FRAME(64, 6), ANIMCMD_FRAME(65, 6), ANIMCMD_JUMP(0) };
static const union AnimCmd sAnim_MoteDot[]  = { ANIMCMD_FRAME(65, 8), ANIMCMD_FRAME(64, 4), ANIMCMD_JUMP(0) };
static const union AnimCmd *const sAnims_Mote[] = { sAnim_MoteStar, sAnim_MoteDot };

static const struct SpriteTemplate sBeamTemplate =
{
    .tileTag = TAG_AOL_BEAM,
    .paletteTag = TAG_AOL_BEAM,
    .oam = &sBeamOam,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static void SpriteCB_Mote(struct Sprite *sprite);

static const struct SpriteTemplate sMoteTemplate =
{
    .tileTag = TAG_AOL_BEAM,
    .paletteTag = TAG_AOL_BEAM,
    .oam = &sMoteOam,
    .anims = sAnims_Mote,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Mote,
};

#define tBattler   data[0]
#define tBall      data[1]   // the (invisible) ball sprite that normally carries the send-out; -1 when called back
#define tTimer     data[2]
#define tState     data[3]
#define tMatrix    data[4]   // the OAM matrix the light's sprites share
#define tBeam      data[5]   // data[5..7]: the light's sprites, or MAX_SPRITES
#define tBldCnt    data[8]
#define tBldAlpha  data[9]
#define tUp        data[10]
#define tDelay     data[11]  // frames before the light opens (the player is still stepping aside)
#define tMotes     data[12]  // motes alive
#define tTop       data[13]  // screen row the light starts at (its top segment's top edge)
#define tBottom    data[14]  // screen row of ARCEUS's feet
#define tCall      data[15]  // frames of the flute's call still to wait before the light

// mote sprite data
#define sSpeed     data[0]   // 8.8 px a frame
#define sY         data[1]   // 8.8
#define sEnd       data[2]   // fades out past this row
#define sTask      data[3]

static void SetLight(s32 eva)
{
    // no TGT1 layer: only the light's own semi-transparent sprites blend, every other sprite stays solid
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BG_ALL | BLDCNT_TGT2_BD);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(eva, 16));
}

static void SetWidth(s16 *data, s32 width)
{
    if (tMatrix != 0xFF)
        SetOamMatrixRotationScaling(tMatrix, width, 256, 0);
}

static void SpriteCB_Mote(struct Sprite *sprite)
{
    sprite->sY += sprite->sSpeed;
    sprite->y = sprite->sY >> 8;
    if (sprite->y >= sprite->sEnd)
    {
        gTasks[sprite->sTask].tMotes--;
        DestroySprite(sprite);
    }
}

static void SpawnMote(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct Sprite *mon = &gSprites[gBattlerSpriteIds[tBattler]];
    s32 y = tTop + Random() % 24;
    u8 id;

    if (tMotes >= MOTES)
        return;
    id = CreateSprite(&sMoteTemplate, mon->x - 22 + Random() % 45, y, mon->subpriority + 1);
    if (id == MAX_SPRITES)
        return;
    gSprites[id].oam.priority = mon->oam.priority;
    gSprites[id].sSpeed = 192 + Random() % 192;
    gSprites[id].sY = y << 8;
    gSprites[id].sEnd = tBottom - 4;
    gSprites[id].sTask = taskId;
    StartSpriteAnim(&gSprites[id], Random() % 2);
    tMotes++;
}

static void OpenLight(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct Sprite *mon = &gSprites[gBattlerSpriteIds[tBattler]];
    s32 i;

    tBottom = mon->y + 30;   // down to its feet
    tBldCnt = GetGpuReg(REG_OFFSET_BLDCNT);
    tBldAlpha = GetGpuReg(REG_OFFSET_BLDALPHA);
    LoadSpriteSheet(&sBeamSheet);
    LoadSpritePalette(&sBeamPalette);
    tMatrix = 0xFF;
    for (i = 0; i < BEAM_SEGMENTS; i++)
    {
        s32 y = tBottom - 32 - 64 * i;
        u8 id = MAX_SPRITES;
        if (y > -32)   // nothing above the top edge
        {
            id = CreateSprite(&sBeamTemplate, mon->x, y, mon->subpriority + 1);
            if (id != MAX_SPRITES)
            {
                gSprites[id].oam.priority = mon->oam.priority;
                // the segments share the first one's matrix (CreateSprite gave each its own)
                if (tMatrix == 0xFF)
                {
                    tMatrix = gSprites[id].oam.matrixNum;
                }
                else
                {
                    FreeOamMatrix(gSprites[id].oam.matrixNum);
                    gSprites[id].oam.matrixNum = tMatrix;
                }
                tTop = y - 32;
            }
        }
        (&tBeam)[i] = id;
    }
    if (tTop < 0)
        tTop = 0;
    if (tMatrix != 0xFF)
        SetWidth(data, NARROW);
    SetLight(0);
    if (tUp)
        PlaySE(SE_M_SOLAR_BEAM);   // the flute is the sound on the way in (both use the SE2 player)
}

static void CloseLight(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 i;

    for (i = 0; i < BEAM_SEGMENTS; i++)
        if ((&tBeam)[i] != MAX_SPRITES)
            DestroySprite(&gSprites[(&tBeam)[i]]);
    for (i = 0; i < MAX_SPRITES; i++)
        if (gSprites[i].inUse && gSprites[i].callback == SpriteCB_Mote && gSprites[i].sTask == taskId)
            DestroySprite(&gSprites[i]);
    if (tMatrix != 0xFF)
        FreeOamMatrix(tMatrix);
    FreeSpriteTilesByTag(TAG_AOL_BEAM);
    FreeSpritePaletteByTag(TAG_AOL_BEAM);
}

// ARCEUS's colours blended toward white: 16 = all white, 0 = itself
static void WhitenMon(struct Sprite *mon, s32 coeff)
{
    BlendPalette(OBJ_PLTT_ID(mon->oam.paletteNum), 16, coeff, RGB_WHITE);
}

static void Task_ArceusLight(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct Sprite *mon = &gSprites[gBattlerSpriteIds[tBattler]];
    s32 t = tTimer;

    switch (tState)
    {
    case 0: // the player steps aside, the flute calls, then the light opens: widens and brightens
        if (tDelay > 0)
        {
            tDelay--;
            break;
        }
        if (tCall > 0)
        {
            if (tCall == T_CALL)
            {
                m4aSongNumStart(MUS_AOL_FLUTE_CALL);
                m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, 48);
            }
            tCall--;
            break;
        }
        if (t == 0)
            OpenLight(taskId);
        SetLight(t < 8 ? EVA_MAX * t / 8 : EVA_MAX);
        SetWidth(data, NARROW + (WIDE - NARROW) * (T_OPEN * T_OPEN - (T_OPEN - t) * (T_OPEN - t)) / (T_OPEN * T_OPEN));
        if (t % 2 == 0)
            SpawnMote(taskId);
        if (++tTimer > T_OPEN)
        {
            tTimer = 0;
            tState++;
        }
        break;
    case 1: // ARCEUS forms out of the light (or dissolves into it)
        if (!tUp)
        {
            if (t == 0)
            {
                StartSpriteAffineAnim(mon, BATTLER_AFFINE_NORMAL);
                WhitenMon(mon, 16);
                mon->invisible = FALSE;
            }
            else
            {
                WhitenMon(mon, 16 * (T_FORM - t) / T_FORM);
            }
            if (t == T_FORM)
            {
                mon->callback = SpriteCB_PlayerMonFromBall;
                AoL_StartReleaseCry(tBattler);
            }
        }
        else
        {
            WhitenMon(mon, 16 * t / T_FORM);
            if (t == T_FORM)
            {
                mon->invisible = TRUE;
                WhitenMon(mon, 0);
            }
        }
        if (t % 3 == 0)
            SpawnMote(taskId);
        if (++tTimer > T_FORM)
        {
            tTimer = 0;
            tState++;
        }
        break;
    case 2: // the light holds a moment (longer while the flute's last note rings)
        if (t % 3 == 0)
            SpawnMote(taskId);
        if (++tTimer > (tUp ? T_HOLD : T_HOLD_CALL))
        {
            tTimer = 0;
            tState++;
        }
        break;
    case 3: // the light narrows and fades
        SetLight(EVA_MAX * (T_CLOSE - t) / T_CLOSE);
        SetWidth(data, NARROW + (WIDE - NARROW) * (T_CLOSE - t) * (T_CLOSE - t) / (T_CLOSE * T_CLOSE));
        if (++tTimer > T_CLOSE)
        {
            CloseLight(taskId);
            tState++;
        }
        break;
    case 4: // a frame later (tasks run after this frame's OAM was built, so the sprites must be gone before the blend
            // registers go back, or the light shows solid for one frame)
        SetGpuReg(REG_OFFSET_BLDCNT, tBldCnt);
        SetGpuReg(REG_OFFSET_BLDALPHA, tBldAlpha);
        if (!tUp)
        {
            m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, 256);
            AoL_FinishBallSendOut(tBall, tBattler);
        }
        else
            gBattleSpritesDataPtr->healthBoxesData[tBattler].specialAnimActive = FALSE;
        DestroyTask(taskId);
        break;
    }
}

static u8 StartArceusLight(enum BattlerId battler, bool32 up, s16 ballSpriteId)
{
    u8 taskId = CreateTask(Task_ArceusLight, 5);
    s16 *data = gTasks[taskId].data;

    tBattler = battler;
    tBall = ballSpriteId;
    tUp = up;
    tDelay = up ? 0 : 12;
    tCall = up ? 0 : T_CALL;
    tMotes = 0;
    (&tBeam)[0] = (&tBeam)[1] = (&tBeam)[2] = MAX_SPRITES;
    return taskId;
}

// The player's own ARCEUS: the friend from the Hall of Origin, under the player's control (not a partner's).
bool32 AoL_IsPlayersOwnArceus(enum BattlerId battler)
{
    return IsOnPlayerSide(battler) && gBattlerBattleController[battler] == BATTLE_CONTROLLER_PLAYER
        && GET_BASE_SPECIES_ID(GetMonData(GetBattlerMon(battler), MON_DATA_SPECIES)) == SPECIES_ARCEUS;
}

// Sent out (pokeball.c, in place of the ball's flight and opening). ballSpriteId is the send-out's invisible ball
// sprite; it is freed at the end as the normal animation would.
void AoL_ArceusDescend(u8 ballSpriteId, enum BattlerId battler)
{
    gSprites[gBattlerSpriteIds[battler]].invisible = TRUE;
    StartArceusLight(battler, FALSE, ballSpriteId);
}

// Called back (battle_controllers.c, in place of the return-to-ball animation).
void AoL_ArceusAscend(enum BattlerId battler)
{
    gBattleSpritesDataPtr->healthBoxesData[battler].specialAnimActive = TRUE;
    StartArceusLight(battler, TRUE, -1);
}
