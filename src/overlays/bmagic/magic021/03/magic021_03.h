#ifndef OVERLAY_BMAGIC_MAGIC021_03_H
#define OVERLAY_BMAGIC_MAGIC021_03_H

/* The bmagic/magic021/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern s16 g_ScratchPadHalves;
extern s16 D_1F800004;

/* D_801EFE08 */
extern Callback     g_BMagicBonebreakMoteHandlers[];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801EFE14[];
#define BMAGIC_EFFECT_SLOTS D_801EFE14
#define BMAGIC_EFFECT_COUNT 64

typedef struct BMagicBonebreakStepHandlers {
    Callback steps[3];
} BMagicBonebreakStepHandlers;

ASSERT_SIZE(BMagicBonebreakStepHandlers, 0x0C);

typedef struct BMagicBonebreakSequenceStepHandlers {
    Callback steps[6];
} BMagicBonebreakSequenceStepHandlers;

ASSERT_SIZE(BMagicBonebreakSequenceStepHandlers, 0x18);

/* D_801EEC04 */
extern BMagicBonebreakStepHandlers g_BMagicBonebreakStepHandlers;

/* D_801EEC10 */
extern const BMagicBonebreakSequenceStepHandlers g_BMagicBonebreakHitStepHandlers;

#endif
