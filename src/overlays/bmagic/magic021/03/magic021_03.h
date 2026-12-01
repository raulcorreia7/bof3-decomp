#ifndef OVERLAY_BMAGIC_MAGIC021_03_H
#define OVERLAY_BMAGIC_MAGIC021_03_H

/* The bmagic/magic021/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"
#include "battle/bmagic.h"

extern s16 g_ScratchPadHalves;
extern s16 D_1F800004;

/* D_801EFE08 */
extern Callback     g_BMagicBonebreakMoteHandlers[];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801EFE14[];
#define BMAGIC_EFFECT_SLOTS D_801EFE14
#define BMAGIC_EFFECT_COUNT 64

/* D_801EEC04 */
extern StepHandlers3 g_BMagicBonebreakStepHandlers;

extern StepHandlers6 D_801EEC10;

void BMagic_BonebreakEffectEnd(void);
void BMagic_BonebreakMoteLaunch(void);
void BMagic_BonebreakMoteRun(void);
void BMagic_BonebreakRunStep(void);
void Effect_CountUpByTwoAndStep(void);

#endif
