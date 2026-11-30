#ifndef OVERLAY_BMAGIC_MAGIC071_03_H
#define OVERLAY_BMAGIC_MAGIC071_03_H

/* The bmagic/magic071/03 overlay (Healing Herb, Rejuvenate). Only this image includes the file. */

/* The sparkle type this image spawns. */
#define EFFECT_SPARKLE_TYPE BMAGIC_SPARKLE_REJUVENATE

#include "overlays/bmagic/shared/sparkle.h"

/* D_801F01B0 */
extern void (*g_BMagicSparkleRecordModeRoutines[])(void);
extern MagicModule g_BMagicModule;

#endif
