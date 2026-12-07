#ifndef OVERLAY_BMAGIC_MAGIC068_03_H
#define OVERLAY_BMAGIC_MAGIC068_03_H

/* The bmagic/magic068/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern u8                       D_801EC2E4;
/* D_801EEC04 */
extern BMagicEffectStepHandlers g_BMagicOverlayModeHandlers;
/* The Foretell score bonus, indexed by the standing party count less the standing enemy count. */
/* D_801EFC9F */
extern s8                       g_BMagicForetellCountBias[];
extern u16                      D_801EFCA4[][3];

void func_801DE8C0(s8 index, s8 record_type, u8* text);

#endif
