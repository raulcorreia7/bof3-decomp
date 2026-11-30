#ifndef OVERLAY_BMAGIC_MAGIC088_03_H
#define OVERLAY_BMAGIC_MAGIC088_03_H

/* The bmagic/magic088/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

s32 func_801EF34C(void);

#include "overlays/battle/battle/15/battle_15.h"

extern Callback D_801EEC04[];
extern Callback D_801F0030[];
/* func_801EF68C */
void            BMagic_MolassesDrawFan(void);

/* The red, green and blue weight of each of the six bands, one table per effect index (byte 0x04). */
extern u8          D_801EFFE0[][6][3];
extern s32         D_801F003C[];
extern Callback    D_801F005C[];
extern u8          g_BMagicMolassesDrawWaveStepRoutines[][6][3];
extern MagicModule g_BMagicModule;
void               func_801EFAE8(void);
/* func_801EFB34 */
void               BMagic_MolassesDrawWave(void);

#endif
