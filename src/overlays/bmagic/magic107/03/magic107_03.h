#ifndef OVERLAY_BMAGIC_MAGIC107_03_H
#define OVERLAY_BMAGIC_MAGIC107_03_H

/* The bmagic/magic107/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

#define EFFECT_TICK_INCREMENT 1
#define EFFECT_TICK_LIMIT     0xC0
extern s32 D_1F80000C;

/* Column views of g_BattleEffects: BMagic_SleepStart stores through them because member stores let the g_BattleActiveActor load move above the target store. */
extern u8          D_801EC338[];
extern u8          D_801EC364[];
extern u8          D_801EC368[];
extern u8          D_801EC36C[];
extern u8          D_801EC3A4[];
extern Callback    g_BMagicSleepChildRoutines[];
extern MagicModule g_BMagicModule;

void func_801EED40(void);

#endif
