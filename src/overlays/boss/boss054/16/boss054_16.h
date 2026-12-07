#ifndef OVERLAY_BOSS_BOSS054_16_H
#define OVERLAY_BOSS_BOSS054_16_H

/* The boss/boss054/16 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/boss/boss.h"
#include "overlays/battle/battle.h"
#include "battle/records.h"

typedef struct Boss054ModeHandlers {
    Callback modes[10];
} Boss054ModeHandlers;

ASSERT_OFFSET(Boss054ModeHandlers, modes, 0x00);
ASSERT_SIZE(Boss054ModeHandlers, 0x28);

typedef struct Boss054StepHandlers {
    Callback steps[3];
} Boss054StepHandlers;

ASSERT_OFFSET(Boss054StepHandlers, steps, 0x00);
ASSERT_SIZE(Boss054StepHandlers, 0x0C);

extern Boss054ModeHandlers D_800C1804;

extern Boss054StepHandlers D_800C182C;
extern u8                  D_800C2078[];
extern u16                 D_800C2084[];

extern BattleEffect* D_801EC2E0;
extern u8            g_BossEnemyScript[];
extern Callback      g_BossEnemyActions[];

#endif
