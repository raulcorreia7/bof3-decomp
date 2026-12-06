#ifndef OVERLAY_BOSS_BOSS012_16_H
#define OVERLAY_BOSS_BOSS012_16_H

/* The boss/boss012/16 overlay. */

#include "overlays/boss/boss.h"

extern u8       g_BossBalioSunderEnemyScript[];
extern u16      g_BossBalioSunderEnemyActions[];
extern u8       g_BossBalioSunderPaletteAnimation[];
extern Callback g_BossBalioSunderDeathStepHandlers[];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss012+16.toml. */

/* Boss_BalioSunderDeathDrawFade */
void Boss_BalioSunderDeathDrawFade(s32 shade);

#endif
