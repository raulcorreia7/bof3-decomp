#ifndef OVERLAY_BMAGIC_MAGIC040_03_H
#define OVERLAY_BMAGIC_MAGIC040_03_H

/* The bmagic/magic040/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern StepHandlers4 D_801EEC10;
extern Pos2          D_801EFC74[][2];
extern Pos2          D_801EFCCC[][2];
extern u8            D_801EFD24[];

void BMagic_EnlightenRaysPlace(void);
void Effect_CountDownTimer(void);
void Effect_CountUpAndStepAt32(void);
void Effect_CountUpTimersAndStep(void);

void BMagic_EnlightenRaysRun(void);
void BMagic_EnlightenRingRun(void);

#endif
