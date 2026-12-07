#ifndef OVERLAY_BOSS_BOSS012_16_H
#define OVERLAY_BOSS_BOSS012_16_H

/* The boss/boss012/16 overlay. */

#include "overlays/boss/boss.h"

/* D_800C1E14 */
extern u8       g_BossBalioSunderEnemyScript[];
/* D_800C1E20 */
extern u16      g_BossBalioSunderEnemyActions[];
/* D_800C1E64 */
extern u8       g_BossBalioSunderPaletteAnimation[];
/* D_800C1EBC */
extern Callback g_BossBalioSunderDeathStepHandlers[];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss012+16.toml. */

/* Boss_BalioSunderDeathDrawFade */

#endif
