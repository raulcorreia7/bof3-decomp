#ifndef OVERLAY_BOSS_BOSS036_16_H
#define OVERLAY_BOSS_BOSS036_16_H

/* The boss/boss036/16 overlay. */

#include "overlays/boss/boss.h"
#include "overlays/battle/battle.h"

/* The scratchpad work area is a PartyMember record in this image. */

extern Callback D_800C1804[];
extern u8       D_800C2020[];
extern u16      D_800C202C[];
/* D_800C2034 */
extern Callback g_BossModeHandlers[];
/* D_800C2064 */
extern Callback g_BossStepHandlers[];
/* D_800C206C */
extern Callback g_BossStep2Handlers[];
/* D_800C2074 */
extern Callback g_BossEnemyScriptModeHandlers[];
/* D_800C2080 */
extern Callback g_BossModeEnemy2Handlers[];
/* D_800C20B0 */
extern Callback g_BossEnemyScriptEnemy2ModeHandlers[];
/* D_800C20BC */
extern Callback g_BossEnemy3ModeHandlers[];

u8 Battle_IsEnemyBlocked(void);

#endif
