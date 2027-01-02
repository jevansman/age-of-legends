// Age of Legends: the Badge Box (Start menu). The open case shows all four regions' badges, with a little trophy by each League
// that has been won. A opens a region: the team that won its League, the League's own badge and the time. The World Tournament's
// plaque only appears once it has been won, and its page has the three teams that did it.
// Backgrounds, League badges and shiny icon colours come from graphics/badge_box and src/data/aol_shiny_icons.h.
#include "global.h"
#include "badge_box.h"
#include "bg.h"
#include "decompress.h"
#include "dma3.h"
#include "event_data.h"
#include "four_regions.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "hall_of_fame.h"
#include "international_string_util.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "pokemon_storage_system.h"
#include "regions.h"
#include "save.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "trainer_pokemon_sprites.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

enum { PAGE_KANTO, PAGE_JOHTO, PAGE_HOENN, PAGE_SINNOH, PAGE_WORLD, PAGE_BOX };
#define LEAGUES_COUNT PAGE_WORLD

#define PHOTO_TOP 18        // the photo's first and last rows on the screen
#define PHOTO_BOTTOM 145
#define CELL 64             // every Pokemon has a place of its own this big, so none can hide another
#define FIRST_CELL_X 45
#define STAGE_HEIGHT 43     // one stage of the World Tournament

// BG1 and BG2 share a tile block with the end of the text window
#define TILE_BLANK 95
#define TILE_PLAYER 96
#define TILE_ICONS 192

#define PAL_BOX 0
#define PAL_PHOTO 1
#define PAL_ICONS 2         // six
#define PAL_PLAYER_TOP 8
#define PAL_PLAYER_BOTTOM 9
#define PAL_TEXT 15

#define EDGE_COLOR(i) (BG_PLTT_ID(PAL_BOX) + 11 + (i))
#define RGB_GOLD RGB(31, 25, 9)

#define OBJ_PAL_TEAM 8      // six; the League's badge has the first one

#define TAG_BADGES 0x5600   // eight
#define TAG_TROPHY 0x5610
#define TAG_MEDAL 0x5611
#define TAG_MEDAL_BACK 0x5612
#define TAG_ICONS 0x5620    // twelve

struct BadgeBox
{
    MainCallback callback;
    u8 page;
    u8 cursor;
    u8 badges[LEAGUES_COUNT];
    bool8 won[PAGE_BOX];
    u16 monPics[PARTY_SIZE];
    struct SpriteFrameImage icons[2 * PARTY_SIZE];
    u16 tilemaps[3][0x400];
};

static EWRAM_DATA struct BadgeBox *sBox = NULL;

static const u32 sTiles_Gfx[] = INCGFX_U32("graphics/badge_box/tiles.png", ".4bpp.smol");
static const u32 sBox_Tilemap[] = INCGFX_U32("graphics/badge_box/box.bin", ".smolTM");
static const u32 sBoxWorld_Tilemap[] = INCGFX_U32("graphics/badge_box/box_world.bin", ".smolTM");
static const u32 sPhoto_Tilemap[] = INCGFX_U32("graphics/badge_box/photo.bin", ".smolTM");
static const u32 sWorld_Tilemap[] = INCGFX_U32("graphics/badge_box/world.bin", ".smolTM");
static const u16 sBox_Pal[] = INCGFX_U16("graphics/badge_box/box.pal", ".gbapal");
static const u16 sPhoto_Pal[] = INCGFX_U16("graphics/badge_box/photo.pal", ".gbapal");

static const u32 sTrophy_Gfx[] = INCGFX_U32("graphics/badge_box/trophy.png", ".4bpp.smol");
static const u16 sTrophy_Pal[] = INCGFX_U16("graphics/badge_box/trophy.png", ".gbapal");

static const u32 sMedalKanto_Gfx[] = INCGFX_U32("graphics/badge_box/medal_kanto.png", ".4bpp.smol");
static const u32 sMedalJohto_Gfx[] = INCGFX_U32("graphics/badge_box/medal_johto.png", ".4bpp.smol");
static const u32 sMedalHoenn_Gfx[] = INCGFX_U32("graphics/badge_box/medal_hoenn.png", ".4bpp.smol");
static const u32 sMedalSinnoh_Gfx[] = INCGFX_U32("graphics/badge_box/medal_sinnoh.png", ".4bpp.smol");
static const u32 sMedalWorld_Gfx[] = INCGFX_U32("graphics/badge_box/medal_world.png", ".4bpp.smol");
static const u32 sMedalWorldBack_Gfx[] = INCGFX_U32("graphics/badge_box/medal_world_back.png", ".4bpp.smol");
static const u16 sMedalKanto_Pal[] = INCGFX_U16("graphics/badge_box/medal_kanto.png", ".gbapal");
static const u16 sMedalJohto_Pal[] = INCGFX_U16("graphics/badge_box/medal_johto.png", ".gbapal");
static const u16 sMedalHoenn_Pal[] = INCGFX_U16("graphics/badge_box/medal_hoenn.png", ".gbapal");
static const u16 sMedalSinnoh_Pal[] = INCGFX_U16("graphics/badge_box/medal_sinnoh.png", ".gbapal");
static const u16 sMedalWorld_Pal[] = INCGFX_U16("graphics/badge_box/medal_world.png", ".gbapal");
static const u16 sMedalWorldBack_Pal[] = INCGFX_U16("graphics/badge_box/medal_world_back.png", ".gbapal");
static const u32 *const sMedal_Gfx[] = {sMedalKanto_Gfx, sMedalJohto_Gfx, sMedalHoenn_Gfx, sMedalSinnoh_Gfx, sMedalWorld_Gfx};
static const u16 *const sMedal_Pal[] = {sMedalKanto_Pal, sMedalJohto_Pal, sMedalHoenn_Pal, sMedalSinnoh_Pal, sMedalWorld_Pal};

