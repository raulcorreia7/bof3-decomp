#ifndef OVERLAY_BMAGIC_MAGIC103_03_H
#define OVERLAY_BMAGIC_MAGIC103_03_H

/* The bmagic/magic103/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The effects the task starts: header.mode picks the handler g_BMagicEffectModeHandlers runs. */
typedef enum BMagicSimoonEffectMode {
    BMAGIC_SIMOON_EFFECT_DOME   = 0,
    BMAGIC_SIMOON_EFFECT_GLOW   = 1,
    BMAGIC_SIMOON_EFFECT_SHADOW = 2
} BMagicSimoonEffectMode;

/* D_801F07A0 */
extern Callback g_BMagicSimoonDomeStepHandlers[];
/* D_801F07AC */
extern Vec3S32  g_BMagicSimoonGlowOffsets[];

/* D_801F07C4 */
extern Callback g_BMagicSimoonGlowStepHandlers[];

/* D_801F07D4 */
extern Callback g_BMagicSimoonShadowStepHandlers[];

void BMagic_SimoonDomeEnd(void);
void BMagic_SimoonDomeGrow(void);
void BMagic_SimoonDomePlace(void);
void BMagic_SimoonGlowEnd(void);
void BMagic_SimoonGlowGrow(void);
void BMagic_SimoonGlowPlace(void);
void BMagic_SimoonGlowRise(void);
void BMagic_SimoonShadowGrow(void);
void BMagic_SimoonShadowPlace(void);
void Effect_CountDownTimerCapped(void);
void Effect_CountUpAndStepAt30(void);

#endif
