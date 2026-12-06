#ifndef OVERLAY_BMAGIC_MAGIC040_03_H
#define OVERLAY_BMAGIC_MAGIC040_03_H

/* The bmagic/magic040/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern const StepHandlers4 D_801EEC10;
extern Pos2                D_801EFC74[][2];
extern Pos2                D_801EFCCC[][2];
extern u8                  D_801EFD24[];

void BMagic_EnlightenRaysPlace(void);
void Effect_CountDownTimer(void);
void Effect_CountUpAndStepAt32(void);
void Effect_CountUpTimersAndStep(void);

u8 Battle_CanTarget(s32 selector, u32 battler_index);

#endif
