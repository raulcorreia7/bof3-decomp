#ifndef OVERLAY_BMAGIC_MAGIC222_03_H
#define OVERLAY_BMAGIC_MAGIC222_03_H

/* The bmagic/magic222/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern s16      D_1F800004;
extern u16      D_1F80000A;
extern Callback g_BMagicCombustionActorStepHandlers[];
extern Callback g_BMagicCombustionShadowStepHandlers[];

extern Callback g_BMagicCombustionSparkStepHandlers[];
void            Effect_SetActorMatrix_801F0168(void);
void            BMagic_CombustionDrawSpark(void);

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
