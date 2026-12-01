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
s32 Battle_FindActorByEntry(u8 entry_id);
/* The enemy-work mode dispatch each installer publishes at script_handler. */
/* sig-kept: the retail caller tests the result unextended; the engine's s8 return adds an sll/sra. */
s32 Actor_Run(s32 entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 landing_flags);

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
