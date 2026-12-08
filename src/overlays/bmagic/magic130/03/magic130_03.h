#ifndef OVERLAY_BMAGIC_MAGIC130_03_H
#define OVERLAY_BMAGIC_MAGIC130_03_H

/* The bmagic/magic130/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EFA5C */
extern u16 g_BMagicVenomSpriteWidths[];

/* func_801EF1E0 */
void BMagic_VenomSpriteFade(void);

void BMagic_VenomStart(void);
void Effect_RequestTargetOnTimerZero(void);

#endif
