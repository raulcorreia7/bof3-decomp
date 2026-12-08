#ifndef OVERLAY_BMAGIC_MAGIC138_03_H
#define OVERLAY_BMAGIC_MAGIC138_03_H

/* The bmagic/magic138/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern u16 g_BattleEffectPalette[256];

void Effect_TickDownAndClear(void);

void BMagic_MainCannonStart(void);
void BMagic_MainCannonFire(void);
void BMagic_MainCannonEnd(void);

#endif