// The 32 badges, four to a sheet with a palette each: two sheets for a region
static const u32 sBadges0_Gfx[] = INCGFX_U32("graphics/trainer_card/aol/badges_0.png", ".4bpp.smol", "-mwidth 2 -mheight 2");
static const u32 sBadges1_Gfx[] = INCGFX_U32("graphics/trainer_card/aol/badges_1.png", ".4bpp.smol", "-mwidth 2 -mheight 2");
static const u32 sBadges2_Gfx[] = INCGFX_U32("graphics/trainer_card/aol/badges_2.png", ".4bpp.smol", "-mwidth 2 -mheight 2");
static const u32 sBadges3_Gfx[] = INCGFX_U32("graphics/trainer_card/aol/badges_3.png", ".4bpp.smol", "-mwidth 2 -mheight 2");
static const u32 sBadges4_Gfx[] = INCGFX_U32("graphics/trainer_card/aol/badges_4.png", ".4bpp.smol", "-mwidth 2 -mheight 2");
static const u32 sBadges5_Gfx[] = INCGFX_U32("graphics/trainer_card/aol/badges_5.png", ".4bpp.smol", "-mwidth 2 -mheight 2");
static const u32 sBadges6_Gfx[] = INCGFX_U32("graphics/trainer_card/aol/badges_6.png", ".4bpp.smol", "-mwidth 2 -mheight 2");
static const u32 sBadges7_Gfx[] = INCGFX_U32("graphics/trainer_card/aol/badges_7.png", ".4bpp.smol", "-mwidth 2 -mheight 2");
static const u16 sBadges0_Pal[] = INCGFX_U16("graphics/trainer_card/aol/badges_0.png", ".gbapal");
static const u16 sBadges1_Pal[] = INCGFX_U16("graphics/trainer_card/aol/badges_1.png", ".gbapal");
static const u16 sBadges2_Pal[] = INCGFX_U16("graphics/trainer_card/aol/badges_2.png", ".gbapal");
static const u16 sBadges3_Pal[] = INCGFX_U16("graphics/trainer_card/aol/badges_3.png", ".gbapal");
static const u16 sBadges4_Pal[] = INCGFX_U16("graphics/trainer_card/aol/badges_4.png", ".gbapal");
static const u16 sBadges5_Pal[] = INCGFX_U16("graphics/trainer_card/aol/badges_5.png", ".gbapal");
static const u16 sBadges6_Pal[] = INCGFX_U16("graphics/trainer_card/aol/badges_6.png", ".gbapal");
static const u16 sBadges7_Pal[] = INCGFX_U16("graphics/trainer_card/aol/badges_7.png", ".gbapal");
static const u32 *const sBadges_Gfx[] = {sBadges0_Gfx, sBadges1_Gfx, sBadges2_Gfx, sBadges3_Gfx, sBadges4_Gfx, sBadges5_Gfx, sBadges6_Gfx, sBadges7_Gfx};
static const u16 *const sBadges_Pal[] = {sBadges0_Pal, sBadges1_Pal, sBadges2_Pal, sBadges3_Pal, sBadges4_Pal, sBadges5_Pal, sBadges6_Pal, sBadges7_Pal};

// The Trainer ID's drawings of the players: 72x80, the last two tile rows with their own palette
static const u8 sBoyTop_Gfx[] = INCGFX_U8("graphics/trainer_card/aol/card_boy_top.png", ".4bpp");
static const u8 sBoyBottom_Gfx[] = INCGFX_U8("graphics/trainer_card/aol/card_boy_bot.png", ".4bpp");
static const u8 sGirlTop_Gfx[] = INCGFX_U8("graphics/trainer_card/aol/card_girl_top.png", ".4bpp");
static const u8 sGirlBottom_Gfx[] = INCGFX_U8("graphics/trainer_card/aol/card_girl_bot.png", ".4bpp");
static const u16 sBoyTop_Pal[] = INCGFX_U16("graphics/trainer_card/aol/card_boy_top.png", ".gbapal");
static const u16 sBoyBottom_Pal[] = INCGFX_U16("graphics/trainer_card/aol/card_boy_bot.png", ".gbapal");
static const u16 sGirlTop_Pal[] = INCGFX_U16("graphics/trainer_card/aol/card_girl_top.png", ".gbapal");
static const u16 sGirlBottom_Pal[] = INCGFX_U16("graphics/trainer_card/aol/card_girl_bot.png", ".gbapal");

static const u8 sRegions[LEAGUES_COUNT] = {REGION_KANTO, REGION_JOHTO, REGION_HOENN, REGION_SINNOH};
static const u16 sClearFlags[PAGE_BOX] = {FLAG_KANTO_GAME_CLEAR, FLAG_JOHTO_CHAMPION_DEFEATED, FLAG_HOENN_GAME_CLEAR, FLAG_SN_GAME_CLEAR, FLAG_AOL_WORLD_CHAMPION};

