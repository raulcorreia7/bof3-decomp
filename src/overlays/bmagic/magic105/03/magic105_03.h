#ifndef OVERLAY_BMAGIC_MAGIC105_03_H
#define OVERLAY_BMAGIC_MAGIC105_03_H

/* The bmagic/magic105/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

typedef struct BMagicKyrieOrbStepHandlers {
    GuestCallback steps[4];
} BMagicKyrieOrbStepHandlers;

ASSERT_SIZE(BMagicKyrieOrbStepHandlers, 0x10);

/* D_801EEC04 */
extern BMagicKyrieOrbStepHandlers g_BMagicKyrieModeHandlers;
/* The x/y speed pairs the step indexes by the work counter. */
extern s16                        D_801F004C[];
/* D_801F004E */
extern s16                        g_BMagicKyrieWaveOffsets[];
/* The ray colours the work counter picks: red, green and blue per row. */
extern u8                         D_801F005C[][3];
/* The step handlers the bank-swap runner dispatches. */
/* D_801F0078 */
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect               D_801F00A0[];
#define BMAGIC_EFFECT_SLOTS D_801F00A0
#define BMAGIC_EFFECT_COUNT 64

/* The sprite cell sizes the cell record picks with its low nibble: width and height. */
extern u8 g_BMagicKyrieSpriteSizes[][2];

void BMagic_KyrieOrbPlace(void);
void BMagic_KyrieOrbEmit(void);
void BMagic_KyrieOrbHold(void);
void Effect_TickOnZeroTick(void);
void BMagic_KyrieOrbUpdate(void);
void BMagic_KyrieMoteUpdate(void);

#endif
