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
extern BattleEffect D_801EFA14[];
#define BMAGIC_EFFECT_SLOTS D_801EFA14
#define BMAGIC_EFFECT_COUNT 32
u32 func_800AF720(u32 start, u32 end, u32 value);

/* battle/15 defines this as Battle_StepRangeToward(VECTOR, s16); magma_breath.c passes four words plus step. */
void Battle_StepRangeToward(s32 vx, s32 vy, s32 vz, s32 pad, s32 step);

#endif
