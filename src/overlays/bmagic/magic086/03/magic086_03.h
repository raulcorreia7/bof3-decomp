#ifndef OVERLAY_BMAGIC_MAGIC086_03_H
#define OVERLAY_BMAGIC_MAGIC086_03_H

/* The bmagic/magic086/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern StepHandlers6 D_801EEC04;
/* The first scratchpad word: the ring radius BMagic_BarrierDiscDraw stages. */
extern s32           D_1F800000_WORD[];
/* g_BMagicBarrierDiscStepHandlers */
/* D_801F0360 */
extern Callback      g_BMagicBarrierDiscStepHandlers[];

/* g_BMagicBarrierRingStepHandlers */
/* D_801F036C */
extern Callback g_BMagicBarrierRingStepHandlers[];

extern Callback D_801F0384[];

void BMagic_BarrierDiscEnd(void);
void BMagic_BarrierDiscGrow(void);
void BMagic_BarrierDiscWait(void);
void BMagic_BarrierRingEnd(void);
void BMagic_BarrierRingGrow(void);
void BMagic_BarrierRingHold(void);
void BMagic_BarrierRingShrink(void);
void BMagic_BarrierSparkFall(void);
void BMagic_BarrierSparkWait(void);
void Effect_CountDownTickerAndStep(void);
void Effect_CountUpAndStep(void);
void Effect_NextStepOnLastTick(void);

#endif
