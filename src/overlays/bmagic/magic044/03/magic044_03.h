#ifndef OVERLAY_BMAGIC_MAGIC044_03_H
#define OVERLAY_BMAGIC_MAGIC044_03_H

/* The bmagic/magic044/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* BMagic_EvilEyeSparkDraw */
extern Callback         D_801F0A1C[];
extern Callback         D_801F0A2C[];
/* D_801F0A38 */
extern BMagicTrailPoint BMagic_Trail[][BMAGIC_TRAIL_LENGTH];
extern MagicModule      g_BMagicModule;
/* func_801F0390 */
/* func_801F06D8 */
void                    BMagic_EvilEyeSparkDraw(void);

#endif
