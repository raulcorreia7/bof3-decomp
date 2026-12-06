#ifndef OVERLAY_BMAGIC_MAGIC124_03_H
#define OVERLAY_BMAGIC_MAGIC124_03_H

/* The bmagic/magic124/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern const StepHandlers4 g_BMagicThundrBreathStepHandlers;
/* g_BMagicThundrBreathThunderSparkStepHandlers */
/* D_801F08F4 */
extern Callback            g_BMagicThundrBreathThunderSparkStepHandlers[];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect        D_801F0900[];
#define BMAGIC_EFFECT_SLOTS D_801F0900
#define BMAGIC_EFFECT_COUNT 64
void func_800B0118(void);

void BMagic_ThundrBreathStart(void);
void BMagic_ThundrBreathWaitBolts(void);
void Effect_RequestTargetOnTimerZero(void);

void BMagic_ThundrBreathThunderBoltAim(void);
void BMagic_ThundrBreathThunderBoltEnd(void);
void BMagic_ThundrBreathThunderBoltGrow(void);
void BMagic_ThundrBreathThunderBoltHold(void);
void BMagic_ThundrBreathThunderBoltTask(void);
void BMagic_ThundrBreathThunderSparkGrow(void);
void BMagic_ThundrBreathThunderSparkUpdate(void);
void BMagic_ThundrBreathThunderSparkStart(void);
void func_801F0368(void);

#endif
