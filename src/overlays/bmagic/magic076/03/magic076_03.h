#ifndef OVERLAY_BMAGIC_MAGIC076_03_H
#define OVERLAY_BMAGIC_MAGIC076_03_H

/* The bmagic/magic076/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern s16 D_1F800004;

typedef struct BMagicReviveStepHandlers {
    Callback steps[6];
} BMagicReviveStepHandlers;

ASSERT_SIZE(BMagicReviveStepHandlers, 0x18);

extern BMagicReviveStepHandlers          D_801EEC04;
extern const BMagicDrawRingsStepHandlers D_801EEC1C;
/* The number of effects each type spawns. */
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect                      D_801F04A4[];
#define BMAGIC_EFFECT_SLOTS D_801F04A4
#define BMAGIC_EFFECT_COUNT 64

/* func_801EF2E8 */
u8   BMagic_ActionIsNotRaiseDead(void);
/* func_801EF8A8 */
void BMagic_DispatchEffectModeAt6(void);

void BMagic_ReviveStart(void);
void Effect_BrightenPalette(void);
void Effect_DarkenPalette(void);
void Effect_NextStep(void);
void Effect_PreparePalette(void);
void Effect_CountDownAndStep(void);
void Effect_TickOnTimerZero(void);

#endif
