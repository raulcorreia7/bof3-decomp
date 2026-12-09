#include "area087_13.h"

/* D_801F57EC */
Vec2U16 g_FlockVelocity[4] ALIGNED(4) = {
    {0,     57344},
    {57344, 0    },
    {0,     8192 },
    {8192,  0    }
};
/* D_801F57FC */
u8 g_FlockScript[4][2] ALIGNED(4) = {
    {0x00, 0x00},
    {0x00, 0x01},
    {0x01, 0x00},
    {0x01, 0x01}
};
GuestCallback D_801F5804[2] ALIGNED(4) = {GUEST_CELL(func_801F4640), GUEST_CELL(Area_StepStreamSetDrawMode)};
