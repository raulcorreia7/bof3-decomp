#ifndef OVERLAY_BOSS_BOSS021_16_H
#define OVERLAY_BOSS_BOSS021_16_H

/* The boss/boss021/16 overlay. */

#include "overlays/boss/boss.h"

/* g_BossEmitaiEnemyScript */
extern u8  g_BossEmitaiEnemyScript[];
/* D_800C1CBC */
extern u8  g_BossPartnerScripts[];
extern u16 g_BossEnemyActions[];
/* D_800C1CD0 */
extern u16 g_BossPartnerSoundIds[];
extern u8  g_BossEnemyScript[];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss021+16.toml. */

/* The enemy-work mode dispatch each installer publishes at script_handler. */

void Boss_DoNothing(void);

void Battle_EnemyRunHPChange(void);

#endif
