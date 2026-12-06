#ifndef OVERLAY_BMAGIC_MAGIC043_03_H
#define OVERLAY_BMAGIC_MAGIC043_03_H

/* The bmagic/magic043/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801EFCA4[];
#define BMAGIC_EFFECT_SLOTS D_801EFCA4
#define BMAGIC_EFFECT_COUNT 64
/* func_800AED5C */
u8 Battle_TryStatChange(s32 stat_index, u32 battler_index);

void func_801EEEF0(void);

#endif
