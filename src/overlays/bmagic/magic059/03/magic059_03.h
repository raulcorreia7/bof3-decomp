#ifndef OVERLAY_BMAGIC_MAGIC059_03_H
#define OVERLAY_BMAGIC_MAGIC059_03_H

/* The bmagic/magic059/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The orbit angle cell the effect path keeps in the scratchpad. */

/* D_8003AC00 */

/* The facing lookup that seeds the actor's effect timer. */
extern u32           g_BMagicTornadoFacingPhases[4];
extern GuestCallback g_BMagicTornadoFunnelStepHandlers[];

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicTornadoEffects[];
#define BMAGIC_EFFECT_SLOTS g_BMagicTornadoEffects
#define BMAGIC_EFFECT_COUNT 24

#endif