static const u8 sText_BadgeBox[] = _("Badge Box");
static const u8 sText_WorldChampion[] = _("World Champion");
static const u8 sText_WorldTournament[] = _("World Tournament");
static const u8 sText_NoPhotoYet[] = _("No team photo yet");
static const u8 sText_NoRecord[] = _("No record of this team");
static const u8 sText_Time[] = _("{STR_VAR_1}:{STR_VAR_2}:{STR_VAR_3}");
static const u8 *const sRegionNames[LEAGUES_COUNT] = {COMPOUND_STRING("Kanto"), COMPOUND_STRING("Johto"), COMPOUND_STRING("Hoenn"), COMPOUND_STRING("Sinnoh")};
static const u8 *const sLeagueNames[LEAGUES_COUNT] = {COMPOUND_STRING("Kanto League"), COMPOUND_STRING("Johto League"), COMPOUND_STRING("Hoenn League"), COMPOUND_STRING("Sinnoh League")};
static const u8 *const sChampions[LEAGUES_COUNT] = {COMPOUND_STRING("Beat Champion Blue"), COMPOUND_STRING("Beat Champion Lance"), COMPOUND_STRING("Beat Champion Wallace"), COMPOUND_STRING("Beat Champion Cynthia")};
static const u8 *const sStageRounds[] = {COMPOUND_STRING("Rounds 1-4"), COMPOUND_STRING("Rounds 5-8"), COMPOUND_STRING("Semi-final and Final")};
static const u8 *const sStageVenues[] = {COMPOUND_STRING("Battle Arena"), COMPOUND_STRING("Battle Palace"), COMPOUND_STRING("Battle Dome")};

enum { INK_NONE, INK_GOLD, INK_NIGHT, INK_SNOW, INK_DEEP, INK_PALE, INK_MIST, INK_BROWN, INK_AMBER };
static const u16 sText_Pal[16] =
{
    [INK_GOLD] = RGB_GOLD, [INK_NIGHT] = RGB(2, 2, 6), [INK_SNOW] = RGB(30, 30, 31), [INK_DEEP] = RGB(7, 7, 14),
    [INK_PALE] = RGB(20, 20, 27), [INK_MIST] = RGB(27, 27, 30), [INK_BROWN] = RGB(12, 8, 2), [INK_AMBER] = RGB(27, 20, 6),
};
// background, letters, shadow
static const u8 sInk_Gold[] = {INK_NONE, INK_GOLD, INK_NIGHT};
static const u8 sInk_Name[] = {INK_NONE, INK_SNOW, INK_DEEP};
static const u8 sInk_Pale[] = {INK_NONE, INK_PALE, INK_NIGHT};
static const u8 sInk_Mist[] = {INK_NONE, INK_MIST, INK_NIGHT};
static const u8 sInk_Caption[] = {INK_NONE, INK_DEEP, INK_MIST};
static const u8 sInk_Plaque[] = {INK_NONE, INK_BROWN, INK_AMBER};

static const struct BgTemplate sBgTemplates[] =
{
    {.bg = 0, .charBaseIndex = 0, .mapBaseIndex = 28, .priority = 0},   // text
    {.bg = 1, .charBaseIndex = 1, .mapBaseIndex = 29, .priority = 2},   // the last stage's small Pokemon
    {.bg = 2, .charBaseIndex = 1, .mapBaseIndex = 30, .priority = 1},   // the player, in front of every Pokemon
    {.bg = 3, .charBaseIndex = 2, .mapBaseIndex = 31, .priority = 3},   // the case, the photo
};

static const struct WindowTemplate sWindowTemplates[] =
{
    {.bg = 0, .tilemapLeft = 0, .tilemapTop = 0, .width = 30, .height = 20, .paletteNum = PAL_TEXT, .baseBlock = 1},
    DUMMY_WIN_TEMPLATE
};

static const struct OamData sOam_8x8 = {.shape = SPRITE_SHAPE(8x8), .size = SPRITE_SIZE(8x8), .priority = 2};
static const struct OamData sOam_16x16 = {.shape = SPRITE_SHAPE(16x16), .size = SPRITE_SIZE(16x16), .priority = 2};
static const struct OamData sOam_32x32 = {.shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .priority = 2};
static const struct OamData sOam_64x64 = {.shape = SPRITE_SHAPE(64x64), .size = SPRITE_SIZE(64x64), .priority = 2};

static const union AnimCmd sAnim_0[] = {ANIMCMD_FRAME(0, 1), ANIMCMD_END};
static const union AnimCmd sAnim_1[] = {ANIMCMD_FRAME(4, 1), ANIMCMD_END};
static const union AnimCmd sAnim_2[] = {ANIMCMD_FRAME(8, 1), ANIMCMD_END};
static const union AnimCmd sAnim_3[] = {ANIMCMD_FRAME(12, 1), ANIMCMD_END};
static const union AnimCmd sAnim_Lower[] = {ANIMCMD_FRAME(64, 1), ANIMCMD_END};
#define ANIM_LOWER 4    // the lower half of a 64x128 picture
static const union AnimCmd *const sAnims_Badges[] = {sAnim_0, sAnim_1, sAnim_2, sAnim_3, [ANIM_LOWER] = sAnim_Lower};

static void CB2_LoadBadgeBox(void);
static void CB2_BadgeBox(void);
static void CB2_ChangePage(void);

// ---- The team photos ----

