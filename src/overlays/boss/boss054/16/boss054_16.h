#ifndef OVERLAY_BOSS_BOSS054_16_H
#define OVERLAY_BOSS_BOSS054_16_H

/* The boss/boss054/16 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/boss/boss.h"
#include "overlays/battle/battle.h"
#include "battle/records.h"

typedef struct Boss054ModeRoutines {
    Callback modes[10];
} Boss054ModeRoutines;

ASSERT_OFFSET(Boss054ModeRoutines, modes, 0x00);
ASSERT_SIZE(Boss054ModeRoutines, 0x28);

extern Boss054ModeRoutines D_800C1804;

extern StepRoutines3 D_800C182C;
extern u8            D_800C2078[];
extern u16           D_800C2084[];
/* D_800C2090 */
extern Callback      g_BossModeRoutines[];
/* D_800C20C0 */
extern Callback      g_BossEnemyScriptModeRoutines[];

/* func_800C18E0 */
void Boss_EnemyScriptMode(s32 mode);
void func_800C1D7C(void);

extern BattleEffect* D_801EC2E0;
extern u8            g_BossEnemyScript[];
extern Callback      g_BossEnemyActions[];

#endif
