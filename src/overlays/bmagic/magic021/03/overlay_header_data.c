#include "magic021_03.h"

/* D_801EEC04 */
BMagicBonebreakStepHandlers g_BMagicBonebreakStepHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_BonebreakStart), GUEST_CELL(Effect_ReleaseActiveBattlerOnTickerZero),
     GUEST_CELL(Effect_StartPlaying)}
};
/* D_801EEC10 */
BMagicBonebreakSequenceStepHandlers g_BMagicBonebreakHitStepHandlers ALIGNED(4) = {
    {GUEST_CELL(Effect_SetDuration), GUEST_CELL(BMagic_BonebreakSpawn), GUEST_CELL(BMagic_BonebreakWaitScript),
     GUEST_CELL(BMagic_BonebreakFade), GUEST_CELL(BMagic_BonebreakWaitTick), GUEST_CELL(Effect_End)}
};
