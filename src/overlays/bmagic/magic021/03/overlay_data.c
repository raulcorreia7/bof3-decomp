#include "magic021_03.h"

/* D_801EFE00 */
GuestCallback g_BMagicEffectModeHandlers[2] ALIGNED(4)    = {GUEST_CELL(BMagic_BonebreakUpdateStep),
                                                             GUEST_CELL(BMagic_BonebreakMoteUpdate)};
/* D_801EFE08 */
GuestCallback g_BMagicBonebreakMoteHandlers[3] ALIGNED(4) = {GUEST_CELL(BMagic_BonebreakMoteLaunch),
                                                             GUEST_CELL(Effect_CountUpByTwoAndStep),
                                                             GUEST_CELL(BMagic_BonebreakEffectEnd)};
BattleEffect  D_801EFE14[64] ALIGNED(4)                   = {{0}};
