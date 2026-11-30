#ifndef OVERLAY_BOSS_BOSS032_16_H
#define OVERLAY_BOSS_BOSS032_16_H

/* The boss/boss032/16 overlay. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

#define g_CurrentActor ((void*)g_CurrentActor)

/* D_800C1C2C */
extern u8       g_BossEnemyScript[];
/* D_800C1C38 */
extern u16      g_BossEnemyActions[];
/* D_800C1C40 */
extern Callback g_BossModeRoutines[];
/* D_800C1C70 */
extern Callback g_BossStepRoutines[];
/* D_800C1C88 */
extern Callback g_BossEnemyScriptModeRoutines[];

/* func_800C1978 */
void Boss_EnemyScriptMode(s32 mode);

#endif
