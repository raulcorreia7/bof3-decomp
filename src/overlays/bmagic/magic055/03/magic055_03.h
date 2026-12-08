#ifndef OVERLAY_BMAGIC_MAGIC055_03_H
#define OVERLAY_BMAGIC_MAGIC055_03_H

/* The bmagic/magic055/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/shared/ring.h"

void BMagic_RingStart(void);
void BMagic_RingExpand(void);
void BMagic_RingEnd(void);
void BMagic_RingBandWait(void);
void BMagic_RingBandShrink(void);
void BMagic_RingBandEnd(void);
void BMagic_RingBandFade(void);

#endif
