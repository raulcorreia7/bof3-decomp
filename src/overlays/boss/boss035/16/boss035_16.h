#ifndef OVERLAY_BOSS_BOSS035_16_H
#define OVERLAY_BOSS_BOSS035_16_H

/* The boss/boss035/16 overlay. */

#include "overlays/boss/boss.h"

extern u8       D_800C1D04[];
extern u8       D_800C1D10[];
extern u16      D_800C1D1C[];
extern u16      D_800C1D24[];
/* D_800C1D68 */
extern Callback g_BossModeEnemy2Handlers[];
/* D_800C1D98 */
extern Callback g_BossEnemyScriptEnemy2ModeHandlers[];
/* D_800C1DA4 */
extern Callback g_BossModeEnemy3Handlers[];
/* D_800C1DD4 */
extern Callback g_BossEnemyScriptEnemy3Handlers[];
extern Callback g_BossModeHandlers[];
extern Callback g_BossEnemyScriptModeHandlers[];

#endif
