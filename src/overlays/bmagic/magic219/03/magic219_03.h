#ifndef OVERLAY_BMAGIC_MAGIC219_03_H
#define OVERLAY_BMAGIC_MAGIC219_03_H

/* The bmagic/magic219/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The ring radius, a word at scratch 0x00: the effect view names only halfwords there, so the word goes through the scratch math word view. */
#define MAGIC219_RING_RADIUS g_ScratchPad.cells.words[0]
/* The orbit angle, the word after it. */
#define MAGIC219_ORBIT_ANGLE g_ScratchPad.cells.words[1]

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
/* D_801EFA04 */
extern Callback     g_BMagicMagmaBreathRecordRoutines[];
extern BattleEffect D_801EFA14[];
#define BMAGIC_EFFECT_SLOTS D_801EFA14
#define BMAGIC_EFFECT_COUNT 32
u32 func_800AF720(s32 start, s32 end, s32 value);

/* D_801EEC04 */
extern StepHandlers4 g_BMagicMagmaBreathStepRoutines;
extern u8            D_801EF9E8[];
extern MagicModule   g_BMagicModule;

#endif
