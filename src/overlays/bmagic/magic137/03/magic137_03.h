#ifndef OVERLAY_BMAGIC_MAGIC137_03_H
#define OVERLAY_BMAGIC_MAGIC137_03_H

/* The bmagic/magic137/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"
#include "sys/exe.h"

extern StepHandlers3 D_801EEC10;

/* func_801EF3B0 */
void Effect_SetFacingMatrix(void);

extern Callback    D_801F0104[];
extern MagicModule g_BMagicModule;
/* func_801EFDF8 */
void               BMagic_CoronaFlashDraw(void);

#endif
