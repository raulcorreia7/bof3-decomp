#ifndef OVERLAY_BMAGIC_MAGIC039_03_H
#define OVERLAY_BMAGIC_MAGIC039_03_H

/* The bmagic/magic039/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC10 */
extern StepHandlers6 g_BMagicFocusAuraStepHandlers;
/* D_801EEC28 */
extern StepHandlers3 g_BMagicFocusMoteStepHandlers;

/* The red, green and blue of each colour row, indexed by the effect byte 0x04: the disc rows, the box rows and the flame rows. */
/* D_801F0404 */
extern u8 g_BMagicFocusAuraDiscColors[][3];
/* D_801F040C */
extern u8 g_BMagicFocusMoteColors[][3];
/* D_801F0414 */
extern u8 g_BMagicFocusAuraRingColors[][3];

/* The start phase each of the eight pieces adds to 9, indexed by piece. */
extern u8 D_801F041C[];

void BMagic_FocusAuraBrighten(void);
void BMagic_FocusAuraEnd(void);
void BMagic_FocusAuraGrow(void);
void BMagic_FocusAuraSwell(void);
void BMagic_FocusMoteGrow(void);
void BMagic_FocusMoteStart(void);
void Effect_CountDownTimer(void);
void func_801EF070(void);
void func_801EF320(void);

void BMagic_FocusAuraRun(void);
void BMagic_FocusMoteRun(void);

#endif
