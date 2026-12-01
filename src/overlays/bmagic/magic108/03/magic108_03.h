#ifndef OVERLAY_BMAGIC_MAGIC108_03_H
#define OVERLAY_BMAGIC_MAGIC108_03_H

/* The bmagic/magic108/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The four diamond corners RotTransPers4 projects. */

#define EFFECT_TICK_INCREMENT 8
#define EFFECT_TICK_LIMIT     0x80

/* battle/15 defines this as func_800AF3A0(VECTOR, s16). */
void Battle_StepRangeToward(s32, s32, s32, s32, s32);

extern Callback g_BMagicHypnotizeChildHandlers[];

#endif
