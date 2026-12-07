#ifndef OVERLAY_BMAGIC_MAGIC041_03_H
#define OVERLAY_BMAGIC_MAGIC041_03_H

/* The bmagic/magic041/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers;

void Effect_CountUpByTwoAndStep(void);
void Effect_NextStepOnLastTick(void);
void Effect_TickOnTimerZero(void);

#endif

/* func_801EF27C */
void BMagic_BerserkRingStart(void);
