#ifndef OVERLAY_BMAGIC_MAGIC096_03_H
#define OVERLAY_BMAGIC_MAGIC096_03_H

/* The bmagic/magic096/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The scratch words func_801F0164 sums the screen x, y and height of the living targets into, and their count; the effect view names only halfwords there, so the words go through the scratch math word view. */
#define MAGIC096_SUM_X     g_ScratchPad.cells.words[0]
#define MAGIC096_SUM_Y     g_ScratchPad.cells.words[1]
#define MAGIC096_SUM_Z     g_ScratchPad.cells.words[2]
#define MAGIC096_SUM_COUNT g_ScratchPad.cells.words[3]
void BMagic_DrawGlowRing(void);
void func_801F0164(void);

extern StepHandlers5 D_801EEC10;

/* The x and y offset from the battler each spawned effect starts at, one row per effect index (byte 0x04). */
extern Offset2     D_801F0408[];
/* D_801F0488 */
extern u8          g_BMagicBlizzardShardGrowStepRoutines[];
/* One byte per spawned effect. */
extern u8          D_801F0498[];
extern MagicModule g_BMagicModule;

#endif
