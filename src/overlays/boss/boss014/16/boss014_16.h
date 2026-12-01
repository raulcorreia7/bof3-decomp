#ifndef OVERLAY_BOSS_BOSS014_16_H
#define OVERLAY_BOSS_BOSS014_16_H

/* The boss/boss014/16 overlay. */

#include "overlays/boss/boss.h"

#define BOSS_ENEMY_SCRIPT    D_800C1B28
#define BOSS_ENEMY_STEP_DATA D_800C1B3C

extern u8  D_800C1B28[];
/* D_800C1B34 */
extern u16 g_BossEnemyActions[];
extern u16 D_800C1B3C[];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss014+16.toml. */

/* The enemy-work mode dispatch each installer publishes at script_handler. */

extern Callback D_800C1B80[];
extern Callback D_800C1BB0[];

void Boss_DoNothing(void);
void Boss_DoNothing_800C18E0(void);
void Boss_DoNothing_800C18E8(void);
void Boss_DoNothing_800C19D0(void);
void Boss_DoNothing_800C19D8(void);
void Boss_DoNothing_800C19E0(void);

#endif
