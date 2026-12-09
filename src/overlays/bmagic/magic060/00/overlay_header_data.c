#include "magic060_00.h"

/* D_801EEC04 */
BMagicIdentifyStepHandlers g_BMagicIdentifyStepHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_IdentifyStart), GUEST_FN(BMagic_IdentifyWaitOpen), GUEST_FN(BMagic_IdentifyShowTimed),
     GUEST_FN(BMagic_IdentifyShowUntilInput), GUEST_FN(BMagic_IdentifyEnd)}
};
u8 D_801EEC18[4] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00};
