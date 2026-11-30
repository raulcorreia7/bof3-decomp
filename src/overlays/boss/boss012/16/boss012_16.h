#ifndef OVERLAY_BOSS_BOSS012_16_H
#define OVERLAY_BOSS_BOSS012_16_H

/* The boss/boss012/16 overlay. */

#include "overlays/boss/boss.h"

extern u8       D_800C1E14[];
extern u16      D_800C1E20[];
extern u8       D_800C1E64[];
extern Callback D_800C1EBC[];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss012+16.toml. */

/* func_800C1CD8 */
void Boss_BalioSunderDeathDrawFade(s32 mode);

#endif
