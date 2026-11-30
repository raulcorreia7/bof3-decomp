#ifndef OVERLAY_BOSS_BOSS028_16_H
#define OVERLAY_BOSS_BOSS028_16_H

/* The boss/boss028/16 overlay. */

#include "overlays/boss/boss.h"
#include "overlays/battle/battle.h"

/* The scratchpad work area is the party member the boss moves; each use reloads the cell. */

/* D_800C2140 */
extern u8       g_BossEnemyScript[];
/* D_800C214C */
extern u16      g_BossEnemyActions[];
/* D_800C2154 */
extern Callback g_BossModeRoutines[];
/* D_800C2184 */
extern Callback g_BossStepRoutines[];
/* D_800C2190 */
extern Callback g_BossStep2Routines[];
/* D_800C2198 */
extern Callback g_BossEnemyScriptModeRoutines[];
/* D_800C21A4 */
extern Callback g_BossModeEnemy2Routines[];
extern Callback D_800C21AC[];

/* func_800C1AF0 */
void Boss_EnemyScriptMode(s32 mode);

#endif
