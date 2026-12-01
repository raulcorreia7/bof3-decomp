#ifndef OVERLAY_BOSS_BOSS030_16_H
#define OVERLAY_BOSS_BOSS030_16_H

/* The boss/boss030/16 overlay. */

#include "overlays/boss/boss.h"

extern u8       D_800C1AB4[];
extern u8       D_800C1AC0[];
extern u16      D_800C1ACC[];
extern u16      D_800C1AD4[];
extern Callback D_800C1B18[];
extern Callback D_800C1B48[];
extern u16      g_BossEnemyActions[];
extern u8       g_BossEnemyScript[];

void Boss_DoNothing(void);
void Boss_DoNothing_800C18E0(void);
void Boss_DoNothing_800C18E8(void);
void Boss_DoNothing_800C19C4(void);
void Boss_DoNothing_800C19CC(void);
void Boss_DoNothing_800C19D4(void);

#endif
