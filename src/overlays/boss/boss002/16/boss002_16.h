#ifndef OVERLAY_BOSS_BOSS002_16_H
#define OVERLAY_BOSS_BOSS002_16_H

/* The boss/boss002/16 overlay. */

#include "overlays/boss/boss.h"

extern u8  D_800C1F9C[];
extern u16 D_800C1FAC[];
extern u16 D_800C1FB4[];
/* D_801EB630 */

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss002+16.toml. */

/* func_800AC7D0 */
s32 Battle_FindActorByEntry(s32 entry_id);

void Boss_DoNothing(void);

void Battle_EnemyRunHPChange(void);

#endif
