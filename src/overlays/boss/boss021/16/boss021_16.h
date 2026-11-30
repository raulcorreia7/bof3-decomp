#ifndef OVERLAY_BOSS_BOSS021_16_H
#define OVERLAY_BOSS_BOSS021_16_H

/* The boss/boss021/16 overlay. */

#include "overlays/boss/boss.h"

/* g_BossEmitaiEnemyScript */
extern u8       g_BossEmitaiEnemyScript[];
extern u8       D_800C1CBC[];
extern u16      D_800C1CC8[];
extern u16      D_800C1CD0[];
extern Callback g_BossEnemyScriptEnemy2Handlers[];
extern u16      g_BossEnemyActions[];
extern u8       g_BossEnemyScript[];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss021+16.toml. */

/* The enemy-work mode dispatch each installer publishes at script_handler. */

#endif
