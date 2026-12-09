#include "magic105_03.h"

/* D_801F0048 */
GuestCallback g_BMagicEffectModeHandlers[1] ALIGNED(4) = {GUEST_CELL(BMagic_KyrieOrbUpdate)};
s16           D_801F004C[8] ALIGNED(4)                 = {-288, -192, -128, -64, 0, 64, 128, 224};
u8            D_801F005C[8][3] ALIGNED(4)              = {
    {0x01, 0x01, 0x01},
    {0x80, 0x01, 0x01},
    {0x80, 0x40, 0x01},
    {0x80, 0x80, 0x01},
    {0x01, 0x80, 0x01},
    {0x01, 0x01, 0x80},
    {0x40, 0x01, 0x80},
    {0x01, 0x01, 0x01}
};
GuestCallback D_801F0074[1] ALIGNED(4) = {GUEST_CELL(BMagic_KyrieMoteUpdate)};
