#ifndef GUARD_AOL_CROWD_H
#define GUARD_AOL_CROWD_H

void AoLCrowd_Update(void);
void AoLCrowd_Clear(void);
u32 AoLCrowd_TryFreePaletteSlot(void);
bool32 AoLCrowd_TryFreeTiles(u16 tileCount);
void AoLCrowd_OnCameraStep(void);
bool32 AoL_SpriteOnTileInView(s32 x, s32 y, u32 w, u32 h);
void AoL_TightObjectView(void);
void AoL_CrowdHold(void);
extern bool8 gAoLTightObjectView;
bool32 AoL_TightViewActive(void);
bool32 AoL_MapPixelInView(s32 x, s32 y, s32 margin);
void AoL_GetViewRect(s32 *l, s32 *r, s32 *t, s32 *b);
u8 AoLCrowd_SpriteAt(s32 x, s32 y);
bool32 AoLCrowd_IsSpriteAt(u8 spriteId, s32 x, s32 y);
bool32 AoLCrowd_WarActive(void);

#endif
