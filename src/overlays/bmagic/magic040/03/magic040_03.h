#ifndef OVERLAY_BMAGIC_MAGIC040_03_H
#define OVERLAY_BMAGIC_MAGIC040_03_H

/* The bmagic/magic040/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern StepRoutines4 D_801EEC10;
extern Pos2          D_801EFC74[][2];
extern Pos2          D_801EFCCC[][2];
extern u8            D_801EFD24[];
extern MagicModule   g_BMagicModule;

/* func_801EF430 */
void BMagic_EnlightenAnchorToActor(void* task);
void BMagic_DrawShrinkingRing(void);
/* func_801EF600 */
void BMagic_EnlightenRaysDrawLines(u8 start, u16 radius);

#endif
