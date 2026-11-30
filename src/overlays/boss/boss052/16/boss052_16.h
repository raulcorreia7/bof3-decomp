#ifndef OVERLAY_BOSS_BOSS052_16_H
#define OVERLAY_BOSS_BOSS052_16_H

/* The boss/boss052/16 overlay. */

#include "overlays/boss/boss.h"
#include "overlays/battle/battle.h"

#define g_CurrentActor ((void*)g_CurrentActor)

extern Callback D_800C1804[];
extern u8       D_800C1F3C[];
extern u16      D_800C1F48[];
/* D_800C1F50 */
extern Callback g_BossModeHandlers[];
/* D_800C1F80 */
extern Callback g_BossStepHandlers[];
/* D_800C1F98 */
extern Callback g_BossEnemyScriptModeHandlers[];
/* D_800C1FA4 */
extern Callback g_BossModeEnemy2Handlers[];
extern u8       g_BossEnemyScript[];
extern u16      g_BossEnemyActions[];

#endif
