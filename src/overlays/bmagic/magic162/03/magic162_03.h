#ifndef OVERLAY_BMAGIC_MAGIC162_03_H
#define OVERLAY_BMAGIC_MAGIC162_03_H

/* The bmagic/magic162/03 overlay (Transfer). Only this image includes the file. */

/* The sparkle type this image spawns. */
#define EFFECT_SPARKLE_TYPE BMAGIC_SPARKLE_TRANSFER

#include "overlays/bmagic/shared/sparkle.h"

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
#define BMAGIC_EFFECT_SLOTS g_BMagicSparkles
#define BMAGIC_EFFECT_COUNT EFFECT_SPARKLE_COUNT

void BMagic_SparkleInitQueueSound(void);
void Effect_ReplacePaletteFade(void);
void Effect_BrightenPalette(void);
void Effect_SparkleWait(void);
void Effect_FadePaletteOut(void);
void Effect_SparkleLaunch(void);
void Effect_SparkleGrow(void);
void Effect_SparkleFade(void);
void Effect_SparkleStep(void);

#endif
