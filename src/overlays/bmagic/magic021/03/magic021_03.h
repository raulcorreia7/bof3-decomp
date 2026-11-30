#ifndef OVERLAY_BMAGIC_MAGIC021_03_H
#define OVERLAY_BMAGIC_MAGIC021_03_H

/* The bmagic/magic021/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"
#include "battle/bmagic.h"

extern s16 g_ScratchPadHalves;
extern s16 D_1F800004;

/* D_801EFE08 */
extern Callback     g_BMagicBonebreakMoteRoutines[];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801EFE14[];
#define BMAGIC_EFFECT_SLOTS D_801EFE14
#define BMAGIC_EFFECT_COUNT 64
/* func_801EF534 */
void BMagic_DispatchEffectModeAt1(void);

/* D_801EEC04 */
extern StepHandlers3 g_BMagicBonebreakStepRoutines;

extern StepHandlers6 D_801EEC10;
extern MagicModule   g_BMagicModule;

#endif
