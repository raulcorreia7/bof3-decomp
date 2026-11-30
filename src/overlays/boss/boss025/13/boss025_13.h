#ifndef OVERLAY_BOSS_BOSS025_13_H
#define OVERLAY_BOSS_BOSS025_13_H

/* The boss/boss025/13 overlay. */

#include "overlays/boss/boss.h"
#include "menu/panel.h"

/* The scratchpad work area is a PartyMember record in this image. */

extern u8           D_800C3174[];
extern u8           D_800C3180[];
extern u16          D_800C318C[];
extern u16          D_800C3194[];
/* D_800C319C */
extern Callback     g_BossModeRoutines[];
/* D_800C31CC */
extern Callback     g_BossStepRoutines[];
extern Callback     D_800C31E4[];
extern Callback     D_800C31F0[];
extern Callback     D_800C3220[];
extern Callback     D_800C3238[];
extern Callback     D_800C3244[];
extern Callback     D_800C3274[];
extern Callback     D_800C327C[];
extern Callback     D_800C3294[];
extern Callback     D_800C32A0[];
extern u8           D_800C32B4;
extern u8           D_800C32B8;
extern u16          D_80145F18;
/* The word at g_Battle.scroll_dir: its bytes are the scroll direction, g_Battle.boss_flags, D_801462EE and g_Battle.selection_latch. func_800C1E34 tests the boss flag bits 3 and 5 together through it. */
extern u16          D_801462E8;
extern u32          D_801462EC;
extern volatile u8  D_80146322;
extern EnemyBattler D_801EB748[];
extern u8           D_801FE4E4;
extern u8           D_801FE4EC[];

void func_800C1A68(u8 index);
/* func_800C1D2C */
void Boss_EnemyScriptModeEnemy2(s32 mode);
/* func_800C20F0 */
void Boss_EnemyScriptModeEnemy3(s32 mode);
u8   func_800C2208(u32 mode);
void func_800C2634(void);
void func_800C2680(void);

extern u8       D_800C184C[];
extern u8       D_800C32A8[];
extern u32      D_801463D0;
extern u16      D_801EB6C4;
extern u8       D_801EB724;
extern u8       D_801EB725;
extern u32      D_801EB730;
extern Callback g_BossEnemy2ModeRoutines[];
extern Callback g_BossEnemy2StepRoutines[];
extern Callback g_BossEnemyScriptEnemy2ModeRoutines[];
extern Callback g_BossEnemy3ModeRoutines[];
extern Callback g_BossEnemy3StepRoutines[];
extern Callback g_BossEnemyScriptEnemy3ModeRoutines[];
extern Callback g_BossEnemy4ModeRoutines[];

#endif
