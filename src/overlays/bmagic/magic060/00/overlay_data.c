#include "magic060_00.h"

GuestCallback D_801F0BDC[3] ALIGNED(4) = {GUEST_CELL(BMagic_IdentifyFadeStart), GUEST_CELL(BMagic_IdentifyFadeUp),
                                          GUEST_CELL(BMagic_IdentifyFadeDown)};
