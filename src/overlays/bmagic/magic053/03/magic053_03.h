#ifndef OVERLAY_BMAGIC_MAGIC053_03_H
#define OVERLAY_BMAGIC_MAGIC053_03_H

/* The bmagic/magic053/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"
#include "sys/scene.h"
#include "battle/bmagic.h"

extern s16          D_1F800004;
extern u16          D_1F80000A;
extern Callback     D_801F056C[];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801F0578[];
#define BMAGIC_EFFECT_SLOTS D_801F0578
#define BMAGIC_EFFECT_COUNT 32
void BMagic_DispatchEffectModeAt6(void);
void BMagic_LavaburstRecordDraw(void);

extern StepHandlers3 g_BMagicLavaburstStepHandlers;

extern Callback g_BMagicLavaburstChildHandlers[];

void BMagic_LavaburstStart(void);
void Effect_RequestTargetOnTimerZero(void);
void BMagic_LavaburstChildEnd(void);
void BMagic_LavaburstChildLaunch(void);
void BMagic_LavaburstChildQuake(void);
void BMagic_LavaburstChildRise(void);
void BMagic_LavaburstChildSettle(void);
void BMagic_CombustionSparkPlace(void);
void func_801EFF24(void);

void BMagic_LavaburstChildRun(void);

#endif
