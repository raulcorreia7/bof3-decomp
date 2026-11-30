#ifndef OVERLAY_BOSS_BOSS001_13_H
#define OVERLAY_BOSS_BOSS001_13_H

/* The boss/boss001/13 overlay. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

extern u8           D_800C217C[];
extern u8           D_800C2188;
extern u8           D_800C2194[];
extern u8           D_800C21A0;
extern u16          D_800C21AC[];
extern u16          D_800C21B4[];
/* D_800C21EC */
extern Callback     g_BossStepRoutines[];
extern Callback     D_800C2204[];
extern Callback     D_800C2210[];
extern Callback     D_800C221C[];
/* D_800C224C */
extern Callback     g_BossStep2Routines[];
/* D_800C2264 */
extern Callback     g_BossStep3Routines[];
/* D_800C2270 */
extern Callback     g_BossEnemyScriptModeRoutines[];
/* Battle RAM cell cleared by the mode start; the block around it belongs to include/battle/records.h, which does not name this halfword yet. */
extern volatile u16 D_801463BE;
extern Callback     g_BossModeRoutines[];
/* D_801EB630 */

/* The three battle hooks the image installs; the addresses are in config/symbols/emi+boss+boss001+13.toml. */

/* The enemy-work mode dispatch each installer publishes at unk_E4. */
/* func_800C1E00 */
void Boss_EnemyScriptMode(s32 mode);

/* func_800C1AF0 */
void Boss_EnemyScriptMode_800C1AF0(s32 mode);

#endif
