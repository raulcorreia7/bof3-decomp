#include "magic169_03.h"

/* D_801EEC04 */
BMagicBenedictionStepHandlers g_BMagicBenedictionStepHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_BenedictionStart), GUEST_CELL(BMagic_BenedictionSpawn), GUEST_CELL(BMagic_BenedictionWait),
     GUEST_CELL(Effect_StartPlaying)}
};
/* D_801EEC14 */
BMagicBenedictionSequenceStepHandlers g_BMagicBenedictionRunStepHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_BenedictionChildStart), GUEST_CELL(BMagic_BenedictionMemberFadeStart),
     GUEST_CELL(BMagic_BenedictionMemberFadeUp), GUEST_CELL(Effect_NextStepUnderTickLimit),
     GUEST_CELL(BMagic_BenedictionChildFade), GUEST_CELL(BMagic_BenedictionMemberEnd)}
};
/* D_801EEC2C */
BMagicDrawRingsStepHandlers BMagic_EffectStepHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_BenedictionMoteLaunch), GUEST_CELL(Effect_RingSpreadRise), GUEST_CELL(Effect_RingSpreadFade)}
};
