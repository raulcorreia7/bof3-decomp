#ifndef OVERLAY_BMAGIC_MAGIC108_03_H
#define OVERLAY_BMAGIC_MAGIC108_03_H

/* The bmagic/magic108/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The four diamond corners RotTransPers4 projects. */

#define EFFECT_TICK_INCREMENT 8
#define EFFECT_TICK_LIMIT     0x80

/* func_800AF3A0 */
/* battle/15 defines this as func_800AF3A0(VECTOR, s16). */
void Battle_StepRangeToward(s32 vx, s32 vy, s32 vz, s32 pad, s32 step);

#endif
