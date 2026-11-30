#ifndef OVERLAY_BOSS_BOSS015_16_H
#define OVERLAY_BOSS_BOSS015_16_H

/* The boss/boss015/16 overlay. */

#include "overlays/boss/boss.h"

extern u8       D_800C199C[];
extern u16      D_800C19A8[];
/* D_800C19B0 */
extern Callback g_BossModeRoutines[];
/* D_800C19E0 */
extern Callback g_BossEnemyScriptModeRoutines[];
extern u16      g_BossEnemyActions[];
extern u8       g_BossEnemyScript[];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss015+16.toml. */

/* The enemy-work mode dispatch each installer publishes at unk_E4. */
/* func_800C18A0 */
void Boss_EnemyScriptMode(s32 mode);

#endif
