#ifndef OVERLAY_BMAGIC_MAGIC223_03_H
#define OVERLAY_BMAGIC_MAGIC223_03_H

/* The bmagic/magic223/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern s32 D_1F800004;

extern s32      D_1F800008;
extern s32      D_1F80000C;
/* D_801EFC40 */
extern Callback g_BMagicTempestGustModeHandlers[];
/* D_801EFC44 */
extern Callback g_BMagicTempestGustStepHandlers[];

/* The four facing angle offsets the wind sway adds to the phase. */
extern s32          g_BMagicTempestFacingAngles[];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicTempestEffects[];
#define BMAGIC_EFFECT_SLOTS     g_BMagicTempestEffects
#define BMAGIC_EFFECT_COUNT     64
#define BMAGIC_EFFECT_SLOT_STEP BMagic_TempestGustUpdate
/* D_801EEC04 */
extern MagicModuleStepHandlers g_BMagicOverlayModeHandlers;

void Effect_ArmCounterNextStep(void);
void Effect_CountUpAndStep(void);
void Effect_StepWhileTickUnderTwo(void);
void Effect_TickOnTimerZero(void);
void BMagic_TempestGustDrift(void);
void BMagic_TempestGustLaunch(void);
void BMagic_TempestGustSweep(void);

void BMagic_TempestGustStep(void);

/* func_801EF3C0 */
void BMagic_TempestGustUpdate(void);

void BMagic_TempestStart(void);
void Effect_RequestTargetOnTimerZero(void);
void BMagic_TempestEnd(void);

#endif
