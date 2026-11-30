#ifndef OVERLAY_BMAGIC_MAGIC093_03_H
#define OVERLAY_BMAGIC_MAGIC093_03_H

/* The bmagic/magic093/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern u16 D_1F80000A;

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801F08D4[];
extern MagicModule  g_BMagicModule;
void                BMagic_InfernoEnd(void);
#define BMAGIC_EFFECT_SLOTS         D_801F08D4
#define BMAGIC_EFFECT_COUNT         32
#define BMAGIC_EFFECT_SETUP_HANDLER BMagic_InfernoStart
#define BMAGIC_EFFECT_START_HANDLER BMagic_InfernoEnd
#define BMAGIC_EFFECT_SLOT_STEP     BMagic_DispatchEffectModeAt4

#endif
