#ifndef OVERLAY_BOSS_BOSS054_16_H
#define OVERLAY_BOSS_BOSS054_16_H

/* The boss/boss054/16 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/boss/boss.h"
#include "overlays/battle/battle.h"
#include "battle/records.h"

typedef struct Boss054ModeRoutines {
    Callback modes[10];
} Boss054ModeRoutines;

ASSERT_OFFSET(Boss054ModeRoutines, modes, 0x00);
ASSERT_SIZE(Boss054ModeRoutines, 0x28);

extern Boss054ModeRoutines D_800C1804;

#define BOSS054_EFFECT_STEP_COUNT 3

typedef struct BossEffect054StepRoutines {
    Callback steps[BOSS054_EFFECT_STEP_COUNT];
} BossEffect054StepRoutines;

extern BossEffect054StepRoutines D_800C182C;
extern u8                        D_800C2078[];
extern u16                       D_800C2084[];
extern Callback                  D_800C2090[];
extern Callback                  D_800C20C0[];

void func_800C18E0(s32 mode);
void func_800C1D7C(void);

extern BattleEffect* D_801EC2E0;

#endif
