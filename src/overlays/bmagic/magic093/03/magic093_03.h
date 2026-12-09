#ifndef OVERLAY_BMAGIC_MAGIC093_03_H
#define OVERLAY_BMAGIC_MAGIC093_03_H

/* The bmagic/magic093/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

FAKE_ALIAS_DECL(u16 D_1F80000A);

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern GuestCallback g_BMagicInfernoSparkStepHandlers[];
extern BattleEffect  g_BMagicInfernoEffects[];
void                 BMagic_InfernoEnd(void);
#define BMAGIC_EFFECT_SLOTS         g_BMagicInfernoEffects
#define BMAGIC_EFFECT_COUNT         32
#define BMAGIC_EFFECT_SETUP_HANDLER BMagic_InfernoStart
#define BMAGIC_EFFECT_START_HANDLER BMagic_InfernoEnd
#define BMAGIC_EFFECT_SLOT_STEP     BMagic_InfernoSlotUpdate

#endif
