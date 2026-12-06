#ifndef OVERLAY_BMAGIC_MAGIC111_03_H
#define OVERLAY_BMAGIC_MAGIC111_03_H

/* The bmagic/magic111/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern Callback D_801EFAA8[];

/* The two colour angles of the full-screen glow, kept as scratch halfwords. */
extern s16 g_ScratchPadHalves[];
extern s16 D_1F800002;

extern const StepHandlers3 D_801EEC10;

extern Callback D_801EFAB8[];

void Effect_End(void);
void func_801EF0F0(void);
void Effect_CountDownAndStep(void);
void Effect_CountUpAndStep(void);
void Effect_CountUpByTwoAndStep(void);
void Effect_TickOnTimerZero(void);
void Effect_TickOnTimerZero_801EF914(void);
void func_801EF1D4(void);
void func_801EF870(void);

void func_801EF03C(void);
void func_801EF7F8(void);

#endif
