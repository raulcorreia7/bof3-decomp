#ifndef OVERLAY_BMAGIC_MAGIC117_00_H
#define OVERLAY_BMAGIC_MAGIC117_00_H

/* The bmagic/magic117/00 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* Battle flag and the request hand-off these overlays toggle. */
/* D_801EEC04 */
extern BMagicRingStepHandlers g_BMagicOverlayModeHandlers;

void Effect_StartPaletteFade(void);

void BMagic_RestTintSet(void);
void Effect_BrightenPalette(void);
void BMagic_RestDim(void);
void Effect_PlayOnce(void);

#endif
