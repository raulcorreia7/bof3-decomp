#include "magic021_03.h"

/* D_801EFE00 */
Callback g_BMagicEffectModeHandlers[2] ALIGNED(4)    = {(Callback)BMagic_BonebreakUpdateStep,
                                                        (Callback)BMagic_BonebreakMoteUpdate};
/* D_801EFE08 */
Callback g_BMagicBonebreakMoteHandlers[3] ALIGNED(4) = {
    (Callback)BMagic_BonebreakMoteLaunch, (Callback)Effect_CountUpByTwoAndStep, (Callback)BMagic_BonebreakEffectEnd};
BattleEffect D_801EFE14[64] ALIGNED(4) = {{0}};
