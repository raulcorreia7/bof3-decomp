#ifndef OVERLAY_BMAGIC_MAGIC088_03_H
#define OVERLAY_BMAGIC_MAGIC088_03_H

/* The bmagic/magic088/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

#include "overlays/battle/battle/15/battle_15.h"

extern Callback D_801EEC04[];

/* The red, green and blue weight of each of the six bands, one table per effect index (byte 0x04). */
extern u8          D_801EFFE0[][6][3];
/* D_801F0030 */
extern Callback    g_BMagicMolassesFanStepHandlers[];
extern s32         D_801F003C[];
/* D_801F005C */
extern Callback    g_BMagicMolassesWaveStepHandlers[];
extern u8          g_BMagicMolassesDrawWaveStepHandlers[][6][3];
extern MagicModule g_BMagicModule;

#endif
