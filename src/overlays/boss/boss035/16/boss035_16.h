#ifndef OVERLAY_BOSS_BOSS035_16_H
#define OVERLAY_BOSS_BOSS035_16_H

/* The boss/boss035/16 overlay. */

#include "overlays/boss/boss.h"

extern u8       D_800C1D04[];
extern u8       D_800C1D10[];
extern u16      D_800C1D1C[];
extern u16      D_800C1D24[];
/* D_800C1DA4 */
extern Callback g_BossModeEnemy3ModeHandlers[];
/* D_800C1DD4 */
extern Callback g_BossEnemyScriptEnemy3Handlers[];

void Boss_DoNothing(void);
void Boss_DoNothing_800C18FC(void);
void func_800C190C(void);
void Boss_DoNothing_800C1A44(void);
void Boss_DoNothing_800C1A4C(void);
void func_800C1A30(void);
void Boss_DoNothing_800C1B34(void);
void Boss_DoNothing_800C1B3C(void);
void Boss_DoNothing_800C1B44(void);

#endif
