#ifndef OVERLAY_BOSS_BOSS034_16_H
#define OVERLAY_BOSS_BOSS034_16_H

/* The boss/boss034/16 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

/* This boss's bits of g_Battle.boss_flags, each set once. */
typedef enum Boss034Flags {
    BOSS034_FLAG_FIRST_TURN_INSERTED = 1 << 0,
    BOSS034_FLAG_WERETIGER_GRANTED   = 1 << 1,
} Boss034Flags;

extern u8       D_800C26B8[];
extern u16      D_800C26C4[];
extern Callback D_800C2714[];
extern u8       D_800C2778;
extern u8       D_80181B14;

void Boss_DoNothing(void);
void Boss_DoNothing_800C1D98(void);
void Boss_DoNothing_800C1DA8(void);
void Boss_StepScriptAnimation(void);
void func_800C1940(void);
void func_800C199C(void);
void func_800C1A78(void);
void func_800C1B40(void);
void func_800C1C44(void);
void func_800C1CBC(void);
void Boss_DoNothing_800C1E90(void);
void Boss_DoNothing_800C1E98(void);
void Boss_DoNothing_800C1EA0(void);

void Battle_EnemyRunHPChange(void);

void Battle_InsertTurnFirst();
#endif
