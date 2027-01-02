#ifndef GUARD_AOL_RIFTS_H
#define GUARD_AOL_RIFTS_H

// Age of Legends test 165: the three rifts (Palkia's space, Dialga's time, Giratina's Distortion World)
bool32 AoL_PalkiaRiftOpen(void);
bool32 AoL_DialgaRiftOpen(void);
bool32 AoL_GiratinaRiftOpen(void);
u16 AoL_RemapLayoutId(u16 mapLayoutId);
u16 AoL_RiftMusic(u8 mapGroup, u8 mapNum);

// the Origin Forme comeback in the rift battles
bool32 AoL_OriginComebackArmed(u32 battler);
s32 AoL_OriginClampDamage(u32 battler, s32 damage);
bool32 AoL_TryOriginComeback(u32 battler);

void AoL_TimeRiftFrame(void);
bool32 AoL_TryFreeFlyerTiles(void);

#endif // GUARD_AOL_RIFTS_H