static bool32 IsPhotoWorthy(struct Pokemon *mon)
{
    return GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && !GetMonData(mon, MON_DATA_IS_EGG);
}

static void SetPhotoMon(struct AoLPhotoMon *dest, enum Species species, u32 personality, bool32 isShiny)
{
    dest->species = GetIconSpecies(species, personality);
    dest->isShiny = isShiny;
    dest->isFemale = IsPersonalityFemale(species, personality);
}

// The team that is winning a League, or walking into a stage of the World Tournament
void AoL_SaveTeamPhoto(u32 photo)
{
    struct AoLPhotoMon *team = gPokemonStoragePtr->aolTeamPhotos[photo];
    u32 i, n = 0;

    memset(team, 0, sizeof(gPokemonStoragePtr->aolTeamPhotos[photo]));
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        if (IsPhotoWorthy(mon))
            SetPhotoMon(&team[n++], GetMonData(mon, MON_DATA_SPECIES), GetMonData(mon, MON_DATA_PERSONALITY), GetMonData(mon, MON_DATA_IS_SHINY));
    }
}

bool32 AoL_HasTeamPhoto(u32 photo)
{
    return gPokemonStoragePtr->aolTeamPhotos[photo][0].species != SPECIES_NONE;
}

// Script: a stage begins (VAR_AOL_WT is 0, 4 or 8). Losing starts the stage again, so the last team to walk in is the one that wins.
void AoL_SaveStagePhoto(void)
{
    AoL_SaveTeamPhoto(TEAM_PHOTO_ARENA + min(VarGet(VAR_AOL_WT) / 4, 2));
}

// Saves from before the Badge Box: the Hall of Fame still has the winning teams, oldest first. They can only be told apart when
// there is one for each League won (no rematches); the first of all is always Kanto's.
void AoL_FindOldTeamPhotos(void)
{
    static const u8 sPhotos[PAGE_BOX] = {TEAM_PHOTO_KANTO, TEAM_PHOTO_JOHTO, TEAM_PHOTO_HOENN, TEAM_PHOTO_SINNOH, TEAM_PHOTO_DOME};
    u32 i, j, wins = 0, teams = 0, missing = 0;

    for (i = 0; i < PAGE_BOX; i++)
    {
        if (FlagGet(sClearFlags[i]))
        {
            wins++;
            if (!AoL_HasTeamPhoto(sPhotos[i]))
                missing++;
        }
    }
    if (missing == 0)
        return;

    gHoFSaveBuffer = AllocZeroed(SECTOR_SIZE * NUM_HOF_SECTORS);
    if (gHoFSaveBuffer == NULL)
        return;
    if (LoadGameSave(SAVE_HALL_OF_FAME) == SAVE_STATUS_OK)
    {
        while (teams < HALL_OF_FAME_MAX_TEAMS && gHoFSaveBuffer[teams].mon[0].species != SPECIES_NONE)
            teams++;
        for (i = 0, wins = (teams == wins) ? wins : min(teams, 1), teams = 0; i < PAGE_BOX && teams < wins; i++)
        {
            struct AoLPhotoMon *team = gPokemonStoragePtr->aolTeamPhotos[sPhotos[i]];

            if (!FlagGet(sClearFlags[i]))
                continue;
            if (!AoL_HasTeamPhoto(sPhotos[i]))
            {
                for (j = 0; j < PARTY_SIZE; j++)
                {
                    struct HallofFameMon *mon = &gHoFSaveBuffer[teams].mon[j];

                    if (mon->species != SPECIES_NONE && mon->species < NUM_SPECIES)
                        SetPhotoMon(&team[j], mon->species, mon->personality, mon->isShiny);
                }
            }
            teams++;
        }
    }
    FREE_AND_SET_NULL(gHoFSaveBuffer);
}

// ---- Drawing ----

static void Print(u32 font, u32 x, u32 y, const u8 *ink, const u8 *text)
{
    AddTextPrinterParameterized4(0, font, x, y, 0, 0, ink, TEXT_SKIP_DRAW, text);
}

static void PrintCentered(u32 font, u32 center, u32 y, const u8 *ink, const u8 *text)
{
    Print(font, center - GetStringWidth(font, text, 0) / 2, y, ink, text);
}

static void PrintRight(u32 font, u32 right, u32 y, const u8 *ink, const u8 *text)
{
    Print(font, right - GetStringWidth(font, text, 0), y, ink, text);
}

static u32 AddSprite(const struct OamData *oam, u32 tileTag, u32 palTag, u32 x, u32 y, u32 anim)
{
    struct SpriteTemplate template =
    {
        .tileTag = tileTag,
        .paletteTag = palTag,
        .oam = oam,
        .anims = sAnims_Badges,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCallbackDummy,
    };
    u32 id = CreateSprite(&template, x, y, 0);

    if (id != MAX_SPRITES)
        StartSpriteAnim(&gSprites[id], anim);
    return id;
}

static void LoadSheet(const u32 *gfx, u32 size, const u16 *pal, u32 tag)
{
    struct CompressedSpriteSheet sheet = {.data = gfx, .size = size, .tag = tag};
    struct SpritePalette palette = {.data = pal, .tag = tag};

    LoadCompressedSpriteSheet(&sheet);
    LoadSpritePalette(&palette);
}

