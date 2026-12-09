#include "boss051_16.h"

/* D_800C1800 */
OverlayHeader g_EmiOverlayHeader = {0x13D};
GuestCallback D_800C1804[4]      = {GUEST_CELL(Boss_InitStrikeEffect), GUEST_CELL(Boss_StepStrikeEffect),
                                    GUEST_CELL(Boss_EndStrikeEffect), GUEST_CELL(Effect_StartPlaying)};
