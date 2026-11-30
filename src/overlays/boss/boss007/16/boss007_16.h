#ifndef OVERLAY_BOSS_BOSS007_16_H
#define OVERLAY_BOSS_BOSS007_16_H

/* The boss/boss007/16 overlay. */

#include "overlays/boss/boss.h"

extern u8       D_800C1D78[];
extern u8       D_800C1D84[];
extern u16      D_800C1D90[];
extern u16      D_800C1D98[];
/* D_800C1DA0 */
extern Callback g_BossModeRoutines[];
/* D_800C1DD0 */
extern Callback g_BossEnemyScriptModeRoutines[];
/* D_800C1DDC */
extern Callback g_BossModeEnemy2Routines[];
/* D_800C1E0C */
extern Callback g_BossEnemyScriptEnemy2ModeRoutines[];
/* The text buffer SYS_CopyString fills with an ability name. */
extern s32      D_80149298;
extern u16      g_BossEnemyActions[];
extern u8       g_BossEnemyScript[];
/* The battle cell base is declared by src/overlays/battle/battle.h; this overlay only clears the halfword at +0x4. */

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss007+16.toml. */

/* The enemy-work mode dispatch each installer publishes at unk_E4. */
/* func_800C18BC */
void Boss_EnemyScriptMode(s32 mode);
/* func_800C19B4 */
void Boss_EnemyScriptModeEnemy2(s32 mode);

#endif
