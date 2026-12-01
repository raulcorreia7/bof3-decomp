#ifndef OVERLAY_BMAGIC_MAGIC067_03_H
#define OVERLAY_BMAGIC_MAGIC067_03_H

/* The bmagic/magic067/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern StepHandlers5 g_BMagicChillStepHandlers;
extern StepHandlers3 D_801EEC18;
/* g_BMagicChillRayStepHandlers */
/* D_801F04C8 */
extern Callback      g_BMagicChillRayStepHandlers[];
/* g_BMagicChillFlashStepHandlers */
/* D_801F04D8 */
extern Callback      g_BMagicChillFlashStepHandlers[];

void BMagic_ChillEnemyStart(void);
void BMagic_ChillSpawnMarks(void);
void BMagic_ChillStart(void);
void BMagic_ChillWaitChildren(void);
void Effect_AddActor(void);
void Effect_CountDownTimerCallSelector(void);
void Effect_End(void);
void BMagic_ChillEnemyRun(void);
void BMagic_ChillFlashRun(void);
void BMagic_ChillRayGrow(void);
void BMagic_ChillRayRun(void);
void BMagic_ChillRayStart(void);
void BMagic_DispatchEffectStepAt12(void);
void Effect_ArmCounterNextStep(void);
void Effect_CountDownAndStep(void);
void Effect_CountUpAndStep(void);
void Effect_Drift(void);
void Effect_QueueEntry(void);
void Effect_TickOnTimerZero(void);
void Effect_TickOnZeroTick(void);
void func_801EF4F4(void);

#endif
