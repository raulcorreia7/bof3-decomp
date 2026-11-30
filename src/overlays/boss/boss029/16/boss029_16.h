#ifndef OVERLAY_BOSS_BOSS029_16_H
#define OVERLAY_BOSS_BOSS029_16_H

/* The boss/boss029/16 overlay. */

#include "overlays/boss/boss.h"

/* D_800C19A8 */
extern u8       g_BossEnemyScript[];
/* D_800C19B4 */
extern u16      g_BossEnemyActions[];
/* D_800C19BC */
extern Callback g_BossModeRoutines[];
/* D_800C19EC */
extern Callback g_BossEnemyScriptModeRoutines[];

/* func_800C18A0 */
void Boss_EnemyScriptMode(s32 mode);

#endif
