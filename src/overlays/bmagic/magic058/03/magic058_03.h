#ifndef OVERLAY_BMAGIC_MAGIC058_03_H
#define OVERLAY_BMAGIC_MAGIC058_03_H

/* The bmagic/magic058/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern u8  D_801EC2E4;
/* The scratchpad base read as a halfword: the radius the range test uses. */
extern s16 g_ScratchPadHalves;

/* D_801EEC04 */
extern StepHandlers3       g_BMagicSanctuaryStepHandlers;
/* D_801EEC10 */
extern const StepHandlers3 g_BMagicSanctuaryWaveStepHandlers;
/* D_801EEC1C */
extern const StepHandlers3 g_BMagicSanctuaryRippleStepHandlers;
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect        D_801EFEF4[];
#define BMAGIC_EFFECT_SLOTS D_801EFEF4
#define BMAGIC_EFFECT_COUNT 36

void func_801DE8C0(s32 index, s32 record_type, s32 text);

/* One claim byte per battler slot: set to -1 once the slot has drawn its effects. */
/* D_801F0FD4 */
extern s8 g_BMagicSanctuaryHitFlags[];

#endif
