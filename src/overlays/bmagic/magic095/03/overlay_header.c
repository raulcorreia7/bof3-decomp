#include "magic095_03.h"

static EMIModuleId s_BMagicModuleId                           = 0x181;
/* D_801EEC04 */
GuestCallback      g_BMagicIceblastModeHandlers[5] ALIGNED(4) = {
    GUEST_CELL(BMagic_IceblastStart), GUEST_CELL(BMagic_IceblastChill), GUEST_CELL(BMagic_IceblastRise),
    GUEST_CELL(BMagic_IceblastSink), GUEST_CELL(BMagic_IceblastEnd)};
