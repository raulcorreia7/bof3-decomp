#include "area088_13.h"

/* D_801F6258 */
Vec2U16 g_FlockVelocity[4] ALIGNED(4) = {
    {0,     57344},
    {57344, 0    },
    {0,     8192 },
    {8192,  0    }
};
/* D_801F6268 */
u8 g_FlockScript[4][2] ALIGNED(4) = {
    {0x00, 0x00},
    {0x00, 0x01},
    {0x01, 0x00},
    {0x01, 0x01}
};
/* D_801F6270 */
GuestCallback g_AreaDispatchModeHandlers[2] ALIGNED(4) = {GUEST_CELL(func_801F5170),
                                                          GUEST_CELL(Area_StepStreamSetDrawMode)};
