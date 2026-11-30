#ifndef OVERLAY_BOSS_BOSS051_16_H
#define OVERLAY_BOSS_BOSS051_16_H

/* The boss/boss051/16 overlay. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

#include "game/enemy.h"
#include "overlays/battle/battle.h"

extern Callback D_800C1804[];
/* D_800C1DB0 */
extern u8       g_BossEnemyScript[];
/* D_800C1DBC */
extern u16      g_BossEnemyActions[];
/* D_800C1DC4 */
extern Callback g_BossModeHandlers[];
/* D_800C1DF4 */
extern Callback g_BossStepHandlers[];
/* D_800C1DFC */
extern Callback g_BossEnemyScriptModeHandlers[];

#endif
