#include "boss050_16.h"

/* D_800C1800 */
OverlayHeader g_EmiOverlayHeader = {0x13C};
GuestCallback D_800C1804[3]      = {GUEST_CELL(Boss_StartAttackEffect), GUEST_CELL(Boss_StepAttackEffect),
                                    GUEST_CELL(Effect_PlayOnce)};
