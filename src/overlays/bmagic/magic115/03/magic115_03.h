#ifndef OVERLAY_BMAGIC_MAGIC115_03_H
#define OVERLAY_BMAGIC_MAGIC115_03_H

/* The bmagic/magic115/03 overlay. Only this image includes the file. */

/* The scratchpad base here is the 32-bit word the effect angles orbit on. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern BMagicCastStepHandlers g_BMagicOverlayModeHandlers;

void BMagic_RemedyStart(void);
void BMagic_RemedyTintUp(void);
void BMagic_RemedyFadeOut(void);

#endif
