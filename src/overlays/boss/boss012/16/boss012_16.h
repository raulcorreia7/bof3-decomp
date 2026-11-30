#ifndef OVERLAY_BOSS_BOSS012_16_H
#define OVERLAY_BOSS_BOSS012_16_H

/* The boss/boss012/16 overlay. */

#include "overlays/boss/boss.h"

extern u8       D_800C1E14[];
extern u16      D_800C1E20[];
extern u8       D_800C1E64[];
/* D_800C1E74 */
extern Callback g_BossModeRoutines[];
/* D_800C1EA4 */
extern Callback g_BossStepRoutines[];
extern Callback D_800C1EBC[];
/* D_800C1ECC */
extern Callback g_BossEnemyScriptModeRoutines[];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss012+16.toml. */

void func_800C1CD8(s32 mode);

/* func_800C1B18 */
void Boss_EnemyScriptMode(s32 mode);

#endif
