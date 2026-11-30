#ifndef OVERLAY_BMAGIC_MAGIC066_03_H
#define OVERLAY_BMAGIC_MAGIC066_03_H

/* The bmagic/magic066/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801F006C */
extern Callback    g_BMagicTsunamiWaveRoutines[];
extern Vec3S32     D_801F008C[];
extern u8          D_801F00B0[];
extern MagicModule g_BMagicModule;

void func_801EF984(void);
/* func_801EFCC8 */
void BMagic_TsunamiRingDrawQuads(void);
void func_801EFFB0(void);

#endif
