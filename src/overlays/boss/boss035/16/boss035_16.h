#ifndef OVERLAY_BOSS_BOSS035_16_H
#define OVERLAY_BOSS_BOSS035_16_H

/* The boss/boss035/16 overlay. */

#include "overlays/boss/boss.h"

extern u8       D_800C1D04[];
extern u8       D_800C1D10[];
extern u16      D_800C1D1C[];
extern u16      D_800C1D24[];
/* D_800C1D68 */
extern Callback g_BossModeEnemy2Routines[];
extern Callback D_800C1D98[];
/* D_800C1DA4 */
extern Callback g_BossModeEnemy3Routines[];
/* D_800C1DD4 */
extern Callback g_BossEnemyScriptEnemy3Routines[];
extern Callback g_BossModeRoutines[];
extern Callback g_BossEnemyScriptModeRoutines[];
extern u16      g_BossEnemyScriptEnemy2ModeRoutines[];

/* func_800C19F8 */
void Boss_EnemyScriptModeEnemy2(s32 mode);
/* func_800C1AFC */
void Boss_EnemyScriptModeEnemy3(s32 mode);

/* func_800C18C4 */
void Boss_EnemyScriptMode(s32 mode);

#endif
