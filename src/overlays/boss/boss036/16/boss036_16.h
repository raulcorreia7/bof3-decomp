#ifndef OVERLAY_BOSS_BOSS036_16_H
#define OVERLAY_BOSS_BOSS036_16_H

/* The boss/boss036/16 overlay. */

#include "overlays/boss/boss.h"
#include "overlays/battle/battle.h"

/* The scratchpad work area is a PartyMember record in this image. */

extern Callback D_800C1804[];
extern u8       D_800C2020[];
extern u16      D_800C202C[];

u8 Battle_IsEnemyBlocked(void);

void Boss_DoNothing(void);
void Boss_DoNothing_800C1B64(void);
void func_800C18FC(void);
void func_800C1980(void);
void func_800C1A98(void);
void func_800C1AE8(void);
void func_800C1B6C(void);

#endif
