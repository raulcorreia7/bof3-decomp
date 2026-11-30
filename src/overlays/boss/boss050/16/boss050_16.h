#ifndef OVERLAY_BOSS_BOSS050_16_H
#define OVERLAY_BOSS_BOSS050_16_H

/* The boss/boss050/16 overlay. */

#include "overlays/boss/boss.h"
#include "battle/records.h"

extern Callback D_800C1804[];
extern u8       D_800C1B34[];
extern u16      D_800C1B40[];
/* D_800C1B4C */
extern Callback g_BossModeHandlers[];
/* D_800C1B7C */
extern Callback g_BossEnemyScriptModeHandlers[];

extern BattleEffect* D_801EC2E0;
extern u16           g_BossEnemyScript[];
extern u16           g_BossEnemyActions[];

#endif
