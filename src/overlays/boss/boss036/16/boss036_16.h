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
extern Callback g_BossModeRoutines[];
/* D_800C2064 */
extern Callback g_BossStepRoutines[];
extern Callback D_800C206C[];
/* D_800C2074 */
extern Callback g_BossEnemyScriptModeRoutines[];
extern Callback D_800C2080[];
extern Callback D_800C20B0[];
extern Callback D_800C20BC[];
extern Callback g_BossEnemy2ModeRoutines[];
extern Callback g_BossEnemyScriptEnemy2ModeRoutines[];
extern Callback g_BossEnemy3ModeRoutines[];

u8   Battle_IsEnemyBlocked(void);
/* func_800C1B24 */
void Boss_EnemyScriptMode(s32 mode);
/* func_800C1D40 */
void Boss_EnemyScriptModeEnemy2(s32 mode);

#endif
