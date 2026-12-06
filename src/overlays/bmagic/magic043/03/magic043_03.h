#ifndef OVERLAY_BMAGIC_MAGIC043_03_H
#define OVERLAY_BMAGIC_MAGIC043_03_H

/* The bmagic/magic043/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern StepHandlers5 g_BMagicWardOfLightStepHandlers;

extern Callback     D_801EFC8C[];
extern u16          D_801EFC9C[];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801EFCA4[];
#define BMAGIC_EFFECT_SLOTS D_801EFCA4
#define BMAGIC_EFFECT_COUNT 64
/* func_800AED5C */
u8 Battle_TryStatChange(s32 stat_index, u32 battler_index);

void BMagic_WardOfLightBrighten(void);
void BMagic_WardOfLightFade(void);
void func_801EED30(void);
void func_801EEEF0(void);

void BMagic_WardOfLightMoteFly(void);
void BMagic_WardOfLightMoteGrow(void);
void BMagic_WardOfLightMoteLaunch(void);
void func_801EF64C(void);

void BMagic_WardOfLightMoteRun(void);

#endif
