#ifndef OVERLAY_BMAGIC_MAGIC059_03_H
#define OVERLAY_BMAGIC_MAGIC059_03_H

/* The bmagic/magic059/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The orbit angle cell the effect path keeps in the scratchpad. */
extern volatile s16 D_1F80000E;

extern u16 g_BattleEffectPalette[256];

/* The facing lookup that seeds the actor's effect timer. */
extern u32      D_801F065C[4];
extern Callback D_801F0670[];
extern Callback g_BMagicTornadoMoteTaskHandlers[];

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801F0694[];
#define BMAGIC_EFFECT_SLOTS D_801F0694
#define BMAGIC_EFFECT_COUNT 24

void BMagic_TornadoStart(void);

#endif
