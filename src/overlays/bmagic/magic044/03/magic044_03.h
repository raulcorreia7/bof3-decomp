#ifndef OVERLAY_BMAGIC_MAGIC044_03_H
#define OVERLAY_BMAGIC_MAGIC044_03_H

/* The bmagic/magic044/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* BMagic_EvilEyeSparkDraw */
/* s_BMagicEvilEyeBeamStepHandlers */
/* s_BMagicEvilEyeBeamStepHandlers */
/* D_801F0A1C */
/* g_BMagicEvilEyeSparkStepHandlers */
/* D_801F0A2C */
extern Callback         g_BMagicEvilEyeSparkStepHandlers[];
/* D_801F0A38 */
extern BMagicTrailPoint BMagic_Trail[][BMAGIC_TRAIL_LENGTH];
/* func_801F0390 */

void Effect_EndTrail(void);
void BMagic_EvilEyeSparkFade(void);
void BMagic_EvilEyeSparkGrow(void);
void BMagic_EvilEyeSparkStart(void);

void Battle_StepRangeToward(VECTOR pos, s16 step);

#endif