static void DrawBox(void)
{
    u32 r, i;

    LoadPalette(sBox_Pal, BG_PLTT_ID(PAL_BOX), PLTT_SIZE_4BPP);
    PrintCentered(FONT_NORMAL, 120, 3, sInk_Gold, sText_BadgeBox);
    LoadSheet(sTrophy_Gfx, TILE_SIZE_4BPP, sTrophy_Pal, TAG_TROPHY);
    for (r = 0; r < LEAGUES_COUNT; r++)
    {
        u32 x = 7 + (r % 2) * 114, y = 20 + (r / 2) * 61;

        Print(FONT_NORMAL, x + 7, y + 1, sInk_Name, sRegionNames[r]);
        if (sBox->won[r])
            AddSprite(&sOam_8x8, TAG_TROPHY, TAG_TROPHY, x + 97 + 4, y + 4 + 4, 0);
        for (i = 0; i < NUM_BADGES; i++)
        {
            u32 sheet = r * 2 + i / 4;

            if (i % 4 == 0 && (sBox->badges[r] >> i) & 0xF)
                LoadSheet(sBadges_Gfx[sheet], 16 * TILE_SIZE_4BPP, sBadges_Pal[sheet], TAG_BADGES + sheet);
            if ((sBox->badges[r] >> i) & 1)
                AddSprite(&sOam_16x16, TAG_BADGES + sheet, TAG_BADGES + sheet, x + 12 + 24 * (i % 4) + 8, y + 17 + 20 * (i / 4) + 8, i % 4);
        }
    }
    if (sBox->won[PAGE_WORLD])
        PrintCentered(FONT_NORMAL, 120, 141, sInk_Plaque, sText_WorldChampion);
}

static void MarkCursor(void)
{
    static const u16 sGold = RGB_GOLD, sInk = RGB(2, 2, 6), sBrown = RGB(12, 8, 2), sWhite = RGB(31, 31, 31);
    u32 i;

    for (i = 0; i < PAGE_BOX; i++)
    {
        if (i == PAGE_WORLD)
            LoadPalette(i == sBox->cursor ? &sWhite : &sBrown, EDGE_COLOR(i), PLTT_SIZEOF(1));
        else
            LoadPalette(i == sBox->cursor ? &sGold : &sInk, EDGE_COLOR(i), PLTT_SIZEOF(1));
    }
}

static void DrawPlayer(void)
{
    bool32 girl = (gSaveBlock2Ptr->playerGender != MALE);

    LoadBgTiles(2, girl ? sGirlTop_Gfx : sBoyTop_Gfx, 9 * 8 * TILE_SIZE_4BPP, TILE_PLAYER);
    LoadBgTiles(2, girl ? sGirlBottom_Gfx : sBoyBottom_Gfx, 9 * 2 * TILE_SIZE_4BPP, TILE_PLAYER + 9 * 8);
    LoadPalette(girl ? sGirlTop_Pal : sBoyTop_Pal, BG_PLTT_ID(PAL_PLAYER_TOP), PLTT_SIZE_4BPP);
    LoadPalette(girl ? sGirlBottom_Pal : sBoyBottom_Pal, BG_PLTT_ID(PAL_PLAYER_BOTTOM), PLTT_SIZE_4BPP);
    WriteSequenceToBgTilemapBuffer(2, TILE_PLAYER, 0, 8, 9, 8, PAL_PLAYER_TOP, 1);
    WriteSequenceToBgTilemapBuffer(2, TILE_PLAYER + 9 * 8, 0, 16, 9, 2, PAL_PLAYER_BOTTOM, 1);
    // the figure starts 9 pixels into its picture (the girl 5) and stands on the photo's last row
    ChangeBgX(2, ((girl ? 5 : 9) - 3) << 8, BG_COORD_SET);
    ChangeBgY(2, -2 << 8, BG_COORD_SET);
}

static void DrawMedal(u32 page)
{
    LoadSheet(sMedal_Gfx[page], 64 * TILE_SIZE_4BPP, sMedal_Pal[page], TAG_MEDAL);
    AddSprite(&sOam_64x64, TAG_MEDAL, TAG_MEDAL, 32, 16 + 32, 0);
    if (page == PAGE_WORLD)     // the laurel and the long ribbons, which fall behind the player, have colours of their own
    {
        u32 i;

        LoadSheet(sMedalWorldBack_Gfx, 2 * 64 * TILE_SIZE_4BPP, sMedalWorldBack_Pal, TAG_MEDAL_BACK);
        for (i = 0; i < 2; i++)
        {
            u32 id = AddSprite(&sOam_64x64, TAG_MEDAL_BACK, TAG_MEDAL_BACK, 32, 16 + 32 + 64 * i, i == 0 ? 0 : ANIM_LOWER);

            if (id != MAX_SPRITES)
                gSprites[id].subpriority = 1;
        }
    }
}

static void PrintTime(u32 page)
{
    u32 time = GetGameStat(GAME_STAT_AOL_HOF_TIME_KANTO + page);

    if (time == 0 && page == PAGE_KANTO) // Kanto's League is always the first, and the first win has always been kept
        time = GetGameStat(GAME_STAT_FIRST_HOF_PLAY_TIME);
    if (time == 0)                       // won before each region had a time of its own
        return;
    ConvertIntToDecimalStringN(gStringVar1, time >> 16, STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar2, (time >> 8) & 0xFF, STR_CONV_MODE_LEADING_ZEROS, 2);
    ConvertIntToDecimalStringN(gStringVar3, time & 0xFF, STR_CONV_MODE_LEADING_ZEROS, 2);
    StringExpandPlaceholders(gStringVar4, sText_Time);
    PrintRight(FONT_SMALL, 233, PHOTO_BOTTOM - 1, sInk_Caption, gStringVar4);
}

