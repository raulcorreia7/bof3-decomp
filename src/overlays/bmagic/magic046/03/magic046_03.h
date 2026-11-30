#ifndef OVERLAY_BMAGIC_MAGIC046_03_H
#define OVERLAY_BMAGIC_MAGIC046_03_H

/* The bmagic/magic046/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern StepRoutines3 D_801EEC10;

extern StepRoutines3 D_801EEC1C;
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect  D_801EFF3C[];
extern MagicModule   g_BMagicModule;
#define BMAGIC_EFFECT_SLOTS D_801EFF3C
#define BMAGIC_EFFECT_COUNT BATTLE_EFFECT_COUNT
void func_801EED28(void);

void func_801EF324(void);

/* func_801EF7E8 */

void BMagic_FirebreathBreathMoteDraw(void);

/* func_801EFC48 */

void BMagic_FirebreathBreathMoteDrawFlare(void);

#endif
