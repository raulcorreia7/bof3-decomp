#include "magic169_03.h"

/* D_801EEC04 */
BMagicBenedictionStepHandlers g_BMagicBenedictionStepHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_BenedictionStart), GUEST_FN(BMagic_BenedictionSpawn), GUEST_FN(BMagic_BenedictionWait),
     GUEST_FN(Effect_StartPlaying)}
};
/* D_801EEC14 */
BMagicBenedictionSequenceStepHandlers g_BMagicBenedictionRunStepHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_BenedictionChildStart), GUEST_FN(BMagic_BenedictionMemberFadeStart),
     GUEST_FN(BMagic_BenedictionMemberFadeUp), GUEST_FN(Effect_NextStepUnderTickLimit),
     GUEST_FN(BMagic_BenedictionChildFade), GUEST_FN(BMagic_BenedictionMemberEnd)}
};
/* D_801EEC2C */
BMagicDrawRingsStepHandlers BMagic_EffectStepHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_BenedictionMoteLaunch), GUEST_FN(Effect_RingSpreadRise), GUEST_FN(Effect_RingSpreadFade)}
};
