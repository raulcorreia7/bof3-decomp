#ifndef OVERLAY_BOSS_BOSS033_16_H
#define OVERLAY_BOSS_BOSS033_16_H

/* The boss/boss033/16 overlay. */

#include "overlays/boss/boss.h"
#include "overlays/battle/battle.h"

extern u8       D_800C2744[];
extern u16      D_800C2750[];
/* D_800C275C */
extern Callback g_BossModeHandlers[];
/* D_800C278C */
extern Callback g_BossStepHandlers[];
/* D_800C2798 */
extern Callback g_BossStep2Handlers[];
/* D_800C27A0 */
extern Callback g_BossEnemyScriptModeHandlers[];
/* D_800C27AC */
extern Callback g_BossModeEnemy2Handlers[];
extern Callback D_800C27B4[];
extern Callback D_800C27D0[];
extern u16      g_BossEnemyActions[];
extern Callback g_BossEnemyScript[];

/* The battle target calls the battle image defines. */

#endif
