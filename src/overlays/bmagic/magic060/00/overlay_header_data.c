#include "magic060_00.h"

/* D_801EEC04 */
BMagicIdentifyStepHandlers g_BMagicIdentifyStepHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_IdentifyStart), GUEST_CELL(BMagic_IdentifyWaitOpen), GUEST_CELL(BMagic_IdentifyShowTimed),
     GUEST_CELL(BMagic_IdentifyShowUntilInput), GUEST_CELL(BMagic_IdentifyEnd)}
};
u8 D_801EEC18[4] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00};
