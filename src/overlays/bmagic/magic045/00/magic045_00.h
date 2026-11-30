#ifndef OVERLAY_BMAGIC_MAGIC045_00_H
#define OVERLAY_BMAGIC_MAGIC045_00_H

/* The bmagic/magic045/00 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EF8DC */
extern Callback    g_BMagicBoneDartShaftRoutines[];
/* D_801EF8EC */
extern Callback    g_BMagicBoneDartShadowRoutines[];
extern MagicModule g_BMagicModule;

/* func_800AF3A0 */
void Battle_StepRangeToward(VECTOR pos, s16 step);

#endif
