#ifndef OVERLAY_BMAGIC_MAGIC009_03_H
#define OVERLAY_BMAGIC_MAGIC009_03_H

/* The bmagic/magic009/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The timer reloads from the second table. */
#define EFFECT_TIMER_RELOAD func_800B0058

extern StepRoutines5 D_801EEC04;

/* D_801EEC18 */
extern StepRoutines4 g_BMagicChlorineCopyStepRoutines;
extern Callback      D_801EF8A4[];
/* The per-ticker position offset BMagic_ChlorineCloudStart adds to the selected actor. */
extern Vec3S32       D_801EF8B0[];
extern MagicModule   g_BMagicModule;

/* func_801EF3B8 */
void BMagic_ChlorineCloudDraw(void);

#endif
