#ifndef OVERLAY_BMAGIC_MAGIC173_03_H
#define OVERLAY_BMAGIC_MAGIC173_03_H

/* The bmagic/magic173/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The counter (byte 0x09) drops by 4 per frame. */
#define EFFECT_TIMER_TICK 4
/* D_801F0990 */
extern Callback g_BMagicIntimidateStreakStepHandlers[];
/* D_801F09A0 */
extern Callback g_BMagicIntimidateImpactStepHandlers[];

/* D_801F09B0 */
extern BMagicTrailPoint BMagic_Trail[][BMAGIC_TRAIL_LENGTH];
extern MagicModule      g_BMagicModule;

/* func_800AF3A0 */
void Battle_StepRangeToward(VECTOR pos, s16 step);
/* func_801F02B0 */
/* func_801F03A0 */

#endif
