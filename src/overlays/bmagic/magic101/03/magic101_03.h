#ifndef OVERLAY_BMAGIC_MAGIC101_03_H
#define OVERLAY_BMAGIC_MAGIC101_03_H

/* The bmagic/magic101/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern const StepHandlers5 g_BMagicTyphoonStepHandlers;

extern u16      D_801EFCC0[];
extern u16      D_801EFCE0[];
extern Callback D_801EFCE8[];

void BMagic_TyphoonSpiralGrow(void);
void BMagic_TyphoonSpiralHold(void);
void BMagic_TyphoonSpiralStart(void);
void func_801EF690(void);
void func_801EF700(void);

void BMagic_TyphoonHit(void);
void BMagic_TyphoonStart(void);
void BMagic_TyphoonWait(void);
void Effect_CountDownTimerNextStep(void);

void BMagic_TyphoonSpiralRun(void);

#endif
