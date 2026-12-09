#ifndef OVERLAY_BOSS_BOSS050_16_H
#define OVERLAY_BOSS_BOSS050_16_H

/* The boss/boss050/16 overlay. */

#include "overlays/boss/boss.h"

extern GuestCallback D_800C1804[];
extern u8            D_800C1B34[];
extern u16           D_800C1B40[];

extern BattleEffect* D_801EC2E0;
extern u16           g_BossEnemyScript[];
extern u16           g_BossEnemyActions[];

void Boss_StartAttackEffect(void);
void Boss_StepAttackEffect(void);
void Effect_PlayOnce(void);

#endif
