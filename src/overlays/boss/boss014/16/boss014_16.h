#ifndef OVERLAY_BOSS_BOSS014_16_H
#define OVERLAY_BOSS_BOSS014_16_H

/* The boss/boss014/16 overlay. */

#include "overlays/boss/boss.h"

#define BOSS_ENEMY_SCRIPT    g_BossEnemyScripts
#define BOSS_ENEMY_STEP_DATA D_800C1B3C

/* D_800C1B28 */
extern u8  g_BossEnemyScripts[];
/* D_800C1B34 */
extern u16 g_BossEnemyActions[];
extern u16 D_800C1B3C[];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss014+16.toml. */

/* The enemy-work mode dispatch each installer publishes at script_handler. */

/* D_800C1B80 */
extern Callback g_BossPartnerModeHandlers[];
/* D_800C1BB0 */
extern Callback g_BossPartnerScriptHandlers[];

void Boss_DoNothing(void);

#endif