// A personality that only says male or female
static u32 PhotoPersonality(const struct AoLPhotoMon *mon)
{
    return mon->isFemale ? 0 : 0xFF;
}

struct PicSize { u8 left, top, width, height; };

// Where the drawing really is in a 64x64 picture
static void MeasurePic(const u8 *tiles, struct PicSize *size)
{
    u32 x, y, left = 63, top = 63, right = 0, bottom = 0;

    for (y = 0; y < 64; y++)
    {
        for (x = 0; x < 64; x++)
        {
            u32 pixels = tiles[((y / 8) * 8 + x / 8) * TILE_SIZE_4BPP + (y % 8) * 4 + (x % 8) / 2];

            if ((x % 2) ? (pixels >> 4) : (pixels & 0xF))
            {
                left = min(left, x);
                right = max(right, x);
                top = min(top, y);
                bottom = max(bottom, y);
            }
        }
    }
    if (left > right)
        left = top = 0, right = bottom = 63;
    size->left = left;
    size->top = top;
    size->width = right - left + 1;
    size->height = bottom - top + 1;
}

// Two rows of three places, one Pokemon to a place, the narrowest beside the player. A short row is moved to the right.
static void DrawTeam(const struct AoLPhotoMon *team)
{
    struct PicSize sizes[PARTY_SIZE];
    u8 order[PARTY_SIZE], rows[2][3];
    u32 i, j, row, count = 0, rowCount[2];

    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 id;

        if (team[i].species == SPECIES_NONE)
            continue;
        id = CreateMonPicSprite(team[i].species, team[i].isShiny, PhotoPersonality(&team[i]), TRUE, 0, 0, OBJ_PAL_TEAM + count, TAG_NONE);
        if (id == 0xFFFF)
            continue;
        sBox->monPics[count] = id;
        gSprites[id].oam.priority = 2;
        MeasurePic(gSprites[id].images[0].data, &sizes[count]);
        for (j = count; j > 0 && sizes[order[j - 1]].width > sizes[count].width; j--)
            order[j] = order[j - 1];
        order[j] = count++;
    }

    rowCount[0] = (count > 3) ? (count + 1) / 2 : 0;
    rowCount[1] = count - rowCount[0];
    // the narrowest two start the rows; the rest fill the bottom row, then the top one
    i = 0;
    if (rowCount[1])
        rows[1][0] = order[i++];
    if (rowCount[0])
        rows[0][0] = order[i++];
    for (row = 2; row-- > 0;)
    {
        for (j = 1; j < rowCount[row]; j++)
            rows[row][j] = order[i++];
    }

    for (row = 0; row < 2; row++)
    {
        for (j = 0; j < rowCount[row]; j++)
        {
            struct Sprite *sprite = &gSprites[sBox->monPics[rows[row][j]]];
            const struct PicSize *size = &sizes[rows[row][j]];
            u32 spare = CELL - size->width;
            u32 x = FIRST_CELL_X + (CELL / 2) * (3 - rowCount[row]) + CELL * j + (j == 0 ? spare - spare / 4 : spare / 2);
            u32 y = PHOTO_TOP + CELL * (row + 1) - size->height;

            sprite->x = x - size->left + 32;
            sprite->y = y - size->top + 32;
        }
    }
}

static const u16 *GetPhotoIconPalette(const struct AoLPhotoMon *mon)
{
    enum Species species = mon->species;

    if (mon->isShiny)
    {
        const u16 *shiny = GetShinyMonIconPalette(species, mon->isFemale);

        if (shiny != NULL)
            return shiny;
    }
#if P_GENDER_DIFFERENCES
    if (mon->isFemale && gSpeciesInfo[species].iconSpriteFemale != NULL)
        return gMonIconPalettes[gSpeciesInfo[species].iconPalIndexFemale];
#endif
    return gMonIconPalettes[gSpeciesInfo[species].iconPalIndex];
}

// Eighteen small Pokemon with up to eighteen palettes: two stages are sprites, the third is a background
static void DrawStage(u32 stage, const struct AoLPhotoMon *team)
{
    u32 i, n = 0, y = PHOTO_TOP + STAGE_HEIGHT * stage;

    Print(FONT_SMALL, 50, y - 2, sInk_Gold, sStageRounds[stage]);
    PrintRight(FONT_SMALL, 234, y - 2, sInk_Mist, sStageVenues[stage]);
    for (i = 0; i < PARTY_SIZE; i++)
    {
        const u8 *tiles;
        const u16 *palette;

        if (team[i].species == SPECIES_NONE)
            continue;
        tiles = GetMonIconTiles(team[i].species, PhotoPersonality(&team[i]));
        palette = GetPhotoIconPalette(&team[i]);
        if (stage < 2)
        {
            u32 slot = stage * PARTY_SIZE + n;
            struct SpritePalette spritePalette = {.data = palette, .tag = TAG_ICONS + slot};
            struct SpriteTemplate template =
            {
                .tileTag = TAG_NONE,
                .paletteTag = TAG_ICONS + slot,
                .oam = &sOam_32x32,
                .anims = sAnims_Badges,
                .images = &sBox->icons[slot],
                .affineAnims = gDummySpriteAffineAnimTable,
                .callback = SpriteCallbackDummy,
            };

            sBox->icons[slot].data = tiles;
            sBox->icons[slot].size = 16 * TILE_SIZE_4BPP;
            LoadSpritePalette(&spritePalette);
            CreateSprite(&template, 46 + 32 * n + 16, y + 10 + 16, 0);
        }
        else
        {
            LoadBgTiles(1, tiles, 16 * TILE_SIZE_4BPP, TILE_ICONS + 16 * n);
            LoadPalette(palette, BG_PLTT_ID(PAL_ICONS + n), PLTT_SIZE_4BPP);
            WriteSequenceToBgTilemapBuffer(1, TILE_ICONS + 16 * n, 5 + 4 * n, 14, 4, 4, PAL_ICONS + n, 1);
        }
        n++;
    }
    if (n == 0)
        PrintCentered(FONT_SMALL, 141, y + 18, sInk_Pale, sText_NoRecord);
}

