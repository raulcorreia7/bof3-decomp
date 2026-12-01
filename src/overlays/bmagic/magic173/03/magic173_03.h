#ifndef OVERLAY_BMAGIC_MAGIC173_03_H
#define OVERLAY_BMAGIC_MAGIC173_03_H

/* The bmagic/magic173/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The counter (byte 0x09) drops by 4 per frame. */
#define EFFECT_TIMER_TICK 4
extern Callback g_BMagicIntimidateStreakStepHandlers[];
extern Callback g_BMagicIntimidateImpactStepHandlers[];

extern BMagicTrailPoint BMagic_Trail[][BMAGIC_TRAIL_LENGTH];

void Battle_StepRangeToward(VECTOR pos, s16 step);

#endif
