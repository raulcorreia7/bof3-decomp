#include "magic021_03.h"

/* D_801EEC04 */
BMagicBonebreakStepHandlers g_BMagicBonebreakStepHandlers ALIGNED(4) = {{(Callback)BMagic_BonebreakStart, (Callback)Effect_ReleaseActiveBattlerOnTickerZero, (Callback)Effect_StartPlaying}};
Callback                                                  bonebreak_data[6] ALIGNED(4) = {(Callback)Effect_SetDuration,   (Callback)BMagic_BonebreakSpawn,    (Callback)BMagic_BonebreakWaitScript,
                                                                                          (Callback)BMagic_BonebreakFade, (Callback)BMagic_BonebreakWaitTick, (Callback)Effect_End};
