#ifndef OVERLAY_BMAGIC_MAGIC039_03_H
#define OVERLAY_BMAGIC_MAGIC039_03_H

/* The bmagic/magic039/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern StepHandlers6 g_BMagicFocusAuraStepHandlers;
extern StepHandlers3 g_BMagicFocusMoteStepHandlers;

/* The red, green and blue of each colour row, indexed by the effect byte 0x04: the disc rows, the box rows and the flame rows. */
extern u8 g_BMagicFocusAuraDiscColors[][3];
extern u8 g_BMagicFocusMoteColors[][3];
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

#endif
