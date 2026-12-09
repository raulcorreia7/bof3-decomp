#include "magic021_03.h"

/* D_801EEC04 */
BMagicBonebreakStepHandlers g_BMagicBonebreakStepHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_BonebreakStart), GUEST_FN(Effect_ReleaseActiveBattlerOnTickerZero),
     GUEST_FN(Effect_StartPlaying)}
};
/* D_801EEC10 */
BMagicBonebreakSequenceStepHandlers g_BMagicBonebreakHitStepHandlers ALIGNED(4) = {
    {GUEST_FN(Effect_SetDuration), GUEST_FN(BMagic_BonebreakSpawn), GUEST_FN(BMagic_BonebreakWaitScript),
     GUEST_FN(BMagic_BonebreakFade), GUEST_FN(BMagic_BonebreakWaitTick), GUEST_FN(Effect_End)}
};
