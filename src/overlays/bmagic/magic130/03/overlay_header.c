#include "magic130_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {0x1A0,
                              {{GUEST_CELL(BMagic_VenomStart), GUEST_CELL(Effect_RequestTargetOnTimerZero),
                                GUEST_CELL(Effect_MarkDamagedOnZeroTick)}}};
