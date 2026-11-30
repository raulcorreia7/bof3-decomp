#ifndef OVERLAY_BMAGIC_MAGIC041_03_H
#define OVERLAY_BMAGIC_MAGIC041_03_H

/* The bmagic/magic041/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern StepRoutines6 D_801EEC04;

/* D_801EEC1C */
extern StepRoutines3 g_BMagicBerserkRingStepRoutines;

/* D_801EEC28 */
extern StepRoutines4 g_BMagicBerserkGlowStepRoutines;
extern MagicModule   g_BMagicModule;

/* func_801EF670 */
void BMagic_BerserkRingDraw(void);

#endif
