#ifndef OVERLAY_BMAGIC_MAGIC046_03_H
#define OVERLAY_BMAGIC_MAGIC046_03_H

/* The bmagic/magic046/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern StepHandlers3 D_801EEC10;

extern StepHandlers3 D_801EEC1C;
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect  D_801EFF3C[];
#define BMAGIC_EFFECT_SLOTS D_801EFF3C
#define BMAGIC_EFFECT_COUNT BATTLE_EFFECT_COUNT

/* func_801EF7E8 */

/* func_801EFC48 */

void BMagic_FirebreathBreathMoteFade(void);
void BMagic_FirebreathBreathMoteFlow(void);
void BMagic_FirebreathBreathMoteStart(void);

void BMagic_FirebreathBreathRun(void);
void Effect_DispatchStep(void);

#endif