static void DrawLeaguePage(u32 page)
{
    LoadPalette(sPhoto_Pal, BG_PLTT_ID(PAL_PHOTO), PLTT_SIZE_4BPP);
    PrintCentered(FONT_NORMAL, 120, 1, sInk_Gold, sLeagueNames[page]);
    if (!sBox->won[page])
    {
        PrintCentered(FONT_NORMAL, 120, 42, sInk_Pale, sText_NoPhotoYet);
        return;
    }
    DrawPlayer();
    DrawMedal(page);
    Print(FONT_SMALL, 7, PHOTO_BOTTOM - 1, sInk_Caption, sChampions[page]);
    PrintTime(page);
    if (AoL_HasTeamPhoto(TEAM_PHOTO_KANTO + page))
        DrawTeam(gPokemonStoragePtr->aolTeamPhotos[TEAM_PHOTO_KANTO + page]);
    else
        PrintCentered(FONT_NORMAL, 141, 42, sInk_Pale, sText_NoRecord);
}

static void DrawWorldPage(void)
{
    u32 i;

    LoadPalette(sPhoto_Pal, BG_PLTT_ID(PAL_PHOTO), PLTT_SIZE_4BPP);
    PrintCentered(FONT_NORMAL, 120, 1, sInk_Gold, sText_WorldChampion);
    DrawPlayer();
    DrawMedal(PAGE_WORLD);
    for (i = 0; i < ARRAY_COUNT(sStageRounds); i++)
        DrawStage(i, gPokemonStoragePtr->aolTeamPhotos[TEAM_PHOTO_ARENA + i]);
    ChangeBgX(1, -6 << 8, BG_COORD_SET);    // the third stage's line starts at (46, 114)
    ChangeBgY(1, -2 << 8, BG_COORD_SET);
    Print(FONT_SMALL, 7, PHOTO_BOTTOM - 1, sInk_Caption, sText_WorldTournament);
    PrintTime(PAGE_WORLD);
}

static void ClearPage(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (sBox->monPics[i] != 0xFFFF)
            FreeAndDestroyMonPicSprite(sBox->monPics[i]);
        sBox->monPics[i] = 0xFFFF;
    }
    ResetSpriteData();
    FreeAllSpritePalettes();
    FillBgTilemapBufferRect_Palette0(1, TILE_BLANK, 0, 0, 32, 32);
    FillBgTilemapBufferRect_Palette0(2, TILE_BLANK, 0, 0, 32, 32);
    FillWindowPixelBuffer(0, PIXEL_FILL(0));
}

static void DrawPage(void)
{
    const u32 *tilemap;

    ClearPage();
    switch (sBox->page)
    {
    case PAGE_BOX:
        tilemap = sBox->won[PAGE_WORLD] ? sBoxWorld_Tilemap : sBox_Tilemap;
        DrawBox();
        MarkCursor();
        break;
    case PAGE_WORLD:
        tilemap = sWorld_Tilemap;
        DrawWorldPage();
        break;
    default:
        tilemap = sPhoto_Tilemap;
        DrawLeaguePage(sBox->page);
        break;
    }
    DecompressDataWithHeaderWram(tilemap, sBox->tilemaps[2]);
    PutWindowTilemap(0);
    CopyWindowToVram(0, COPYWIN_FULL);
    CopyBgTilemapBufferToVram(1);
    CopyBgTilemapBufferToVram(2);
    CopyBgTilemapBufferToVram(3);
}

// ---- Running ----

static void VBlankCB_BadgeBox(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void GoToPage(u32 page)
{
    sBox->page = page;
    BeginNormalPaletteFade(PALETTES_ALL, -1, 0, 16, RGB_BLACK);
    SetMainCallback2(CB2_ChangePage);
}

static void MoveCursor(u32 cursor)
{
    if (cursor == sBox->cursor)
        return;
    sBox->cursor = cursor;
    PlaySE(SE_SELECT);
    MarkCursor();
}

static void HandleBoxInput(void)
{
    u32 cursor = sBox->cursor;

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        GoToPage(PAGE_BOX + 1);     // leave
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        GoToPage(cursor);
    }
    else if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT) && cursor != PAGE_WORLD)
    {
        if (JOY_NEW(DPAD_RIGHT) ? cursor % 2 == 0 : cursor % 2 == 1)
            MoveCursor(cursor ^ 1);
    }
    else if (JOY_NEW(DPAD_UP))
    {
        if (cursor >= 2)
            MoveCursor(cursor == PAGE_WORLD ? PAGE_HOENN : cursor - 2);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        if (cursor < 2)
            MoveCursor(cursor + 2);
        else if (cursor < PAGE_WORLD && sBox->won[PAGE_WORLD])
            MoveCursor(PAGE_WORLD);
    }
}

