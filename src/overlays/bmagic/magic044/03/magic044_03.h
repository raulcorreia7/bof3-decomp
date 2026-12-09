#ifndef OVERLAY_BMAGIC_MAGIC044_03_H
#define OVERLAY_BMAGIC_MAGIC044_03_H

/* The bmagic/magic044/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801F0A2C */
extern GuestCallback    g_BMagicEvilEyeSparkStepHandlers[];
/* D_801F0A38 */
extern BMagicTrailPoint BMagic_Trail[][BMAGIC_TRAIL_LENGTH];

void Effect_EndTrail(void);
void BMagic_EvilEyeSparkFade(void);
void BMagic_EvilEyeSparkGrow(void);
void BMagic_EvilEyeSparkStart(void);

void Battle_StepRangeToward(VECTOR pos, s16 step);

void BMagic_EvilEyeBeamUpdate(void);
void BMagic_EvilEyeSparkUpdate(void);

#endif
