#ifndef OVERLAY_BOSS_BOSS022_13_H
#define OVERLAY_BOSS_BOSS022_13_H

/* The boss/boss022/13 overlay. */

#include "overlays/boss/boss.h"

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss022+13.toml. */

extern u8       D_800C1B18[];
extern u16      D_800C1B24[];
/* D_800C1B2C */
extern Callback g_BossModeRoutines[];
/* D_800C1B5C */
extern Callback g_BossStepRoutines[];
/* FAKE: g_Game.battle_order as a global of its own; the stores match only through a separate symbol. */
extern u8       g_BattlePartyOrder;
extern Callback g_BossEnemyScriptModeRoutines[];

/* func_800C19B8 */
void Boss_EnemyScriptMode(s32 mode);

#endif
