#ifndef OVERLAY_BMAGIC_MAGIC039_03_H
#define OVERLAY_BMAGIC_MAGIC039_03_H

/* The bmagic/magic039/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC10 */
extern StepHandlers6 g_BMagicFocusAuraStepRoutines;
/* D_801EEC28 */
extern StepHandlers3 g_BMagicFocusMoteStepRoutines;

/* func_801EF758 */
void BMagic_FocusMoteDraw(void);

/* The red, green and blue of each colour row, indexed by the effect byte 0x04: the disc rows, the box rows and the flame rows. */
extern u8 D_801F0404[][3];
extern u8 D_801F040C[][3];
extern u8 D_801F0414[][3];

/* The start phase each of the eight pieces adds to 9, indexed by piece. */
extern u8          D_801F041C[];
extern u8          g_BMagicFocusMoteDrawStepRoutines[][3];
extern u8          g_BMagicFocusAuraDrawRingStepRoutines[][3];
extern u8          g_BMagicFocusAuraDrawDiscStepRoutines[][3];
extern MagicModule g_BMagicModule;

#endif