static void HandlePhotoInput(void)
{
    u32 pages = sBox->won[PAGE_WORLD] ? PAGE_BOX : PAGE_WORLD;

    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        PlaySE(SE_SELECT);
        sBox->cursor = sBox->page;
        GoToPage(PAGE_BOX);
    }
    else if (JOY_NEW(DPAD_RIGHT | R_BUTTON))
    {
        PlaySE(SE_SELECT);
        GoToPage((sBox->page + 1) % pages);
    }
    else if (JOY_NEW(DPAD_LEFT | L_BUTTON))
    {
        PlaySE(SE_SELECT);
        GoToPage((sBox->page + pages - 1) % pages);
    }
}

static void CB2_BadgeBox(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    if (UpdatePaletteFade())
        return;
    if (sBox->page == PAGE_BOX)
        HandleBoxInput();
    else
        HandlePhotoInput();
}

static void CB2_ChangePage(void)
{
    AnimateSprites();
    BuildOamBuffer();
    if (UpdatePaletteFade())
        return;
    SetVBlankCallback(NULL);
    gMain.state = 0;
    SetMainCallback2(CB2_LoadBadgeBox);
}

static void CloseBadgeBox(void)
{
    MainCallback callback = sBox->callback;

    ClearPage();
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    FreeAllWindowBuffers();
    UnsetBgTilemapBuffer(1);
    UnsetBgTilemapBuffer(2);
    UnsetBgTilemapBuffer(3);
    FREE_AND_SET_NULL(sBox);
    SetMainCallback2(callback);
}

static void CB2_LoadBadgeBox(void)
{
    switch (gMain.state)
    {
    case 0:     // nothing is shown yet, or the last page has faded out
        if (sBox->page > PAGE_BOX)
        {
            CloseBadgeBox();
            return;
        }
        DrawPage();
        gMain.state++;
        break;
    case 1:
        AnimateSprites();
        BuildOamBuffer();
        if (IsDma3ManagerBusyWithBgCopy())
            break;
        BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
        BeginNormalPaletteFade(PALETTES_ALL, -1, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB_BadgeBox);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
        ShowBg(0);
        ShowBg(1);
        ShowBg(2);
        ShowBg(3);
        SetMainCallback2(CB2_BadgeBox);
        break;
    }
}

static void CB2_InitBadgeBox(void)
{
    u32 i;

    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        SetHBlankCallback(NULL);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        DmaClearLarge16(3, (void *)VRAM, VRAM_SIZE, 0x1000);
        DmaClear32(3, (void *)OAM, OAM_SIZE);
        DmaClear16(3, (void *)PLTT, PLTT_SIZE);
        gMain.state++;
        break;
    case 1:
        ScanlineEffect_Stop();
        ResetTasks();
        ResetPaletteFade();
        ResetSpriteData();
        FreeAllSpritePalettes();
        ResetAllPicSprites();
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        for (i = 0; i < ARRAY_COUNT(sBgTemplates); i++)
        {
            ChangeBgX(i, 0, BG_COORD_SET);
            ChangeBgY(i, 0, BG_COORD_SET);
            if (i != 0)
                SetBgTilemapBuffer(i, sBox->tilemaps[i - 1]);
        }
        InitWindows(sWindowTemplates);
        DeactivateAllTextPrinters();
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_BLDALPHA, 0);
        SetGpuReg(REG_OFFSET_BLDY, 0);
        SetGpuReg(REG_OFFSET_MOSAIC, 0);
        gMain.state++;
        break;
    case 2:
        DecompressAndCopyTileDataToVram(3, sTiles_Gfx, 0, 0, 0);
        LoadPalette(sText_Pal, BG_PLTT_ID(PAL_TEXT), PLTT_SIZE_4BPP);
        gMain.state++;
        break;
    case 3:
        if (FreeTempTileDataBuffersIfPossible())
            break;
        gMain.state = 0;
        SetMainCallback2(CB2_LoadBadgeBox);
        break;
    }
}

void ShowBadgeBox(MainCallback callback)
{
    u32 r, i;

    sBox = AllocZeroed(sizeof(*sBox));
    if (sBox == NULL)
    {
        SetMainCallback2(callback);
        return;
    }
    sBox->callback = callback;
    sBox->page = PAGE_BOX;
    for (r = 0; r < LEAGUES_COUNT; r++)
    {
        if (sRegions[r] == GetCurrentRegion())
            sBox->cursor = r;
        for (i = 0; i < NUM_BADGES; i++)
        {
            if (FlagGet(GetRegionBadgeFlag(sRegions[r], i)))
                sBox->badges[r] |= 1 << i;
        }
    }
    for (r = 0; r < PAGE_BOX; r++)
        sBox->won[r] = FlagGet(sClearFlags[r]);
    for (i = 0; i < PARTY_SIZE; i++)
        sBox->monPics[i] = 0xFFFF;
    gMain.state = 0;
    SetMainCallback2(CB2_InitBadgeBox);
}
