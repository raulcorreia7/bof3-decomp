#ifndef OVERLAY_BOSS_BOSS030_16_H
#define OVERLAY_BOSS_BOSS030_16_H

/* The boss/boss030/16 overlay. */

#include "overlays/boss/boss.h"

extern u8       D_800C1AB4[];
extern u8       D_800C1AC0[];
extern u16      D_800C1ACC[];
extern u16      D_800C1AD4[];
/* D_800C1B0C */
extern Callback g_BossEnemyScriptModeRoutines[];
extern Callback D_800C1B18[];
extern Callback D_800C1B48[];
extern Callback g_BossModeRoutines[];
extern u16      g_BossEnemyActions[];
extern u8       g_BossEnemyScript[];

/* func_800C18A0 */
void Boss_EnemyScriptMode(s32 mode);
/* func_800C198C */
void Boss_EnemyScriptMode2(s32 mode);

#endif
