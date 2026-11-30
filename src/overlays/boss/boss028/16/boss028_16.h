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
extern Callback g_BossModeHandlers[];
/* D_800C2184 */
extern Callback g_BossStepHandlers[];
/* D_800C2190 */
extern Callback g_BossStep2Handlers[];
/* D_800C2198 */
extern Callback g_BossEnemyScriptModeHandlers[];
/* D_800C21A4 */
extern Callback g_BossModeEnemy2Handlers[];
extern Callback D_800C21AC[];

#endif
