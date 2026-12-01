#ifndef OVERLAY_BMAGIC_MAGIC044_03_H
#define OVERLAY_BMAGIC_MAGIC044_03_H

/* The bmagic/magic044/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* BMagic_EvilEyeSparkDraw */
/* g_BMagicEvilEyeBeamStepHandlers */
/* g_BMagicEvilEyeBeamStepHandlers */
extern Callback         g_BMagicEvilEyeBeamStepHandlers[];
/* g_BMagicEvilEyeSparkStepHandlers */
extern Callback         g_BMagicEvilEyeSparkStepHandlers[];
extern BMagicTrailPoint BMagic_Trail[][BMAGIC_TRAIL_LENGTH];

void BMagic_EvilEyeBeamAim(void);
void BMagic_EvilEyeBeamTrail(void);
void Effect_EndTrail(void);
void func_801EF138(void);
void BMagic_EvilEyeSparkFade(void);
void BMagic_EvilEyeSparkGrow(void);
void BMagic_EvilEyeSparkStart(void);

void Battle_StepRangeToward(VECTOR pos, s16 step);

#endif
