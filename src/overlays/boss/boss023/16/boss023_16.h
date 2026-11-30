#ifndef OVERLAY_BOSS_BOSS023_16_H
#define OVERLAY_BOSS_BOSS023_16_H

/* The boss/boss023/16 overlay. */

#include "overlays/boss/boss.h"

extern u8       D_800C1A40[];
extern u8       D_800C1A4C[];
extern u16      D_800C1A58[];
extern u16      D_800C1A60[];
extern u16      D_800C1A68[];
/* D_800C1AA0 */
extern Callback g_BossEnemyScriptModeRoutines[];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss023+16.toml. */

/* func_800C1934 */
void Boss_EnemyScriptMode(s32 mode);

#endif
