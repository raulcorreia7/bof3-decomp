#ifndef OVERLAY_BMAGIC_MAGIC041_03_H
#define OVERLAY_BMAGIC_MAGIC041_03_H

/* The bmagic/magic041/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern StepHandlers6 D_801EEC04;

/* D_801EEC1C */
extern StepHandlers3 g_BMagicBerserkRingStepHandlers;

/* D_801EEC28 */
extern StepHandlers4 g_BMagicBerserkGlowStepHandlers;

void BMagic_BerserkRingGrow(void);
void Effect_CountUpByTwoAndStep(void);
void Effect_NextStepOnLastTick(void);
void Effect_TickOnTimerZero(void);
void func_801EF27C(void);
void func_801EF358(void);
void func_801EF484(void);

void BMagic_BerserkGlowRun(void);
void BMagic_BerserkRingRun(void);

#endif
