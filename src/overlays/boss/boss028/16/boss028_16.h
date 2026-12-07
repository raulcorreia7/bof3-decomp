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
/* D_800C21AC */
extern Callback g_BossDropStepHandlers[];
/* D_800C21BC */
extern Callback g_BossShadowStepHandlers[];

#endif
