#include "boss052_16.h"

/* D_800C1800 */
OverlayHeader g_EmiOverlayHeader = {0x13E};
GuestCallback D_800C1804[3]      = {GUEST_CELL(Boss_InitCastOverlay), GUEST_CELL(Boss_StepCastOverlay),
                                    GUEST_CELL(Boss_ResetEffect)};
