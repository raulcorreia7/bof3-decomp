#ifndef OVERLAY_BOSS_BOSS021_16_H
#define OVERLAY_BOSS_BOSS021_16_H

/* The boss/boss021/16 overlay. */

#include "overlays/boss/boss.h"

/* g_BossEmitaiEnemyScript */
extern u8            g_BossEmitaiEnemyScript[];
/* D_800C1CBC */
extern u8            g_BossGolemScripts[];
extern u16           g_BossEnemyActions[];
/* D_800C1CD0 */
extern u16           g_BossGolemSoundIds[];
extern u8            g_BossEnemyScript[];
/* D_800C1D2C */
extern GuestCallback g_BossGolemModeHandlers[];
/* D_800C1D5C */
extern GuestCallback g_BossGolemScriptHandlers[];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss021+16.toml. */

/* The enemy-work mode dispatch each installer publishes at script_handler. */

void Boss_DoNothing(void);

void Battle_EnemyRunHPChange(void);

#endif
