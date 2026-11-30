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

extern Callback    D_801F0384[];
extern MagicModule g_BMagicModule;

#endif
