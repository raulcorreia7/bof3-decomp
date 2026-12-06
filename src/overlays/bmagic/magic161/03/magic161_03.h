#ifndef OVERLAY_BMAGIC_MAGIC161_03_H
#define OVERLAY_BMAGIC_MAGIC161_03_H

/* The bmagic/magic161/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC10 */
extern const StepHandlers5 g_BMagicTimedBlowCopyStepHandlers;

void BMagic_TimedBlowCopyFlash(void);
void BMagic_TimedBlowCopyStrike(void);
void Effect_End(void);
void Effect_LowerTickerStepOnReady(void);
void Effect_SetDuration(void);

#endif
