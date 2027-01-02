#ifndef GUARD_AOL_FX_H
#define GUARD_AOL_FX_H

// test 107: the war all round you at Spear Pillar (src/aol_fx.c), run every overworld frame by the war's crowd
void AoLFx_WarAmbientFrame(void);
void AoLFx_RaidAmbientFrame(void); // test 188

// test 171: used by the Deoxys sky battle (src/aol_deoxys.c)
void AoL_FxScreenToWorld(s32 sx, s32 sy, u16 *wx, u16 *wy);
void AoL_FxSetOnTop(bool32 onTop);
void AoL_WeatherLightning(bool32 longBolt);
void AoL_FxBurst(void);
void AoL_FxRings(void);
void AoL_FxSparkles(void);
void AoL_FxPsychic(void);
void AoL_FxStream(void);
void AoL_FxCharge(void);
void AoL_FxStop(void);
void AoL_FxScatter(void);

#endif // GUARD_AOL_FX_H
