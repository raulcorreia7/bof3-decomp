#ifndef OVERLAY_BMAGIC_MAGIC146_03_H
#define OVERLAY_BMAGIC_MAGIC146_03_H

/* The bmagic/magic146/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"
#include "battle/bmagic.h"

extern Callback     g_BMagicNotingTargetStepHandlers[];
extern Callback     g_BMagicNotingQuadModeHandlers[];
/* g_BMagicNotingQuadStepHandlers */
extern Callback     g_BMagicNotingQuadStepHandlers[];
extern Vec3S32      D_801EF9D0[];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801EF9F4[];
#define BMAGIC_EFFECT_SLOTS D_801EF9F4
#define BMAGIC_EFFECT_COUNT 64

extern StepHandlers3 D_801EEC04;

#endif
