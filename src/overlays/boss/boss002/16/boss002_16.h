#ifndef OVERLAY_BOSS_BOSS002_16_H
#define OVERLAY_BOSS_BOSS002_16_H

/* The boss/boss002/16 overlay. */

#include "overlays/boss/boss.h"

extern u8       D_800C1F9C[];
extern u16      D_800C1FAC[];
extern u16      D_800C1FB4[];
/* D_800C1FBC */
extern Callback g_BossModeRoutines[];
/* D_800C1FEC */
extern Callback g_BossStepRoutines[];
/* D_800C1FF4 */
extern Callback g_BossEnemyScriptModeRoutines[];
extern Callback D_800C2000[];
extern Callback D_800C2030[];
extern Callback D_800C2048[];
extern Callback D_800C2054[];
extern Callback D_800C2084[];
extern Callback g_BossEnemy2ModeRoutines[];
extern Callback g_BossEnemy2StepRoutines[];
extern Callback g_BossEnemyScriptEnemy2ModeRoutines[];
extern Callback g_BossEnemy3ModeRoutines[];
extern Callback g_BossEnemyScriptEnemy3ModeRoutines[];
/* D_801EB630 */

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss002+16.toml. */

/* func_800AC7D0 */
s32  Battle_FindActorByEntry(u8 entry_id);
/* The enemy-work mode dispatch each installer publishes at unk_E4. */
/* func_800C19C8 */
void Boss_EnemyScriptMode(s32 mode);
/* func_800C1D00 */
void Boss_EnemyScriptModeEnemy3(s32 mode);
/* sig-kept: the retail caller tests the result unextended; the engine's s8 return adds an sll/sra. */
s32  Actor_Run(s32 entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 landing_flags);

/* func_800C1C08 */
void Boss_EnemyScriptModeEnemy2(s32 mode);

#endif
