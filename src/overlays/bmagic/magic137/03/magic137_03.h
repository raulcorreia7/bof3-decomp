#ifndef OVERLAY_BMAGIC_MAGIC137_03_H
#define OVERLAY_BMAGIC_MAGIC137_03_H

/* The bmagic/magic137/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"
#include "sys/exe.h"

extern const StepHandlers3 D_801EEC10;

extern Callback D_801F0104[];

void BMagic_ChillRayGrow(void);
void BMagic_CoronaRayStart(void);
void Effect_ArmCounterNextStep(void);
void Effect_CountDownAndStep(void);
void Effect_CountUpAndStep(void);
void Effect_DispatchStep(void);
void Effect_Drift(void);
void Effect_TickOnTimerZero(void);
void func_801EF018(void);
void func_801EF21C(void);
void func_801EFC58(void);

#endif
