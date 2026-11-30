#ifndef OVERLAY_BMAGIC_MAGIC100_03_H
#define OVERLAY_BMAGIC_MAGIC100_03_H

/* The bmagic/magic100/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The step handlers the module runner dispatches. */
/* D_801EFDD0 */
extern Callback    g_BMagicCycloneFunnelTaskRoutines[];
extern MagicModule g_BMagicModule;

void func_801EF434(void);
/* func_801EF4E8 */
void BMagic_CycloneFunnelDraw(void);
void func_801EF8E8(void);
/* func_801EF9D4 */
void BMagic_CycloneFunnelDrawGround(void);

#endif
