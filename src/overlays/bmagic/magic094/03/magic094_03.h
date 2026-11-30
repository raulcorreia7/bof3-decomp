#ifndef OVERLAY_BMAGIC_MAGIC094_03_H
#define OVERLAY_BMAGIC_MAGIC094_03_H

/* The bmagic/magic094/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The first scratchpad word: the ring radius func_801EF710 stages. */
extern s32 D_1F800000_WORD[];

/* D_801EF988 */
extern Callback    g_BMagicFrostRingTaskRoutines[];
extern MagicModule g_BMagicModule;

/* func_801EED60 */
void BMagic_FrostWait(void);

#endif
