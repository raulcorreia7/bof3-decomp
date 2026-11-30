#ifndef OVERLAY_BOSS_BOSS021_16_H
#define OVERLAY_BOSS_BOSS021_16_H

/* The boss/boss021/16 overlay. */

#include "overlays/boss/boss.h"

extern u8       D_800C1CB0[];
extern u8       D_800C1CBC[];
extern u16      D_800C1CC8[];
extern u16      D_800C1CD0[];
/* D_800C1CD8 */
extern Callback g_BossModeRoutines[];
/* D_800C1D08 */
extern Callback g_BossStepRoutines[];
/* D_800C1D20 */
extern Callback g_BossEnemyScriptModeRoutines[];
extern Callback g_BossModeEnemy2Routines[];
extern Callback g_BossEnemyScriptEnemy2Routines[];
extern u16      g_BossEnemyActions[];
extern u8       g_BossEnemyScript[];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss021+16.toml. */

/* The enemy-work mode dispatch each installer publishes at unk_E4. */
/* func_800C198C */
void Boss_EnemyScriptMode(s32 mode);

/* func_800C1A80 */
void Boss_EnemyScriptModeEnemy2(s32 mode);

#endif
