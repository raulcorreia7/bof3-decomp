#ifndef OVERLAY_BOSS_BOSS028_16_H
#define OVERLAY_BOSS_BOSS028_16_H

/* The boss/boss028/16 overlay. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is the party member the boss moves; each use reloads the cell. */

/* D_800C2140 */
extern u8            g_BossEnemyScript[];
/* D_800C214C */
extern u16           g_BossEnemyActions[];
/* D_800C2190 */
extern GuestCallback g_BossDropHitStepHandlers[];
/* D_800C21A4 */
extern GuestCallback g_BossDropEffectModeHandlers[];
/* D_800C21AC */
extern GuestCallback g_BossDropStepHandlers[];
/* D_800C21BC */
extern GuestCallback g_BossShadowStepHandlers[];

#endif
