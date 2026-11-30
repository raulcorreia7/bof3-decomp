#ifndef OVERLAY_BOSS_BOSS017_16_H
#define OVERLAY_BOSS_BOSS017_16_H

/* The boss/boss017/16 overlay. */

#include "overlays/boss/boss.h"

extern u16      D_800C1A94[];
/* D_800C1AAC */
extern Callback g_BossModeRoutines[];
/* D_800C1AF4 */
extern Callback g_BossEnemyScriptModeRoutines[];
extern Callback g_BossStepRoutines[];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss017+16.toml. */

/* The enemy-work mode dispatch each installer publishes at unk_E4. */

#endif
