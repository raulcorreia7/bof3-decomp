#ifndef OVERLAY_BMAGIC_MAGIC044_03_H
#define OVERLAY_BMAGIC_MAGIC044_03_H

/* The bmagic/magic044/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* BMagic_EvilEyeSparkDraw */
/* g_BMagicEvilEyeBeamStepHandlers */
/* g_BMagicEvilEyeBeamStepHandlers */
/* D_801F0A1C */
extern Callback         g_BMagicEvilEyeBeamStepHandlers[];
/* g_BMagicEvilEyeSparkStepHandlers */
/* D_801F0A2C */
extern Callback         g_BMagicEvilEyeSparkStepHandlers[];
/* D_801F0A38 */
extern BMagicTrailPoint BMagic_Trail[][BMAGIC_TRAIL_LENGTH];
/* func_801F0390 */

void BMagic_EvilEyeBeamAim(void);
void BMagic_EvilEyeBeamTrail(void);
void Effect_EndTrail(void);
void func_801EF138(void);
void BMagic_EvilEyeSparkFade(void);
void BMagic_EvilEyeSparkGrow(void);
void BMagic_EvilEyeSparkStart(void);

void BMagic_EvilEyeBeamRun(void);
void BMagic_EvilEyeSparkRun(void);

#endif
