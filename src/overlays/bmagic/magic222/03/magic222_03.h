#ifndef OVERLAY_BMAGIC_MAGIC222_03_H
#define OVERLAY_BMAGIC_MAGIC222_03_H

/* The bmagic/magic222/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern s16      D_1F800004;
extern u16      D_1F80000A;
/* D_801F0D64 */
extern Callback g_BMagicCombustionActorStepHandlers[];
/* D_801F0D7C */
extern Callback g_BMagicCombustionShadowStepHandlers[];

/* D_801F0D8C */
extern Callback g_BMagicCombustionSparkStepHandlers[];
/* func_801F0168 */
void            Effect_SetActorMatrix_801F0168(void);
/* func_801F0218 */
void            BMagic_CombustionDrawSpark(void);

/* D_801F0D98 */
extern Callback g_BMagicCombustionWaveStepHandlers[];

void BMagic_CombustionActorFade(void);
void BMagic_CombustionActorFall(void);
void BMagic_CombustionActorPlace(void);
void BMagic_CombustionActorSpawnWave(void);
void Effect_StartTint(void);
void Effect_SwingCameraAngle(void);
void BMagic_CombustionShadowGrow(void);
void BMagic_CombustionShadowPlace(void);
void Effect_CountDownAndStep(void);
void Effect_TickOnTimerZero(void);
void BMagic_CombustionSparkEnd(void);
void BMagic_CombustionSparkFly(void);
void BMagic_CombustionSparkPlace(void);
void BMagic_CombustionWaveEnd(void);
void BMagic_CombustionWavePlace(void);
void BMagic_CombustionWaveRise(void);
void BMagic_CombustionWaveWait(void);
void Effect_CountUpByTwoAndStep(void);

#endif
