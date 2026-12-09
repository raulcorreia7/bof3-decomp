#ifndef OVERLAY_BOSS_BOSS052_16_H
#define OVERLAY_BOSS_BOSS052_16_H

/* The boss/boss052/16 overlay. */

#include "overlays/boss/boss.h"

extern GuestCallback D_800C1804[];
extern u8            D_800C1F3C[];
extern u16           D_800C1F48[];
extern u8            g_BossEnemyScript[];
extern u16           g_BossEnemyActions[];
/* D_800C1FA4 */
extern GuestCallback g_BossCastOverlayModeHandlers[];

void Boss_InitCastOverlay(void);
void Boss_ResetEffect(void);
void Boss_StepCastOverlay(void);

#endif
