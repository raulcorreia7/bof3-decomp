#ifndef OVERLAY_BMAGIC_MAGIC038_03_H
#define OVERLAY_BMAGIC_MAGIC038_03_H

/* The bmagic/magic038/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EF9A8 */
extern Callback g_BMagicWarShoutMoteHandlers[];

/* The script each piece of the effect runs, indexed by its ticker (param 0x0B). */
extern u8 D_801EF9C0[];

void BMagic_DispatchEffectStepAt11(void);
void BMagic_WarShoutMoteRun(void);

#endif
