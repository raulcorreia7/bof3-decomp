#ifndef OVERLAY_BOSS_BOSS031_13_H
#define OVERLAY_BOSS_BOSS031_13_H

/* The boss/boss031/13 overlay. */

#include "overlays/boss/boss.h"

#define g_CurrentActor ((void*)g_CurrentActor)

extern u8       D_800C1AB8[];
extern u16      D_800C1AC4[];
/* D_800C1ACC */
extern Callback g_BossModeRoutines[];
/* D_800C1AFC */
extern Callback g_BossStepRoutines[];
/* D_800C1B14 */
extern Callback g_BossEnemyScriptModeRoutines[];
extern u16      g_BossEnemyActions[];
extern u8       g_BossEnemyScript[];

/* func_800C1978 */
void Boss_EnemyScriptMode(s32 mode);

#endif
