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

void Boss_DoNothing_800C1AA0(void);
void func_800C18E4(void);
void func_800C191C(void);
void func_800C1A00(void);
void func_800C1A4C(void);
void Boss_DoNothing(void);
void Boss_DoNothing_800C1C48(void);
void Boss_DoNothing_800C1C50(void);
void Boss_DoNothing_800C1D38(void);
void Boss_DoNothing_800C1D40(void);
void Boss_DoNothing_800C1D48(void);

void Battle_EnemyRunHPChange(void);

#endif
