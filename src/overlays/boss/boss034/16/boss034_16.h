#ifndef OVERLAY_BOSS_BOSS034_16_H
#define OVERLAY_BOSS_BOSS034_16_H

/* The boss/boss034/16 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

/* This boss's bits of g_Battle.boss_flags, each set once. */
typedef enum Boss034Flags {
    BOSS034_FLAG_FIRST_TURN_INSERTED = 1 << 0,
    BOSS034_FLAG_WERETIGER_GRANTED   = 1 << 1,
} Boss034Flags;

extern u8       D_800C26B8[];
extern u16      D_800C26C4[];
extern Callback D_800C2714[];
/* D_800C2730 */
extern Callback g_BossEnemyScriptModeRoutines[];
extern Callback D_800C273C[];
extern Callback D_800C276C[];
extern u8       D_800C2778;
extern u8       D_80181B14;
extern Callback g_BossModeRoutines[];
extern Callback g_BossStepRoutines[];
extern Callback g_BossEnemy2ModeRoutines[];
extern Callback g_BossEnemyScriptEnemy2ModeRoutines[];

/* func_800C1D60 */
void Boss_EnemyScriptMode(s32 mode);
u8   func_800C1F30(u32 mode);
void func_800C20A8(void);
void func_800C22D0(void);

/* func_800C1E58 */
void Boss_EnemyScriptModeEnemy2(s32 mode);

#endif
