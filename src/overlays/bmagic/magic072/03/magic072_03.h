#ifndef OVERLAY_BMAGIC_MAGIC072_03_H
#define OVERLAY_BMAGIC_MAGIC072_03_H

/* The bmagic/magic072/03 overlay (Restore). Only this image includes the file. */

/* The sparkle type this image spawns. */
#define EFFECT_SPARKLE_TYPE BMAGIC_SPARKLE_RESTORE

#include "overlays/bmagic/shared/sparkle.h"

/* D_801F01B0 */
extern void (*g_BMagicSparkleRecordModeRoutines[])(void);
extern MagicModule g_BMagicModule;

#endif
