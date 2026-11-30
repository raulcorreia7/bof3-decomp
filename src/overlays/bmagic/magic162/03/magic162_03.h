#ifndef OVERLAY_BMAGIC_MAGIC162_03_H
#define OVERLAY_BMAGIC_MAGIC162_03_H

/* The bmagic/magic162/03 overlay (Transfer). Only this image includes the file. */

/* The sparkle type this image spawns. */
#define EFFECT_SPARKLE_TYPE BMAGIC_SPARKLE_TRANSFER

#include "overlays/bmagic/shared/sparkle.h"

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
#define BMAGIC_EFFECT_SLOTS g_BMagicSparkles
#define BMAGIC_EFFECT_COUNT EFFECT_SPARKLE_COUNT

extern MagicModule g_BMagicModule;

#endif
