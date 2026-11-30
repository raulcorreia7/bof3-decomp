#ifndef OVERLAY_BOSS_BOSS013_16_H
#define OVERLAY_BOSS_BOSS013_16_H

/* The boss/boss013/16 overlay. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

extern u8          D_800C25D8;
extern u8          D_800C25E4;
extern u8          D_800C25F0[];
extern u8          D_800C25FC;
extern u16         D_800C2608;
extern u16         D_800C2610;
extern u16         D_800C2618[];
/* D_800C2620 */
extern Callback    g_BossModeRoutines[];
extern Callback    D_800C2650[];
extern Callback    D_800C265C[];
/* D_800C268C */
extern Callback    g_BossEnemyScriptModeRoutines[];
/* D_800C2698 */
extern Callback    g_BossModeEnemy2Routines[];
extern Callback    D_800C26C8[];
extern Callback    D_800C26D4[];
extern u8          D_800C26E0;
extern u8          D_80146322;
/* The selection-type byte: battle/records.h names the cell as g_Battle.active_battler but declares only the 6375 byte. */
extern u8          D_80181B11;
extern PartyMember D_801EB860;
extern Callback    g_BossEnemy2StepRoutines[];
extern Callback    g_BossEnemyScriptEnemy2ModeRoutines[];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss013+16.toml. */

u8   func_800C2138(u32 mode);
void func_800C2348(void);
void func_800C243C(void);

/* func_800C18FC */
void func_800C18FC(s32 mode);

/* func_800C1B14 */
void Boss_EnemyScriptMode(s32 mode);

/* func_800C1E58 */
void Boss_EnemyScriptModeEnemy2(s32 mode);

#endif
