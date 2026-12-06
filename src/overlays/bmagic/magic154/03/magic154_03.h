#ifndef OVERLAY_BMAGIC_MAGIC154_03_H
#define OVERLAY_BMAGIC_MAGIC154_03_H

/* The bmagic/magic154/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern StepHandlers4 D_801EEC04;

/* D_801EEC14 */
extern const StepHandlers4 g_BMagicMightyChopCopyStepHandlers;

void BMagic_MightyChopBladeGrow(void);
void BMagic_MightyChopBladeUpdate(void);
void BMagic_MightyChopBladeShrink(void);
void BMagic_MightyChopBladeStart(void);
void BMagic_MightyChopCopyUpdate(void);
void func_801EF454(void);

void BMagic_MightyChopCopyPlay(void);
void Effect_End(void);
void Effect_LowerTickerStepOnReady(void);
void Effect_SetDuration(void);

#endif
