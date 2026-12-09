#include "magic066_03.h"

GuestCallback D_801F0080[3] ALIGNED(4) = {GUEST_CELL(BMagic_TsunamiRingsStart), GUEST_CELL(BMagic_TsunamiRingsGrow),
                                          GUEST_CELL(BMagic_TsunamiRingsEnd)};
Vec3S32       D_801F008C[3] ALIGNED(4) = {
    {0,      0,      12582912},
    {-16384, -32768, 0       },
    {16384,  -32768, 0       }
};
u8 D_801F00B0[4] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00};
